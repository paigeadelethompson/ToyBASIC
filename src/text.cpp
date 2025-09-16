#include "ui.hpp"
#include <cstdlib>

namespace toybasic {

void UI::setTextMode() {
    textMode_ = true;
    clearScreen();
}

void UI::putChar(char c) {
    if (c == '\n') {
        // For display text, move to next line and reset to column 0
        cursorY_++;
        cursorX_ = 0;
        if (cursorY_ >= textRows_ - 1) {
            scrollText();
        }
    } else if (c == '\r') {
        resetCursorToInputStart();
    } else {
        if (cursorY_ < textRows_) {
            if (cursorX_ < textCols_) {
                textBuffer_[cursorY_][cursorX_] = c;
                advanceCursor();
            }
        }
    }
}

void UI::putString(const std::string& str) {
    for (char c : str) {
        putChar(c);
    }
}

void UI::newLine() {
    cursorX_ = 0; // Start at beginning of line
    cursorY_++;
    if (cursorY_ >= textRows_) {
        scrollText();
    }
}

void UI::clearScreen() {
    for (int i = 0; i < textRows_; i++) {
        textBuffer_[i] = std::string(textCols_, ' ');
    }
    cursorX_ = 0;
    cursorY_ = 0;
}

void UI::setCursor(int x, int y) {
    setCursorPosition(x, y);
}

void UI::scrollText() {
    for (int i = 0; i < textRows_ - 2; i++) {
        textBuffer_[i] = textBuffer_[i + 1];
    }
    textBuffer_[textRows_ - 2] = std::string(textCols_, ' ');
    cursorY_ = textRows_ - 2;
}

void UI::setGraphicsMode() {
    textMode_ = false;
    // In a real implementation, this would switch to graphics mode
    // For now, just clear the screen
    clearScreen();
}

void UI::drawPixel(int x, int y, int color) {
    // In a real implementation, this would draw a pixel
    // For now, just put a character at the position
    if (x >= 0 && x < textCols_ && y >= 0 && y < textRows_) {
        char pixelChar = (color > 0) ? '*' : ' ';
        textBuffer_[y][x] = pixelChar;
    }
}

void UI::drawLine(int x1, int y1, int x2, int y2, int color) {
    // Simple line drawing using Bresenham's algorithm
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    
    int x = x1, y = y1;
    
    while (true) {
        drawPixel(x, y, color);
        
        if (x == x2 && y == y2) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}

} // namespace toybasic
