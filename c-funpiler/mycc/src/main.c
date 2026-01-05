#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>

static char *read_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        perror("fopen");
        exit(1);
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    char *buf = malloc(size + 1);
    if (!buf) {
        perror("malloc");
        exit(1);
    }

    fread(buf, 1, size, f);
    buf[size] = '\0';

    fclose(f);
    return buf;
}

int main(int argc, char **argv) {
	if (argc < 2) {
    		fprintf(stderr, "usage: %s [options] <source.c>\n", argv[0]);
    		return 1;
	}

/* test-compiler always puts the source file last */
	const char *source_path = argv[argc - 1];
	char *source = read_file(source_path);

    Lexer lexer;
    lexer_init(&lexer, source);

    for (;;) {
        Token tok = lexer_next(&lexer);

        printf("%s", token_type_to_string(tok.type));

        if (tok.type == TOK_IDENTIFIER || tok.type == TOK_NUMBER) {
            printf("(%s)", tok.lexeme);
        }

        printf("\n");

        if (tok.type == TOK_EOF)
            break;
    }

    free(source);
    return 0;
}

