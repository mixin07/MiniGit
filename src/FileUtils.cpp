#include "FileUtils.h"
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <algorithm>

// Read entire file to string
std::string FileUtils::readFile(const std::string& filepath) {
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filepath);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Write string to file
void FileUtils::writeFile(const std::string& filepath, const std::string& content) {
    std::ofstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot write to file: " + filepath);
    }
    file << content;
    file.close();
}

// Check if file exists
bool FileUtils::fileExists(const std::string& filepath) {
    return fs::exists(filepath) && fs::is_regular_file(filepath);
}

// Check if directory exists
bool FileUtils::directoryExists(const std::string& dirpath) {
    return fs::exists(dirpath) && fs::is_directory(dirpath);
}

// Create directory (recursively)
void FileUtils::createDirectory(const std::string& dirpath) {
    if (!directoryExists(dirpath)) {
        fs::create_directories(dirpath);
    }
}

// Delete file
void FileUtils::deleteFile(const std::string& filepath) {
    if (fileExists(filepath)) {
        fs::remove(filepath);
    }
}

// Delete directory recursively
void FileUtils::deleteDirectory(const std::string& dirpath) {
    if (directoryExists(dirpath)) {
        fs::remove_all(dirpath);
    }
}

// Copy file
void FileUtils::copyFile(const std::string& src, const std::string& dest) {
    fs::copy_file(src, dest, fs::copy_options::overwrite_existing);
}

// Simple hash of file content (SHA-256 simplified)
std::string FileUtils::computeFileHash(const std::string& filepath) {
    if (!fileExists(filepath)) {
        throw std::runtime_error("File not found: " + filepath);
    }
    std::string content = readFile(filepath);
    return hashString(content);
}

// Simple hash of string content
std::string FileUtils::hashString(const std::string& content) {
    // Simple hash function (not cryptographic, but deterministic)
    // For real Git-like system, use SHA-256
    unsigned long hash = 5381;
    for (char c : content) {
        hash = ((hash << 5) + hash) + (unsigned char)c;
    }
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%016lx", hash);
    return std::string(buffer);
}

// Check if two files have identical content
bool FileUtils::filesHaveSameContent(const std::string& filepath1, const std::string& filepath2) {
    if (!fileExists(filepath1) || !fileExists(filepath2)) {
        return false;
    }
    return readFile(filepath1) == readFile(filepath2);
}

// List files in directory (non-recursive)
std::vector<std::string> FileUtils::listFiles(const std::string& dirpath) {
    std::vector<std::string> files;
    if (!directoryExists(dirpath)) {
        return files;
    }
    for (const auto& entry : fs::directory_iterator(dirpath)) {
        if (entry.is_regular_file()) {
            files.push_back(entry.path().filename().string());
        }
    }
    return files;
}

// List all files recursively
std::vector<std::string> FileUtils::listFilesRecursive(const std::string& dirpath) {
    std::vector<std::string> files;
    if (!directoryExists(dirpath)) {
        return files;
    }
    for (const auto& entry : fs::recursive_directory_iterator(dirpath)) {
        if (entry.is_regular_file()) {
            // Skip hidden .mygit directory
            std::string path = entry.path().string();
            if (path.find(".mygit") == std::string::npos) {
                files.push_back(entry.path().filename().string());
            }
        }
    }
    return files;
}

// Normalize path for cross-platform compatibility
std::string FileUtils::normalizePath(const std::string& path) {
    return fs::path(path).string();
}

// Join path components
std::string FileUtils::joinPath(const std::string& dir, const std::string& file) {
    return (fs::path(dir) / file).string();
}

// Get filename from path
std::string FileUtils::getFileName(const std::string& filepath) {
    return fs::path(filepath).filename().string();
}

// Get file extension
std::string FileUtils::getFileExtension(const std::string& filepath) {
    return fs::path(filepath).extension().string();
}

// Get absolute path
std::string FileUtils::getAbsolutePath(const std::string& relativePath) {
    return fs::absolute(relativePath).string();
}

// Get current timestamp in ISO format
std::string FileUtils::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}
