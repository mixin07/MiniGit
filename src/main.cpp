#include <iostream>
#include <exception>
#include "CommandParser.h"
#include "Repository.h"

int main(int argc, char* argv[]) {
    try {
        // Parse command-line arguments
        Command cmd = CommandParser::parse(argc, argv);
        
        if (!cmd.isValid) {
            std::cerr << "Error: " << cmd.errorMessage << "\n";
            return 1;
        }
        
        // Create repository instance
        Repository repo(".");
        
        // Dispatch to appropriate command handler
        if (cmd.name == "init") {
            repo.init();
        } 
        else if (cmd.name == "add") {
            repo.add(cmd.args[0]);
        } 
        else if (cmd.name == "commit") {
            repo.commit(cmd.args[0]);
        } 
        else if (cmd.name == "log") {
            repo.log();
        } 
        else if (cmd.name == "status") {
            repo.status();
        } 
        else if (cmd.name == "diff") {
            repo.diff(cmd.args[0]);
        } 
        else if (cmd.name == "checkout") {
            repo.checkout(cmd.args[0]);
        }
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
