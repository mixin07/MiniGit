#include "StagingArea.h"
#include "FileUtils.h"
#include "Common.h"
#include <sstream>
#include <iostream>

StagingArea::StagingArea(const std::string& mygitPath) : mygitPath_(mygitPath) {
    load();
}

// Add file to staging area
void StagingArea::addFile(const std::string& filepath) {
    // Read file
    std::string content = FileUtils::readFile(filepath);
    std::string hash = FileUtils::hashString(content);
    std::string filename = FileUtils::getFileName(filepath);
    
    // Store in staging directory
    std::string stagingPath = FileUtils::joinPath(mygitPath_, STAGING_DIR);
    FileUtils::createDirectory(stagingPath);
    
    std::string stagedFile = FileUtils::joinPath(stagingPath, filename);
    FileUtils::writeFile(stagedFile, content);
    
    // Update index
    index_[filename] = hash;
    save();
}

// Remove file from staging
void StagingArea::removeFile(const std::string& filename) {
    index_.erase(filename);
    
    std::string stagingPath = FileUtils::joinPath(mygitPath_, STAGING_DIR);
    std::string stagedFile = FileUtils::joinPath(stagingPath, filename);
    FileUtils::deleteFile(stagedFile);
    
    save();
}

// Clear all staged files
void StagingArea::clear() {
    index_.clear();
    std::string stagingPath = FileUtils::joinPath(mygitPath_, STAGING_DIR);
    
    // Delete all files in staging directory instead of directory itself
    auto files = FileUtils::listFiles(stagingPath);
    for (const auto& file : files) {
        std::string filePath = FileUtils::joinPath(stagingPath, file);
        FileUtils::deleteFile(filePath);
    }
    
    save();
}

// Get all staged files as FileEntry objects
std::vector<FileEntry> StagingArea::getStagedFiles() const {
    std::vector<FileEntry> result;
    for (const auto& pair : index_) {
        result.push_back({pair.first, pair.second});
    }
    return result;
}

// Check if file is staged
bool StagingArea::isStaged(const std::string& filename) const {
    return index_.find(filename) != index_.end();
}

// Check if staging area is empty
bool StagingArea::isEmpty() const {
    return index_.empty();
}

// Load index from disk
void StagingArea::load() {
    index_.clear();
    std::string indexPath = FileUtils::joinPath(mygitPath_, INDEX_FILE);
    
    if (!FileUtils::fileExists(indexPath)) {
        return;  // No index yet
    }
    
    std::string content = FileUtils::readFile(indexPath);
    std::stringstream ss(content);
    std::string line;
    
    while (std::getline(ss, line)) {
        if (line.empty()) continue;
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string filename = line.substr(0, colonPos);
            std::string hash = line.substr(colonPos + 1);
            index_[filename] = hash;
        }
    }
}

// Save index to disk
void StagingArea::save() {
    updateIndexFile();
}

// Update index.txt with current index map
void StagingArea::updateIndexFile() {
    std::string indexPath = FileUtils::joinPath(mygitPath_, INDEX_FILE);
    
    std::stringstream ss;
    for (const auto& pair : index_) {
        ss << pair.first << ":" << pair.second << "\n";
    }
    
    FileUtils::writeFile(indexPath, ss.str());
}
