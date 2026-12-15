#include <stdlib.h>
#include <string.h>

#include "bignum.h"

#define BASE 10

typedef struct {
    bool neg;
    char *mag;
} number_t;

typedef char *(*operation_t)(number_t, number_t);

bool bignum_is_valid(const char *str)
{
    if (str == NULL) {
        return false;
    }
    if (*str == '-') {
        str++;
    }
    if (*str == '\0') {
        return false;
    }
    for (; *str != '\0'; str++) {
        if (*str < '0' || *str > '9') {
            return false;
        }
    }
    return true;
}

static int to_digit(const char *mag, size_t len, size_t pos)
{
    return pos < len ? mag[len - 1 - pos] - '0' : 0;
}

static char to_char(int digit)
{
    return (char)('0' + digit);
}

static char *new_digits(size_t len)
{
    char *digits = malloc(len + 1);

    if (digits != NULL) {
        memset(digits, '0', len);
        digits[len] = '\0';
    }
    return digits;
}

static char *strip_zeros(char *mag)
{
    size_t start = 0;

    if (mag == NULL) {
        return NULL;
    }
    start = strspn(mag, "0");
    if (start > 0 && mag[start] == '\0') {
        start--;
    }
    memmove(mag, mag + start, strlen(mag + start) + 1);
    return mag;
}

static bool parse(const char *str, number_t *out)
{
    if (!bignum_is_valid(str)) {
        return false;
    }
    out->neg = *str == '-';
    out->mag = strip_zeros(strdup(out->neg ? str + 1 : str));
    if (out->mag == NULL) {
        return false;
    }
    if (strcmp(out->mag, "0") == 0) {
        out->neg = false;
    }
    return true;
}

static char *with_sign(bool neg, char *mag)
{
    size_t len = 0;
    char *signed_mag = NULL;

    if (mag == NULL || !neg || strcmp(mag, "0") == 0) {
        return mag;
    }
    len = strlen(mag);
    signed_mag = malloc(len + 2);
    if (signed_mag != NULL) {
        signed_mag[0] = '-';
        memcpy(signed_mag + 1, mag, len + 1);
    }
    free(mag);
    return signed_mag;
}

static int mag_cmp(const char *lhs, const char *rhs)
{
    size_t lhs_len = strlen(lhs);
    size_t rhs_len = strlen(rhs);

    if (lhs_len != rhs_len) {
        return lhs_len < rhs_len ? -1 : 1;
    }
    return strcmp(lhs, rhs);
}

static char *mag_add(const char *lhs, const char *rhs)
{
    size_t lhs_len = strlen(lhs);
    size_t rhs_len = strlen(rhs);
    size_t len = (lhs_len > rhs_len ? lhs_len : rhs_len) + 1;
    char *res = new_digits(len);
    int carry = 0;

    if (res == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < len; i++) {
        int sum = to_digit(lhs, lhs_len, i) + to_digit(rhs, rhs_len, i) + carry;

        res[len - 1 - i] = to_char(sum % BASE);
        carry = sum / BASE;
    }
    return strip_zeros(res);
}

/* Requires lhs >= rhs. */
static char *mag_sub(const char *lhs, const char *rhs)
{
    size_t lhs_len = strlen(lhs);
    size_t rhs_len = strlen(rhs);
    char *res = new_digits(lhs_len);
    int borrow = 0;

    if (res == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < lhs_len; i++) {
        int diff = to_digit(lhs, lhs_len, i) - to_digit(rhs, rhs_len, i) - borrow;

        borrow = diff < 0;
        res[lhs_len - 1 - i] = to_char(borrow ? diff + BASE : diff);
    }
    return strip_zeros(res);
}

static char *mag_mul(const char *lhs, const char *rhs)
{
    size_t lhs_len = strlen(lhs);
    size_t rhs_len = strlen(rhs);
    size_t len = lhs_len + rhs_len;
    char *res = new_digits(len);

    if (res == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < lhs_len; i++) {
        int carry = 0;

        for (size_t j = 0; j < rhs_len || carry != 0; j++) {
            int cur = to_digit(res, len, i + j) + carry
                + (to_digit(lhs, lhs_len, i) * to_digit(rhs, rhs_len, j));

            res[len - 1 - i - j] = to_char(cur % BASE);
            carry = cur / BASE;
        }
    }
    return strip_zeros(res);
}

/* Appends one digit to the remainder: rem = rem * 10 + digit. */
static char *shift_in(char *rem, char digit)
{
    size_t len = strlen(rem);
    char *res = realloc(rem, len + 2);

    if (res == NULL) {
        free(rem);
        return NULL;
    }
    res[len] = digit;
    res[len + 1] = '\0';
    return strip_zeros(res);
}

