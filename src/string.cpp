#include "program.hpp"
#include "ui.hpp"
#include <sstream>
#include <algorithm>

namespace toybasic {

// String function implementations
bool executeStringCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == Commands::LEN_CMD) {
        std::string varName, resultVar;
        if (iss >> varName >> resultVar && variables.exists(varName)) {
            std::string str = variables.get(varName).toString();
            variables.set(resultVar, Value(static_cast<double>(str.length())));
        }
        return true;
    } else if (command == Commands::LEFT_CMD) {
        std::string varName, resultVar;
        int length;
        if (iss >> varName >> length >> resultVar && variables.exists(varName)) {
            std::string str = variables.get(varName).toString();
            std::string result = str.substr(0, std::min(length, static_cast<int>(str.length())));
            variables.set(resultVar, Value(result));
        }
        return true;
    } else if (command == Commands::RIGHT_CMD) {
        std::string varName, resultVar;
        int length;
        if (iss >> varName >> length >> resultVar && variables.exists(varName)) {
            std::string str = variables.get(varName).toString();
            int start = std::max(0, static_cast<int>(str.length()) - length);
            std::string result = str.substr(start);
            variables.set(resultVar, Value(result));
        }
        return true;
    } else if (command == Commands::MID_CMD) {
        std::string varName, resultVar;
        int start, length;
        if (iss >> varName >> start >> length >> resultVar && variables.exists(varName)) {
            std::string str = variables.get(varName).toString();
            start = std::max(0, start - 1); // BASIC is 1-indexed
            std::string result = str.substr(start, length);
            variables.set(resultVar, Value(result));
        }
        return true;
    } else if (command == Commands::STR_CMD) {
        std::string varName, resultVar;
        if (iss >> varName >> resultVar && variables.exists(varName)) {
            std::string result = variables.get(varName).toString();
            variables.set(resultVar, Value(result));
        }
        return true;
    } else if (command == Commands::VAL_CMD) {
        std::string varName, resultVar;
        if (iss >> varName >> resultVar && variables.exists(varName)) {
            std::string str = variables.get(varName).toString();
            try {
                double value = std::stod(str);
                variables.set(resultVar, Value(value));
            } catch (...) {
                variables.set(resultVar, Value(0.0));
            }
        }
        return true;
    } else if (command == Commands::CHR_CMD) {
        std::string varName, resultVar;
        if (iss >> varName >> resultVar && variables.exists(varName)) {
            int ascii = static_cast<int>(variables.get(varName).toNumber());
            std::string result(1, static_cast<char>(ascii));
            variables.set(resultVar, Value(result));
        }
        return true;
    } else if (command == Commands::ASC_CMD) {
        std::string varName, resultVar;
        if (iss >> varName >> resultVar && variables.exists(varName)) {
            std::string str = variables.get(varName).toString();
            int ascii = str.empty() ? 0 : static_cast<int>(str[0]);
            variables.set(resultVar, Value(static_cast<double>(ascii)));
        }
        return true;
    }
    return false;
}

} // namespace toybasic
