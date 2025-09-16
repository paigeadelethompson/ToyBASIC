#include "program.hpp"
#include "ui.hpp"
#include <sstream>
#include <stack>

namespace toybasic {

// Subroutine return stack
static std::stack<int> returnStack;

// Subroutine command implementations
bool executeSubCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables,
                      const std::vector<std::unique_ptr<ProgramLine>>& lines, int& currentLine) {
    if (command == Commands::GOSUB_CMD) {
        int targetLine;
        if (iss >> targetLine) {
            // Push current line + 1 onto return stack
            returnStack.push(currentLine + 1);
            
            // Jump to subroutine
            for (size_t i = 0; i < lines.size(); i++) {
                if (lines[i]->lineNumber == targetLine) {
                    currentLine = static_cast<int>(i);
                    return true;
                }
            }
        }
        return true;
    } else if (command == Commands::RETURN_CMD) {
        // Return from subroutine
        if (!returnStack.empty()) {
            int returnLine = returnStack.top();
            returnStack.pop();
            
            // Find the return line
            for (size_t i = 0; i < lines.size(); i++) {
                if (lines[i]->lineNumber == returnLine) {
                    currentLine = static_cast<int>(i);
                    return true;
                }
            }
        }
        return true;
    } else if (command == Commands::CALL_CMD) {
        // CALL - call external routine
        std::string routineName;
        if (iss >> routineName) {
            // TODO: Implement external routine calling
            // For now, just continue
        }
        return true;
    } else if (command == Commands::CHAIN_CMD) {
        // CHAIN - chain to another program
        std::string programName;
        if (iss >> programName) {
            // TODO: Implement program chaining
            // For now, just continue
        }
        return true;
    } else if (command == Commands::COMMON_CMD) {
        // COMMON - shared variables
        std::string varList;
        std::getline(iss, varList);
        // TODO: Implement shared variable handling
        return true;
    }
    return false;
}

} // namespace toybasic
