#ifndef ASSEMBLER_LEXER_H
#define ASSEMBLER_LEXER_H

#include "pch.h"

// [ INFO ] --------------------------------------------------------------------+
// Lexical analyzer (tokenizer) for the assembler. This module is responsible   |
// for consuming raw character streams from the input source file and grouping  |
// them into a structured sequence of tokens (Lexemes) for the parser.          |
//                                                                              |
// It tracks line and column coordinates for diagnostics, handles lookahead     |
// buffering for multi-character tokens, and classifies raw text into           |
// identifiers, keywords, literals, operators, and punctuation.                 |
// -----------------------------------------------------------------------------+

// [ IDEA ] --------------------------------------------------------------------+
// The parser shouldn't deal with raw file offsets or character-by-character    |
// string slicing. Instead, it pulls self-contained "Lexeme" objects via a      |
// Tagged Union pattern:                                                        |
//                                                                              |
//      struct LEXEME tok;                                                      |
//      lexer_next(&lexer, &tok);  -> populates { LEXEME_KEY, .as.key = ... }   |
//                                                                              |
// Each variant carries its exact source coordinates (l_no, c_no) so downstream |
// stages can emit accurate syntax and semantic error messages.                 |
// -----------------------------------------------------------------------------+

// enum LEXEME_TYPE aka LexemeType & LexType
// defines specifics and roles of lexemes present in content
//
// -------------+---------------------------------------------------------------+
// LEXEME_IDN   | Representation of an identifier. variable names, lables etc...|
// LEXEME_PUN   | Representation of punctuations. symbols such as '%',':' etc...|
// LEXEME_KEY   | Representation of pre defined keywords such as add, sub etc...|
// LEXEME_LIT   | Representation of special data such as strings, numeric etc...|
// LEXEME_OPR   | Representation of operations such as negetive, pointers etc...|
// LEXEME_NUL   | Representation of unrecognized charachters                    |
// -------------+---------------------------------------------------------------+
typedef enum LEXEME_TYPE {
    LEXEME_IDN,     // Identifiers
    LEXEME_PUN,     // Punctuations
    LEXEME_KEY,     // Keywords
    LEXEME_LIT,     // Literals
    LEXEME_OPR,     // Operations
    LEXEME_NUL,     // Null
} LexemeType, LexType;

// [ INFO ] --------------------------------------------------------------------+
// The following structures define the concrete payloads for each LexemeType.   |
// Multi-character tokens store a heap/buffer slice (`data` + `size`), while    |
// single-character tokens store the raw `char` directly. Every payload retains |
// its starting line (`l_no`) and column (`c_no`) in the source file.           |
//                                                                              |
// Each structure is paired with an internal `_debug_lexeme_*` helper used for  |
// debugging and dumping token streams.                                         |
// -----------------------------------------------------------------------------+

// struct LEXEME_IDENTIFIER aka LexemeIdentifier & LexIdn
// Holds user-defined symbols such as register aliases, variables, and labels.
typedef struct LEXEME_IDENTIFIER {
    size_t l_no;                    // Line number where the identifier starts
    size_t c_no;                    // Column number where the identifier starts
    size_t size;                    // Length of the identifier string
    char*  data;                    // Pointer to identifier character data
} LexemeIdentifier, LexIdn;

void _debug_lexeme_idn(struct LEXEME_IDENTIFIER* idn);

// struct LEXEME_PUNCTUATION aka LexemePunctuation & LexPun
// Holds single-character structural delimiters (e.g., ':', ',', '%', '(', ')').
typedef struct LEXEME_PUNCTUATION {
    size_t l_no;                    // Line number of the punctuation character
    size_t c_no;                    // Column number of the punctuation character
    char   data;                    // Raw punctuation character
} LexemePunctuation, LexPun;

void _debug_lexeme_pun(struct LEXEME_PUNCTUATION* pun);

// struct LEXEME_KEYWORD aka LexemeKeyword & LexKey
// Holds reserved ISA mnemonics and assembler directives (e.g., mov, add, jmp).
typedef struct LEXEME_KEYWORD {
    size_t l_no;                    // Line number where the keyword starts
    size_t c_no;                    // Column number where the keyword starts
    size_t size;                    // Length of the keyword string
    char*  data;                    // Pointer to keyword character data
} LexemeKeyword, LexKey;

void _debug_lexeme_key(struct LEXEME_KEYWORD* key);

