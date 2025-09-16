%{
#include "monitor.tab.h"
#include <stdlib.h>

extern int line_number;
extern int column_number;
extern char* yytext;

%}

%option yylineno
%option noyywrap

%%

[ \t]+                   { column_number += yyleng; }
\n                       { line_number++; column_number = 1; }

[0-9]+                   { 
                           monitorlval.number = atoi(yytext);
                           column_number += yyleng;
                           return NUMBER;
                         }

[A-Za-z_][A-Za-z0-9_]*   {
                           monitorlval.string = strdup(yytext);
                           column_number += yyleng;
                           return IDENTIFIER;
                         }

\"([^\"\\]|\\.)*\"        {
                           monitorlval.string = strdup(yytext);
                           column_number += yyleng;
                           return STRING;
                         }

"+"                      { column_number += yyleng; return PLUS; }
"-"                      { column_number += yyleng; return MINUS; }
"*"                      { column_number += yyleng; return MULTIPLY; }
"/"                      { column_number += yyleng; return DIVIDE; }
"="                      { column_number += yyleng; return EQUALS; }
"<"                      { column_number += yyleng; return LESS_THAN; }
">"                      { column_number += yyleng; return GREATER_THAN; }
"<="                     { column_number += yyleng; return LESS_EQUAL; }
">="                     { column_number += yyleng; return GREATER_EQUAL; }
"<>"                     { column_number += yyleng; return NOT_EQUAL; }
"("                      { column_number += yyleng; return LPAREN; }
")"                      { column_number += yyleng; return RPAREN; }
","                      { column_number += yyleng; return COMMA; }
";"                      { column_number += yyleng; return SEMICOLON; }
":"                      { column_number += yyleng; return COLON; }
"["                      { column_number += yyleng; return LBRACKET; }
"]"                      { column_number += yyleng; return RBRACKET; }
"."                      { column_number += yyleng; return DOT; }

"help"                   { column_number += yyleng; return HELP; }
"quit"                   { column_number += yyleng; return QUIT; }
"exit"                   { column_number += yyleng; return EXIT; }
"status"                 { column_number += yyleng; return STATUS; }
"variables"              { column_number += yyleng; return VARIABLES; }
"program"                { column_number += yyleng; return PROGRAM; }
"memory"                 { column_number += yyleng; return MEMORY; }
"ui"                     { column_number += yyleng; return UI_CMD; }
"set"                    { column_number += yyleng; return SET; }
"get"                    { column_number += yyleng; return GET; }
"clear"                  { column_number += yyleng; return CLEAR; }
"run"                    { column_number += yyleng; return RUN; }
"step"                   { column_number += yyleng; return STEP; }
"break"                  { column_number += yyleng; return BREAK; }
"watch"                  { column_number += yyleng; return WATCH; }
"dump"                   { column_number += yyleng; return DUMP; }
"breakpoints"            { column_number += yyleng; return BREAKPOINTS; }
"continue"               { column_number += yyleng; return CONTINUE; }
"trace"                  { column_number += yyleng; return TRACE; }
"stack"                  { column_number += yyleng; return STACK; }
"registers"              { column_number += yyleng; return REGISTERS; }
"disassemble"            { column_number += yyleng; return DISASSEMBLE; }
"hex"                    { column_number += yyleng; return HEX; }
"dec"                    { column_number += yyleng; return DEC; }
"bin"                    { column_number += yyleng; return BIN; }

.                        { column_number += yyleng; return yytext[0]; }

%%
