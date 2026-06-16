#include "CommandParser.h"
#include <iostream>
#include <algorithm>

Command CommandParser::parse(int argc, char* argv[]) {
    Command cmd;
    
    if (argc < 2) {
        cmd.isValid = false;
        cmd.errorMessage = "No command provided";
        printUsage();
        return cmd;
    }
    
    cmd.name = argv[1];
    
    // Extract additional arguments
    for (int i = 2; i < argc; ++i) {
        cmd.args.push_back(argv[i]);
    }
    
    // Validate based on command type
    if (cmd.name == "init") {
        validateInit(cmd);
    } else if (cmd.name == "add") {
        validateAdd(cmd);
    } else if (cmd.name == "commit") {
        validateCommit(cmd);
    } else if (cmd.name == "log") {
        validateLog(cmd);
    } else if (cmd.name == "status") {
        validateStatus(cmd);
    } else if (cmd.name == "diff") {
        validateDiff(cmd);
    } else if (cmd.name == "checkout") {
        validateCheckout(cmd);
    } else {
        cmd.isValid = false;
        cmd.errorMessage = "Unknown command: " + cmd.name;
        printUsage();
    }
    
    return cmd;
}

void CommandParser::printUsage() {
    std::cout << "Mini Git - Simplified version control system\n\n";
    std::cout << "Usage: mygit <command> [arguments]\n\n";
    std::cout << "Commands:\n";
    std::cout << "  init                    Initialize a new repository\n";
    std::cout << "  add <filename>          Add a file to staging area\n";
    std::cout << "  commit \"<message>\"      Create a commit with staged files\n";
    std::cout << "  log                     Display commit history\n";
    std::cout << "  status                  Show repository status\n";
    std::cout << "  diff <filename>         Show changes to a file\n";
    std::cout << "  checkout <commit_id>    Restore files from a commit\n";
}

void CommandParser::validateInit(Command& cmd) {
    if (!cmd.args.empty()) {
        cmd.isValid = false;
        cmd.errorMessage = "init command takes no arguments";
    }
}

void CommandParser::validateAdd(Command& cmd) {
    if (cmd.args.size() != 1) {
        cmd.isValid = false;
        cmd.errorMessage = "add requires exactly one filename argument";
    }
}

void CommandParser::validateCommit(Command& cmd) {
    if (cmd.args.size() != 1) {
        cmd.isValid = false;
        cmd.errorMessage = "commit requires exactly one message argument";
    }
}

void CommandParser::validateLog(Command& cmd) {
    if (!cmd.args.empty()) {
        cmd.isValid = false;
        cmd.errorMessage = "log command takes no arguments";
    }
}

void CommandParser::validateStatus(Command& cmd) {
    if (!cmd.args.empty()) {
        cmd.isValid = false;
        cmd.errorMessage = "status command takes no arguments";
    }
}

void CommandParser::validateDiff(Command& cmd) {
    if (cmd.args.size() != 1) {
        cmd.isValid = false;
        cmd.errorMessage = "diff requires exactly one filename argument";
    }
}

void CommandParser::validateCheckout(Command& cmd) {
    if (cmd.args.size() != 1) {
        cmd.isValid = false;
        cmd.errorMessage = "checkout requires exactly one commit ID argument";
    }
}
