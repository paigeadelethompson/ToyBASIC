#include "ast.hpp"
#include "interpreter.hpp"
#include "ui.hpp"
#include <cstring>
#include <cstdlib>
#include <iostream>

extern "C" {

// Global variables for line and column tracking (used by lexer)
int line_number = 1;
int column_number = 1;

// Function to parse a BASIC line and return the AST
BasicAST* parse_basic_line(const char* input) {
    current_ast = nullptr;
    parse_error_callback = nullptr;
    
    // Set up input for lexer
    YY_BUFFER_STATE buffer = basic_scan_string(input);
    
    // Parse the input
    int result = basicparse();
    
    // Clean up
    basic_delete_buffer(buffer);
    
    return current_ast;
}

// Global UI pointer for error reporting
static toybasic::UI* global_ui = nullptr;

// C-compatible error callback wrapper
extern "C" void ui_error_callback(const char* message) {
    if (global_ui) {
        global_ui->putString(std::string(message) + "\n");
    }
}

// Function to parse a BASIC line with UI error reporting
BasicAST* parse_basic_line_with_ui(const char* input, void* ui_ptr) {
    fprintf(stderr, "PARSER: Input string: '%s'\n", input);
    current_ast = nullptr;
    
    // Set up error callback if UI is provided
    if (ui_ptr) {
        global_ui = static_cast<toybasic::UI*>(ui_ptr);
        parse_error_callback = ui_error_callback;
    } else {
        global_ui = nullptr;
        parse_error_callback = nullptr;
    }
    
    // Set up input for lexer
    YY_BUFFER_STATE buffer = basic_scan_string(input);
    fprintf(stderr, "PARSER: Buffer created, starting parse\n");
    
    // Parse the input
    int result = basicparse();
    fprintf(stderr, "PARSER: Parse result: %d\n", result);
    
    // Clean up
    basic_delete_buffer(buffer);
    
    return current_ast;
}

// Function to free a BasicExpression
void free_basic_expression(BasicExpression* expr) {
    if (!expr) return;
    
    switch (expr->type) {
        case EXPR_STRING:
            if (expr->data.string) {
                free(expr->data.string);
            }
            break;
        case EXPR_VARIABLE:
            if (expr->data.variable) {
                free(expr->data.variable);
            }
            break;
        case EXPR_BINARY_OP:
            free_basic_expression(expr->data.binary.left);
            free_basic_expression(expr->data.binary.right);
            break;
        default:
            break;
    }
    
    free(expr);
}

// Function to free a BasicStatement
void free_basic_statement(BasicStatement* stmt) {
    if (!stmt) return;
    
    switch (stmt->type) {
        case STMT_PRINT:
            if (stmt->data.print.expressions) {
                for (int i = 0; i < stmt->data.print.count; i++) {
                    free_basic_expression(stmt->data.print.expressions[i]);
                }
                free(stmt->data.print.expressions);
            }
            break;
        case STMT_LET:
            if (stmt->data.let.variable) {
                free(stmt->data.let.variable);
            }
            free_basic_expression(stmt->data.let.expression);
            break;
        default:
            break;
    }
    
    free(stmt);
}

// Function to free a BasicAST
void free_basic_ast(BasicAST* ast) {
    if (!ast) return;
    
    free_basic_statement(ast->statement);
    free(ast);
}

} // extern "C"

// C++ AST execution functions
namespace {

// Forward declaration
toybasic::Value evaluate_expression(BasicExpression* expr, toybasic::Variables& vars);

// Evaluate a BASIC expression and return a Value
toybasic::Value evaluate_expression(BasicExpression* expr, toybasic::Variables& vars) {
    if (!expr) {
        return toybasic::Value(0.0);
    }
    
    switch (expr->type) {
        case EXPR_NUMBER:
            return toybasic::Value(expr->data.number);
            
        case EXPR_STRING:
            return toybasic::Value(std::string(expr->data.string));
            
        case EXPR_VARIABLE: {
            std::string varName(expr->data.variable);
            if (vars.exists(varName)) {
                return vars.get(varName);
            } else {
                // Undefined variable - return 0 for numbers, empty string for strings
                return toybasic::Value(0.0);
            }
        }
        
        case EXPR_BINARY_OP: {
            toybasic::Value left = evaluate_expression(expr->data.binary.left, vars);
            toybasic::Value right = evaluate_expression(expr->data.binary.right, vars);
            
            switch (expr->data.binary.op) {
                case OP_ADD:
                    return toybasic::Value(left.toNumber() + right.toNumber());
                case OP_SUB:
                    return toybasic::Value(left.toNumber() - right.toNumber());
                case OP_MUL:
                    return toybasic::Value(left.toNumber() * right.toNumber());
                case OP_DIV:
                    if (right.toNumber() == 0) {
                        return toybasic::Value(0.0); // Division by zero
                    }
                    return toybasic::Value(left.toNumber() / right.toNumber());
                default:
                    return toybasic::Value(0.0);
            }
        }
        
        default:
            return toybasic::Value(0.0);
    }
}

} // anonymous namespace

// Execute a BASIC AST statement
bool execute_basic_ast(BasicAST* ast, toybasic::Variables& vars, toybasic::UI& ui) {
    if (!ast || !ast->statement) {
        return false;
    }
    
    switch (ast->statement->type) {
        case STMT_PRINT: {
            if (ast->statement->data.print.expressions) {
                for (int i = 0; i < ast->statement->data.print.count; i++) {
                    BasicExpression* expr = ast->statement->data.print.expressions[i];
                    try {
                        toybasic::Value value = evaluate_expression(expr, vars);
                        ui.putString(value.toString());
                    } catch (const std::exception& e) {
                        ui.putString("Error: " + std::string(e.what()) + "\n");
                        return false;
                    }
                }
            }
            ui.putString("\n"); // Add newline after each PRINT statement
            return true;
        }
        
        case STMT_LET: {
            std::string varName(ast->statement->data.let.variable);
            try {
                toybasic::Value value = evaluate_expression(ast->statement->data.let.expression, vars);
                vars.set(varName, value);
            } catch (const std::exception& e) {
                ui.putString("Error: " + std::string(e.what()) + "\n");
                return false;
            }
            return true;
        }
        
        case STMT_GOTO: {
            // GOTO is handled by the program execution loop
            return true;
        }
        
        case STMT_END:
        case STMT_RUN:
        case STMT_REM:
            return true;
            
        default:
            return false;
    }
}
