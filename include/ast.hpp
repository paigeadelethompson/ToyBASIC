#pragma once

// Prevent macro conflicts between basic and monitor parsers
#ifndef MONITOR_PARSER_ACTIVE
#include "basic.tab.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Struct definitions (copied from parser/basic.y)
typedef enum {
    EXPR_NUMBER,
    EXPR_STRING,
    EXPR_VARIABLE,
    EXPR_BINARY_OP,
    EXPR_UNARY_OP,
    EXPR_FUNCTION_CALL,
    EXPR_ARRAY_ACCESS,
    EXPR_STRING_CONCAT,
    EXPR_LOGICAL_OP,
    EXPR_COMPARISON_OP,
    EXPR_BOOLEAN
} BasicExprType;

typedef enum {
    // Core statements
    STMT_PRINT,
    STMT_LET,
    STMT_GOTO,
    STMT_END,
    STMT_RUN,
    STMT_REM,
    
    // Control flow
    STMT_IF,
    STMT_THEN,
    STMT_ELSE,
    STMT_FOR,
    STMT_NEXT,
    STMT_WHILE,
    STMT_WEND,
    STMT_GOSUB,
    STMT_RETURN,
    STMT_ON,
    
    // I/O statements
    STMT_INPUT,
    STMT_READ,
    STMT_DATA,
    STMT_RESTORE,
    
    // Program management
    STMT_LIST,
    STMT_CLEAR,
    STMT_NEW,
    STMT_SAVE,
    STMT_LOAD,
    STMT_STOP,
    
    // Graphics (Commodore/Apple/QBasic)
    STMT_SCREEN,
    STMT_CLS,
    STMT_PSET,
    STMT_LINE,
    STMT_CIRCLE,
    STMT_PAINT,
    STMT_COLOR,
    STMT_COLORS,
    
    // Arrays and data structures
    STMT_DIM,
    STMT_ERASE,
    
    // Functions and procedures
    STMT_DEF,
    STMT_FN,
    STMT_CALL,
    STMT_CHAIN,
    STMT_COMMON,
    
    // System commands
    STMT_HELP,
    STMT_SYSTEM,
    STMT_SHELL,
    STMT_FILES,
    STMT_DIR,
    STMT_KILL,
    STMT_NAME,
    STMT_MKDIR,
    STMT_RMDIR,
    STMT_CHDIR,
    
    // Sound (Commodore/Apple/QBasic)
    STMT_SOUND,
    STMT_PLAY,
    STMT_BEEP,
    
    // Timer and system
    STMT_SLEEP,
    STMT_WAIT,
    STMT_TIMER,
    STMT_RANDOMIZE,
    
    // File operations
    STMT_OPEN,
    STMT_CLOSE,
    STMT_WRITE,
    STMT_GET,
    STMT_PUT,
    STMT_SEEK,
    STMT_LOF,
    STMT_EOF,
    STMT_FREE,
    
    // String operations
    STMT_INSTR,
    STMT_LEFT,
    STMT_RIGHT,
    STMT_MID,
    STMT_LEN,
    STMT_STR,
    STMT_VAL,
    STMT_CHR,
    STMT_ASC,
    STMT_LCASE,
    STMT_UCASE,
    STMT_TRIM,
    STMT_LTRIM,
    STMT_RTRIM,
    
    // Mathematical functions
    STMT_ABS,
    STMT_SQR,
    STMT_SIN,
    STMT_COS,
    STMT_TAN,
    STMT_ATN,
    STMT_LOG,
    STMT_EXP,
    STMT_INT,
    STMT_FIX,
    STMT_SGN,
    STMT_RND,
    // Type conversion
    STMT_CDBL,
    STMT_CSNG,
    STMT_CINT,
    STMT_CLNG,
    STMT_CSTR,
    STMT_CBOOL,
    
    // Date and time
    STMT_DATE,
    STMT_TIME,
    STMT_NOW,
    
    // Error handling
    STMT_ON_ERROR,
    STMT_RESUME,
    STMT_ERROR,
    
    // Memory and system
    STMT_PEEK,
    STMT_POKE,
    STMT_FRE,
    STMT_VARPTR,
    STMT_VARSEG,
    
    // Commodore specific
    STMT_SYS,
    STMT_USR,
    STMT_GETKEY,
    
    // Apple specific
    STMT_HIMEM,
    STMT_LOMEM,
    STMT_HGR,
    STMT_HGR2,
    STMT_GR,
    STMT_PLOT,
    STMT_HLIN,
    STMT_VLIN,
    STMT_HCOLOR,
    STMT_HPLOT,
    STMT_DRAW,
    STMT_XDRAW,
    STMT_ROT,
    STMT_SCALE,
    STMT_SHLOAD,
    
    // QBasic specific - simplified
    STMT_SUB,
    STMT_FUNCTION,
    STMT_TYPE,
    STMT_SELECT,
    STMT_CASE,
    STMT_DO,
    STMT_LOOP,
    STMT_EXIT
} BasicStmtType;

typedef enum {
    // Arithmetic operators
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_MOD,
    OP_POW,
    OP_IDIV,
    
    // Comparison operators
    OP_EQ,
    OP_NE,
    OP_LT,
    OP_LE,
    OP_GT,
    OP_GE,
    
    // Logical operators
    OP_AND,
    OP_OR,
    OP_NOT,
    OP_XOR,
    OP_IMP,
    OP_EQV,
    
    // String operators
    OP_CONCAT,
    OP_LIKE,
    
    // Unary operators
    OP_NEG,
    OP_POS,
    OP_NOT_UNARY
} BasicOpType;

