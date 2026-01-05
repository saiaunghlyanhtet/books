#include "lexer.h"
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static char peek(Lexer *l) {
    return l->src[l->pos];
}

static char advance(Lexer *l) {
    return l->src[l->pos++];
}

static void skip_ignored(Lexer *l) {
    for (;;) {
        while (isspace(peek(l))) {
            advance(l);
        }

        char c = peek(l);
        char next = c ? l->src[l->pos + 1] : '\0';

        /* Skip // line comments */
        if (c == '/' && next == '/') {
            while (peek(l) && peek(l) != '\n') {
                advance(l);
            }
            continue;
        }

        /* Skip block comments */
        if (c == '/' && next == '*') {
            advance(l); /* consume '/' */
            advance(l); /* consume '*' */
            while (peek(l)) {
                if (peek(l) == '*' && l->src[l->pos + 1] == '/') {
                    advance(l); /* consume '*' */
                    advance(l); /* consume '/' */
                    break;
                }
                advance(l);
            }
            continue;
        }

        break;
    }
}

void lexer_init(Lexer *lexer, const char *src) {
    lexer->src = src;
    lexer->pos = 0;
}

static Token make_token(TokenType type, const char *lexeme) {
    Token t;
    t.type = type;
    strncpy(t.lexeme, lexeme, sizeof(t.lexeme) - 1);
    t.lexeme[sizeof(t.lexeme) - 1] = '\0';
    return t;
}

Token lexer_next(Lexer *l) {
    skip_ignored(l);

    char c = peek(l);
    if (c == '\0') {
        return make_token(TOK_EOF, "");
    }

    /* Single-character tokens */
    switch (c) {
    case '(': advance(l); return make_token(TOK_LPAREN, "(");
    case ')': advance(l); return make_token(TOK_RPAREN, ")");
    case '{': advance(l); return make_token(TOK_LBRACE, "{");
    case '}': advance(l); return make_token(TOK_RBRACE, "}");
    case ';': advance(l); return make_token(TOK_SEMICOLON, ";");
    }

    /* Identifiers or keywords */
    if (isalpha(c) || c == '_') {
        size_t start = l->pos;
        while (isalnum(peek(l)) || peek(l) == '_') {
            advance(l);
        }

        size_t len = l->pos - start;
        char buf[64];
        strncpy(buf, l->src + start, len);
        buf[len] = '\0';

        if (strcmp(buf, "int") == 0)
            return make_token(TOK_INT, buf);
        if (strcmp(buf, "return") == 0)
            return make_token(TOK_RETURN, buf);

        return make_token(TOK_IDENTIFIER, buf);
    }

    /* Numbers */
    if (isdigit(c)) {
        size_t start = l->pos;
        while (isdigit(peek(l))) {
            advance(l);
        }

        if (isalpha(peek(l)) || peek(l) == '_') {
            fprintf(stderr, "lexer error: identifiers cannot start with a digit\n");
            exit(1);
        }

        size_t len = l->pos - start;
        char buf[64];
        strncpy(buf, l->src + start, len);
        buf[len] = '\0';

        return make_token(TOK_NUMBER, buf);
    }
	fprintf(stderr, "lexer error: invalid character '%c'\n", c);
	exit(1);
}

const char *token_type_to_string(TokenType type) {
    switch (type) {
    case TOK_INT: return "INT";
    case TOK_RETURN: return "RETURN";
    case TOK_IDENTIFIER: return "IDENT";
    case TOK_NUMBER: return "NUMBER";
    case TOK_LPAREN: return "LPAREN";
    case TOK_RPAREN: return "RPAREN";
    case TOK_LBRACE: return "LBRACE";
    case TOK_RBRACE: return "RBRACE";
    case TOK_SEMICOLON: return "SEMICOLON";
    case TOK_EOF: return "EOF";
    default: return "INVALID";
    }
}

