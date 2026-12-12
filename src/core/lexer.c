#include "lexer.h"
#include "logging.h"
#include "exceptions.h"
#include "strdump.h"

// Implemetaion for _debug_lexeme_[...]
void _debug_lexeme_idn(struct LEXEME_IDENTIFIER *idn) {
    DEBUG(LEXER_PRINT_IDN, {}, LEXER_PRINT_ARG_STR(idn));
}
void _debug_lexeme_pun(struct LEXEME_PUNCTUATION *pun) {
    DEBUG(LEXER_PRINT_PUN, {}, LEXER_PRINT_ARG_CHR(pun));
}
void _debug_lexeme_key(struct LEXEME_KEYWORD* key) {
    DEBUG(LEXER_PRINT_KEY, {}, LEXER_PRINT_ARG_STR(key));
}
void _debug_lexeme_lit(struct LEXEME_LITERAL* lit) {
    DEBUG(LEXER_PRINT_LIT, {}, LEXER_PRINT_ARG_STR(lit));
}
void _debug_lexeme_opr(struct LEXEME_OPERATION* opr) {
    DEBUG(LEXER_PRINT_OPR, {}, LEXER_PRINT_ARG_CHR(opr));
}
void _debug_lexeme_nul(struct LEXEME_NULL* nul) {
    DEBUG(LEXER_PRINT_NUL, {}, LEXER_PRINT_ARG_CHR(nul));
}

// Implementaion for print_lexeme
void _debug_lexeme(struct LEXEME *lex) {
    switch (lex->type) {
        case LEXEME_IDN:
            _debug_lexeme_idn(&lex->as.idn);
            break;
        case LEXEME_PUN:
            _debug_lexeme_pun(&lex->as.pun);
            break;
        case LEXEME_KEY:
            _debug_lexeme_key(&lex->as.key);
            break;
        case LEXEME_LIT:
            _debug_lexeme_lit(&lex->as.lit);
            break;
        case LEXEME_OPR:
            _debug_lexeme_opr(&lex->as.opr);
            break;
        case LEXEME_NUL:
            _debug_lexeme_nul(&lex->as.nul);
            break;
        default:
            EXCEPTION(LEXER_PRINT_UKN, {
                EXCEPTION_LN(LEXER_PRINT_UKN_INF, "");
                EXCEPTION_EN(LEXER_PRINT_UKN_END, TFILE, TLINE);
            }, "");
            break;
    }
}

// useless definitions to make things cleaner
#define INCREMENT(x) x += 1
#define DECREMENT(x) x -= 1
#define CHECKC(v) (c == v)
#define CHECKS(v) (strncmp(v, s, strlen(v)) == 0)
#define PROPER(v) (s[strlen(v)] == ' '          \
                || s[strlen(v)] == '\n'         \
                || s[strlen(v)] == '\t'         \
                || s[strlen(v)] == '\0'         \
                || !isalpha(s[strlen(v)])       \
                || !isalnum(s[strlen(v)])       \
                || s[strlen(v)] == EOF          \
        )

// some pre-defined keywords
static const char* keywords[] = {
    "align",
    "const",
    "data",
    "datatype",
    "endmacro",
    "entry",
    "extern",
    "global",
    "include",
    "macro",
    "optimization",
    "register",
    "reserve",
    "section",
};

// some pre-defined instructions
static const char* isawords[] = {
    "mov", "push", "pop",
    "inc", "dec" ,
    "add", "sub" , "mul", "div",
    "and", "or"  , "xor", "not",
    "shl", "shr" ,
    "beq", "bneq",
    "bg" , "bgeq",
    "bs" , "bseq",
    "jmp", "call", "ret",
    "nop", "hlt" ,
    "int", "sti" , "cli",
};

