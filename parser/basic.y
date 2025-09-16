%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/ast.hpp"

// Global variables
extern int line_number;
extern int column_number;

// Global AST for the current statement being parsed
struct BasicAST* current_ast = 0;
%}

%union {
    int number;
    char* string;
    struct BasicExpression* expr;
    struct BasicStatement* stmt;
    struct BasicAST* ast;
}


%token <number> NUMBER
%token <string> IDENTIFIER STRING

/* Core BASIC commands */
%token PRINT LET GOTO RUN END REM STOP LIST CLEAR NEW SAVE LOAD

/* Control flow */
%token IF THEN ELSE FOR NEXT TO STEP WHILE WEND GOSUB RETURN ON

/* I/O statements */
%token INPUT READ DATA RESTORE

/* Graphics commands */
%token SCREEN CLS PSET LINE CIRCLE PAINT COLOR COLORS

/* Arrays and data structures */
%token DIM ERASE

/* Functions and procedures */
%token DEF FN CALL CHAIN COMMON

/* System commands */
%token HELP SYSTEM SHELL FILES DIR KILL NAME MKDIR RMDIR CHDIR

/* Sound commands */
%token SOUND PLAY BEEP

/* Timer and system */
%token SLEEP WAIT TIMER RANDOMIZE

/* File operations */
%token OPEN CLOSE WRITE GET PUT SEEK LOF EOF FREE

/* String functions */
%token INSTR LEFT RIGHT MID LEN STR VAL CHR ASC LCASE UCASE TRIM LTRIM RTRIM

/* Mathematical functions */
%token ABS SQR SIN COS TAN ATN LOG EXP INT FIX SGN RND

/* Type conversion - simplified */
%token CINT CSTR

/* Date and time */
%token DATE TIME NOW

/* Error handling - simplified */
%token RESUME ERROR

/* Memory and system */
%token PEEK POKE FRE VARPTR VARSEG

/* Commodore specific */
%token SYS USR GETKEY

/* Apple specific */
%token HIMEM LOMEM HGR HGR2 GR PLOT HLIN VLIN HCOLOR HPLOT DRAW XDRAW ROT SCALE SHLOAD

/* QBasic specific - simplified */
%token SUB FUNCTION TYPE SELECT CASE DO LOOP EXIT

/* Operators */
%token PLUS MINUS MULTIPLY DIVIDE IDIV MOD POW
%token EQUALS LESS_THAN GREATER_THAN LESS_EQUAL GREATER_EQUAL NOT_EQUAL
%token AND OR NOT XOR IMP EQV
%token CONCAT LIKE
%token LPAREN RPAREN COMMA SEMICOLON COLON

%type <expr> expression variable_expression
%type <stmt> statement
%type <ast> line
%type <string> expression_list

%%

program:
    /* empty */
    | program line
    ;

line:
    NUMBER statement {
        fprintf(stderr, "PARSER: Parsed line %d\n", $1);
        struct BasicAST* ast = (struct BasicAST*)malloc(sizeof(struct BasicAST));
        ast->line_number = $1;
        ast->statement = $2;
        current_ast = ast;
        $$ = ast;
    }
    | statement {
        struct BasicAST* ast = (struct BasicAST*)malloc(sizeof(struct BasicAST));
        ast->line_number = 0; // Immediate statement
        ast->statement = $1;
        current_ast = ast;
        $$ = ast;
    }
    ;