/* Long division, requires rhs != 0. */
static char *mag_div(const char *lhs, const char *rhs)
{
    size_t len = strlen(lhs);
    char *quotient = new_digits(len);
    char *rem = strdup("0");

    for (size_t i = 0; quotient != NULL && rem != NULL && i < len; i++) {
        rem = shift_in(rem, lhs[i]);
        while (rem != NULL && mag_cmp(rem, rhs) >= 0) {
            char *next = mag_sub(rem, rhs);

            free(rem);
            rem = next;
            quotient[i]++;
        }
    }
    if (rem == NULL) {
        free(quotient);
        return NULL;
    }
    free(rem);
    return strip_zeros(quotient);
}

static char *replace(char *old, char *value)
{
    free(old);
    return value;
}

/* Remainder of the long division, requires rhs != 0. */
static char *mag_mod(const char *lhs, const char *rhs)
{
    char *quotient = mag_div(lhs, rhs);
    char *product = quotient == NULL ? NULL : mag_mul(quotient, rhs);
    char *res = product == NULL ? NULL : mag_sub(lhs, product);

    free(quotient);
    free(product);
    return res;
}

/*
 * Exponentiation by squaring. The result size grows linearly with the
 * exponent: huge exponents (millions) take a long time, add a limit if needed.
 */
static char *mag_pow(const char *base, const char *exp)
{
    char *result = strdup("1");
    char *square = strdup(base);
    char *left = strdup(exp);

    while (result != NULL && square != NULL && left != NULL && strcmp(left, "0") != 0) {
        if ((left[strlen(left) - 1] - '0') % 2 == 1) {
            result = replace(result, mag_mul(result, square));
        }
        left = replace(left, mag_div(left, "2"));
        if (left != NULL && strcmp(left, "0") != 0) {
            square = replace(square, mag_mul(square, square));
        }
    }
    if (square == NULL || left == NULL) {
        free(result);
        result = NULL;
    }
    free(square);
    free(left);
    return result;
}

static char *op_add(number_t lhs, number_t rhs)
{
    if (lhs.neg == rhs.neg) {
        return with_sign(lhs.neg, mag_add(lhs.mag, rhs.mag));
    }
    if (mag_cmp(lhs.mag, rhs.mag) >= 0) {
        return with_sign(lhs.neg, mag_sub(lhs.mag, rhs.mag));
    }
    return with_sign(rhs.neg, mag_sub(rhs.mag, lhs.mag));
}

static char *op_sub(number_t lhs, number_t rhs)
{
    rhs.neg = !rhs.neg;
    return op_add(lhs, rhs);
}

static char *op_mul(number_t lhs, number_t rhs)
{
    return with_sign(lhs.neg != rhs.neg, mag_mul(lhs.mag, rhs.mag));
}

static char *op_div(number_t lhs, number_t rhs)
{
    if (strcmp(rhs.mag, "0") == 0) {
        return NULL;
    }
    return with_sign(lhs.neg != rhs.neg, mag_div(lhs.mag, rhs.mag));
}

static char *apply(const char *lhs_str, const char *rhs_str, operation_t operation)
{
    number_t lhs = {0};
    number_t rhs = {0};
    char *res = NULL;

    if (parse(lhs_str, &lhs)) {
        if (parse(rhs_str, &rhs)) {
            res = operation(lhs, rhs);
            free(rhs.mag);
        }
        free(lhs.mag);
    }
    return res;
}

char *bignum_normalize(const char *str)
{
    number_t num = {0};

    if (!parse(str, &num)) {
        return NULL;
    }
    return with_sign(num.neg, num.mag);
}

char *bignum_add(const char *lhs, const char *rhs)
{
    return apply(lhs, rhs, op_add);
}

char *bignum_sub(const char *lhs, const char *rhs)
{
    return apply(lhs, rhs, op_sub);
}

char *bignum_mul(const char *lhs, const char *rhs)
{
    return apply(lhs, rhs, op_mul);
}

char *bignum_div(const char *lhs, const char *rhs)
{
    return apply(lhs, rhs, op_div);
}

static char *op_mod(number_t lhs, number_t rhs)
{
    if (strcmp(rhs.mag, "0") == 0) {
        return NULL;
    }
    return with_sign(lhs.neg, mag_mod(lhs.mag, rhs.mag));
}

static char *op_pow(number_t lhs, number_t rhs)
{
    size_t len = strlen(rhs.mag);

    if (rhs.neg) {
        return NULL;
    }
    return with_sign(lhs.neg && (rhs.mag[len - 1] - '0') % 2 == 1, mag_pow(lhs.mag, rhs.mag));
}

char *bignum_mod(const char *lhs, const char *rhs)
{
    return apply(lhs, rhs, op_mod);
}

char *bignum_pow(const char *lhs, const char *rhs)
{
    return apply(lhs, rhs, op_pow);
}