// utility function for deciding begining
bool _begin_idn(char c, char* s) {
    return isalpha(c)
        || CHECKC('_');
}
bool _begin_pun(char c, char* s) {
    return CHECKC('%')
        || CHECKC(':')
        || CHECKC('[')
        || CHECKC(']')
        || CHECKC('(')
        || CHECKC(')')
        || CHECKC('@')
        || CHECKC(',')
        || CHECKC('.');
}
bool _begin_key(char c, char* s) {
    bool is_key = false;
    for (size_t i=0; i<sizeof(keywords)/sizeof(keywords[0]); i++)
        is_key |= CHECKS(keywords[i]) && PROPER(keywords[i]);
    for (size_t i=0; i<sizeof(isawords)/sizeof(isawords[0]); i++)
        is_key |= CHECKS(isawords[i]) && PROPER(isawords[i]);
    return is_key;
}
bool _begin_lit(char c, char* s) {
    return CHECKC('"')
        || CHECKC(';')
        || isdigit(c);
}
bool _begin_opr(char c, char* s) {
    return CHECKC('=')
        || CHECKC('*')
        || CHECKC('-')
        || CHECKC('+');
}
bool _begin_nul(char c, char* s) {
    return true;
}

// collect identifiers
bool _collect_idn(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming we have checked that upcoming token is supposedly a identifier
    char c;
    long b = ftell(lexer->file);
    while ((c = fgetc(lexer->file)) != EOF) {
        if (!isalnum(c) && !CHECKC('_')) {
            break;
        }
    }
    long e = ftell(lexer->file);
    lexeme->type = LEXEME_IDN;
    lexeme->as.idn.size = e-b-1;
    lexeme->as.idn.data = malloc(sizeof(char)*(e-b));
    
    if (!lexeme->as.idn.data)
        return false;

    fseek(lexer->file, b, SEEK_SET);
    fread(lexeme->as.idn.data, 1, e-b-1, lexer->file);
    lexeme->as.idn.data[e-b-1] = '\0';
    return true;
}

// collect punctuation
bool _collect_pun(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming we have checked that upcoming token is supposedly a punctuation
    lexeme->type = LEXEME_PUN;
    lexeme->as.pun.data = fgetc(lexer->file);
    return true;
}

// collect keyword
bool _collect_key(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming we have checked that upcoming token is supposedly a keyword
    
    char  c = EOF; /**insignificant*/
    char* s = lexer->look_ahead_buff;
    
    char* key = NULL;
    for (size_t i=0; i<sizeof(keywords)/sizeof(keywords[0]); i++)
        if (CHECKS(keywords[i]) && PROPER(keywords[i]))
            key = (char*) keywords[i];
    for (size_t i=0; i<sizeof(isawords)/sizeof(isawords[0]); i++)
        if (CHECKS(isawords[i]) && PROPER(isawords[i]))
            key = (char*) isawords[i];
    lexeme->type = LEXEME_KEY;
    lexeme->as.key.data = key;
    lexeme->as.key.size = strlen(key);
    fseek(lexer->file, ftell(lexer->file) + lexeme->as.key.size, SEEK_SET);
    return true;
}

// collect literal numeric
bool _collect_lit_numeric(struct LEXER* lexer, struct LEXEME* lexeme) {
    char c;
    long b = ftell(lexer->file);
    while ((c = fgetc(lexer->file)) != EOF) {
        if (CHECKC('\n') || CHECKC(' ')
                || _begin_pun(c, "") || _begin_opr(c, "")) {
            break;
        }
    }
    long e = ftell(lexer->file);
    lexeme->as.lit.size = e-b-1;
    lexeme->as.lit.data = malloc(sizeof(char)*(e-b));

    if (!lexeme->as.lit.data)
        return false;

    fseek(lexer->file, b, SEEK_SET);
    fread(lexeme->as.lit.data, 1, e-b-1, lexer->file);
    lexeme->as.lit.data[e-b-1] = '\0';
    return true;
}

// collect literal numeric base 2
bool _collect_lit_numeric_2(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming first charachter is (b) and has been handled by caller
    bool result = _collect_lit_numeric(lexer, lexeme);
    char c;
    for (int i=0; i<lexeme->as.lit.size; i++) {
        c = lexeme->as.lit.data[i];
        // FIXME: Raise exception if not a binary string
        assert(
               CHECKC('0')
            || CHECKC('1')
        );
    }
    lexeme->as.lit.meta.num = B2;
    return result;
}

