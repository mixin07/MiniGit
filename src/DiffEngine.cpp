#include "DiffEngine.h"
#include "FileUtils.h"
#include <sstream>
#include <iostream>

// Generate diff between two files
std::string DiffEngine::diffFiles(const std::string& oldFilePath, 
                                 const std::string& newFilePath) {
    if (!FileUtils::fileExists(oldFilePath) || !FileUtils::fileExists(newFilePath)) {
        return "(files not found)\n";
    }
    std::string oldContent = FileUtils::readFile(oldFilePath);
    std::string newContent = FileUtils::readFile(newFilePath);
    return diffContent(oldContent, newContent);
}

// Generate diff between two contents
std::string DiffEngine::diffContent(const std::string& oldContent, 
                                   const std::string& newContent) {
    auto oldLines = splitLines(oldContent);
    auto newLines = splitLines(newContent);
    return formatDiff(oldLines, newLines);
}

// Split content into lines
std::vector<std::string> DiffEngine::splitLines(const std::string& content) {
    std::vector<std::string> lines;
    if (content.empty()) {
        return lines;
    }
    
    std::stringstream ss(content);
    std::string line;
    
    while (std::getline(ss, line)) {
        // Remove trailing \r for Windows files
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
    }
    
    return lines;
}

// Format diff output - simple algorithm showing deleted then added lines
std::string DiffEngine::formatDiff(const std::vector<std::string>& oldLines,
                                  const std::vector<std::string>& newLines) {
    std::ostringstream ss;
    
    // Simple algorithm: compare line by line
    size_t maxLines = std::max(oldLines.size(), newLines.size());
    bool hasChanges = false;
    
    for (size_t i = 0; i < maxLines; ++i) {
        std::string oldLine = i < oldLines.size() ? oldLines[i] : "";
        std::string newLine = i < newLines.size() ? newLines[i] : "";
        
        if (oldLine != newLine) {
            hasChanges = true;
            if (i < oldLines.size()) {
                ss << "- " << oldLines[i] << "\n";
            }
            if (i < newLines.size()) {
                ss << "+ " << newLines[i] << "\n";
            }
        }
    }
    
    if (!hasChanges) {
        return "(no changes)\n";
    }
    
    return ss.str();
}
