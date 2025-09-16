#include <iostream>
#include <memory>
#include <string>
#include <unistd.h>
#include <SDL2/SDL.h>
#include "ui.hpp"
#include "interpreter.hpp"
#include "monitor.hpp"
#include "commands.hpp"

using namespace toybasic;

int main(int argc, char* argv[]) {
    // Parse command line arguments
    bool monitorMode = false;
    int opt;
    
    while ((opt = getopt(argc, argv, "mh")) != -1) {
        switch (opt) {
            case 'm':
                monitorMode = true;
                break;
            case 'h':
                std::cout << "Usage: " << argv[0] << " [options]\n";
                std::cout << "Options:\n";
                std::cout << "  -m, --monitor    Run in monitor mode\n";
                std::cout << "  -h, --help       Show this help message\n";
                return 0;
            case '?':
                std::cerr << "Unknown option: " << (char)optopt << std::endl;
                std::cerr << "Use -h for help" << std::endl;
                return 1;
            default:
                break;
        }
    }
    
    if (monitorMode) {
        // Run in monitor mode
        auto interpreter = std::make_unique<Interpreter>();
        auto ui = std::make_unique<UI>();
        
        Monitor monitor(interpreter.get(), ui.get());
        monitor.run();
        
        return 0;
    }
    auto ui = std::make_unique<UI>();
    auto interpreter = std::make_unique<Interpreter>();

    if (!ui->initialize()) {
        std::cerr << "Failed to initialize UI" << std::endl;
        return 1;
    }

    ui->setTextMode();
    ui->setCursor(0, 0);
    ui->putString("ToyBASIC Interpreter v1.0\n");
    ui->putString("Copyright 2025 Paige Thompson / Netcrave Communications All rights reserved\n");
    ui->putString("\n");
    ui->putString("Type 'HELP' for commands\n");
    ui->putString("Keyboard: Ctrl+G = Break, Ctrl+Shift+/- = Font size, Arrow keys = Cursor\n");
    ui->putString("Commands: quit/exit = Exit, HELP = Commands\n");
    
    // Play startup jingle
    playStartupJingle(*ui);
    
    ui->putString(std::to_string(interpreter->getCurrentLineNumber()) + "] ");

    while (ui->isRunning()) {
        ui->handleEvents();
        ui->render();
        
        // Check for program interrupt
        if (ui->isProgramInterrupted()) {
            ui->putString("\nProgram interrupted by Ctrl+G\n");
            ui->clearInterrupt();
            if (interpreter->getProgram()) {
                interpreter->getProgram()->stop();
            }
            ui->putString(std::to_string(interpreter->getCurrentLineNumber()) + "] ");
        }
        
        // Execute next line of program if running
        if (interpreter->getProgram() && interpreter->getProgram()->isRunning()) {
            if (!interpreter->getProgram()->executeNextLine(*ui)) {
                // Program finished - show prompt without advancing line number
                ui->putString(std::to_string(interpreter->getCurrentLineNumber()) + "] ");
            }
        }
        
        if (ui->hasInput()) {
            std::string input = ui->readLine();
            
            if (input == "quit" || input == "exit") {
                break;
            }
            
            if (!input.empty()) {
                ui->clearInterrupt(); // Clear any previous interrupt
                try {
                    if (!interpreter->parseAndExecute(input, *ui)) {
                        ui->putString("Error: Invalid command\n");
                    }
                    // Always show prompt after command (unless it's a run command that starts program execution)
                    if (input != "run" && input != "RUN") {
                        ui->putString(std::to_string(interpreter->getCurrentLineNumber()) + "] ");
                    }
                } catch (const std::exception& e) {
                    ui->putString("Error: " + std::string(e.what()) + "\n");
                    ui->putString(std::to_string(interpreter->getCurrentLineNumber()) + "] ");
                }
            } else {
                ui->putString(std::to_string(interpreter->getCurrentLineNumber()) + "] ");
            }
        }
        
        // Small delay to prevent excessive CPU usage
        SDL_Delay(16); // ~60 FPS
    }

    ui->cleanup();
    cleanupAudio();
    return 0;
}
