#pragma once

#include "interpreter.hpp"

namespace toybasic {

// BASIC command constants
namespace Commands {
    // Core statements
    constexpr const char* PRINT_CMD = "PRINT";
    constexpr const char* GOTO_CMD = "GOTO";
    constexpr const char* LET_CMD = "LET";
    constexpr const char* IF_CMD = "IF";
    constexpr const char* FOR_CMD = "FOR";
    constexpr const char* NEXT_CMD = "NEXT";
    constexpr const char* END_CMD = "END";
    constexpr const char* STOP_CMD = "STOP";
    constexpr const char* REM_CMD = "REM";
    
    // Input/Output
    constexpr const char* INPUT_CMD = "INPUT";
    constexpr const char* READ_CMD = "READ";
    constexpr const char* DATA_CMD = "DATA";
    constexpr const char* RESTORE_CMD = "RESTORE";
    
    // Arrays and Memory
    constexpr const char* DIM_CMD = "DIM";
    constexpr const char* ERASE_CMD = "ERASE";
    constexpr const char* OPTION_CMD = "OPTION";
    constexpr const char* RANDOMIZE_CMD = "RANDOMIZE";
    constexpr const char* SWAP_CMD = "SWAP";
    constexpr const char* TYPE_CMD = "TYPE";
    constexpr const char* USING_CMD = "USING";
    
    // Subroutines
    constexpr const char* GOSUB_CMD = "GOSUB";
    constexpr const char* RETURN_CMD = "RETURN";
    
    // Loops
    constexpr const char* WHILE_CMD = "WHILE";
    constexpr const char* WEND_CMD = "WEND";
    
    // Control flow
    constexpr const char* THEN_CMD = "THEN";
    constexpr const char* ELSE_CMD = "ELSE";
    constexpr const char* TO_CMD = "TO";
    constexpr const char* STEP_CMD = "STEP";
    constexpr const char* ON_CMD = "ON";
    
    // Functions
    constexpr const char* DEF_CMD = "DEF";
    constexpr const char* FN_CMD = "FN";
    constexpr const char* CALL_CMD = "CALL";
    constexpr const char* CHAIN_CMD = "CHAIN";
    constexpr const char* COMMON_CMD = "COMMON";
    
    // Mathematical functions
    constexpr const char* ABS_CMD = "ABS";
    constexpr const char* SQR_CMD = "SQR";
    constexpr const char* SIN_CMD = "SIN";
    constexpr const char* COS_CMD = "COS";
    constexpr const char* TAN_CMD = "TAN";
    constexpr const char* ATN_CMD = "ATN";
    constexpr const char* LOG_CMD = "LOG";
    constexpr const char* EXP_CMD = "EXP";
    constexpr const char* INT_CMD = "INT";
    constexpr const char* RND_CMD = "RND";
    constexpr const char* SGN_CMD = "SGN";
    
    // String functions
    constexpr const char* LEN_CMD = "LEN";
    constexpr const char* LEFT_CMD = "LEFT$";
    constexpr const char* RIGHT_CMD = "RIGHT$";
    constexpr const char* MID_CMD = "MID$";
    constexpr const char* STR_CMD = "STR$";
    constexpr const char* VAL_CMD = "VAL";
    constexpr const char* CHR_CMD = "CHR$";
    constexpr const char* ASC_CMD = "ASC";
}

} // namespace toybasic
