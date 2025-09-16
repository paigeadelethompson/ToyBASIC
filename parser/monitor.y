%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int line_number;
extern int column_number;
extern char* yytext;
extern int yylex();
extern int yyparse();

%}

%union {
    int number;
    char* string;
}

%token <number> NUMBER
%token <string> IDENTIFIER STRING
%token HELP QUIT EXIT STATUS VARIABLES PROGRAM MEMORY UI_CMD
%token SET GET CLEAR RUN STEP BREAK WATCH DUMP BREAKPOINTS
%token CONTINUE TRACE STACK REGISTERS DISASSEMBLE
%token HEX DEC BIN
%token PLUS MINUS MULTIPLY DIVIDE EQUALS
%token LESS_THAN GREATER_THAN LESS_EQUAL GREATER_EQUAL NOT_EQUAL
%token LPAREN RPAREN COMMA SEMICOLON COLON LBRACKET RBRACKET DOT

%type <number> expression
%type <str_ptr> command

%%

program:
    /* empty */
    | program command
    ;

command:
    HELP
    | QUIT
    | EXIT
    | STATUS
    | VARIABLES
    | PROGRAM
    | MEMORY
    | UI_CMD
    | SET IDENTIFIER EQUALS expression
    | GET IDENTIFIER
    | CLEAR
    | RUN
    | STEP
    | BREAK NUMBER
    | WATCH IDENTIFIER
    | DUMP IDENTIFIER
    | BREAKPOINTS
    | CONTINUE
    | TRACE
    | STACK
    | REGISTERS
    | DISASSEMBLE IDENTIFIER
    | expression
    ;

expression:
    NUMBER
    | IDENTIFIER
    | STRING
    | expression PLUS expression
    | expression MINUS expression
    | expression MULTIPLY expression
    | expression DIVIDE expression
    | expression LESS_THAN expression
    | expression GREATER_THAN expression
    | expression LESS_EQUAL expression
    | expression GREATER_EQUAL expression
    | expression NOT_EQUAL expression
    | expression EQUALS expression
    | LPAREN expression RPAREN
    | IDENTIFIER LBRACKET expression RBRACKET
    ;

%%

int yyerror(const char* s) {
    fprintf(stderr, "Monitor parse error at line %d, column %d: %s\n", line_number, column_number, s);
    return 0;
}

