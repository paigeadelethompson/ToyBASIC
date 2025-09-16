#include "ui.hpp"
#include "font_data.h"
#include <iostream>

namespace toybasic {

UI::UI() : window_(nullptr), renderer_(nullptr), font_(nullptr), 
           running_(true), textMode_(true), programInterrupted_(false), cleanedUp_(false), cursorX_(0), cursorY_(0),
           windowWidth_(0), windowHeight_(0), charWidth_(0), charHeight_(0), 
           textCols_(0), textRows_(0), graphicsBuffer_(nullptr), inputReady_(false), 
           inputStartX_(0), inputStartY_(0), currentForegroundColor_(1), currentBackgroundColor_(0) {
}

UI::~UI() {
    cleanup();
}

bool UI::initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize: " << SDL_GetError() << std::endl;
        return false;
    }

    if (TTF_Init() == -1) {
        std::cerr << "TTF could not initialize: " << TTF_GetError() << std::endl;
        return false;
    }

    // Create window - start with reasonable default size
    window_ = SDL_CreateWindow("ToyBASIC",
                              SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                              1024, 768,
                              SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window_) {
        std::cerr << "Window could not be created: " << SDL_GetError() << std::endl;
        return false;
    }

    // Create renderer
    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer_) {
        std::cerr << "Renderer could not be created: " << SDL_GetError() << std::endl;
        return false;
    }

    // Load font from embedded data
    SDL_RWops* fontRW = SDL_RWFromConstMem(font_data, font_data_len);
    if (!fontRW) {
        std::cerr << "Could not create RWops for font: " << SDL_GetError() << std::endl;
        return false;
    }
    
    font_ = TTF_OpenFontRW(fontRW, 1, 24); // 1 = free RWops when done
    if (!font_) {
        std::cerr << "Font could not be loaded from embedded data: " << TTF_GetError() << std::endl;
        return false;
    }
    
    std::cout << "Font loaded from embedded data" << std::endl;

    // Initialize window dimensions and text buffer
    updateWindowDimensions();
    calculateTextDimensions();
    initTextBuffer();
    initGraphicsBuffer();

    return true;
}

void UI::cleanup() {
    if (cleanedUp_) {
        return; // Already cleaned up
    }
    
    if (graphicsBuffer_) {
        SDL_DestroyTexture(graphicsBuffer_);
        graphicsBuffer_ = nullptr;
    }
    if (font_) {
        TTF_CloseFont(font_);
        font_ = nullptr;
    }
    if (renderer_) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    
    // Only quit if we're not already cleaned up
    if (TTF_WasInit()) {
        TTF_Quit();
    }
    if (SDL_WasInit(0)) {
        SDL_Quit();
    }
    
    cleanedUp_ = true;
}

void UI::updateWindowDimensions() {
    SDL_GetWindowSize(window_, &windowWidth_, &windowHeight_);
}

void UI::calculateTextDimensions() {
    if (font_) {
        // Get character dimensions from font
        TTF_SizeText(font_, "M", &charWidth_, &charHeight_);
        
        // Calculate how many characters fit in the window
        textCols_ = windowWidth_ / charWidth_;
        textRows_ = windowHeight_ / charHeight_;
        
        // Ensure minimum dimensions
        if (textCols_ < 40) textCols_ = 40;
        if (textRows_ < 20) textRows_ = 20;
    } else {
        // Fallback dimensions
        charWidth_ = 8;
        charHeight_ = 16;
        textCols_ = windowWidth_ / charWidth_;
        textRows_ = windowHeight_ / charHeight_;
    }
}

void UI::initTextBuffer() {
    textBuffer_.resize(textRows_);
    for (int i = 0; i < textRows_; i++) {
        textBuffer_[i] = std::string(textCols_, ' ');
    }
}

void UI::initGraphicsBuffer() {
    graphicsBuffer_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGBA8888,
                                       SDL_TEXTUREACCESS_TARGET,
                                       windowWidth_, windowHeight_);
}

void UI::changeFontSize(int delta) {
    if (!font_) return;
    
    // Get current font size
    int currentSize = TTF_FontHeight(font_);
    int newSize = currentSize + delta;
    
    // Limit font size to reasonable bounds
    if (newSize < 8) newSize = 8;
    if (newSize > 48) newSize = 48;
    
    if (newSize == currentSize) return;
    
    // Close current font
    TTF_CloseFont(font_);
    
    // Load font with new size
    SDL_RWops* fontRW = SDL_RWFromConstMem(font_data, font_data_len);
    font_ = TTF_OpenFontRW(fontRW, 1, newSize);
    
    if (font_) {
        // Recalculate text dimensions and resize buffers
        calculateTextDimensions();
        initTextBuffer();
        initGraphicsBuffer();
    }
}

} // namespace toybasic
