#include "program.hpp"
#include "ui.hpp"
#include <sstream>
#include <map>
#include <stack>

namespace toybasic {

// Loop state management
struct ForLoopState {
    std::string varName;
    double startValue;
    double endValue;
    double stepValue;
    int nextLineIndex;
};

static std::map<std::string, ForLoopState> forLoops;
static std::stack<std::string> forLoopStack;

// Loop command implementations
bool executeLoopCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == Commands::FOR_CMD) {
        std::string varName, equals, toKeyword;
        double startValue, endValue;
        double stepValue = 1.0; // Default step
        
        if (iss >> varName >> equals >> startValue >> toKeyword >> endValue) {
            // Check for STEP
            std::string stepKeyword;
            if (iss >> stepKeyword && stepKeyword == "STEP") {
                iss >> stepValue;
            }
            
            // Set initial value
            variables.set(varName, Value(startValue));
            
            // Store loop state
            ForLoopState loopState;
            loopState.varName = varName;
            loopState.startValue = startValue;
            loopState.endValue = endValue;
            loopState.stepValue = stepValue;
            loopState.nextLineIndex = 0; // Will be set by NEXT
            
            forLoops[varName] = loopState;
            forLoopStack.push(varName);
        }
        return true;
    } else if (command == Commands::NEXT_CMD) {
        std::string varName;
        if (iss >> varName && forLoops.find(varName) != forLoops.end()) {
            ForLoopState& loopState = forLoops[varName];
            
            // Increment loop variable
            double currentValue = variables.get(varName).toNumber();
            double newValue = currentValue + loopState.stepValue;
            variables.set(varName, Value(newValue));
            
            // Check if loop should continue
            bool shouldContinue = false;
            if (loopState.stepValue > 0) {
                shouldContinue = newValue <= loopState.endValue;
            } else {
                shouldContinue = newValue >= loopState.endValue;
            }
            
            if (shouldContinue) {
                // Continue loop - jump back to FOR line
                // This would need to be handled by the main program loop
                // For now, just continue to next line
            } else {
                // Loop finished - clean up
                forLoops.erase(varName);
                if (!forLoopStack.empty() && forLoopStack.top() == varName) {
                    forLoopStack.pop();
                }
            }
        }
        return true;
    } else if (command == Commands::TO_CMD) {
        // TO is part of FOR statement, just continue
        return true;
    } else if (command == Commands::STEP_CMD) {
        // STEP is part of FOR statement, just continue
        return true;
    } else if (command == Commands::WHILE_CMD) {
        // WHILE loop - store condition for later evaluation
        std::string condition;
        std::getline(iss, condition);
        // TODO: Store condition and implement WHILE-WEND logic
        return true;
    } else if (command == Commands::WEND_CMD) {
        // WEND - end of WHILE loop
        // TODO: Implement WHILE-WEND logic
        return true;
    }
    return false;
}

} // namespace toybasic
