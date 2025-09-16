#include "ui.hpp"

namespace toybasic {

void UI::render() {
    // Use Commodore 128 background color
    const auto& bgColor = c128Colors[currentBackgroundColor_];
    SDL_SetRenderDrawColor(renderer_, bgColor.r, bgColor.g, bgColor.b, 255);
    SDL_RenderClear(renderer_);

    if (textMode_) {
        renderText();
    }

    SDL_RenderPresent(renderer_);
}

void UI::renderText() {
    if (font_) {
        // Use Commodore 128 colors
        const auto& fgColor = c128Colors[currentForegroundColor_];
        const auto& bgColor = c128Colors[currentBackgroundColor_];
        
        SDL_Color textColor = {fgColor.r, fgColor.g, fgColor.b, 255};
        SDL_Color backgroundColor = {bgColor.r, bgColor.g, bgColor.b, 255};
        
        for (int y = 0; y < textRows_; y++) {
            std::string line = textBuffer_[y];
            if (!line.empty()) {
                // Choose color based on content
                SDL_Color currentTextColor = textColor;
                if (line.find("]") != std::string::npos) {
                    // Prompt in green (C128 color 5)
                    const auto& promptColor = c128Colors[5];
                    currentTextColor = {promptColor.r, promptColor.g, promptColor.b, 255};
                } else if (line.find("Error:") != std::string::npos) {
                    // Errors in red (C128 color 2)
                    const auto& errorColor = c128Colors[2];
                    currentTextColor = {errorColor.r, errorColor.g, errorColor.b, 255};
                } else if (line.find("ToyBASIC") != std::string::npos) {
                    // Title in yellow (C128 color 7)
                    const auto& titleColor = c128Colors[7];
                    currentTextColor = {titleColor.r, titleColor.g, titleColor.b, 255};
                }
                
                // Use shaded rendering for better quality
                SDL_Surface* surface = TTF_RenderText_Shaded(font_, line.c_str(), currentTextColor, backgroundColor);
                if (surface) {
                    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer_, surface);
                    if (texture) {
                        SDL_Rect dest = {10, y * charHeight_ + 10, surface->w, surface->h};
                        SDL_RenderCopy(renderer_, texture, nullptr, &dest);
                        SDL_DestroyTexture(texture);
                    }
                    SDL_FreeSurface(surface);
                }
            }
        }
        
        // Draw cursor using dedicated cursor rendering
        renderCursor();
    } else {
        // Fallback: simple pixel-based rendering
        SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
        for (int y = 0; y < textRows_; y++) {
            for (int x = 0; x < textCols_; x++) {
                char c = textBuffer_[y][x];
                if (c != ' ') {
                    // Simple character rendering using dynamic dimensions
                    for (int py = 0; py < charHeight_; py++) {
                        for (int px = 0; px < charWidth_; px++) {
                            // Basic character pattern
                            if ((c & (1 << (7 - px))) || (py == charHeight_ - 1)) {
                                SDL_RenderDrawPoint(renderer_, x * charWidth_ + px, y * charHeight_ + py);
                            }
                        }
                    }
                }
            }
        }
        
        // Draw cursor
        SDL_Rect cursor = {cursorX_ * charWidth_, cursorY_ * charHeight_, charWidth_, charHeight_};
        SDL_SetRenderDrawColor(renderer_, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer_, &cursor);
    }
}

} // namespace toybasic
