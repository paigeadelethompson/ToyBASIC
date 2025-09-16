%{
#include "basic.tab.h"
#include "../include/ast.hpp"

extern int line_number;
extern int column_number;
%}

%option yylineno
%option noyywrap

%%

[ \t]+                   { column_number += yyleng; }
\n                       { line_number++; column_number = 1; }

[0-9]+                   { 
                           basiclval.number = atoi(yytext);
                           column_number += yyleng;
                           fprintf(stderr, "LEXER: NUMBER token: %s\n", yytext);
                           return NUMBER;
                         }

"PRINT"|"print"|"Print"  { column_number += yyleng; return PRINT; }
"LET"|"let"|"Let"        { column_number += yyleng; return LET; }
"GOTO"|"goto"|"Goto"     { column_number += yyleng; return GOTO; }
"RUN"|"run"|"Run"        { column_number += yyleng; return RUN; }
"END"|"end"|"End"        { column_number += yyleng; return END; }
"REM"|"rem"|"Rem"        { column_number += yyleng; return REM; }
"STOP"|"stop"|"Stop"     { column_number += yyleng; return STOP; }
"LIST"|"list"|"List"     { column_number += yyleng; return LIST; }
"CLEAR"|"clear"|"Clear"  { column_number += yyleng; return CLEAR; }
"NEW"|"new"|"New"        { column_number += yyleng; return NEW; }
"SAVE"|"save"|"Save"     { column_number += yyleng; return SAVE; }
"LOAD"|"load"|"Load"     { column_number += yyleng; return LOAD; }

"IF"|"if"|"If"           { column_number += yyleng; return IF; }
"THEN"|"then"|"Then"     { column_number += yyleng; return THEN; }
"ELSE"|"else"|"Else"     { column_number += yyleng; return ELSE; }
"FOR"|"for"|"For"        { column_number += yyleng; return FOR; }
"NEXT"|"next"|"Next"     { column_number += yyleng; return NEXT; }
"TO"|"to"|"To"           { column_number += yyleng; return TO; }
"STEP"|"step"|"Step"     { column_number += yyleng; return STEP; }
"WHILE"|"while"|"While"  { column_number += yyleng; return WHILE; }
"WEND"|"wend"|"Wend"     { column_number += yyleng; return WEND; }
"GOSUB"|"gosub"|"Gosub"  { column_number += yyleng; return GOSUB; }
"RETURN"|"return"|"Return" { column_number += yyleng; return RETURN; }
"ON"|"on"|"On"           { column_number += yyleng; return ON; }

"INPUT"|"input"|"Input"  { column_number += yyleng; return INPUT; }
"READ"|"read"|"Read"     { column_number += yyleng; return READ; }
"DATA"|"data"|"Data"     { column_number += yyleng; return DATA; }
"RESTORE"|"restore"|"Restore" { column_number += yyleng; return RESTORE; }

"SCREEN"|"screen"|"Screen" { column_number += yyleng; return SCREEN; }
"CLS"|"cls"|"Cls"        { column_number += yyleng; return CLS; }
"PSET"|"pset"|"Pset"     { column_number += yyleng; return PSET; }
"LINE"|"line"|"Line"     { column_number += yyleng; return LINE; }
"CIRCLE"|"circle"|"Circle" { column_number += yyleng; return CIRCLE; }
"PAINT"|"paint"|"Paint"  { column_number += yyleng; return PAINT; }
"COLOR"|"color"|"Color"  { column_number += yyleng; return COLOR; }
"COLORS"|"colors"|"Colors" { column_number += yyleng; return COLORS; }

"DIM"|"dim"|"Dim"        { column_number += yyleng; return DIM; }
"ERASE"|"erase"|"Erase"  { column_number += yyleng; return ERASE; }

"DEF"|"def"|"Def"        { column_number += yyleng; return DEF; }
"FN"|"fn"|"Fn"           { column_number += yyleng; return FN; }
"CALL"|"call"|"Call"     { column_number += yyleng; return CALL; }
"CHAIN"|"chain"|"Chain"  { column_number += yyleng; return CHAIN; }
"COMMON"|"common"|"Common" { column_number += yyleng; return COMMON; }

"HELP"|"help"|"Help"     { column_number += yyleng; return HELP; }
"SYSTEM"|"system"|"System" { column_number += yyleng; return SYSTEM; }
"SHELL"|"shell"|"Shell"  { column_number += yyleng; return SHELL; }
"FILES"|"files"|"Files"  { column_number += yyleng; return FILES; }
"DIR"|"dir"|"Dir"        { column_number += yyleng; return DIR; }
"KILL"|"kill"|"Kill"     { column_number += yyleng; return KILL; }
"NAME"|"name"|"Name"     { column_number += yyleng; return NAME; }
"MKDIR"|"mkdir"|"Mkdir"  { column_number += yyleng; return MKDIR; }
"RMDIR"|"rmdir"|"Rmdir"  { column_number += yyleng; return RMDIR; }
"CHDIR"|"chdir"|"Chdir"  { column_number += yyleng; return CHDIR; }

