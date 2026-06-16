#pragma once

#include <string>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

// FileUtils provides low-level file and directory operations
// Handles:
// - Reading/writing files
// - Computing file hashes
// - Directory traversal
// - Path handling (Windows-safe)
// - File existence checks

class FileUtils {
public:
    // File I/O operations
    static std::string readFile(const std::string& filepath);
    static void writeFile(const std::string& filepath, const std::string& content);
    static bool fileExists(const std::string& filepath);
    static bool directoryExists(const std::string& dirpath);
    
    // Directory operations
    static void createDirectory(const std::string& dirpath);
    static void deleteFile(const std::string& filepath);
    static void deleteDirectory(const std::string& dirpath);
    static void copyFile(const std::string& src, const std::string& dest);
    
    // File hashing & comparison
    static std::string computeFileHash(const std::string& filepath);
    static std::string hashString(const std::string& content);
    static bool filesHaveSameContent(const std::string& filepath1, const std::string& filepath2);
    
    // Directory traversal
    static std::vector<std::string> listFiles(const std::string& dirpath);
    static std::vector<std::string> listFilesRecursive(const std::string& dirpath);
    
    // Path utilities
    static std::string normalizePath(const std::string& path);
    static std::string joinPath(const std::string& dir, const std::string& file);
    static std::string getFileName(const std::string& filepath);
    static std::string getFileExtension(const std::string& filepath);
    static std::string getAbsolutePath(const std::string& relativePath);
    
    // Timestamp
    static std::string getCurrentTimestamp();
};
