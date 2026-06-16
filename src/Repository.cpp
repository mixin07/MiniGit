#include "Repository.h"
#include "FileUtils.h"
#include "DiffEngine.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <set>

Repository::Repository(const std::string& workingDir) 
    : workingDir_(workingDir), 
      mygitPath_(FileUtils::joinPath(workingDir, MYGIT_DIR)),
      stagingArea_(nullptr) {
    
    if (isInitialized()) {
        stagingArea_ = std::make_unique<StagingArea>(mygitPath_);
    }
}

// Initialize a new repository
void Repository::init() {
    if (isInitialized()) {
        throw std::runtime_error("Repository already initialized");
    }
    
    createDirectoryStructure();
    setupInitialState();
    
    std::cout << "Initialized empty Mini Git repository in " << mygitPath_ << "\n";
}

// Add file to staging area
void Repository::add(const std::string& filename) {
    validateInitialized();
    validateFileExists(filename);
    
    if (!stagingArea_) {
        stagingArea_ = std::make_unique<StagingArea>(mygitPath_);
    }
    
    std::string filepath = FileUtils::joinPath(workingDir_, filename);
    stagingArea_->addFile(filepath);
    
    std::cout << "Added " << filename << " to staging area\n";
}

// Commit staged files
void Repository::commit(const std::string& message) {
    validateInitialized();
    
    if (!stagingArea_) {
        stagingArea_ = std::make_unique<StagingArea>(mygitPath_);
    }
    
    if (stagingArea_->isEmpty()) {
        throw std::runtime_error("Nothing to commit (use \"mygit add\" to stage files)");
    }
    
    // Build commit from staging
    Commit newCommit = buildCommitFromStaging(message);
    newCommit.computeId();
    newCommit.save(mygitPath_);
    
    // Update HEAD
    writeHead(newCommit.getId());
    
    // Clear staging area
    stagingArea_->clear();
    
    std::cout << "[main " << newCommit.getId().substr(0, 7) << "] " << message << "\n";
    std::cout << newCommit.getFiles().size() << " file(s) committed\n";
}

// Display commit history
void Repository::log() {
    validateInitialized();
    
    std::string headId = readHead();
    if (headId.empty()) {
        std::cout << "No commits yet\n";
        return;
    }
    
    // Walk backwards through commits
    try {
        Commit current = Commit::load(mygitPath_, headId);
        
        while (true) {
            std::cout << current.toString() << "\n";
            
            if (current.getParentId().empty()) {
                break;
            }
            
            if (!Commit::exists(mygitPath_, current.getParentId())) {
                break;
            }
            
            current = Commit::load(mygitPath_, current.getParentId());
        }
    } catch (const std::exception& e) {
        throw std::runtime_error("Error reading commits: " + std::string(e.what()));
    }
}

// Show repository status
void Repository::status() {
    validateInitialized();
    
    std::cout << "On branch main\n\n";
    
    // Get staged files
    if (!stagingArea_) {
        stagingArea_ = std::make_unique<StagingArea>(mygitPath_);
    }
    
    auto staged = stagingArea_->getStagedFiles();
    if (!staged.empty()) {
        std::cout << "Changes to be committed:\n";
        for (const auto& entry : staged) {
            std::cout << "  new file: " << entry.filename << "\n";
        }
        std::cout << "\n";
    }
    
    // Get all working files and compare with ALL commits in history
    auto workingFiles = FileUtils::listFilesRecursive(workingDir_);
    
    // Collect all tracked files from entire history
    std::set<std::string> trackedFiles;
    std::string headId = readHead();
    if (!headId.empty()) {
        try {
            std::string currentId = headId;
            while (!currentId.empty()) {
                Commit commit = Commit::load(mygitPath_, currentId);
                for (const auto& entry : commit.getFiles()) {
                    trackedFiles.insert(entry.filename);
                }
                currentId = commit.getParentId();
                if (!Commit::exists(mygitPath_, currentId)) {
                    break;
                }
            }
        } catch (...) {
            // Error loading commits
        }
    }
    
    // Show untracked files (not staged and not in any commit)
    std::vector<std::string> untracked;
    for (const auto& file : workingFiles) {
        if (!stagingArea_->isStaged(file) && trackedFiles.find(file) == trackedFiles.end()) {
            untracked.push_back(file);
        }
    }
    
    if (!untracked.empty()) {
        std::cout << "Untracked files:\n";
        for (const auto& file : untracked) {
            std::cout << "  " << file << "\n";
        }
    }
}

