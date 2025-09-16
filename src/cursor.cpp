#include "ui.hpp"

namespace toybasic {

void UI::updateCursor() {
    // Ensure cursor doesn't go out of bounds
    if (cursorX_ < 0) cursorX_ = 0;
    if (cursorX_ >= textCols_) cursorX_ = textCols_ - 1;
    if (cursorY_ < 0) cursorY_ = 0;
    if (cursorY_ >= textRows_) cursorY_ = textRows_ - 1;
}

void UI::advanceCursor() {
    if (cursorX_ < textCols_ - 1) {
        cursorX_++;
    }
    updateCursor();
}

void UI::retreatCursor() {
    if (cursorX_ > 2) { // Don't go before the prompt (] + space)
        cursorX_--;
    }
    updateCursor();
}

void UI::setCursorPosition(int x, int y) {
    cursorX_ = x;
    cursorY_ = y;
    updateCursor();
}

void UI::resetCursorToInputStart() {
    cursorX_ = 1; // After "]"
    // Don't reset cursorY_ - keep it on the current line
    updateCursor();
}

void UI::renderCursor() {
    if (!font_) return;
    
    // Calculate cursor position to match text rendering exactly
    int cursorPixelX = 10 + (cursorX_ * charWidth_);
    int cursorPixelY = 10 + (cursorY_ * charHeight_);
    
    // Get the character at cursor position
    char cursorChar = ' ';
    if (cursorY_ < textRows_ && cursorX_ < textCols_) {
        cursorChar = textBuffer_[cursorY_][cursorX_];
    }
    
    // Create a string from the character
    std::string charStr(1, cursorChar);
    
    // Render the character with inverted colors
    // Use bright green background and black text for the cursor
    SDL_Color cursorBg = {0, 255, 0, 255}; // Bright green
    SDL_Color cursorFg = {0, 0, 0, 255};   // Black
    
    SDL_Surface* textSurface = TTF_RenderText_Shaded(font_, charStr.c_str(), cursorFg, cursorBg);
    if (textSurface) {
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer_, textSurface);
        if (textTexture) {
            SDL_Rect textRect = {cursorPixelX, cursorPixelY, textSurface->w, textSurface->h};
            SDL_RenderCopy(renderer_, textTexture, nullptr, &textRect);
            SDL_DestroyTexture(textTexture);
        }
        SDL_FreeSurface(textSurface);
    }
}

void UI::handleCursorMovement(SDL_Keycode key) {
    switch (key) {
        case SDLK_LEFT:
            retreatCursor();
            break;
        case SDLK_RIGHT:
            advanceCursor();
            break;
        case SDLK_HOME:
            // Move to beginning of input text (after "]")
            cursorX_ = 1;
            updateCursor();
            break;
        case SDLK_END:
            // Move to end of current input text
            cursorX_ = 1 + inputBuffer_.length();
            if (cursorX_ >= textCols_) cursorX_ = textCols_ - 1;
            updateCursor();
            break;
        case SDLK_UP:
            if (cursorY_ > 0) {
                cursorY_--;
                updateCursor();
            }
            break;
        case SDLK_DOWN:
            if (cursorY_ < textRows_ - 1) {
                cursorY_++;
                updateCursor();
            }
            break;
    }
}

void UI::handleCursorInput(char c) {
    if (c >= 32 && c <= 126) { // Printable ASCII
        // Advance cursor after character is inserted
        advanceCursor();
    }
}

void UI::handleCursorBackspace() {
    if (cursorX_ > 1) { // Don't delete the prompt
        retreatCursor();
        // Erase the character from the text buffer
        if (cursorY_ < textRows_) {
            textBuffer_[cursorY_][cursorX_] = ' ';
        }
    }
}

void UI::handleCursorDelete() {
    // Delete the character at the current cursor position and shift remaining text left
    if (cursorY_ < textRows_ && cursorX_ < textCols_) {
        std::string& line = textBuffer_[cursorY_];
        if (cursorX_ < line.length()) {
            // Shift all characters after cursor position one position left
            for (int i = cursorX_; i < line.length() - 1; i++) {
                line[i] = line[i + 1];
            }
            // Set the last character to space
            line[line.length() - 1] = ' ';
        }
    }
}

void UI::handleWordNavigation(SDL_Keycode key) {
    if (cursorY_ >= textRows_) return;
    
    std::string line = textBuffer_[cursorY_];
    
    if (key == SDLK_LEFT) {
        // Move to previous word
        // First, move to the beginning of current word if we're in the middle
        while (cursorX_ > 1 && line[cursorX_] != ' ') {
            cursorX_--;
        }
        // Then skip spaces to find the previous word
        while (cursorX_ > 1 && line[cursorX_] == ' ') {
            cursorX_--;
        }
        // Move to the beginning of the previous word
        while (cursorX_ > 1 && line[cursorX_] != ' ') {
            cursorX_--;
        }
        // Move to the first character of the word
        if (cursorX_ < line.length() - 1 && line[cursorX_ + 1] != ' ') {
            cursorX_++;
        }
    } else if (key == SDLK_RIGHT) {
        // Move to next word
        // First, move to the end of current word if we're in the middle
        while (cursorX_ < line.length() && line[cursorX_] != ' ') {
            cursorX_++;
        }
        // Then skip spaces to find the next word
        while (cursorX_ < line.length() && line[cursorX_] == ' ') {
            cursorX_++;
        }
    }
    
    updateCursor();
}

} // namespace toybasic
