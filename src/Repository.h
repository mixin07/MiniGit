#pragma once

#include <string>
#include <vector>
#include <memory>
#include "Commit.h"
#include "StagingArea.h"
#include "Common.h"

// Repository is the main coordinator of Mini Git
// Orchestrates all operations: init, add, commit, log, status, diff, checkout
// Maintains .mygit directory structure and HEAD state
// Works with StagingArea, Commit, and FileUtils

class Repository {
public:
    explicit Repository(const std::string& workingDir = ".");
    
    // Core commands (7 features)
    void init();
    void add(const std::string& filename);
    void commit(const std::string& message);
    void log();
    void status();
    void diff(const std::string& filename);
    void checkout(const std::string& commitId);
    
    // Query operations
    bool isInitialized() const;
    std::string getCurrentHeadId() const;
    Commit getCurrentHead() const;
    std::string getMiniGitPath() const;
    
private:
    std::string workingDir_;
    std::string mygitPath_;
    std::unique_ptr<StagingArea> stagingArea_;
    
    // Initialization handlers
    void createDirectoryStructure();
    void setupInitialState();
    
    // Commit helpers
    std::string generateCommitId() const;
    Commit buildCommitFromStaging(const std::string& message);
    
    // HEAD management
    std::string readHead() const;
    void writeHead(const std::string& commitId);
    
    // File tracking
    std::vector<WorkingFileStatus> getFileStatuses() const;
    Commit getHeadCommit() const;
    
    // Validation
    void validateInitialized() const;
    void validateFileExists(const std::string& filename) const;
};
