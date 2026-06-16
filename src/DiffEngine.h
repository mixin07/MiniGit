#pragma once

#include <string>
#include <vector>

// DiffEngine performs simple line-by-line comparisons between file versions
// Shows additions (+), deletions (-), and unchanged lines (space)
// Used by: mygit diff <file>

class DiffEngine {
public:
    // Generate diff between two file paths
    static std::string diffFiles(const std::string& oldFilePath, 
                                 const std::string& newFilePath);
    
    // Generate diff between two text contents
    static std::string diffContent(const std::string& oldContent, 
                                   const std::string& newContent);
    
private:
    // Helper: split content into lines
    static std::vector<std::string> splitLines(const std::string& content);
    
    // Helper: format diff output with +/- prefixes
    static std::string formatDiff(const std::vector<std::string>& oldLines,
                                  const std::vector<std::string>& newLines);
};
