#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "bignum.h"

/*
 * Recursive descent parser, from the lowest to the highest priority:
 *   expr    := term (('+' | '-') term)*
 *   term    := unary (('*' | 'x' | '/' | '%') unary)*
 *   unary   := '-' unary | power
 *   power   := primary ('^' unary)?        (right associative)
 *   primary := '(' expr ')' | number
 */

typedef struct {
    const char *pos;
} parser_t;

static char *parse_expr(parser_t *parser);
static char *parse_unary(parser_t *parser);

static char peek(parser_t *parser)
{
    while (isspace((unsigned char)*parser->pos)) {
        parser->pos++;
    }
    return *parser->pos;
}

static char *combine(char *lhs, char operator, char *rhs)
{
    char *res = NULL;

    if (lhs != NULL && rhs != NULL) {
        if (operator == '+') {
            res = bignum_add(lhs, rhs);
        } else if (operator == '-') {
            res = bignum_sub(lhs, rhs);
        } else if (operator == '/') {
            res = bignum_div(lhs, rhs);
        } else if (operator == '%') {
            res = bignum_mod(lhs, rhs);
        } else if (operator == '^') {
            res = bignum_pow(lhs, rhs);
        } else {
            res = bignum_mul(lhs, rhs);
        }
    }
    free(lhs);
    free(rhs);
    return res;
}

static char *parse_number(parser_t *parser)
{
    const char *start = parser->pos;

    while (isdigit((unsigned char)*parser->pos)) {
        parser->pos++;
    }
    if (parser->pos == start) {
        return NULL;
    }
    return strndup(start, (size_t)(parser->pos - start));
}

static char *parse_primary(parser_t *parser)
{
    char *res = NULL;

    if (peek(parser) != '(') {
        return parse_number(parser);
    }
    parser->pos++;
    res = parse_expr(parser);
    if (res == NULL || peek(parser) != ')') {
        free(res);
        return NULL;
    }
    parser->pos++;
    return res;
}

static char *parse_power(parser_t *parser)
{
    char *res = parse_primary(parser);

    if (res != NULL && peek(parser) == '^') {
        parser->pos++;
        res = combine(res, '^', parse_unary(parser));
    }
    return res;
}

static char *parse_unary(parser_t *parser)
{
    if (peek(parser) == '-') {
        parser->pos++;
        return combine(strdup("-1"), '*', parse_unary(parser));
    }
    return parse_power(parser);
}

static char *parse_term(parser_t *parser)
{
    char *res = parse_unary(parser);
    char operator = peek(parser);

    while (res != NULL && operator != '\0' && strchr("*x/%", operator) != NULL) {
        parser->pos++;
        res = combine(res, operator, parse_unary(parser));
        operator = peek(parser);
    }
    return res;
}

static char *parse_expr(parser_t *parser)
{
    char *res = parse_term(parser);
    char operator = peek(parser);

    while (res != NULL && (operator == '+' || operator == '-')) {
        parser->pos++;
        res = combine(res, operator, parse_term(parser));
        operator = peek(parser);
    }
    return res;
}

char *bignum_evaluate(const char *expr)
{
    parser_t parser = {expr};
    char *res = NULL;

    if (expr == NULL) {
        return NULL;
    }
    res = parse_expr(&parser);
    if (res != NULL && peek(&parser) != '\0') {
        free(res);
        return NULL;
    }
    return res;
}
