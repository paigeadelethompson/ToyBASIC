#include "program.hpp"
#include "ui.hpp"
#include <sstream>
#include <algorithm>

namespace toybasic {

// Helper function to evaluate simple expressions
double evaluateExpression(const std::string& expr, const Variables& variables) {
    // Simple expression evaluator - handles basic arithmetic
    std::istringstream iss(expr);
    std::string token;
    double result = 0.0;
    char op = '+';
    
    while (iss >> token) {
        double value = 0.0;
        
        // Check if it's a variable
        if (variables.exists(token)) {
            value = variables.get(token).toNumber();
        } else {
            // Try to parse as number
            try {
                value = std::stod(token);
            } catch (...) {
                value = 0.0;
            }
        }
        
        switch (op) {
            case '+': result += value; break;
            case '-': result -= value; break;
            case '*': result *= value; break;
            case '/': if (value != 0) result /= value; break;
        }
        
        // Get next operator
        if (iss >> token) {
            if (token == "+") op = '+';
            else if (token == "-") op = '-';
            else if (token == "*") op = '*';
            else if (token == "/") op = '/';
            else {
                // Put token back and break
                iss.seekg(-static_cast<int>(token.length()), std::ios::cur);
                break;
            }
        }
    }
    
    return result;
}

// Branching command implementations
bool executeBranchCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables, 
                         const std::vector<std::unique_ptr<ProgramLine>>& lines, int& currentLine) {
    if (command == Commands::GOTO_CMD) {
        int targetLine;
        if (iss >> targetLine) {
            // Find the target line and set currentLine_ to it
            for (size_t i = 0; i < lines.size(); i++) {
                if (lines[i]->lineNumber == targetLine) {
                    currentLine = static_cast<int>(i);
                    return true;
                }
            }
        }
        return true;
    } else if (command == Commands::IF_CMD) {
        // Parse IF condition
        std::string condition;
        std::getline(iss, condition);
        
        // Find THEN keyword
        size_t thenPos = condition.find("THEN");
        if (thenPos != std::string::npos) {
            std::string expr = condition.substr(0, thenPos);
            std::string thenPart = condition.substr(thenPos + 4);
            
            // Evaluate condition (simple: just check if expression is non-zero)
            double result = evaluateExpression(expr, variables);
            
            if (result != 0.0) {
                // Condition is true - execute THEN part
                std::istringstream thenStream(thenPart);
                std::string thenCommand;
                thenStream >> thenCommand;
                
                if (thenCommand == "GOTO") {
                    int targetLine;
                    if (thenStream >> targetLine) {
                        for (size_t i = 0; i < lines.size(); i++) {
                            if (lines[i]->lineNumber == targetLine) {
                                currentLine = static_cast<int>(i);
                                return true;
                            }
                        }
                    }
                }
                // Add more THEN command handling here
            }
        }
        return true;
    } else if (command == Commands::THEN_CMD) {
        // THEN is part of IF statement, just continue
        return true;
    } else if (command == Commands::ELSE_CMD) {
        // ELSE is part of IF statement, just continue
        return true;
    } else if (command == Commands::ON_CMD) {
        // ON-GOTO or ON-GOSUB
        std::string expr, gotoOrGosub;
        int targetLine;
        
        if (iss >> expr >> gotoOrGosub >> targetLine) {
            double index = evaluateExpression(expr, variables);
            int idx = static_cast<int>(index);
            
            if (idx >= 1 && idx <= 10) { // Limit to reasonable range
                // Find the target line
                for (size_t i = 0; i < lines.size(); i++) {
                    if (lines[i]->lineNumber == targetLine) {
                        currentLine = static_cast<int>(i);
                        return true;
                    }
                }
            }
        }
        return true;
    }
    return false;
}

} // namespace toybasic
