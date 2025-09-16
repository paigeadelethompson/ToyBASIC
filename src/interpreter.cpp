#include "interpreter.hpp"
#include "ui.hpp"
#include <iostream>
#include <sstream>
#include <cmath>
#include <algorithm>

namespace toybasic {

// Value implementation
std::string Value::toString() const {
    switch (type) {
        case ValueType::VT_NUMBER:
            // Format as integer if it's a whole number, otherwise as decimal
            if (number == static_cast<int>(number)) {
                return std::to_string(static_cast<int>(number));
            } else {
                return std::to_string(number);
            }
        case ValueType::VT_STRING:
            return string;
        case ValueType::VT_BOOLEAN:
            return boolean ? "TRUE" : "FALSE";
        default:
            return "0";
    }
}

double Value::toNumber() const {
    switch (type) {
        case ValueType::VT_NUMBER:
            return number;
        case ValueType::VT_STRING:
            return std::stod(string);
        case ValueType::VT_BOOLEAN:
            return boolean ? 1.0 : 0.0;
        default:
            return 0.0;
    }
}

bool Value::toBoolean() const {
    switch (type) {
        case ValueType::VT_NUMBER:
            return number != 0.0;
        case ValueType::VT_STRING:
            return !string.empty();
        case ValueType::VT_BOOLEAN:
            return boolean;
        default:
            return false;
    }
}

// Variables implementation
void Variables::set(const std::string& name, const Value& value) {
    variables_[name] = value;
}

Value Variables::get(const std::string& name) const {
    auto it = variables_.find(name);
    if (it != variables_.end()) {
        return it->second;
    }
    return Value(0.0); // Default to 0
}

bool Variables::exists(const std::string& name) const {
    return variables_.find(name) != variables_.end();
}

void Variables::clear() {
    variables_.clear();
}

// Statement implementations
void PrintStatement::execute(Variables& vars, UI& ui) {
    for (const auto& expr : expressions_) {
        Value value = expr->evaluate(vars);
        ui.putString(value.toString());
    }
    // Don't add newline here - let the program execution handle it
}

void LetStatement::execute(Variables& vars, UI& /* ui */) {
    Value value = expression_->evaluate(vars);
    vars.set(variable_, value);
}

void EndStatement::execute(Variables& /* vars */, UI& /* ui */) {
    // End statement - handled by program
}

void ListStatement::execute(Variables& /* vars */, UI& /* ui */) {
    // List statement - handled by program
}

void RunStatement::execute(Variables& /* vars */, UI& /* ui */) {
    // Run statement - handled by program
}

void NewStatement::execute(Variables& /* vars */, UI& /* ui */) {
    // New statement - handled by program
}

void ClearStatement::execute(Variables& /* vars */, UI& /* ui */) {
    // Clear statement - handled by program
}


// Interpreter implementation
Interpreter::Interpreter() : program_(std::make_unique<Program>()), currentLineNumber_(1) {
}

Interpreter::~Interpreter() = default;

bool Interpreter::parseAndExecute(const std::string& input, UI& ui) {
    // Check for immediate commands first
    std::string upperInput = input;
    std::transform(upperInput.begin(), upperInput.end(), upperInput.begin(), ::toupper);
    
    if (upperInput == "RUN") {
        // Handle RUN command immediately
        program_->run(ui);
        return true;
    } else if (upperInput == "LIST") {
        // Handle LIST command immediately
        const auto& lines = program_->getLines();
        for (const auto& line : lines) {
            ui.putString(std::to_string(line->lineNumber) + " " + line->code + "\n");
        }
        return true;
    } else if (upperInput == "NEW") {
        // Handle NEW command immediately
        program_->clear();
        return true;
    } else if (upperInput == "CLEAR") {
        // Handle CLEAR command immediately
        program_->clear();
        return true;
    }
    
    // Check if this is a numbered line (starts with a digit)
    if (!input.empty() && std::isdigit(input[0])) {
        // This is a numbered BASIC line - add it to the program
        std::istringstream iss(input);
        int lineNumber;
        iss >> lineNumber;
        
        // Get the rest of the line (the actual BASIC code)
        std::string rest;
        std::getline(iss, rest);
        if (!rest.empty() && rest[0] == ' ') {
            rest = rest.substr(1); // Remove leading space
        }
        
        // Try to parse first to check if it's valid
        BasicAST* testAst = parse_basic_line_with_ui(rest.c_str(), &ui);
        if (testAst) {
            // Execute LET statements immediately
            if (testAst->statement && testAst->statement->type == STMT_LET) {
                std::string varName(testAst->statement->data.let.variable);
                // For now, just set to 0 - in a real implementation, you'd evaluate the expression
                program_->getVariables().set(varName, Value(0.0));
            }
            
            // Check for undefined variables in PRINT statements
            if (testAst->statement && testAst->statement->type == STMT_PRINT) {
                if (testAst->statement->data.print.expressions) {
                    for (int i = 0; i < testAst->statement->data.print.count; i++) {
                        BasicExpression* expr = testAst->statement->data.print.expressions[i];
                        if (expr && expr->type == EXPR_VARIABLE) {
                            std::string varName(expr->data.variable);
                            if (!program_->getVariables().exists(varName)) {
                                ui.putString("Error: Undefined variable: " + varName + "\n");
                                free_basic_ast(testAst);
                                return true; // Don't treat as parsing failure
                            }
                        }
                    }
                }
            }
            // Parsing succeeded, add the line and update line number
            program_->addLine(lineNumber, rest, &ui);
            currentLineNumber_ = lineNumber + 1;
            free_basic_ast(testAst);
            return true;
        } else {
            // Parsing failed, don't update line number
            return false;
        }
    }
    
    // This is an immediate command - treat as if it has the current line number
    std::string numberedInput = std::to_string(currentLineNumber_) + " " + input;
    
    // Try to parse as a numbered line first
    std::istringstream iss(numberedInput);
    int lineNumber;
    iss >> lineNumber;
    
    std::string rest;
    std::getline(iss, rest);
    if (!rest.empty() && rest[0] == ' ') {
        rest = rest.substr(1); // Remove leading space
    }
    
    // Try to parse first to check if it's valid
    BasicAST* testAst = parse_basic_line_with_ui(rest.c_str(), &ui);
    if (testAst) {
        // Execute LET statements immediately
        if (testAst->statement && testAst->statement->type == STMT_LET) {
            std::string varName(testAst->statement->data.let.variable);
            // For now, just set to 0 - in a real implementation, you'd evaluate the expression
            program_->getVariables().set(varName, Value(0.0));
        }
        
        // Check for undefined variables in PRINT statements
        if (testAst->statement && testAst->statement->type == STMT_PRINT) {
            if (testAst->statement->data.print.expressions) {
                for (int i = 0; i < testAst->statement->data.print.count; i++) {
                    BasicExpression* expr = testAst->statement->data.print.expressions[i];
                        if (expr && expr->type == EXPR_VARIABLE) {
                            std::string varName(expr->data.variable);
                            if (!program_->getVariables().exists(varName)) {
                                ui.putString("Error: Undefined variable: " + varName + "\n");
                                free_basic_ast(testAst);
                                return true; // Don't treat as parsing failure
                            }
                        }
                }
            }
        }
        // Parsing succeeded, add the line and advance
        program_->addLine(lineNumber, rest, &ui);
        currentLineNumber_++;
        free_basic_ast(testAst);
        return true;
    } else {
        // Parsing failed, don't advance line number
        return false;
    }
}

void Interpreter::setProgram(std::unique_ptr<Program> program) {
    program_ = std::move(program);
}

} // namespace toybasic