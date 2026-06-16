#pragma once

#include <string>
#include <vector>
#include <map>
#include "Common.h"

// StagingArea manages the temporary holding area for files before commit
// Stores files in .mygit/staging/ and maintains index.txt for fast lookups
// Maps filename -> file hash for change detection

class StagingArea {
public:
    explicit StagingArea(const std::string& mygitPath);
    
    // Add file to staging area
    void addFile(const std::string& filepath);
    
    // Remove file from staging area
    void removeFile(const std::string& filename);
    
    // Clear all staged files
    void clear();
    
    // Query staged files
    std::vector<FileEntry> getStagedFiles() const;
    bool isStaged(const std::string& filename) const;
    bool isEmpty() const;
    
    // Load/save index from disk
    void load();
    void save();
    
private:
    std::string mygitPath_;
    std::map<std::string, std::string> index_;  // filename -> hash mapping
    
    // Helper: update index.txt on disk
    void updateIndexFile();
};