// enum LEXEME_LITERAL_TYPE aka LexemeLiteralType & LexLitType
// Sub-categorizes constant values and non-code text captured as literals.
//
// -----------------+-----------------------------------------------------------+
// LITERAL_NUMERIC  | Integer or hex/binary constants (e.g., 42, 0xFF).         |
// LITERAL_COMMENT  | Inline or block source comments stripped/preserved by lex.|
// LITERAL_STRING   | Quoted character sequences (e.g., "hello world").         |
// -----------------+-----------------------------------------------------------+
typedef enum LEXEME_LITERAL_TYPE {
    LITERAL_NUMERIC,                // Numeric constant literal
    LITERAL_COMMENT,                // Source code comment literal
    LITERAL_STRING                  // String constant literal
} LexemeLiteralType, LexLitType;

// struct LEXEME_LITERAL aka LexemeLiteral & LexLit
// Holds constant values (numbers, strings, comments) tagged by literal sub-type.
typedef struct LEXEME_LITERAL {
    enum LEXEME_LITERAL_TYPE type;  // Specific sub-category of this literal
    size_t l_no;                    // Line number where the literal starts
    size_t c_no;                    // Column number where the literal starts
    size_t size;                    // Length of the literal payload
    char*  data;                    // Pointer to raw literal character data
    union {
        enum { B2, B8, B10, B16 } num;  // raw numeric representation
        enum { INLINE, OUTLINE  } com;  // raw comment format
        enum { SINGLE, DOCUMENT } str;  // raw string type
    } meta;
} LexemeLiteral, LexLit;

void _debug_lexeme_lit(struct LEXEME_LITERAL* lit);

// struct LEXEME_OPERATION aka LexemeOperation & LexOpr
// Holds single-character unary or arithmetic operators (e.g., '-', '+', '*').
typedef struct LEXEME_OPERATION {
    size_t l_no;                    // Line number of the operator
    size_t c_no;                    // Column number of the operator
    char   data;                    // Raw operator character
} LexemeOperation, LexOpr;

void _debug_lexeme_opr(struct LEXEME_OPERATION* opr);

// struct LEXEME_NULL aka LexemeNull & LexNul
// Fallback payload capturing unrecognized or invalid characters for erroring.
typedef struct LEXEME_NULL {
    size_t l_no;                    // Line number of the invalid character
    size_t c_no;                    // Column number of the invalid character
    char   data;                    // Raw unrecognized character
} LexemeNull, LexNul;

void _debug_lexeme_nul(struct LEXEME_NULL* nul);

// struct LEXEME aka Lexeme & Lex
// Tagged union representing a single token emitted by the lexer.
//
// [ NOTE ] --------------------------------------------------------------------+
// Always inspect `lexeme.type` before accessing `lexeme.as.*`. Reading the     |
// wrong union member results in undefined behavior / corrupted pointers.       |
// -----------------------------------------------------------------------------+
typedef struct LEXEME {
    enum LEXEME_TYPE type;              // Discriminator tag for the `as` union
    union {
        struct LEXEME_IDENTIFIER    idn;    // Valid when type == LEXEME_IDN
        struct LEXEME_PUNCTUATION   pun;    // Valid when type == LEXEME_PUN
        struct LEXEME_KEYWORD       key;    // Valid when type == LEXEME_KEY
        struct LEXEME_LITERAL       lit;    // Valid when type == LEXEME_LIT
        struct LEXEME_OPERATION     opr;    // Valid when type == LEXEME_OPR
        struct LEXEME_NULL          nul;    // Valid when type == LEXEME_NUL
    } as;
} Lexeme, Lex;

// _debug_lexeme
// Top-level debug printer that dispatches to the appropriate `_debug_lexeme_*`
// helper based on `lex->type`.
void _debug_lexeme(struct LEXEME* lex);

// [ INFO ] --------------------------------------------------------------------+
// The `LEXER` structure encapsulates the active scanning state over an open   |
// source file. It maintains cursor coordinates and a lookahead buffer so the   |
// scanner can peek at upcoming characters without losing stream alignment.     |
// -----------------------------------------------------------------------------+
typedef struct LEXER {
    FILE*  file;                    // Open file stream being tokenized
    size_t l_no;                    // Current 1-based line cursor in the stream
    size_t c_no;                    // Current 1-based column cursor in the stream
    char*  look_ahead_buff;         // Buffer holding peeked/unconsumed characters
    size_t look_ahead_size;         // Number of valid bytes in `look_ahead_buff`
} Lexer;

bool lexer_init(struct LEXER* lexer);
bool lexer_look(struct LEXER* lexer);
bool lexer_next(struct LEXER* lexer, struct LEXEME* lexeme);

#endif
