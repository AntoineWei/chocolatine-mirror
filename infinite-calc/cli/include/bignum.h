#ifndef BIGNUM_H_
#define BIGNUM_H_

#include <stdbool.h>

/*
 * Arbitrary precision signed integers, stored as decimal strings.
 * Every function returning a char * allocates the result (free it),
 * or returns NULL on invalid input, division by zero or allocation failure.
 */

bool bignum_is_valid(const char *str);
char *bignum_normalize(const char *str);
char *bignum_add(const char *lhs, const char *rhs);
char *bignum_sub(const char *lhs, const char *rhs);
char *bignum_mul(const char *lhs, const char *rhs);
char *bignum_div(const char *lhs, const char *rhs);
char *bignum_mod(const char *lhs, const char *rhs);
char *bignum_pow(const char *lhs, const char *rhs);

/* Evaluates an expression: + - * x / % ^, parentheses, unary minus, usual priorities. */
char *bignum_evaluate(const char *expr);

#endif
