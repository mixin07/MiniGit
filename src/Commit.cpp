#include "Commit.h"
#include "FileUtils.h"
#include "Common.h"
#include <sstream>
#include <iostream>
#include <algorithm>

Commit::Commit() : timestamp_(FileUtils::getCurrentTimestamp()), parent_id_("") {}

void Commit::setMessage(const std::string& message) {
    message_ = message;
}

void Commit::setParentId(const std::string& parentId) {
    parent_id_ = parentId;
}

void Commit::addFile(const std::string& filename, const std::string& hash) {
    files_.push_back({filename, hash});
}

std::string Commit::getId() const {
    return id_;
}

std::string Commit::getMessage() const {
    return message_;
}

std::string Commit::getTimestamp() const {
    return timestamp_;
}

std::string Commit::getParentId() const {
    return parent_id_;
}

std::vector<FileEntry> Commit::getFiles() const {
    return files_;
}

// Compute commit ID by hashing message + timestamp + files list
void Commit::computeId() {
    std::stringstream ss;
    ss << message_ << timestamp_;
    for (const auto& entry : files_) {
        ss << entry.filename << entry.hash;
    }
    ss << parent_id_;
    id_ = FileUtils::hashString(ss.str());
}

// Save commit to .mygit/objects/commits/<id>
void Commit::save(const std::string& mygitPath) {
    std::string commitsPath = FileUtils::joinPath(mygitPath, OBJECTS_DIR);
    commitsPath = FileUtils::joinPath(commitsPath, COMMITS_DIR);
    FileUtils::createDirectory(commitsPath);
    
    std::stringstream ss;
    ss << message_ << "\n";
    ss << timestamp_ << "\n";
    ss << parent_id_ << "\n";
    ss << files_.size() << "\n";
    for (const auto& entry : files_) {
        ss << entry.filename << ":" << entry.hash << "\n";
    }
    
    std::string commitFile = FileUtils::joinPath(commitsPath, id_);
    FileUtils::writeFile(commitFile, ss.str());
}

// Load commit from disk
Commit Commit::load(const std::string& mygitPath, const std::string& commitId) {
    std::string commitsPath = FileUtils::joinPath(mygitPath, OBJECTS_DIR);
    commitsPath = FileUtils::joinPath(commitsPath, COMMITS_DIR);
    std::string commitFile = FileUtils::joinPath(commitsPath, commitId);
    
    if (!FileUtils::fileExists(commitFile)) {
        throw std::runtime_error("Commit not found: " + commitId);
    }
    
    std::string content = FileUtils::readFile(commitFile);
    std::stringstream ss(content);
    std::string line;
    
    Commit commit;
    commit.id_ = commitId;
    
    // Read message
    if (!std::getline(ss, commit.message_)) {
        throw std::runtime_error("Invalid commit file format");
    }
    
    // Read timestamp
    if (!std::getline(ss, commit.timestamp_)) {
        throw std::runtime_error("Invalid commit file format");
    }
    
    // Read parent
    if (!std::getline(ss, commit.parent_id_)) {
        throw std::runtime_error("Invalid commit file format");
    }
    
    // Read file count
    int fileCount = 0;
    if (!std::getline(ss, line)) {
        throw std::runtime_error("Invalid commit file format");
    }
    fileCount = std::stoi(line);
    
    // Read files
    for (int i = 0; i < fileCount; ++i) {
        if (!std::getline(ss, line)) {
            throw std::runtime_error("Invalid commit file format");
        }
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string filename = line.substr(0, colonPos);
            std::string hash = line.substr(colonPos + 1);
            commit.files_.push_back({filename, hash});
        }
    }
    
    return commit;
}

// Check if commit exists
bool Commit::exists(const std::string& mygitPath, const std::string& commitId) {
    std::string commitsPath = FileUtils::joinPath(mygitPath, OBJECTS_DIR);
    commitsPath = FileUtils::joinPath(commitsPath, COMMITS_DIR);
    std::string commitFile = FileUtils::joinPath(commitsPath, commitId);
    return FileUtils::fileExists(commitFile);
}

// Format commit for display in log
std::string Commit::toString() const {
    std::stringstream ss;
    ss << "commit " << id_.substr(0, 7) << "\n";
    ss << "Author: Mini Git\n";
    ss << "Date: " << timestamp_ << "\n";
    ss << "\n";
    ss << "    " << message_ << "\n";
    return ss.str();
}