"SOUND"|"sound"|"Sound"  { column_number += yyleng; return SOUND; }
"PLAY"|"play"|"Play"     { column_number += yyleng; return PLAY; }
"BEEP"|"beep"|"Beep"     { column_number += yyleng; return BEEP; }

"SLEEP"|"sleep"|"Sleep"  { column_number += yyleng; return SLEEP; }
"WAIT"|"wait"|"Wait"     { column_number += yyleng; return WAIT; }
"TIMER"|"timer"|"Timer"  { column_number += yyleng; return TIMER; }
"RANDOMIZE"|"randomize"|"Randomize" { column_number += yyleng; return RANDOMIZE; }

"OPEN"|"open"|"Open"     { column_number += yyleng; return OPEN; }
"CLOSE"|"close"|"Close"  { column_number += yyleng; return CLOSE; }
"WRITE"|"write"|"Write"  { column_number += yyleng; return WRITE; }
"GET"|"get"|"Get"        { column_number += yyleng; return GET; }
"PUT"|"put"|"Put"        { column_number += yyleng; return PUT; }
"SEEK"|"seek"|"Seek"     { column_number += yyleng; return SEEK; }
"LOF"|"lof"|"Lof"        { column_number += yyleng; return LOF; }
"EOF"|"eof"|"Eof"        { column_number += yyleng; return EOF; }
"FREE"|"free"|"Free"     { column_number += yyleng; return FREE; }

"INSTR"|"instr"|"Instr"  { column_number += yyleng; return INSTR; }
"LEFT"|"left"|"Left"     { column_number += yyleng; return LEFT; }
"RIGHT"|"right"|"Right"  { column_number += yyleng; return RIGHT; }
"MID"|"mid"|"Mid"        { column_number += yyleng; return MID; }
"LEN"|"len"|"Len"        { column_number += yyleng; return LEN; }
"STR"|"str"|"Str"        { column_number += yyleng; return STR; }
"VAL"|"val"|"Val"        { column_number += yyleng; return VAL; }
"CHR"|"chr"|"Chr"        { column_number += yyleng; return CHR; }
"ASC"|"asc"|"Asc"        { column_number += yyleng; return ASC; }
"LCASE"|"lcase"|"Lcase"  { column_number += yyleng; return LCASE; }
"UCASE"|"ucase"|"Ucase"  { column_number += yyleng; return UCASE; }
"TRIM"|"trim"|"Trim"     { column_number += yyleng; return TRIM; }
"LTRIM"|"ltrim"|"Ltrim"  { column_number += yyleng; return LTRIM; }
"RTRIM"|"rtrim"|"Rtrim"  { column_number += yyleng; return RTRIM; }

"ABS"|"abs"|"Abs"        { column_number += yyleng; return ABS; }
"SQR"|"sqr"|"Sqr"        { column_number += yyleng; return SQR; }
"SIN"|"sin"|"Sin"        { column_number += yyleng; return SIN; }
"COS"|"cos"|"Cos"        { column_number += yyleng; return COS; }
"TAN"|"tan"|"Tan"        { column_number += yyleng; return TAN; }
"ATN"|"atn"|"Atn"        { column_number += yyleng; return ATN; }
"LOG"|"log"|"Log"        { column_number += yyleng; return LOG; }
"EXP"|"exp"|"Exp"        { column_number += yyleng; return EXP; }
"INT"|"int"|"Int"        { column_number += yyleng; return INT; }
"FIX"|"fix"|"Fix"        { column_number += yyleng; return FIX; }
"SGN"|"sgn"|"Sgn"        { column_number += yyleng; return SGN; }
"RND"|"rnd"|"Rnd"        { column_number += yyleng; return RND; }

"CINT"|"cint"|"Cint"     { column_number += yyleng; return CINT; }
"CSTR"|"cstr"|"Cstr"     { column_number += yyleng; return CSTR; }

"DATE"|"date"|"Date"     { column_number += yyleng; return DATE; }
"TIME"|"time"|"Time"     { column_number += yyleng; return TIME; }
"NOW"|"now"|"Now"        { column_number += yyleng; return NOW; }

"RESUME"|"resume"|"Resume" { column_number += yyleng; return RESUME; }
"ERROR"|"error"|"Error"  { column_number += yyleng; return ERROR; }

