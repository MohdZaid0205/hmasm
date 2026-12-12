#ifndef ASSEMBLER_PARSER_H
#define ASSEMBLER_PARSER_H

#include "pch.h"
#include "lexer.h"

typedef enum TOKEN_KIND {

    // KEYWORDS
    T_ALIGN,        // align data
    T_CONST,        // declare contant
    T_DATA,         // declare data
    T_DATATYPE,     // define datatype
    T_ENDMACRO,     // endmacro (i dont know what comments gon help you here)
    T_ENTRY,        // entrypoint
    T_EXTERN,       // external
    T_GLOBAL,       // global (why are you even reading this)
    T_INCLUDE,      // include (what else could it be?)
    T_MACRO,        // macro (man ima stop with these sentences)
    T_OPTIMIZATION, // optimization
    T_REGISTER,     // alias a register
    T_RESERVE,      // reserve data space
    T_SECTION,      // define section

    // INSTRUCTION KEYWORDS
    T_MOV,          // instruction move
    T_PUSH,         // instruction push
    T_POP,          // instruction pop
    T_INC,          // instruction increment
    T_DEC,          // instruction decrement
    T_ADD,          // instruction addition
    T_SUB,          // instruction subtraction
    T_MUL,          // instruction multiplication
    T_DIV,          // instruction divison
    T_AND,          // instruction bitwise and
    T_OR,           // instruction bitwise or
    T_XOR,          // instruction bitwise xor
    T_NOT,          // instruction bitwise not
    T_SHL,          // instruction bitwise shift left
    T_SHR,          // instruction bitwise shift tight
    T_BEQ,          // instruction branch if equal
    T_BNEQ,         // instruction branch if not equal
    T_BG,           // instruction branch if greater
    T_BGEQ,         // instruction branch if greater or equal to
    T_BS,           // instruction branch if smaller
    T_BSEQ,         // instruction branch if smaller or equal to
    T_JMP,          // instruction jump
    T_CALL,         // instruction call
    T_RET,          // instruction return
    T_NOP,          // instruction no operation
    T_HLT,          // instruction halt
    T_INT,          // instruction interrupt
    T_STI,          // instruction stop interrupts
    T_CLI,          // instruction clear interrupts

    // PUNCTUATIONS
    T_COLON,        // :
    T_PERCENT,      // %
    T_LPAREN,       // (
    T_RPAREN,       // )
    T_LSQUARE,      // [
    T_RSQUARE,      // ]
    T_ATRATE,       // @
    T_COMMA,        // ,
    T_DOT,          // .

    // OPERATION
    T_PLUS,         // +
    T_MINUS,        // -
    T_STAR,         // *
    T_EQUAL,        // =

    // IDENTIFIER
    T_IDENTIFIER,   // [a-zA-Z_][a-zA-Z0-9_]*

    // LITERAL
    T_STRING,       // "[_any_]*"
    T_NUMERIC,      // _2, _8, _10, _16
    T_COMMENT,      // ;; _any_ , ;_any_;

    // NULL
    T_START,        // START
    T_SPACE,        // ' '
    T_NLINE,        // '\n'
    T_END,          // EOF
    T_NULL,

} TokenKind;

enum TOKEN_KIND lexeme_as_token(struct LEXEME* lexeme);

#endif
