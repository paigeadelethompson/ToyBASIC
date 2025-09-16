#include "program.hpp"
#include "ui.hpp"
#include <sstream>
#include <cmath>
#include <cstdlib>
#include <ctime>

namespace toybasic {

// Mathematical function implementations
bool executeMathCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == Commands::ABS_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::abs(value)));
        }
        return true;
    } else if (command == Commands::SQR_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::sqrt(value)));
        }
        return true;
    } else if (command == Commands::SIN_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::sin(value)));
        }
        return true;
    } else if (command == Commands::COS_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::cos(value)));
        }
        return true;
    } else if (command == Commands::TAN_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::tan(value)));
        }
        return true;
    } else if (command == Commands::ATN_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::atan(value)));
        }
        return true;
    } else if (command == Commands::LOG_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::log(value)));
        }
        return true;
    } else if (command == Commands::EXP_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::exp(value)));
        }
        return true;
    } else if (command == Commands::INT_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            variables.set(varName, Value(std::floor(value)));
        }
        return true;
    } else if (command == Commands::RND_CMD) {
        std::string varName;
        if (iss >> varName) {
            double randomValue = static_cast<double>(rand()) / RAND_MAX;
            variables.set(varName, Value(randomValue));
        }
        return true;
    } else if (command == Commands::SGN_CMD) {
        std::string varName;
        if (iss >> varName && variables.exists(varName)) {
            double value = variables.get(varName).toNumber();
            double sign = (value > 0) ? 1.0 : (value < 0) ? -1.0 : 0.0;
            variables.set(varName, Value(sign));
        }
        return true;
    } else if (command == Commands::RANDOMIZE_CMD) {
        // RANDOMIZE - seed random number generator
        srand(static_cast<unsigned int>(time(nullptr)));
        return true;
    } else if (command == Commands::SWAP_CMD) {
        // SWAP - swap two variables
        std::string var1, var2;
        if (iss >> var1 >> var2 && variables.exists(var1) && variables.exists(var2)) {
            Value temp = variables.get(var1);
            variables.set(var1, variables.get(var2));
            variables.set(var2, temp);
        }
        return true;
    }
    return false;
}

} // namespace toybasic
