#ifndef MONITOR_HPP
#define MONITOR_HPP

#include <string>
#include <vector>
#include <memory>
#include <map>
#include <functional>

namespace toybasic {

class Interpreter;
class UI;

class Monitor {
public:
    Monitor(Interpreter* interpreter, UI* ui);
    ~Monitor();
    
    void run();
    void stop();
    bool isRunning() const { return running_; }
    
private:
    Interpreter* interpreter_;
    UI* ui_;
    bool running_;
    
    // Command history
    std::vector<std::string> history_;
    size_t historyIndex_;
    
    // Commands
    std::map<std::string, std::function<void(const std::vector<std::string>&)>> commands_;
    
    void initializeCommands();
    void printPrompt();
    std::string readLine();
    std::vector<std::string> parseCommand(const std::string& line);
    void executeCommand(const std::vector<std::string>& args);
    void printHelp();
    
    // Monitor commands
    void cmdHelp(const std::vector<std::string>& args);
    void cmdQuit(const std::vector<std::string>& args);
    void cmdStatus(const std::vector<std::string>& args);
    void cmdVariables(const std::vector<std::string>& args);
    void cmdProgram(const std::vector<std::string>& args);
    void cmdMemory(const std::vector<std::string>& args);
    void cmdUI(const std::vector<std::string>& args);
    void cmdSet(const std::vector<std::string>& args);
    void cmdGet(const std::vector<std::string>& args);
    void cmdClear(const std::vector<std::string>& args);
    void cmdRun(const std::vector<std::string>& args);
    void cmdStep(const std::vector<std::string>& args);
    void cmdBreak(const std::vector<std::string>& args);
    void cmdWatch(const std::vector<std::string>& args);
    void cmdDump(const std::vector<std::string>& args);
};

} // namespace toybasic

#endif // MONITOR_HPP
