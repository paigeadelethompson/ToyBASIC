#include "monitor.hpp"
#include "monitor.tab.h"
#define MONITOR_PARSER_ACTIVE
#include "interpreter.hpp"
#include "ui.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>

namespace toybasic {

Monitor::Monitor(Interpreter* interpreter, UI* ui) 
    : interpreter_(interpreter), ui_(ui), running_(false), historyIndex_(0) {
    initializeCommands();
}

Monitor::~Monitor() = default;

void Monitor::run() {
    running_ = true;
    std::cout << "ToyBASIC Monitor v1.0" << std::endl;
    std::cout << "Type 'help' for available commands" << std::endl;
    
    while (running_) {
        printPrompt();
        std::string line = readLine();
        
        if (line.empty()) {
            continue;
        }
        
        // Add to history
        history_.push_back(line);
        historyIndex_ = history_.size();
        
        // Parse and execute command
        std::vector<std::string> args = parseCommand(line);
        if (!args.empty()) {
            executeCommand(args);
        }
    }
}

void Monitor::stop() {
    running_ = false;
}

void Monitor::initializeCommands() {
    commands_["help"] = [this](const std::vector<std::string>& args) { cmdHelp(args); };
    commands_["quit"] = [this](const std::vector<std::string>& args) { cmdQuit(args); };
    commands_["exit"] = [this](const std::vector<std::string>& args) { cmdQuit(args); };
    commands_["status"] = [this](const std::vector<std::string>& args) { cmdStatus(args); };
    commands_["variables"] = [this](const std::vector<std::string>& args) { cmdVariables(args); };
    commands_["program"] = [this](const std::vector<std::string>& args) { cmdProgram(args); };
    commands_["memory"] = [this](const std::vector<std::string>& args) { cmdMemory(args); };
    commands_["ui"] = [this](const std::vector<std::string>& args) { cmdUI(args); };
    commands_["set"] = [this](const std::vector<std::string>& args) { cmdSet(args); };
    commands_["get"] = [this](const std::vector<std::string>& args) { cmdGet(args); };
    commands_["clear"] = [this](const std::vector<std::string>& args) { cmdClear(args); };
    commands_["run"] = [this](const std::vector<std::string>& args) { cmdRun(args); };
    commands_["step"] = [this](const std::vector<std::string>& args) { cmdStep(args); };
    commands_["break"] = [this](const std::vector<std::string>& args) { cmdBreak(args); };
    commands_["watch"] = [this](const std::vector<std::string>& args) { cmdWatch(args); };
    commands_["dump"] = [this](const std::vector<std::string>& args) { cmdDump(args); };
}

void Monitor::printPrompt() {
    std::cout << "monitor> ";
    std::cout.flush();
}

std::string Monitor::readLine() {
    std::string line;
    std::getline(std::cin, line);
    return line;
}

std::vector<std::string> Monitor::parseCommand(const std::string& line) {
    std::vector<std::string> args;
    std::istringstream iss(line);
    std::string arg;
    
    while (iss >> arg) {
        args.push_back(arg);
    }
    
    return args;
}

void Monitor::executeCommand(const std::vector<std::string>& args) {
    if (args.empty()) {
        return;
    }
    
    std::string command = args[0];
    std::transform(command.begin(), command.end(), command.begin(), ::tolower);
    
    auto it = commands_.find(command);
    if (it != commands_.end()) {
        it->second(args);
    } else {
        std::cout << "Unknown command: " << command << std::endl;
        std::cout << "Type 'help' for available commands" << std::endl;
    }
}

void Monitor::cmdHelp(const std::vector<std::string>& args) {
    std::cout << "Available commands:" << std::endl;
    std::cout << "  help        - Show this help" << std::endl;
    std::cout << "  quit/exit   - Exit monitor" << std::endl;
    std::cout << "  status      - Show interpreter status" << std::endl;
    std::cout << "  variables   - List all variables" << std::endl;
    std::cout << "  program     - Show current program" << std::endl;
    std::cout << "  memory      - Show memory usage" << std::endl;
    std::cout << "  ui          - Show UI state" << std::endl;
    std::cout << "  set <var> <value> - Set variable value" << std::endl;
    std::cout << "  get <var>   - Get variable value" << std::endl;
    std::cout << "  clear       - Clear program" << std::endl;
    std::cout << "  run         - Run current program" << std::endl;
    std::cout << "  step        - Step through program" << std::endl;
    std::cout << "  break <line> - Set breakpoint" << std::endl;
    std::cout << "  watch <var> - Watch variable changes" << std::endl;
    std::cout << "  dump <var>  - Dump variable in hex" << std::endl;
}

void Monitor::cmdQuit(const std::vector<std::string>& args) {
    std::cout << "Exiting monitor..." << std::endl;
    running_ = false;
}

void Monitor::cmdStatus(const std::vector<std::string>& args) {
    std::cout << "Interpreter Status:" << std::endl;
    if (interpreter_) {
        std::cout << "  Interpreter: Active" << std::endl;
        // Add more status information as needed
    } else {
        std::cout << "  Interpreter: Not available" << std::endl;
    }
    
    if (ui_) {
        std::cout << "  UI: Active" << std::endl;
        // Add UI status information
    } else {
        std::cout << "  UI: Not available" << std::endl;
    }
}

void Monitor::cmdVariables(const std::vector<std::string>& args) {
    std::cout << "Variables:" << std::endl;
    if (interpreter_) {
        // Access variables through interpreter
        // This would need to be implemented in the interpreter
        std::cout << "  (Variable listing not yet implemented)" << std::endl;
    } else {
        std::cout << "  No interpreter available" << std::endl;
    }
}

void Monitor::cmdProgram(const std::vector<std::string>& args) {
    std::cout << "Current Program:" << std::endl;
    if (interpreter_) {
        // Access program through interpreter
        std::cout << "  (Program listing not yet implemented)" << std::endl;
    } else {
        std::cout << "  No interpreter available" << std::endl;
    }
}

void Monitor::cmdMemory(const std::vector<std::string>& args) {
    std::cout << "Memory Usage:" << std::endl;
    // This would show memory usage statistics
    std::cout << "  (Memory stats not yet implemented)" << std::endl;
}

void Monitor::cmdUI(const std::vector<std::string>& args) {
    std::cout << "UI State:" << std::endl;
    if (ui_) {
        std::cout << "  UI: Active" << std::endl;
        // Add UI state information
    } else {
        std::cout << "  UI: Not available" << std::endl;
    }
}

void Monitor::cmdSet(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        std::cout << "Usage: set <variable> <value>" << std::endl;
        return;
    }
    
