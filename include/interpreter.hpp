#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <functional>
#include "ast.hpp"

namespace toybasic {

// Forward declarations
class UI;

// Value types
enum class ValueType {
    VT_NUMBER,
    VT_STRING,
    VT_BOOLEAN
};

class Value {
public:
    ValueType type;
    union {
        double number;
        bool boolean;
    };
    std::string string;

    Value() : type(ValueType::VT_NUMBER), number(0) {}
    Value(double n) : type(ValueType::VT_NUMBER), number(n) {}
    Value(const std::string& s) : type(ValueType::VT_STRING), number(0), string(s) {}
    Value(bool b) : type(ValueType::VT_BOOLEAN), boolean(b) {}

    std::string toString() const;
    double toNumber() const;
    bool toBoolean() const;
};

// Variable storage
class Variables {
private:
    std::map<std::string, Value> variables_;

public:
    void set(const std::string& name, const Value& value);
    Value get(const std::string& name) const;
    bool exists(const std::string& name) const;
    void clear();
};

// Expression base class
class Expression {
public:
    virtual ~Expression() = default;
    virtual Value evaluate(const Variables& vars) const = 0;
};

// Statement base class
class Statement {
public:
    virtual ~Statement() = default;
    virtual void execute(Variables& vars, UI& ui) = 0;
};

// Expression implementations
class NumberExpression : public Expression {
private:
    double value_;
public:
    NumberExpression(double value) : value_(value) {}
    Value evaluate(const Variables& /* vars */) const override {
        return Value(value_);
    }
};

class StringExpression : public Expression {
private:
    std::string value_;
public:
    StringExpression(const std::string& value) : value_(value) {}
    Value evaluate(const Variables& /* vars */) const override {
        return Value(value_);
    }
};

class VariableExpression : public Expression {
private:
    std::string name_;
public:
    VariableExpression(const std::string& name) : name_(name) {}
    Value evaluate(const Variables& vars) const override {
        return vars.get(name_);
    }
};

// Statement implementations
class PrintStatement : public Statement {
private:
    std::vector<std::unique_ptr<Expression>> expressions_;
public:
    PrintStatement(std::vector<std::unique_ptr<Expression>> expressions) 
        : expressions_(std::move(expressions)) {}
    void execute(Variables& vars, UI& ui) override;
};

class LetStatement : public Statement {
private:
    std::string variable_;
    std::unique_ptr<Expression> expression_;
public:
    LetStatement(const std::string& variable, std::unique_ptr<Expression> expression)
        : variable_(variable), expression_(std::move(expression)) {}
    void execute(Variables& vars, UI& /* ui */) override;
};

class EndStatement : public Statement {
public:
    void execute(Variables& /* vars */, UI& /* ui */) override;
};

class ListStatement : public Statement {
public:
    void execute(Variables& /* vars */, UI& /* ui */) override;
};

class RunStatement : public Statement {
public:
    void execute(Variables& /* vars */, UI& /* ui */) override;
};

class NewStatement : public Statement {
public:
    void execute(Variables& /* vars */, UI& /* ui */) override;
};

class ClearStatement : public Statement {
public:
    void execute(Variables& /* vars */, UI& /* ui */) override;
};

// Program line
struct ProgramLine {
    int lineNumber;
    std::string code;
    BasicAST* ast;
    
    ProgramLine(int num, const std::string& c) 
        : lineNumber(num), code(c), ast(nullptr) {}
    
    ProgramLine(int num, BasicAST* a) 
        : lineNumber(num), code(""), ast(a) {}
    
    ~ProgramLine() {
        if (ast) {
            free_basic_ast(ast);
        }
    }
};

// Program class
class Program {
private:
    std::vector<std::unique_ptr<ProgramLine>> lines_;
    Variables variables_;
    int currentLine_;
    bool running_;

public:
    Program() : currentLine_(0), running_(false) {}
    
    void addLine(int lineNumber, const std::string& code, UI* ui = nullptr);
    void run(UI& ui);
    bool executeNextLine(UI& ui);
    void stop();
    void clear();
    bool isRunning() const { return running_; }
    
    ProgramLine* getNextLine(int& lineNumber);
    int findLineNumber(int targetLineNumber);
    const std::vector<std::unique_ptr<ProgramLine>>& getLines() const { return lines_; }
    Variables& getVariables() { return variables_; }
};

// Interpreter class
class Interpreter {
private:
    std::unique_ptr<Program> program_;
    int currentLineNumber_;

public:
    Interpreter();
    ~Interpreter();
    
    bool parseAndExecute(const std::string& input, UI& ui);
    void setProgram(std::unique_ptr<Program> program);
    Program* getProgram() const { return program_.get(); }
    int getCurrentLineNumber() const { return currentLineNumber_; }
    void setCurrentLineNumber(int lineNumber) { currentLineNumber_ = lineNumber; }
};

} // namespace toybasic

#endif // INTERPRETER_HPP
