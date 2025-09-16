#include "ui.hpp"
#include "program.hpp"
#include <sstream>
#include <cmath>

namespace toybasic {

// Graphics command implementations
bool executeGraphicsCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == "SCREEN") {
        // SCREEN mode - set graphics mode
        int mode;
        if (iss >> mode) {
            ui.setGraphicsMode();
            variables.set("SCREEN_MODE", Value(static_cast<double>(mode)));
        }
        return true;
    } else if (command == "CLS") {
        // CLS - clear screen
        ui.clearScreen();
        return true;
    } else if (command == "PSET") {
        // PSET x, y [, color] - set pixel
        int x, y, color = 1; // Default to white
        if (iss >> x >> y) {
            if (iss >> color) {
                // Color specified
            }
            ui.drawPixel(x, y, color);
        }
        return true;
    } else if (command == "LINE") {
        // LINE (x1,y1)-(x2,y2) [,color] [,style]
        int x1, y1, x2, y2, color = 1, style = 0;
        std::string line;
        std::getline(iss, line);
        
        // Parse LINE syntax: (x1,y1)-(x2,y2)
        size_t dashPos = line.find('-');
        if (dashPos != std::string::npos) {
            std::string start = line.substr(0, dashPos);
            std::string end = line.substr(dashPos + 1);
            
            // Remove parentheses and parse coordinates
            start.erase(std::remove(start.begin(), start.end(), '('), start.end());
            start.erase(std::remove(start.begin(), start.end(), ')'), start.end());
            end.erase(std::remove(end.begin(), end.end(), '('), end.end());
            end.erase(std::remove(end.begin(), end.end(), ')'), end.end());
            
            size_t comma1 = start.find(',');
            size_t comma2 = end.find(',');
            
            if (comma1 != std::string::npos && comma2 != std::string::npos) {
                x1 = std::stoi(start.substr(0, comma1));
                y1 = std::stoi(start.substr(comma1 + 1));
                x2 = std::stoi(end.substr(0, comma2));
                y2 = std::stoi(end.substr(comma2 + 1));
                
                ui.drawLine(x1, y1, x2, y2, color);
            }
        }
        return true;
    } else if (command == "CIRCLE") {
        // CIRCLE (x,y), radius [,color] [,start] [,end]
        int x, y, radius, color = 1;
        double start_angle = 0, end_angle = 2 * M_PI;
        
        std::string line;
        std::getline(iss, line);
        
        // Parse CIRCLE syntax: (x,y), radius
        size_t parenPos = line.find('(');
        size_t closeParen = line.find(')');
        size_t commaPos = line.find(',');
        
        if (parenPos != std::string::npos && closeParen != std::string::npos && commaPos != std::string::npos) {
            x = std::stoi(line.substr(parenPos + 1, commaPos - parenPos - 1));
            y = std::stoi(line.substr(commaPos + 1, closeParen - commaPos - 1));
            
            // Find radius after the closing parenthesis
            size_t radiusStart = line.find(',', closeParen);
            if (radiusStart != std::string::npos) {
                radius = std::stoi(line.substr(radiusStart + 1));
                
                // Draw circle using line segments
                const int segments = 64;
                for (int i = 0; i < segments; i++) {
                    double angle1 = (2 * M_PI * i) / segments;
                    double angle2 = (2 * M_PI * (i + 1)) / segments;
                    
                    int x1 = x + static_cast<int>(radius * cos(angle1));
                    int y1 = y + static_cast<int>(radius * sin(angle1));
                    int x2 = x + static_cast<int>(radius * cos(angle2));
                    int y2 = y + static_cast<int>(radius * sin(angle2));
                    
                    ui.drawLine(x1, y1, x2, y2, color);
                }
            }
        }
        return true;
    } else if (command == "PAINT") {
        // PAINT (x,y) [,color]
        int x, y, color = 1;
        std::string line;
        std::getline(iss, line);
        
        // Parse PAINT syntax: (x,y)
        size_t parenPos = line.find('(');
        size_t closeParen = line.find(')');
        size_t commaPos = line.find(',');
        
        if (parenPos != std::string::npos && closeParen != std::string::npos && commaPos != std::string::npos) {
            x = std::stoi(line.substr(parenPos + 1, commaPos - parenPos - 1));
            y = std::stoi(line.substr(commaPos + 1, closeParen - commaPos - 1));
            
            // Simple flood fill implementation
            ui.drawPixel(x, y, color);
        }
        return true;
    } else if (command == "COLOR") {
        // COLOR foreground [, background]
        int foreground, background = 0;
        if (iss >> foreground) {
            if (iss >> background) {
                ui.setColor(foreground, background);
            } else {
                ui.setColor(foreground);
            }
        }
        return true;
    } else if (command == "COLORS") {
        // COLORS - list available colors
        ui.putString("Available colors:\n");
        ui.putString("0=Black 1=White 2=Red 3=Cyan 4=Purple 5=Green\n");
        ui.putString("6=Blue 7=Yellow 8=Orange 9=Brown 10=Light Red\n");
        ui.putString("11=Dark Grey 12=Medium Grey 13=Light Green\n");
        ui.putString("14=Light Blue 15=Light Grey\n");
        return true;
    }
    return false;
}

