#include "ui.hpp"

namespace toybasic {

// Commodore 128 color palette
const UI::C128Color UI::c128Colors[16] = {
    {0, 0, 0},       // 0 - Black
    {255, 255, 255}, // 1 - White
    {136, 0, 0},     // 2 - Red
    {170, 255, 238}, // 3 - Cyan
    {204, 68, 204},  // 4 - Purple
    {0, 204, 85},    // 5 - Green
    {0, 0, 170},     // 6 - Blue
    {238, 238, 119}, // 7 - Yellow
    {221, 136, 85},  // 8 - Orange
    {102, 68, 0},    // 9 - Brown
    {255, 119, 119}, // 10 - Light Red
    {51, 51, 51},    // 11 - Dark Grey
    {136, 136, 136}, // 12 - Medium Grey
    {170, 255, 102}, // 13 - Light Green
    {119, 119, 255}, // 14 - Light Blue
    {170, 170, 170}  // 15 - Light Grey
};

void UI::setColor(int foreground, int background) {
    if (foreground >= 0 && foreground < 16) {
        currentForegroundColor_ = foreground;
    }
    if (background >= 0 && background < 16) {
        currentBackgroundColor_ = background;
    }
}

int UI::getColor(int colorIndex) const {
    if (colorIndex >= 0 && colorIndex < 16) {
        return colorIndex;
    }
    return 1; // Default to white
}

} // namespace toybasic
