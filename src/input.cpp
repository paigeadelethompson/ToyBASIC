#include "ui.hpp"

namespace toybasic {

std::string UI::readLine() {
    if (inputReady_) {
        inputReady_ = false;
        std::string result = inputBuffer_;
        inputBuffer_.clear();
        // Don't reset cursor position here - it should already be positioned correctly
        return result;
    }
    return "";
}

bool UI::hasInput() const {
    return inputReady_;
}

char UI::getChar() {
    // Simple implementation
    return 0;
}

} // namespace toybasic