struct BasicExpression {
    BasicExprType type;
    union {
        double number;
        char* string;
        char* variable;
        int boolean;
        struct {
            BasicOpType op;
            struct BasicExpression* left;
            struct BasicExpression* right;
        } binary;
        struct {
            BasicOpType op;
            struct BasicExpression* operand;
        } unary;
        struct {
            char* function_name;
            struct BasicExpression** arguments;
            int argument_count;
        } function_call;
        struct {
            char* array_name;
            struct BasicExpression** indices;
            int index_count;
        } array_access;
        struct {
            struct BasicExpression* left;
            struct BasicExpression* right;
        } string_concat;
    } data;
};

struct BasicStatement {
    BasicStmtType type;
    union {
        // Core statements
        struct {
            struct BasicExpression** expressions;
            int count;
        } print;
        struct {
            char* variable;
            struct BasicExpression* expression;
        } let;
        struct {
            int line_number;
        } goto_stmt;
        
        // Control flow
        struct {
            struct BasicExpression* condition;
            struct BasicStatement* then_stmt;
            struct BasicStatement* else_stmt;
        } if_stmt;
        struct {
            char* variable;
            struct BasicExpression* start;
            struct BasicExpression* end;
            struct BasicExpression* step;
        } for_stmt;
        struct {
            char* variable;
        } next_stmt;
        struct {
            struct BasicExpression* condition;
            struct BasicStatement* body;
        } while_stmt;
        struct {
            int line_number;
        } gosub_stmt;
        
        // I/O statements
        struct {
            char** variables;
            int variable_count;
            char* prompt;
        } input_stmt;
        struct {
            char** variables;
            int variable_count;
        } read_stmt;
        struct {
            struct BasicExpression** values;
            int value_count;
        } data_stmt;
        
        // Graphics statements
        struct {
            int mode;
        } screen_stmt;
        struct {
            int x, y;
            int color;
        } pset_stmt;
        struct {
            int x1, y1, x2, y2;
            int color;
            int style;
        } line_stmt;
        struct {
            int x, y;
            int radius;
            int color;
            int start_angle;
            int end_angle;
        } circle_stmt;
        struct {
            int x, y;
            int color;
        } paint_stmt;
        struct {
            int foreground;
            int background;
        } color_stmt;
        
        // Array statements
        struct {
            char* array_name;
            struct BasicExpression** dimensions;
            int dimension_count;
        } dim_stmt;
        
        // Function statements
        struct {
            char* function_name;
            char** parameters;
            int parameter_count;
            struct BasicExpression* expression;
        } def_stmt;
        struct {
            char* function_name;
            struct BasicExpression** arguments;
            int argument_count;
        } fn_stmt;
        
        // File operations
        struct {
            int file_number;
            char* filename;
            char* mode;
        } open_stmt;
        struct {
            int file_number;
        } close_stmt;
        struct {
            int file_number;
            struct BasicExpression** expressions;
            int expression_count;
        } write_stmt;
        
        // Sound statements
        struct {
            double frequency;
            double duration;
        } sound_stmt;
        struct {
            char* music_string;
        } play_stmt;
        
        // System statements
        struct {
            char* command;
        } system_stmt;
        struct {
            char* directory;
        } chdir_stmt;
        
        // Memory statements
        struct {
            int address;
            int value;
        } poke_stmt;
        struct {
            int address;
        } peek_stmt;
        
        // QBasic specific
        struct {
            char* sub_name;
            char** parameters;
            int parameter_count;
        } sub_stmt;
        struct {
            char* function_name;
            char** parameters;
            int parameter_count;
            char* return_type;
        } function_stmt;
        struct {
            char* type_name;
            struct {
                char* field_name;
                char* field_type;
            }* fields;
            int field_count;
        } type_stmt;
        struct {
            struct BasicExpression* expression;
            struct {
                struct BasicExpression* value;
                struct BasicStatement* statements;
            }* cases;
            int case_count;
            struct BasicStatement* default_statements;
        } select_stmt;
        struct {
            struct BasicExpression* condition;
            struct BasicStatement* body;
            int loop_type; // 0=while, 1=until
        } do_stmt;
        
        // Generic statement with expressions
        struct {
            struct BasicExpression** expressions;
            int expression_count;
        } generic_stmt;
        
        // String statement
        struct {
            char* string_content;
        } string_stmt;
    } data;
};

struct BasicAST {
    struct BasicStatement* statement;
    int line_number;
};

// Global variables for lex/yacc (defined in parser.cpp)
extern int line_number;
extern int column_number;
extern char* yytext;

// Global AST for the current statement being parsed (defined in basic.tab.c)
extern struct BasicAST* current_ast;

// Function declarations for lex/yacc (these are generated by lex/yacc)
// Forward declare the buffer state type
struct yy_buffer_state;
typedef struct yy_buffer_state* YY_BUFFER_STATE;

extern YY_BUFFER_STATE basic_scan_string(const char* str);
extern void basic_delete_buffer(YY_BUFFER_STATE buffer);
extern int basicparse();

// Global error callback for parsing
extern void (*parse_error_callback)(const char* message);

// Function declarations
struct BasicAST* parse_basic_line(const char* input);
struct BasicAST* parse_basic_line_with_ui(const char* input, void* ui);
void free_basic_ast(struct BasicAST* ast);
void free_basic_expression(struct BasicExpression* expr);
void free_basic_statement(struct BasicStatement* stmt);

#ifdef __cplusplus
}

// Forward declarations for C++ classes
namespace toybasic {
    class Variables;
    class UI;
}

// C++ AST execution function
bool execute_basic_ast(struct BasicAST* ast, toybasic::Variables& vars, toybasic::UI& ui);

#endif