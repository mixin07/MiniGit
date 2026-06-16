#pragma once

#include <string>
#include <vector>

// Represents a parsed command from CLI arguments
struct Command {
    std::string name;                // "init", "add", "commit", etc.
    std::vector<std::string> args;   // Additional arguments for the command
    bool isValid = true;             // Whether parsing succeeded
    std::string errorMessage;        // Error details if parsing failed
};

// CommandParser handles all CLI argument parsing and validation
// Extracts command name and arguments from argc/argv
// Validates that arguments match expected format for each command

class CommandParser {
public:
    // Main entry point: parse command line arguments
    static Command parse(int argc, char* argv[]);
    
    // Print usage information
    static void printUsage();
    
private:
    // Validation helpers for each command
    static void validateInit(Command& cmd);
    static void validateAdd(Command& cmd);
    static void validateCommit(Command& cmd);
    static void validateLog(Command& cmd);
    static void validateStatus(Command& cmd);
    static void validateDiff(Command& cmd);
    static void validateCheckout(Command& cmd);
};