// collect literal numeric base 8
bool _collect_lit_numeric_8(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming first charachter is (o) and has been handled by caller
    bool result = _collect_lit_numeric(lexer, lexeme);
    char c;
    for (int i=0; i<lexeme->as.lit.size; i++) {
        c = lexeme->as.lit.data[i];
        // FIXME: Raise exception if not a binary string
        assert(
               CHECKC('0')
            || CHECKC('1')
            || CHECKC('2')
            || CHECKC('3')
            || CHECKC('4')
            || CHECKC('5')
            || CHECKC('6')
            || CHECKC('7')
        );
    }
    lexeme->as.lit.meta.num = B8;
    return result;
}

// collect literal numeric base 10
bool _collect_lit_numeric_10(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming first charachter is (d) and has been handled by caller
    bool result = _collect_lit_numeric(lexer, lexeme);
    char c;
    for (int i=0; i<lexeme->as.lit.size; i++) {
        c = lexeme->as.lit.data[i];
        // FIXME: Raise exception if not a binary string
        assert(
               CHECKC('0')
            || CHECKC('1')
            || CHECKC('2')
            || CHECKC('3')
            || CHECKC('4')
            || CHECKC('5')
            || CHECKC('6')
            || CHECKC('7')
            || CHECKC('8')
            || CHECKC('9')
        );
    }
    lexeme->as.lit.meta.num = B10;
    return result;
}

// collect literal numeric base 16
bool _collect_lit_numeric_16(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming first charachter is (x) and has been handled by caller
    bool result = _collect_lit_numeric(lexer, lexeme);
    char c;
    for (int i=0; i<lexeme->as.lit.size; i++) {
        c = lexeme->as.lit.data[i];
        // FIXME: Raise exception if not a binary string
        assert(
               CHECKC('0')
            || CHECKC('1')
            || CHECKC('2')
            || CHECKC('3')
            || CHECKC('4')
            || CHECKC('5')
            || CHECKC('6')
            || CHECKC('7')
            || CHECKC('8')
            || CHECKC('9')
            || CHECKC('A')
            || CHECKC('B')
            || CHECKC('C')
            || CHECKC('D')
            || CHECKC('E')
            || CHECKC('F')
        );
    }
    lexeme->as.lit.meta.num = B16;
    return result;
}

