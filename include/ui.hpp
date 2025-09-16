#ifndef UI_HPP
#define UI_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <vector>
#include <memory>

namespace toybasic {

class UI {
public:
    UI();
    ~UI();

    bool initialize();
    void cleanup();
    void render();
    void handleEvents();
    bool isRunning() const { return running_; }
    bool isProgramInterrupted() const { return programInterrupted_; }
    void clearInterrupt() { programInterrupted_ = false; }
    void changeFontSize(int delta);
    
    // Text mode (80x25)
    void setTextMode();
    void putChar(char c);
    void putString(const std::string& str);
    void newLine();
    void clearScreen();
    void setCursor(int x, int y);
    
    // Commodore 128 color support
    void setColor(int foreground, int background = 0);
    int getColor(int colorIndex) const;
    
    
    // Input
    std::string readLine();
    bool hasInput() const;
    char getChar();
    
    // Graphics functions
    void setGraphicsMode();
    void drawPixel(int x, int y, int color);
    void drawLine(int x1, int y1, int x2, int y2, int color);

private:
    SDL_Window* window_;
    SDL_Renderer* renderer_;
    TTF_Font* font_;
    
    bool running_;
    bool textMode_;
    bool programInterrupted_;
    
    // Text mode
    std::vector<std::string> textBuffer_;
    int cursorX_, cursorY_;
    int windowWidth_, windowHeight_;
    int charWidth_, charHeight_;
    int textCols_, textRows_;
    
    // Graphics mode
    SDL_Texture* graphicsBuffer_;
    
    // Input
    std::string inputBuffer_;
    bool inputReady_;
    int inputStartX_, inputStartY_;
    
    // Commodore 128 colors
    struct C128Color {
        uint8_t r, g, b;
    };
    static const C128Color c128Colors[16];
    int currentForegroundColor_;
    int currentBackgroundColor_;
    bool cleanedUp_;
    
    void initTextBuffer();
    void initGraphicsBuffer();
    void renderText();
    void handleKeyPress(SDL_Keycode key, Uint16 mod = 0);
    void handleTextInput(char c);
    void scrollText();
    void updateWindowDimensions();
    void calculateTextDimensions();
    
    // Cursor management
    void updateCursor();
    void advanceCursor();
    void retreatCursor();
    void setCursorPosition(int x, int y);
    void resetCursorToInputStart();
    void renderCursor();
    void handleCursorMovement(SDL_Keycode key);
    void handleCursorInput(char c);
    void handleCursorBackspace();
    void handleCursorDelete();
    void handleWordNavigation(SDL_Keycode key);
};

} // namespace toybasic

#endif // UI_HPP