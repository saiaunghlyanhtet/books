#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

typedef enum {
    TOK_INT,
    TOK_RETURN,
    TOK_IDENTIFIER,
    TOK_NUMBER,

    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACE,
    TOK_RBRACE,
    TOK_SEMICOLON,

    TOK_EOF,
    TOK_INVALID
} TokenType;

typedef struct {
    TokenType type;
    char lexeme[64];
} Token;

typedef struct {
    const char *src;
    size_t pos;
} Lexer;

void lexer_init(Lexer *lexer, const char *src);
Token lexer_next(Lexer *lexer);
const char *token_type_to_string(TokenType type);

#endif