// Show diff for a file
void Repository::diff(const std::string& filename) {
    validateInitialized();
    validateFileExists(filename);
    
    std::string headId = readHead();
    if (headId.empty()) {
        throw std::runtime_error("No commits yet");
    }
    
    try {
        Commit headCommit = Commit::load(mygitPath_, headId);
        auto files = headCommit.getFiles();
        
        // Find file in commit
        std::string fileHash;
        bool found = false;
        for (const auto& entry : files) {
            if (entry.filename == filename) {
                fileHash = entry.hash;
                found = true;
                break;
            }
        }
        
        if (!found) {
            throw std::runtime_error("File not in last commit: " + filename);
        }
        
        // Load current file content
        std::string workingContent = FileUtils::readFile(
            FileUtils::joinPath(workingDir_, filename)
        );
        
        // Try to load old file from objects/files/<hash>
        std::string filesPath = FileUtils::joinPath(
            FileUtils::joinPath(mygitPath_, OBJECTS_DIR), 
            FILES_DIR
        );
        std::string oldFilePath = FileUtils::joinPath(filesPath, fileHash);
        
        std::string oldContent = "(file not stored in history)";
        if (FileUtils::fileExists(oldFilePath)) {
            oldContent = FileUtils::readFile(oldFilePath);
        }
        
        // Generate diff
        std::string diff = DiffEngine::diffContent(oldContent, workingContent);
        
        std::cout << "diff --git a/" << filename << " b/" << filename << "\n";
        std::cout << "--- a/" << filename << " (committed)\n";
        std::cout << "+++ b/" << filename << " (working)\n";
        std::cout << diff;
        
    } catch (const std::exception& e) {
        throw std::runtime_error("Error in diff: " + std::string(e.what()));
    }
}

// Checkout a previous commit
void Repository::checkout(const std::string& commitId) {
    validateInitialized();
    
    if (!Commit::exists(mygitPath_, commitId)) {
        throw std::runtime_error("Commit not found: " + commitId);
    }
    
    try {
        Commit targetCommit = Commit::load(mygitPath_, commitId);
        
        // Restore files from the target commit
        int filesRestored = 0;
        std::string filesPath = FileUtils::joinPath(
            FileUtils::joinPath(mygitPath_, OBJECTS_DIR), 
            FILES_DIR
        );
        
        for (const auto& entry : targetCommit.getFiles()) {
            // Load file content from objects/files/<hash>
            std::string snapshotPath = FileUtils::joinPath(filesPath, entry.hash);
            
            if (FileUtils::fileExists(snapshotPath)) {
                std::string content = FileUtils::readFile(snapshotPath);
                std::string targetFile = FileUtils::joinPath(workingDir_, entry.filename);
                FileUtils::writeFile(targetFile, content);
                filesRestored++;
            }
        }
        
        // Update HEAD
        writeHead(commitId);
        
        std::cout << "Switched to commit " << commitId.substr(0, 7) << "\n";
        std::cout << "Restored " << filesRestored << " file(s)\n";
        
    } catch (const std::exception& e) {
        throw std::runtime_error("Error during checkout: " + std::string(e.what()));
    }
}

// Check if repository is initialized
bool Repository::isInitialized() const {
    return FileUtils::directoryExists(mygitPath_);
}

// Get current HEAD commit ID
std::string Repository::getCurrentHeadId() const {
    return readHead();
}

// Get current HEAD commit
Commit Repository::getCurrentHead() const {
    validateInitialized();
    std::string headId = readHead();
    if (headId.empty()) {
        throw std::runtime_error("No commits yet");
    }
    return Commit::load(mygitPath_, headId);
}

