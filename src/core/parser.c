#include "parser.h"
#include "lexer.h"

// useless definitions to make things cleaner
#define COMPARABLE_C(with) c == with
#define COMPARABLE_S(with) strncmp(s, with, strlen(with)) == 0


// lexeme as token for state machine
enum TOKEN_KIND lexeme_as_token(struct LEXEME* lexeme) {

    char c; const char* s;

    switch (lexeme->type) {

        case LEXEME_OPR:
            c = lexeme->as.opr.data;

            if      (COMPARABLE_C('+')) return T_PLUS;
            else if (COMPARABLE_C('-')) return T_MINUS;
            else if (COMPARABLE_C('*')) return T_STAR;
            else if (COMPARABLE_C('=')) return T_EQUAL;

            // OTHERWISE
            else assert(false);
            break;

        case LEXEME_PUN:
            c = lexeme->as.pun.data;

            if      (COMPARABLE_C(':')) return T_COLON;
            else if (COMPARABLE_C('%')) return T_PERCENT;
            else if (COMPARABLE_C('(')) return T_LPAREN;
            else if (COMPARABLE_C(')')) return T_RPAREN;
            else if (COMPARABLE_C('[')) return T_LSQUARE;
            else if (COMPARABLE_C(']')) return T_RSQUARE;
            else if (COMPARABLE_C('@')) return T_ATRATE;
            else if (COMPARABLE_C(',')) return T_COMMA;
            else if (COMPARABLE_C('.')) return T_DOT;

            // OTHERWISE
            else assert(false);
            break;

        case LEXEME_IDN:
            return T_IDENTIFIER;
            break;

        case LEXEME_KEY:
            s = lexeme->as.key.data;

            // KEYWORDS
            if      (COMPARABLE_S("align"       )) return T_ALIGN;
            else if (COMPARABLE_S("const"       )) return T_CONST;
            else if (COMPARABLE_S("data"        )) return T_DATA;
            else if (COMPARABLE_S("datatype"    )) return T_DATATYPE;
            else if (COMPARABLE_S("endmacro"    )) return T_ENDMACRO;
            else if (COMPARABLE_S("entry"       )) return T_ENTRY;
            else if (COMPARABLE_S("extern"      )) return T_EXTERN;
            else if (COMPARABLE_S("global"      )) return T_GLOBAL;
            else if (COMPARABLE_S("include"     )) return T_INCLUDE;
            else if (COMPARABLE_S("macro"       )) return T_MACRO;
            else if (COMPARABLE_S("optimization")) return T_OPTIMIZATION;
            else if (COMPARABLE_S("register"    )) return T_REGISTER;
            else if (COMPARABLE_S("reserve"     )) return T_RESERVE;
            else if (COMPARABLE_S("section"     )) return T_SECTION;

            // INSTRUCTION KEYWORDS
            else if (COMPARABLE_S("mov" )) return T_MOV;
            else if (COMPARABLE_S("push")) return T_PUSH;
            else if (COMPARABLE_S("pop" )) return T_POP;
            else if (COMPARABLE_S("inc" )) return T_INC;
            else if (COMPARABLE_S("dec" )) return T_DEC;
            else if (COMPARABLE_S("add" )) return T_ADD;
            else if (COMPARABLE_S("sub" )) return T_SUB;
            else if (COMPARABLE_S("mul" )) return T_MUL;
            else if (COMPARABLE_S("div" )) return T_DIV;
            else if (COMPARABLE_S("and" )) return T_AND;
            else if (COMPARABLE_S("or"  )) return T_OR;
            else if (COMPARABLE_S("xor" )) return T_XOR;
            else if (COMPARABLE_S("not" )) return T_NOT;
            else if (COMPARABLE_S("shl" )) return T_SHL;
            else if (COMPARABLE_S("shr" )) return T_SHR;
            else if (COMPARABLE_S("beq" )) return T_BEQ;
            else if (COMPARABLE_S("bneq")) return T_BNEQ;
            else if (COMPARABLE_S("bg"  )) return T_BG;
            else if (COMPARABLE_S("bgeq")) return T_BGEQ;
            else if (COMPARABLE_S("bs"  )) return T_BS;
            else if (COMPARABLE_S("bseq")) return T_BSEQ;
            else if (COMPARABLE_S("jmp" )) return T_JMP;
            else if (COMPARABLE_S("call")) return T_CALL;
            else if (COMPARABLE_S("ret" )) return T_RET;
            else if (COMPARABLE_S("nop" )) return T_NOP;
            else if (COMPARABLE_S("hlt" )) return T_HLT;
            else if (COMPARABLE_S("int" )) return T_INT;
            else if (COMPARABLE_S("sti" )) return T_STI;
            else if (COMPARABLE_S("cli" )) return T_CLI;

            // OTHERWISE
            else assert(false);
            break;

        case LEXEME_LIT:
            LexemeLiteralType type = lexeme->as.lit.type;

            if      (type == LITERAL_STRING )
                return T_STRING;
            else if (type == LITERAL_NUMERIC)
                return T_NUMERIC;
            else if (type == LITERAL_COMMENT)
                return T_COMMENT;

            // OTHERWISE
            else assert(false);
            break;

        case LEXEME_NUL:
            c = lexeme->as.nul.data;

            if      (COMPARABLE_C(0x0f))
                return T_START;
            else if (COMPARABLE_C(' '))
                return T_SPACE;
            else if (COMPARABLE_C('\n'))
                return T_NLINE;
            else if (COMPARABLE_C(EOF))
                return T_END;
            else
                return T_NULL;
            break;

        default:
            return T_NULL;
    }

    // NOT REACHABLE
    assert(false);
}