"PEEK"|"peek"|"Peek"     { column_number += yyleng; return PEEK; }
"POKE"|"poke"|"Poke"     { column_number += yyleng; return POKE; }
"FRE"|"fre"|"Fre"        { column_number += yyleng; return FRE; }
"VARPTR"|"varptr"|"Varptr" { column_number += yyleng; return VARPTR; }
"VARSEG"|"varseg"|"Varseg" { column_number += yyleng; return VARSEG; }

"SYS"|"sys"|"Sys"        { column_number += yyleng; return SYS; }
"USR"|"usr"|"Usr"        { column_number += yyleng; return USR; }
"GETKEY"|"getkey"|"Getkey" { column_number += yyleng; return GETKEY; }

"HIMEM"|"himem"|"Himem"  { column_number += yyleng; return HIMEM; }
"LOMEM"|"lomem"|"Lomem"  { column_number += yyleng; return LOMEM; }
"HGR"|"hgr"|"Hgr"        { column_number += yyleng; return HGR; }
"HGR2"|"hgr2"|"Hgr2"     { column_number += yyleng; return HGR2; }
"GR"|"gr"|"Gr"           { column_number += yyleng; return GR; }
"PLOT"|"plot"|"Plot"     { column_number += yyleng; return PLOT; }
"HLIN"|"hlin"|"Hlin"     { column_number += yyleng; return HLIN; }
"VLIN"|"vlin"|"Vlin"     { column_number += yyleng; return VLIN; }
"HCOLOR"|"hcolor"|"Hcolor" { column_number += yyleng; return HCOLOR; }
"HPLOT"|"hplot"|"Hplot"  { column_number += yyleng; return HPLOT; }
"DRAW"|"draw"|"Draw"     { column_number += yyleng; return DRAW; }
"XDRAW"|"xdraw"|"Xdraw"  { column_number += yyleng; return XDRAW; }
"ROT"|"rot"|"Rot"        { column_number += yyleng; return ROT; }
"SCALE"|"scale"|"Scale"  { column_number += yyleng; return SCALE; }
"SHLOAD"|"shload"|"Shload" { column_number += yyleng; return SHLOAD; }

"SUB"|"sub"|"Sub"        { column_number += yyleng; return SUB; }
"FUNCTION"|"function"|"Function" { column_number += yyleng; return FUNCTION; }
"TYPE"|"type"|"Type"     { column_number += yyleng; return TYPE; }
"SELECT"|"select"|"Select" { column_number += yyleng; return SELECT; }
"CASE"|"case"|"Case"     { column_number += yyleng; return CASE; }
"DO"|"do"|"Do"           { column_number += yyleng; return DO; }
"LOOP"|"loop"|"Loop"     { column_number += yyleng; return LOOP; }
"EXIT"|"exit"|"Exit"     { column_number += yyleng; return EXIT; }

\"([^\"\\\\]|\\\\.)*\"        {
                           basiclval.string = strdup(yytext);
                           column_number += yyleng;
                           fprintf(stderr, "LEXER: STRING token: %s\n", yytext);
                           return STRING;
                         }

"+"                      { return PLUS; }
"-"                      { return MINUS; }
"*"                      { return MULTIPLY; }
"/"                      { return DIVIDE; }
"\\"                     { return IDIV; }
"MOD"|"mod"|"Mod"        { column_number += yyleng; return MOD; }
"^"                      { return POW; }

"="                      { return EQUALS; }
"<"                      { return LESS_THAN; }
">"                      { return GREATER_THAN; }
"<="                     { return LESS_EQUAL; }
">="                     { return GREATER_EQUAL; }
"<>"                     { return NOT_EQUAL; }
"!="                     { return NOT_EQUAL; }

"AND"|"and"|"And"        { column_number += yyleng; return AND; }
"OR"|"or"|"Or"           { column_number += yyleng; return OR; }
"NOT"|"not"|"Not"        { column_number += yyleng; return NOT; }
"XOR"|"xor"|"Xor"        { column_number += yyleng; return XOR; }
"IMP"|"imp"|"Imp"        { column_number += yyleng; return IMP; }
"EQV"|"eqv"|"Eqv"        { column_number += yyleng; return EQV; }

"&"                      { return CONCAT; }
"LIKE"|"like"|"Like"     { column_number += yyleng; return LIKE; }
"("                      { return LPAREN; }
")"                      { return RPAREN; }
","                      { return COMMA; }
";"                      { return SEMICOLON; }
":"                      { return COLON; }

[A-Za-z_][A-Za-z0-9_]*   {
                           basiclval.string = strdup(yytext);
                           column_number += yyleng;
                           fprintf(stderr, "LEXER: IDENTIFIER token: %s\n", yytext);
                           return IDENTIFIER;
                         }

.                        { return yytext[0]; }

%%
