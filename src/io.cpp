#include "program.hpp"
#include "ui.hpp"
#include <sstream>
#include <vector>
#include <string>

namespace toybasic {

// Global data storage for DATA statements
static std::vector<std::string> dataValues;
static size_t dataPointer = 0;

// Forward declarations
double getValue(const std::string& token, Variables& variables);
double evaluateExpression(const std::string& expr, Variables& variables);

// Get value from variable or parse as number
double getValue(const std::string& token, Variables& variables) {
    if (variables.exists(token)) {
        return variables.get(token).number;
    }
    
    try {
        return std::stod(token);
    } catch (...) {
        return 0.0;
    }
}

// Simple expression evaluator
double evaluateExpression(const std::string& expr, Variables& variables) {
    // For now, handle simple cases like "x + y", "x - y", etc.
    size_t plusPos = expr.find(" + ");
    if (plusPos != std::string::npos) {
        std::string left = expr.substr(0, plusPos);
        std::string right = expr.substr(plusPos + 3);
        
        double leftVal = getValue(left, variables);
        double rightVal = getValue(right, variables);
        return leftVal + rightVal;
    }
    
    size_t minusPos = expr.find(" - ");
    if (minusPos != std::string::npos) {
        std::string left = expr.substr(0, minusPos);
        std::string right = expr.substr(minusPos + 3);
        
        double leftVal = getValue(left, variables);
        double rightVal = getValue(right, variables);
        return leftVal - rightVal;
    }
    
    // Single value
    return getValue(expr, variables);
}

// Helper function to parse PRINT expressions
std::string parsePrintExpression(const std::string& expr, Variables& variables) {
    std::string output;
    size_t pos = 0;
    
    while (pos < expr.length()) {
        // Skip whitespace
        while (pos < expr.length() && std::isspace(expr[pos])) {
            pos++;
        }
        if (pos >= expr.length()) break;
        
        // Handle semicolon - no space added
        if (expr[pos] == ';') {
            pos++;
            continue;
        }
        
        // Handle comma - add tab spacing (simplified)
        if (expr[pos] == ',') {
            output += "    "; // Tab spacing
            pos++;
            continue;
        }
        
        // Handle quoted strings
        if (expr[pos] == '"') {
            size_t endQuote = expr.find('"', pos + 1);
            if (endQuote != std::string::npos) {
                output += expr.substr(pos + 1, endQuote - pos - 1);
                pos = endQuote + 1;
                continue;
            }
        }
        
        // Handle variables and expressions
        size_t start = pos;
        while (pos < expr.length() && !std::isspace(expr[pos]) && 
               expr[pos] != ';' && expr[pos] != ',' && expr[pos] != '"') {
            pos++;
        }
        
        if (pos > start) {
            std::string token = expr.substr(start, pos - start);
            
            // Check if it's a variable
            if (variables.exists(token)) {
                output += variables.get(token).toString();
            } else {
                // Try to evaluate as expression
                double result = evaluateExpression(token, variables);
                if (result == static_cast<int>(result)) {
                    output += std::to_string(static_cast<int>(result));
                } else {
                    output += std::to_string(result);
                }
            }
        }
    }
    
    return output;
}

// Input/Output command implementations
bool executeIOCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == Commands::PRINT_CMD) {
        std::string rest;
        std::getline(iss, rest);
        if (!rest.empty() && rest[0] == ' ') {
            rest = rest.substr(1); // Remove leading space
        }
        
        std::string output = parsePrintExpression(rest, variables);
        ui.putString(output + "\n");
        return true;
    } else if (command == Commands::INPUT_CMD) {
        std::string varName;
        if (iss >> varName) {
            ui.putString("? ");
            // For now, set to 0 - in a real implementation, you'd read from user input
            variables.set(varName, Value(0.0));
        }
        return true;
    } else if (command == Commands::READ_CMD) {
        std::string varName;
        if (iss >> varName && dataPointer < dataValues.size()) {
            // Read next data value
            std::string dataValue = dataValues[dataPointer++];
            try {
                double numValue = std::stod(dataValue);
                variables.set(varName, Value(numValue));
            } catch (...) {
                // If not a number, store as string
                variables.set(varName, Value(dataValue));
            }
        }
        return true;
    } else if (command == Commands::DATA_CMD) {
        // Parse DATA values and store them
        std::string rest;
        std::getline(iss, rest);
        if (!rest.empty() && rest[0] == ' ') {
            rest = rest.substr(1);
        }
        
        std::istringstream dataStream(rest);
        std::string value;
        while (dataStream >> value) {
            // Remove quotes if present
            if (value.length() >= 2 && value[0] == '"' && value.back() == '"') {
                value = value.substr(1, value.length() - 2);
            }
            dataValues.push_back(value);
        }
        return true;
    } else if (command == Commands::RESTORE_CMD) {
        // Reset DATA pointer to beginning
        dataPointer = 0;
        return true;
    }
    return false;
}

} // namespace toybasic