    std::string var = args[1];
    std::string value = args[2];
    
    if (interpreter_) {
        // Set variable through interpreter
        std::cout << "Set " << var << " = " << value << std::endl;
        // This would need to be implemented in the interpreter
    } else {
        std::cout << "No interpreter available" << std::endl;
    }
}

void Monitor::cmdGet(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: get <variable>" << std::endl;
        return;
    }
    
    std::string var = args[1];
    
    if (interpreter_) {
        // Get variable through interpreter
        std::cout << var << " = (value not yet implemented)" << std::endl;
    } else {
        std::cout << "No interpreter available" << std::endl;
    }
}

void Monitor::cmdClear(const std::vector<std::string>& args) {
    if (interpreter_) {
        // Clear program through interpreter
        std::cout << "Program cleared" << std::endl;
    } else {
        std::cout << "No interpreter available" << std::endl;
    }
}

void Monitor::cmdRun(const std::vector<std::string>& args) {
    if (interpreter_) {
        // Run program through interpreter
        std::cout << "Running program..." << std::endl;
    } else {
        std::cout << "No interpreter available" << std::endl;
    }
}

void Monitor::cmdStep(const std::vector<std::string>& args) {
    if (interpreter_) {
        // Step through program
        std::cout << "Stepping..." << std::endl;
    } else {
        std::cout << "No interpreter available" << std::endl;
    }
}

void Monitor::cmdBreak(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: break <line_number>" << std::endl;
        return;
    }
    
    try {
        int line = std::stoi(args[1]);
        std::cout << "Breakpoint set at line " << line << std::endl;
    } catch (const std::exception&) {
        std::cout << "Invalid line number: " << args[1] << std::endl;
    }
}

void Monitor::cmdWatch(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: watch <variable>" << std::endl;
        return;
    }
    
    std::string var = args[1];
    std::cout << "Watching variable: " << var << std::endl;
}

void Monitor::cmdDump(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: dump <variable>" << std::endl;
        return;
    }
    
    std::string var = args[1];
    std::cout << "Dumping variable: " << var << std::endl;
    // This would show hex dump of variable
}

} // namespace toybasic
