#include "program.hpp"
#include "ui.hpp"
#include <sstream>
#include <map>
#include <vector>

namespace toybasic {

// Array storage
static std::map<std::string, std::vector<Value>> arrays;

// Declaration and assignment command implementations
bool executeDeclCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == Commands::LET_CMD) {
        std::string varName, equals;
        double value;
        if (iss >> varName >> equals >> value) {
            variables.set(varName, Value(value));
        }
        return true;
    } else if (command == Commands::DIM_CMD) {
        // DIM - dimension arrays
        std::string arrayName;
        int size;
        
        if (iss >> arrayName >> size) {
            // Create array with specified size
            arrays[arrayName] = std::vector<Value>(size, Value(0.0));
        }
        return true;
    } else if (command == Commands::DEF_CMD) {
        // DEF FN - define function
        std::string functionName, params, body;
        std::getline(iss, functionName);
        // TODO: Implement function definition
        return true;
    } else if (command == Commands::FN_CMD) {
        // FN - function call
        std::string functionName, args;
        std::getline(iss, functionName);
        // TODO: Implement function calling
        return true;
    } else if (command == Commands::TYPE_CMD) {
        // TYPE - type definition
        std::string typeName, fields;
        std::getline(iss, typeName);
        // TODO: Implement type definitions
        return true;
    } else if (command == Commands::USING_CMD) {
        // USING - format specification
        std::string format;
        std::getline(iss, format);
        // TODO: Implement format specifications
        return true;
    } else if (command == Commands::OPTION_CMD) {
        // OPTION - set options
        std::string option;
        std::getline(iss, option);
        // TODO: Implement option setting
        return true;
    }
    return false;
}

// Helper function to access array elements
Value getArrayElement(const std::string& arrayName, int index) {
    if (arrays.find(arrayName) != arrays.end() && index >= 0 && index < static_cast<int>(arrays[arrayName].size())) {
        return arrays[arrayName][index];
    }
    return Value(0.0);
}

// Helper function to set array elements
void setArrayElement(const std::string& arrayName, int index, const Value& value) {
    if (arrays.find(arrayName) != arrays.end() && index >= 0 && index < static_cast<int>(arrays[arrayName].size())) {
        arrays[arrayName][index] = value;
    }
}

} // namespace toybasic
