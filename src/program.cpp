#include "program.hpp"
#include "commands.hpp"
#include "ui.hpp"
#include "ast.hpp"
#include <sstream>
#include <algorithm>

namespace toybasic {

// Program implementation
void Program::addLine(int lineNumber, const std::string& code, UI* ui) {
    // Parse the code into an AST
    BasicAST* ast = parse_basic_line_with_ui(code.c_str(), ui);
    if (!ast) {
        // Parse error - error message already displayed via callback
        return;
    }
    
    // Check if line already exists and replace it
    for (auto& line : lines_) {
        if (line->lineNumber == lineNumber) {
            line->code = code;
            if (line->ast) {
                free_basic_ast(line->ast);
            }
            line->ast = ast;
            return;
        }
    }
    
    // Add new line
    lines_.push_back(std::make_unique<ProgramLine>(lineNumber, ast));
    
    // Sort lines by line number
    std::sort(lines_.begin(), lines_.end(), 
              [](const std::unique_ptr<ProgramLine>& a, const std::unique_ptr<ProgramLine>& b) {
                  return a->lineNumber < b->lineNumber;
              });
}

void Program::run(UI& ui) {
    running_ = true;
    currentLine_ = 0;
}

bool Program::executeNextLine(UI& ui) {
    if (!running_ || lines_.empty() || ui.isProgramInterrupted()) {
        return false;
    }
    
    ProgramLine* line = getNextLine(currentLine_);
    if (!line) {
        running_ = false;
        return false;
    }
    
    // Use AST-based execution if available
    if (line->ast) {
        // Set text color to white for program output
        ui.setColor(1); // 1 = White
        bool executed = execute_basic_ast(line->ast, variables_, ui);
        
        // Don't add newline after PRINT statements - let the main loop handle it
        
        // Handle GOTO statements
        if (executed && line->ast->statement && line->ast->statement->type == STMT_GOTO) {
            int targetLine = line->ast->statement->data.goto_stmt.line_number;
            currentLine_ = findLineNumber(targetLine);
            if (currentLine_ == -1) {
                ui.putString("Line " + std::to_string(targetLine) + " not found\n");
                running_ = false;
                return false;
            }
            return true;
        }
        
        // Handle END statements
        if (executed && line->ast->statement && line->ast->statement->type == STMT_END) {
            running_ = false;
            return false;
        }
        
        if (executed) {
            currentLine_++;
            return true;
        }
    }
    
    // Fallback to string-based execution for commands not handled by AST
    std::istringstream iss(line->code);
    std::string command;
    iss >> command;
    
    std::transform(command.begin(), command.end(), command.begin(), ::toupper);
    
    // Set text color to white for program output
    ui.setColor(1); // 1 = White
    
    // Try to execute the command using modular functions
    bool commandExecuted = false;
    
    // Try I/O commands first
    if (!commandExecuted) {
        commandExecuted = executeIOCommand(command, iss, ui, variables_);
    }
    
    // Try branching commands
    if (!commandExecuted) {
        commandExecuted = executeBranchCommand(command, iss, ui, variables_, lines_, currentLine_);
    }
    
    // Try loop commands
    if (!commandExecuted) {
        commandExecuted = executeLoopCommand(command, iss, ui, variables_);
    }
    
    // Try subroutine commands
    if (!commandExecuted) {
        commandExecuted = executeSubCommand(command, iss, ui, variables_, lines_, currentLine_);
    }
    
    // Try declaration commands
    if (!commandExecuted) {
        commandExecuted = executeDeclCommand(command, iss, ui, variables_);
    }
    
    // Try mathematical commands
    if (!commandExecuted) {
        commandExecuted = executeMathCommand(command, iss, ui, variables_);
    }
    
    // Try string commands
    if (!commandExecuted) {
        commandExecuted = executeStringCommand(command, iss, ui, variables_);
    }
    
    // Try graphics commands
    if (!commandExecuted) {
        commandExecuted = executeGraphicsCommand(command, iss, ui, variables_);
    }
    
    // Try Commodore graphics commands
    if (!commandExecuted) {
        commandExecuted = executeCommodoreGraphicsCommand(command, iss, ui, variables_);
    }
    
    // Try Apple graphics commands
    if (!commandExecuted) {
        commandExecuted = executeAppleGraphicsCommand(command, iss, ui, variables_);
    }
    
    // Try sound commands
    if (!commandExecuted) {
        commandExecuted = executeSoundCommand(command, iss, ui, variables_);
    }
    
        // Try FM synthesizer commands
        if (!commandExecuted) {
            commandExecuted = executeFMCommand(command, iss, ui, variables_);
        }
        
        // Try Apple II sound commands
        if (!commandExecuted) {
            commandExecuted = executeAppleSoundCommand(command, iss, ui, variables_);
        }
    
    // Try control commands
    if (!commandExecuted) {
        commandExecuted = executeControlCommand(command, iss, ui, variables_, running_);
    }
    
    // If command was executed, advance to next line (unless it was a control command that stopped execution)
    // Note: GOTO, GOSUB, and other branching commands will have already set currentLine_ appropriately
    if (commandExecuted && running_) {
        // Only increment if it's not a branching command that already modified currentLine_
        if (command != "GOTO" && command != "GOSUB" && command != "IF") {
            currentLine_++;
        }
    }
    
    return running_;
}

void Program::stop() {
    running_ = false;
}

void Program::clear() {
    lines_.clear();
    variables_.clear();
    currentLine_ = 0;
    running_ = false;
}

ProgramLine* Program::getNextLine(int& lineNumber) {
    if (lineNumber >= 0 && lineNumber < static_cast<int>(lines_.size())) {
        return lines_[lineNumber].get();
    }
    return nullptr;
}

int Program::findLineNumber(int targetLineNumber) {
    for (int i = 0; i < static_cast<int>(lines_.size()); i++) {
        if (lines_[i]->lineNumber == targetLineNumber) {
            return i;
        }
    }
    return -1; // Line not found
}

} // namespace toybasic