// Get path to .mygit directory
std::string Repository::getMiniGitPath() const {
    return mygitPath_;
}

// Create .mygit directory structure
void Repository::createDirectoryStructure() {
    FileUtils::createDirectory(mygitPath_);
    
    // Create objects/ directory
    std::string objectsPath = FileUtils::joinPath(mygitPath_, OBJECTS_DIR);
    FileUtils::createDirectory(objectsPath);
    
    // Create objects/commits/ subdirectory
    std::string commitsPath = FileUtils::joinPath(objectsPath, COMMITS_DIR);
    FileUtils::createDirectory(commitsPath);
    
    // Create objects/files/ subdirectory for storing file snapshots
    std::string filesPath = FileUtils::joinPath(objectsPath, FILES_DIR);
    FileUtils::createDirectory(filesPath);
    
    // Create staging/ directory
    FileUtils::createDirectory(FileUtils::joinPath(mygitPath_, STAGING_DIR));
}

// Setup initial state files
void Repository::setupInitialState() {
    // Create empty HEAD.txt
    writeHead("");
    
    // Create empty index.txt
    FileUtils::writeFile(FileUtils::joinPath(mygitPath_, INDEX_FILE), "");
    
    // Create config.txt
    std::string config = "name = Mini Git\nversion = 1.0\n";
    FileUtils::writeFile(FileUtils::joinPath(mygitPath_, CONFIG_FILE), config);
}

// Generate commit ID (hash-based)
std::string Repository::generateCommitId() const {
    return FileUtils::hashString(FileUtils::getCurrentTimestamp());
}

// Build commit from staged files
Commit Repository::buildCommitFromStaging(const std::string& message) {
    if (!stagingArea_) {
        throw std::runtime_error("Staging area not initialized");
    }
    
    Commit commit;
    commit.setMessage(message);
    
    // Set parent ID if HEAD exists
    std::string headId = readHead();
    if (!headId.empty()) {
        commit.setParentId(headId);
    }
    
    // Add all staged files to commit and store their content
    auto stagedFiles = stagingArea_->getStagedFiles();
    
    std::string filesPath = FileUtils::joinPath(
        FileUtils::joinPath(mygitPath_, OBJECTS_DIR), 
        FILES_DIR
    );
    FileUtils::createDirectory(filesPath);
    
    for (const auto& entry : stagedFiles) {
        // Store file content snapshot
        std::string stagedFilePath = FileUtils::joinPath(
            FileUtils::joinPath(mygitPath_, STAGING_DIR),
            entry.filename
        );
        
        if (FileUtils::fileExists(stagedFilePath)) {
            std::string content = FileUtils::readFile(stagedFilePath);
            std::string snapshotPath = FileUtils::joinPath(filesPath, entry.hash);
            FileUtils::writeFile(snapshotPath, content);
        }
        
        commit.addFile(entry.filename, entry.hash);
    }
    
    return commit;
}

// Read HEAD.txt
std::string Repository::readHead() const {
    std::string headPath = FileUtils::joinPath(mygitPath_, HEAD_FILE);
    if (!FileUtils::fileExists(headPath)) {
        return "";
    }
    std::string content = FileUtils::readFile(headPath);
    // Trim whitespace
    content.erase(content.find_last_not_of(" \n\r\t") + 1);
    return content;
}

// Write to HEAD.txt
void Repository::writeHead(const std::string& commitId) {
    std::string headPath = FileUtils::joinPath(mygitPath_, HEAD_FILE);
    FileUtils::writeFile(headPath, commitId);
}

// Validate repository is initialized
void Repository::validateInitialized() const {
    if (!isInitialized()) {
        throw std::runtime_error("Not a Mini Git repository");
    }
}

// Validate file exists
void Repository::validateFileExists(const std::string& filename) const {
    std::string filepath = FileUtils::joinPath(workingDir_, filename);
    if (!FileUtils::fileExists(filepath)) {
        throw std::runtime_error("File not found: " + filename);
    }
}
