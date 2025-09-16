#pragma once

#include "interpreter.hpp"

namespace toybasic {

// Command execution functions
bool executeIOCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeBranchCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables, 
                         const std::vector<std::unique_ptr<ProgramLine>>& lines, int& currentLine);
bool executeLoopCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeSubCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables,
                      const std::vector<std::unique_ptr<ProgramLine>>& lines, int& currentLine);
bool executeDeclCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeMathCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeStringCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeControlCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables, bool& running);
bool executeGraphicsCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeCommodoreGraphicsCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeAppleGraphicsCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeSoundCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeFMCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
bool executeAppleSoundCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables);
void playStartupJingle(UI& ui);
void cleanupAudio();

} // namespace toybasic
