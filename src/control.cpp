#include "program.hpp"
#include "ui.hpp"
#include <sstream>
#include <cstdlib>
#include <ctime>

namespace toybasic {

// Control flow command implementations
bool executeControlCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables, bool& running) {
    if (command == Commands::END_CMD || command == Commands::STOP_CMD) {
        // END or STOP - halt execution
        running = false;
        return true;
    } else if (command == Commands::REM_CMD) {
        // REM statement - comment, just continue to next line
        return true;
    } else if (command == Commands::ERASE_CMD) {
        // ERASE - erase arrays, just continue
        return true;
    } else if (command == "HELP") {
        // HELP - show help information
        ui.putString("ToyBASIC Commands:\n");
        ui.putString("Core: PRINT, LET, GOTO, RUN, END, REM, STOP, LIST, CLEAR, NEW\n");
        ui.putString("Control: IF-THEN-ELSE, FOR-NEXT, WHILE-WEND, GOSUB-RETURN\n");
        ui.putString("I/O: INPUT, READ, DATA, RESTORE\n");
        ui.putString("Graphics: SCREEN, CLS, PSET, LINE, CIRCLE, PAINT, COLOR\n");
        ui.putString("Math: ABS, SQR, SIN, COS, TAN, ATN, LOG, EXP, INT, RND\n");
        ui.putString("String: LEN, LEFT, RIGHT, MID, STR, VAL, CHR, ASC\n");
        ui.putString("System: SAVE, LOAD, SYSTEM, SHELL, FILES, DIR\n");
        ui.putString("Sound: SOUND, PLAY, BEEP\n");
        ui.putString("Commodore: POKE, PEEK, SYS, USR\n");
        ui.putString("Apple: HGR, HGR2, GR, PLOT, HLIN, VLIN, HCOLOR, HPLOT\n");
        ui.putString("QBasic: SUB, FUNCTION, TYPE, SELECT-CASE, DO-LOOP\n");
        return true;
    } else if (command == "SYSTEM") {
        // SYSTEM - exit to system
        std::string cmd;
        std::getline(iss, cmd);
        if (!cmd.empty() && cmd[0] == ' ') {
            cmd = cmd.substr(1);
        }
        if (!cmd.empty()) {
            ui.putString("System command: " + cmd + "\n");
        } else {
            ui.putString("Exiting to system...\n");
            running = false;
        }
        return true;
    } else if (command == "SHELL") {
        // SHELL - execute shell command
        std::string cmd;
        std::getline(iss, cmd);
        if (!cmd.empty() && cmd[0] == ' ') {
            cmd = cmd.substr(1);
        }
        ui.putString("Shell command: " + cmd + "\n");
        return true;
    } else if (command == "FILES") {
        // FILES - list files
        std::string pattern;
        std::getline(iss, pattern);
        if (!pattern.empty() && pattern[0] == ' ') {
            pattern = pattern.substr(1);
        }
        ui.putString("Files matching: " + (pattern.empty() ? "*" : pattern) + "\n");
        return true;
    } else if (command == "DIR") {
        // DIR - directory listing
        std::string path;
        std::getline(iss, path);
        if (!path.empty() && path[0] == ' ') {
            path = path.substr(1);
        }
        ui.putString("Directory: " + (path.empty() ? "." : path) + "\n");
        return true;
    } else if (command == "KILL") {
        // KILL - delete file
        std::string filename;
        std::getline(iss, filename);
        if (!filename.empty() && filename[0] == ' ') {
            filename = filename.substr(1);
        }
        ui.putString("Deleting file: " + filename + "\n");
        return true;
    } else if (command == "NAME") {
        // NAME - rename file
        std::string oldname, newname;
        if (iss >> oldname >> newname) {
            ui.putString("Renaming " + oldname + " to " + newname + "\n");
        }
        return true;
    } else if (command == "MKDIR") {
        // MKDIR - create directory
        std::string dirname;
        std::getline(iss, dirname);
        if (!dirname.empty() && dirname[0] == ' ') {
            dirname = dirname.substr(1);
        }
        ui.putString("Creating directory: " + dirname + "\n");
        return true;
    } else if (command == "RMDIR") {
        // RMDIR - remove directory
        std::string dirname;
        std::getline(iss, dirname);
        if (!dirname.empty() && dirname[0] == ' ') {
            dirname = dirname.substr(1);
        }
        ui.putString("Removing directory: " + dirname + "\n");
        return true;
    } else if (command == "CHDIR") {
        // CHDIR - change directory
        std::string dirname;
        std::getline(iss, dirname);
        if (!dirname.empty() && dirname[0] == ' ') {
            dirname = dirname.substr(1);
        }
        ui.putString("Changing to directory: " + dirname + "\n");
        return true;
    } else if (command == "SLEEP") {
        // SLEEP - sleep for specified time
        double seconds;
        if (iss >> seconds) {
            ui.putString("Sleeping for " + std::to_string(seconds) + " seconds\n");
        }
        return true;
    } else if (command == "WAIT") {
        // WAIT - wait for condition
        std::string condition;
        std::getline(iss, condition);
        if (!condition.empty() && condition[0] == ' ') {
            condition = condition.substr(1);
        }
        ui.putString("Waiting for: " + condition + "\n");
        return true;
    } else if (command == "TIMER") {
        // TIMER - get/set timer
        std::string action;
        if (iss >> action) {
            if (action == "ON") {
                ui.putString("Timer started\n");
            } else if (action == "OFF") {
                ui.putString("Timer stopped\n");
            } else {
                ui.putString("Timer value: " + action + "\n");
            }
        } else {
            ui.putString("Timer: 0.0\n");
        }
        return true;
    } else if (command == "RANDOMIZE") {
        // RANDOMIZE - seed random number generator
        int seed;
        if (iss >> seed) {
            srand(seed);
        } else {
            srand(static_cast<unsigned int>(time(nullptr)));
        }
        ui.putString("Random number generator seeded\n");
        return true;
    }
    return false;
}

} // namespace toybasic