// collect literal string
bool _collect_lit_string(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming first charachter is (") and has been handled by caller
    char c;
    long b = ftell(lexer->file);
    while ((c = fgetc(lexer->file)) != EOF) {
        if (CHECKC('\n') || CHECKC('"')) {
            break;
        }
    }
    long e = ftell(lexer->file);
    lexeme->as.lit.size = e-b-1;
    lexeme->as.lit.data = malloc(sizeof(char)*(e-b-1));

    if (!lexeme->as.lit.data)
        return false;

    fseek(lexer->file, b, SEEK_SET);
    fread(lexeme->as.lit.data, sizeof(char), e-b-1, lexer->file);
    lexeme->as.lit.data[e-b-1] = '\0';
    lexeme->as.lit.meta.str = SINGLE;
    assert(fgetc(lexer->file) == '"');  // FIXME: raise exception when end is not "
    return true;
}

// collect literal inline
bool _collect_lit_comment_outline(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming first charachter is (;;) and has been handled by caller
    char c;
    long b = ftell(lexer->file);
    while ((c = fgetc(lexer->file)) != EOF) {
        if (CHECKC('\n')) {
            break;
        }
    }
    long e = ftell(lexer->file);
    lexeme->as.lit.size = e-b-1;
    lexeme->as.lit.data = malloc(sizeof(char)*(e-b-1));

    if (!lexeme->as.lit.data)
        return false;

    fseek(lexer->file, b, SEEK_SET);
    fread(lexeme->as.lit.data, sizeof(char), e-b-1, lexer->file);
    lexeme->as.lit.data[e-b-1] = '\0';
    lexeme->as.lit.meta.com = OUTLINE;

    return true;
}

// collect literal string
bool _collect_lit_comment_inline(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming first charachter is (") and has been handled by caller
    char c;
    long b = ftell(lexer->file);
    while ((c = fgetc(lexer->file)) != EOF) {
        if (CHECKC('\n') || CHECKC(';')) {
            break;
        }
    }

    long e = ftell(lexer->file);
    lexeme->as.lit.size = e-b-1;
    lexeme->as.lit.data = malloc(sizeof(char)*(e-b-1));

    if (!lexeme->as.lit.data)
        return false;

    fseek(lexer->file, b, SEEK_SET);
    fread(lexeme->as.lit.data, sizeof(char), e-b-1, lexer->file);
    lexeme->as.lit.data[e-b-1] = '\0';
    lexeme->as.lit.meta.com = INLINE;

    c = fgetc(lexer->file);
    assert(CHECKC(';'));    // FIXME: Raise exception when line ends or eof hist before closing;
    return true;
}

// collect literal
bool _collect_lit(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming first charachter is (0) and has been handled by caller
    lexeme->type = LEXEME_LIT;
    char c = fgetc(lexer->file);

    if (isdigit(c)) {
        lexeme->as.lit.type = LITERAL_NUMERIC;
        lexeme->as.lit.c_no = lexer->c_no;
        lexeme->as.lit.l_no = lexer->l_no;
        lexer->c_no += 2;
        if (CHECKC('0')) {
            c = fgetc(lexer->file);
            if (CHECKC('b'))
                return _collect_lit_numeric_2(lexer, lexeme);
            else
            if (CHECKC('o'))
                return _collect_lit_numeric_8(lexer, lexeme);
            else
            if (CHECKC('d'))
                return _collect_lit_numeric_10(lexer, lexeme);
            else
            if (CHECKC('x'))
                return _collect_lit_numeric_16(lexer, lexeme);
            else {
                fseek(lexer->file, -2, SEEK_CUR);
                return _collect_lit_numeric_10(lexer, lexeme);
            }
            // return false;   // FIXME: Raise exception of preceeding 0s or unrecognized base
        } else {
            lexer->c_no -= 2;
            fseek(lexer->file, -1, SEEK_CUR);
            return _collect_lit_numeric_10(lexer, lexeme);
        }
    } else if (CHECKC('"')) {
        lexeme->as.lit.type = LITERAL_STRING;
        lexeme->as.lit.c_no = lexer->c_no;
        lexeme->as.lit.l_no = lexer->l_no;
        lexer->c_no += 2;
        return _collect_lit_string(lexer, lexeme);
    } else if (CHECKC(';')) {
        lexeme->as.lit.type = LITERAL_COMMENT;
        lexeme->as.lit.c_no = lexer->c_no;
        lexeme->as.lit.l_no = lexer->l_no;
        lexer->c_no += 2;
        c = fgetc(lexer->file);
        if (CHECKC(';'))
            return _collect_lit_comment_outline(lexer, lexeme);
        fseek(lexer->file, -1, SEEK_CUR);
        return _collect_lit_comment_inline(lexer, lexeme);
    }
    return false;
}

// collect operator
bool _collect_opr(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming we have checked that upcoming token is supposedly a operation
    lexeme->type = LEXEME_OPR;
    lexeme->as.opr.data = fgetc(lexer->file);
    lexeme->as.opr.c_no = lexer->c_no;
    lexeme->as.opr.l_no = lexer->l_no;
    return true;
}

// collect null
bool _collect_nul(struct LEXER* lexer, struct LEXEME* lexeme) {
    // assuming we have checked that upcoming token is unclassified
    lexeme->type = LEXEME_NUL;
    lexeme->as.nul.data = fgetc(lexer->file);
    lexeme->as.nul.c_no = lexer->c_no;
    lexeme->as.nul.l_no = lexer->l_no;
    return true;
}

// LEXER look_init Implementaion
bool lexer_init(struct LEXER* lexer) {
    lexer->look_ahead_size = 1;
    
    for (size_t i=0; i<sizeof(keywords)/sizeof(keywords[0]); i++)
        lexer->look_ahead_size = lexer->look_ahead_size > strlen(keywords[i])
            ? lexer->look_ahead_size : strlen(keywords[i]);
    for (size_t i=0; i<sizeof(isawords)/sizeof(isawords[0]); i++)
        lexer->look_ahead_size = lexer->look_ahead_size > strlen(isawords[i])
            ? lexer->look_ahead_size : strlen(isawords[i]);

    lexer->look_ahead_buff = malloc(sizeof(char)*(lexer->look_ahead_size + 2));
    if (lexer->look_ahead_buff == NULL)
        lexer->look_ahead_size = 0;
    
    return lexer->look_ahead_size > 0;
}

// LEXER look_ahead Implementation
bool lexer_look(struct LEXER* lexer) {

    if (lexer->look_ahead_size == 0)
        return false;   // FIXME: consider raising exception

    long b = ftell(lexer->file);
    fread(lexer->look_ahead_buff, sizeof(char), lexer->look_ahead_size, lexer->file);
    fseek(lexer->file, b, SEEK_SET);
    return true;
}

// LEXER implementation
bool lexer_next(struct LEXER* lexer, struct LEXEME* lexeme) {
    lexer_look(lexer);
    char c = fgetc(lexer->file);

    if (c == EOF) {
        lexer->c_no += 1;
        lexeme->as.nul.l_no = lexer->l_no;
        lexeme->as.nul.c_no = lexer->c_no;
        lexeme->as.nul.data = EOF;
        return false;
    }

    // FIXME: remove asserts and comly with custom errors
    if (_begin_pun(c, lexer->look_ahead_buff)) {
        fseek(lexer->file, -1, SEEK_CUR);
        assert(_collect_pun(lexer, lexeme));
        lexer->c_no += 1;
    } else if (_begin_opr(c, lexer->look_ahead_buff)) {
        fseek(lexer->file, -1, SEEK_CUR);
        assert(_collect_opr(lexer, lexeme));
        lexer->c_no += 1;
    } else if (_begin_key(c, lexer->look_ahead_buff)) {
        fseek(lexer->file, -1, SEEK_CUR);
        assert(_collect_key(lexer, lexeme));
        lexer->c_no += lexeme->as.key.size;
    } else if (_begin_lit(c, lexer->look_ahead_buff)) {
        fseek(lexer->file, -1, SEEK_CUR);
        assert(_collect_lit(lexer, lexeme));
        lexer->c_no += lexeme->as.lit.size;
    } else if (_begin_idn(c, lexer->look_ahead_buff)) {
        fseek(lexer->file, -1, SEEK_CUR);
        assert(_collect_idn(lexer, lexeme));
        lexer->c_no += lexeme->as.idn.size;
    } else {
        lexeme->type = LEXEME_NUL;
        if (CHECKC('\n')) {
            lexeme->as.nul.data = c;
            lexeme->as.nul.l_no = lexer->l_no;
            lexeme->as.nul.c_no = lexer->c_no;
            lexer->l_no += 1;
            lexer->c_no  = 0;
        } else if (CHECKC(' ')) {
            lexeme->as.nul.data = c;
            lexeme->as.nul.l_no = lexer->l_no;
            lexeme->as.nul.c_no = lexer->c_no;
            lexer->c_no += 1;
        } else {
            lexeme->as.nul.data = c;
            lexeme->as.nul.l_no = lexer->l_no;
            lexeme->as.nul.c_no = lexer->c_no;
            lexer->c_no += 1;
            // WARNING("MISSED :%c\n", {}, c);
        }
    }
    // if (lexeme->type != LEXEME_NUL)
    //    _debug_lexeme(lexeme);
    return true;
}
