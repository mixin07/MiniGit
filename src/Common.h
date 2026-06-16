#pragma once

#include <string>
#include <vector>
#include <map>

// Shared types and constants used across Mini Git

constexpr const char* MYGIT_DIR = ".mygit";
constexpr const char* OBJECTS_DIR = "objects";
constexpr const char* COMMITS_DIR = "commits";
constexpr const char* FILES_DIR = "files";
constexpr const char* STAGING_DIR = "staging";
constexpr const char* HEAD_FILE = "HEAD.txt";
constexpr const char* INDEX_FILE = "index.txt";
constexpr const char* CONFIG_FILE = "config.txt";

// Represents metadata about a single file in a commit
struct FileEntry {
    std::string filename;
    std::string hash;
};

// Represents a single commit snapshot
struct CommitData {
    std::string id;              // Unique commit identifier
    std::string message;         // Commit message
    std::string timestamp;       // ISO format timestamp
    std::string parent_id;       // Previous commit ID (empty if first)
    std::vector<FileEntry> files; // List of tracked files and their hashes
};

// Represents unstaged file changes
enum class FileStatus {
    Untracked,    // Not in any commit
    Modified,     // In last commit but changed
    Deleted,      // In last commit but deleted from working dir
    Staged,       // Staged for next commit
    Committed     // Up-to-date in last commit
};

struct WorkingFileStatus {
    std::string filename;
    FileStatus status;
};
