#include "parser.h"
#include "lexer.h"

// useless definitions to make things cleaner
#define COMPARABLE_C(with) c == with
#define COMPARABLE_S(with) strncmp(s, with, strlen(with)) == 0

enum TOKEN_KIND lexeme_as_token(struct LEXEME* lexeme) {

    char c;
    const char* s;

    switch (lexeme->type) {

        case LEXEME_OPR:
            c = lexeme->as.opr.data;

            if (COMPARABLE_C('+'))
                return T_PLUS;
            else
            if (COMPARABLE_C('-'))
                return T_MINUS;
            else
            if (COMPARABLE_C('*'))
                return T_STAR;
            else
            if (COMPARABLE_C('='))
                return T_EQUAL;
            else
                assert(false);  // FIXME: throw an exception rather than abrupt exit
            break;

        case LEXEME_PUN:
            c = lexeme->as.pun.data;

            if (COMPARABLE_C(':'))
                return T_COLON;
            else
            if (COMPARABLE_C('%'))
                return T_PERCENT;
            else
            if (COMPARABLE_C('('))
                return T_LPAREN;
            else
            if (COMPARABLE_C(')'))
                return T_RPAREN;
            else
            if (COMPARABLE_C('['))
                return T_LSQUARE;
            else
            if (COMPARABLE_C(']'))
                return T_RSQUARE;
            else
            if (COMPARABLE_C('@'))
                return T_ATRATE;
            else
            if (COMPARABLE_C(','))
                return T_COMMA;
            else
            if (COMPARABLE_C('.'))
                return T_DOT;
            else
                assert(false); // FIXME: throw an exception rather than abrupt exit
            break;

        case LEXEME_IDN:
            break;
        case LEXEME_KEY:
            s = lexeme->as.key.data;

            if (COMPARABLE_S("align"))
                return T_ALIGN;
            else
            if (COMPARABLE_S("const"))
                return T_CONST;
            else
            if (COMPARABLE_S("data"))
                return T_DATA;
            else
            if (COMPARABLE_S("datatype"))
                return T_DATATYPE;
            else
            if (COMPARABLE_S("endmacro"))
                return T_ENDMACRO;
            else
            if (COMPARABLE_S("entry"))
                return T_ENTRY;
            else
            if (COMPARABLE_S("extern"))
                return T_EXTERN;
            else
            if (COMPARABLE_S("global"))
                return T_GLOBAL;
            else
            if (COMPARABLE_S("include"))
                return T_INCLUDE;
            else
            if (COMPARABLE_S("macro"))
                return T_MACRO;
            else
            if (COMPARABLE_S("optimization"))
                return T_OPTIMIZATION;
            else
            if (COMPARABLE_S("register"))
                return T_REGISTER;
            else
            if (COMPARABLE_S("reserve"))
                return T_RESERVE;
            else
            if (COMPARABLE_S("section"))
                return T_SECTION;
            else
                assert(false);  // FIXME: throw an exception rather than abrupt exit
            break;

        case LEXEME_LIT:
            break;
        case LEXEME_NUL:
            break;
        default:
            return T_NULL;
    }
}