// Commodore-specific graphics commands
bool executeCommodoreGraphicsCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == "POKE") {
        // POKE address, value - poke memory location
        int address, value;
        if (iss >> address >> value) {
            // In a real implementation, this would poke memory
            // For now, just store in variables for demonstration
            variables.set("POKE_" + std::to_string(address), Value(static_cast<double>(value)));
        }
        return true;
    } else if (command == "PEEK") {
        // PEEK(address) - peek memory location
        int address;
        if (iss >> address) {
            // In a real implementation, this would peek memory
            // For now, return a default value
            variables.set("PEEK_RESULT", Value(0.0));
        }
        return true;
    } else if (command == "SYS") {
        // SYS address - call machine language routine
        int address;
        if (iss >> address) {
            // In a real implementation, this would call machine code
            ui.putString("SYS call to address " + std::to_string(address) + "\n");
        }
        return true;
    } else if (command == "USR") {
        // USR(address) - call user-defined machine language routine
        int address;
        if (iss >> address) {
            // In a real implementation, this would call user routine
            ui.putString("USR call to address " + std::to_string(address) + "\n");
        }
        return true;
    }
    return false;
}

// Apple-specific graphics commands
bool executeAppleGraphicsCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == "HGR") {
        // HGR - high resolution graphics mode
        ui.setGraphicsMode();
        variables.set("GRAPHICS_MODE", Value(1.0)); // HGR mode
        return true;
    } else if (command == "HGR2") {
        // HGR2 - high resolution graphics mode 2
        ui.setGraphicsMode();
        variables.set("GRAPHICS_MODE", Value(2.0)); // HGR2 mode
        return true;
    } else if (command == "GR") {
        // GR - low resolution graphics mode
        ui.setGraphicsMode();
        variables.set("GRAPHICS_MODE", Value(0.0)); // GR mode
        return true;
    } else if (command == "PLOT") {
        // PLOT x, y - plot point in low resolution
        int x, y;
        if (iss >> x >> y) {
            ui.drawPixel(x, y, 1); // White in low-res
        }
        return true;
    } else if (command == "HLIN") {
        // HLIN x1, x2 AT y - horizontal line in low resolution
        int x1, x2, y;
        std::string at;
        if (iss >> x1 >> x2 >> at >> y) {
            for (int x = x1; x <= x2; x++) {
                ui.drawPixel(x, y, 1);
            }
        }
        return true;
    } else if (command == "VLIN") {
        // VLIN y1, y2 AT x - vertical line in low resolution
        int y1, y2, x;
        std::string at;
        if (iss >> y1 >> y2 >> at >> x) {
            for (int y = y1; y <= y2; y++) {
                ui.drawPixel(x, y, 1);
            }
        }
        return true;
    } else if (command == "HCOLOR") {
        // HCOLOR color - set high resolution color
        int color;
        if (iss >> color) {
            ui.setColor(color);
        }
        return true;
    } else if (command == "HPLOT") {
        // HPLOT x, y - plot point in high resolution
        int x, y;
        if (iss >> x >> y) {
            ui.drawPixel(x, y, 1);
        }
        return true;
    } else if (command == "DRAW") {
        // DRAW shape at x, y - draw shape
        int x, y;
        std::string shape;
        if (iss >> shape >> x >> y) {
            // Simple shape drawing
            ui.drawPixel(x, y, 1);
        }
        return true;
    } else if (command == "XDRAW") {
        // XDRAW shape at x, y - exclusive draw (XOR)
        int x, y;
        std::string shape;
        if (iss >> shape >> x >> y) {
            // XOR drawing
            ui.drawPixel(x, y, 1);
        }
        return true;
    } else if (command == "ROT") {
        // ROT angle - set rotation angle
        int angle;
        if (iss >> angle) {
            variables.set("ROTATION", Value(static_cast<double>(angle)));
        }
        return true;
    } else if (command == "SCALE") {
        // SCALE factor - set scale factor
        int factor;
        if (iss >> factor) {
            variables.set("SCALE_FACTOR", Value(static_cast<double>(factor)));
        }
        return true;
    }
    return false;
}

// Sound command implementations
bool executeSoundCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == "SOUND") {
        // SOUND frequency, duration
        double frequency, duration;
        if (iss >> frequency >> duration) {
            // In a real implementation, this would generate sound
            ui.putString("SOUND: " + std::to_string(frequency) + " Hz for " + std::to_string(duration) + " seconds\n");
        }
        return true;
    } else if (command == "PLAY") {
        // PLAY music_string
        std::string music;
        std::getline(iss, music);
        if (!music.empty() && music[0] == ' ') {
            music = music.substr(1);
        }
        // In a real implementation, this would play music
        ui.putString("PLAY: " + music + "\n");
        return true;
    } else if (command == "BEEP") {
        // BEEP - simple beep
        ui.putString("BEEP!\n");
        return true;
    }
    return false;
}

} // namespace toybasic
