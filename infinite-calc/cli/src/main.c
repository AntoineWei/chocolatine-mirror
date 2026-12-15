#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bignum.h"

/* Exit status on error, as required by the README. */
static const int EXIT_ERROR = 84;

/* Joins the arguments with spaces, so both `./calc "1 + 2"` and `./calc 1 + 2` work. */
static char *join_args(int argc, char **argv)
{
    size_t len = 1;
    size_t pos = 0;
    char *expr = NULL;

    for (int i = 1; i < argc; i++) {
        len += strlen(argv[i]) + 1;
    }
    expr = malloc(len);
    if (expr == NULL) {
        return NULL;
    }
    for (int i = 1; i < argc; i++) {
        size_t arg_len = strlen(argv[i]);

        memcpy(expr + pos, argv[i], arg_len);
        expr[pos + arg_len] = ' ';
        pos += arg_len + 1;
    }
    expr[pos] = '\0';
    return expr;
}

int main(int argc, char **argv)
{
    char *expr = NULL;
    char *result = NULL;

    if (argc < 2) {
        printf("Usage: %s <expression>\n", argv[0]);
        return EXIT_ERROR;
    }
    expr = join_args(argc, argv);
    result = bignum_evaluate(expr);
    free(expr);
    if (result == NULL) {
        printf("Error: invalid expression or division by zero\n");
        return EXIT_ERROR;
    }
    printf("%s\n", result);
    return EXIT_SUCCESS;
}