statement:
    PRINT expression_list {
        fprintf(stderr, "PARSER: Parsed PRINT statement\n");
        struct BasicStatement* stmt = (struct BasicStatement*)malloc(sizeof(struct BasicStatement));
        stmt->type = STMT_PRINT;
        stmt->data.print.expressions = (struct BasicExpression**)$2;
        stmt->data.print.count = 1; // Simplified for now
        $$ = stmt;
    }
    | LET IDENTIFIER EQUALS variable_expression {
        struct BasicStatement* stmt = (struct BasicStatement*)malloc(sizeof(struct BasicStatement));
        stmt->type = STMT_LET;
        stmt->data.let.variable = $2;
        stmt->data.let.expression = $4;
        $$ = stmt;
    }
    | GOTO NUMBER {
        struct BasicStatement* stmt = (struct BasicStatement*)malloc(sizeof(struct BasicStatement));
        stmt->type = STMT_GOTO;
        stmt->data.goto_stmt.line_number = $2;
        $$ = stmt;
    }
    | END {
        struct BasicStatement* stmt = (struct BasicStatement*)malloc(sizeof(struct BasicStatement));
        stmt->type = STMT_END;
        $$ = stmt;
    }
    | STOP {
        struct BasicStatement* stmt = (struct BasicStatement*)malloc(sizeof(struct BasicStatement));
        stmt->type = STMT_END; // STOP is same as END
        $$ = stmt;
    }
    | RUN {
        struct BasicStatement* stmt = (struct BasicStatement*)malloc(sizeof(struct BasicStatement));
        stmt->type = STMT_RUN;
        $$ = stmt;
    }
    | REM STRING {
        struct BasicStatement* stmt = (struct BasicStatement*)malloc(sizeof(struct BasicStatement));
        stmt->type = STMT_REM;
        $$ = stmt;
    }
    ;

expression_list:
    expression { 
        struct BasicExpression** exprs = (struct BasicExpression**)malloc(sizeof(struct BasicExpression*));
        exprs[0] = $1;
        $$ = (char*)exprs;
    }
    | expression_list COMMA expression { 
        // Simplified - just return the new expression
        $$ = (char*)$3;
    }
    ;

expression:
    NUMBER {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_NUMBER;
        expr->data.number = $1;
        $$ = expr;
    }
    | IDENTIFIER {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_VARIABLE;
        expr->data.variable = $1;
        $$ = expr;
    }
    | STRING {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_STRING;
        expr->data.string = $1;
        $$ = expr;
    }
    | expression PLUS expression {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_BINARY_OP;
        expr->data.binary.op = OP_ADD;
        expr->data.binary.left = $1;
        expr->data.binary.right = $3;
        $$ = expr;
    }
    | expression MINUS expression {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_BINARY_OP;
        expr->data.binary.op = OP_SUB;
        expr->data.binary.left = $1;
        expr->data.binary.right = $3;
        $$ = expr;
    }
    | expression MULTIPLY expression {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_BINARY_OP;
        expr->data.binary.op = OP_MUL;
        expr->data.binary.left = $1;
        expr->data.binary.right = $3;
        $$ = expr;
    }
    | expression DIVIDE expression {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_BINARY_OP;
        expr->data.binary.op = OP_DIV;
        expr->data.binary.left = $1;
        expr->data.binary.right = $3;
        $$ = expr;
    }
    | LPAREN expression RPAREN {
        $$ = $2;
    }
    ;

variable_expression:
    NUMBER {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_NUMBER;
        expr->data.number = $1;
        $$ = expr;
    }
    | IDENTIFIER {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_VARIABLE;
        expr->data.variable = $1;
        $$ = expr;
    }
    | STRING {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_STRING;
        expr->data.string = $1;
        $$ = expr;
    }
    | variable_expression PLUS variable_expression {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_BINARY_OP;
        expr->data.binary.op = OP_ADD;
        expr->data.binary.left = $1;
        expr->data.binary.right = $3;
        $$ = expr;
    }
    | variable_expression MINUS variable_expression {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_BINARY_OP;
        expr->data.binary.op = OP_SUB;
        expr->data.binary.left = $1;
        expr->data.binary.right = $3;
        $$ = expr;
    }
    | variable_expression MULTIPLY variable_expression {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_BINARY_OP;
        expr->data.binary.op = OP_MUL;
        expr->data.binary.left = $1;
        expr->data.binary.right = $3;
        $$ = expr;
    }
    | variable_expression DIVIDE variable_expression {
        struct BasicExpression* expr = (struct BasicExpression*)malloc(sizeof(struct BasicExpression));
        expr->type = EXPR_BINARY_OP;
        expr->data.binary.op = OP_DIV;
        expr->data.binary.left = $1;
        expr->data.binary.right = $3;
        $$ = expr;
    }
    | LPAREN variable_expression RPAREN {
        $$ = $2;
    }
    ;

%%

// Global error callback function
void (*parse_error_callback)(const char* message) = 0;

int yyerror(const char* s) {
    if (parse_error_callback) {
        char error_msg[256];
        snprintf(error_msg, sizeof(error_msg), "Parse error at column %d: %s", column_number, s);
        parse_error_callback(error_msg);
    }
    return 0;
}

