#include "ui.hpp"

namespace toybasic {

void UI::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                running_ = false;
                break;
            case SDL_WINDOWEVENT:
                if (event.window.event == SDL_WINDOWEVENT_RESIZED) {
                    updateWindowDimensions();
                    calculateTextDimensions();
                    initTextBuffer();
                    initGraphicsBuffer();
                }
                break;
            case SDL_KEYDOWN:
                handleKeyPress(event.key.keysym.sym, event.key.keysym.mod);
                break;
            case SDL_TEXTINPUT:
                handleTextInput(event.text.text[0]);
                break;
        }
    }
}

void UI::handleKeyPress(SDL_Keycode key, Uint16 mod) {
    switch (key) {
        case SDLK_RETURN:
            if (textMode_) {
                newLine();
                inputReady_ = true;
            }
            break;
        case SDLK_g:
            if (mod & KMOD_CTRL) {
                // Control-G interrupt
                programInterrupted_ = true;
            }
            break;
        case SDLK_PLUS:
        case SDLK_EQUALS:
            if ((mod & KMOD_CTRL) && (mod & KMOD_SHIFT)) {
                // Ctrl+Shift+Plus - increase font size
                changeFontSize(2);
            }
            break;
        case SDLK_MINUS:
            if ((mod & KMOD_CTRL) && (mod & KMOD_SHIFT)) {
                // Ctrl+Shift+Minus - decrease font size
                changeFontSize(-2);
            }
            break;
        case SDLK_BACKSPACE:
            if (textMode_) {
                handleCursorBackspace();
                if (!inputBuffer_.empty()) {
                    inputBuffer_.pop_back();
                }
            }
            break;
        case SDLK_DELETE:
            if (textMode_) {
                handleCursorDelete();
            }
            break;
        case SDLK_LEFT:
        case SDLK_RIGHT:
        case SDLK_HOME:
        case SDLK_END:
        case SDLK_UP:
        case SDLK_DOWN:
            if (textMode_) {
                // Check for Ctrl+Arrow combinations
                bool ctrlPressed = (SDL_GetModState() & KMOD_CTRL) != 0;
                if (ctrlPressed && (key == SDLK_LEFT || key == SDLK_RIGHT)) {
                    handleWordNavigation(key);
                } else {
                    handleCursorMovement(key);
                }
            }
            break;
        case SDLK_ESCAPE:
            // Escape key - do nothing for now
            break;
    }
}

void UI::handleTextInput(char c) {
    if (textMode_) {
        // Only add printable characters and limit input length
        if (c >= 32 && c <= 126 && inputBuffer_.length() < 80) {
            inputBuffer_ += c;
            putChar(c);
        }
    }
}

} // namespace toybasic
