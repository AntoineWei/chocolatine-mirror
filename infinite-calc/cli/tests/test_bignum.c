#include <criterion/criterion.h>
#include <stdlib.h>

#include "bignum.h"

static void expect(char *result, const char *expected)
{
    cr_assert_not_null(result);
    cr_expect_str_eq(result, expected);
    free(result);
}

Test(is_valid, accepts_integers)
{
    cr_expect(bignum_is_valid("123"));
    cr_expect(bignum_is_valid("-42"));
}

Test(is_valid, rejects_garbage)
{
    cr_expect_not(bignum_is_valid(""));
    cr_expect_not(bignum_is_valid("-"));
    cr_expect_not(bignum_is_valid("12a"));
    cr_expect_not(bignum_is_valid(NULL));
}

Test(normalize, strips_leading_zeros)
{
    expect(bignum_normalize("007"), "7");
}

Test(normalize, negative_zero_is_zero)
{
    expect(bignum_normalize("-0"), "0");
}

Test(add, simple)
{
    expect(bignum_add("2", "3"), "5");
}

Test(add, carry)
{
    expect(bignum_add("999", "1"), "1000");
}

Test(add, mixed_signs)
{
    expect(bignum_add("-2", "5"), "3");
}

Test(add, both_negative)
{
    expect(bignum_add("-5", "-4"), "-9");
}

Test(add, huge_numbers)
{
    expect(bignum_add("11111111111111111111111111111111", "22222222222222222222222222222222"),
        "33333333333333333333333333333333");
}

Test(sub, simple)
{
    expect(bignum_sub("10", "3"), "7");
}

Test(sub, negative_result)
{
    expect(bignum_sub("3", "5"), "-2");
}

Test(mul, simple)
{
    expect(bignum_mul("12", "12"), "144");
}

Test(mul, by_zero)
{
    expect(bignum_mul("0", "123"), "0");
}

Test(mul, negatives)
{
    expect(bignum_mul("-4", "-5"), "20");
}

Test(mul, huge_numbers)
{
    expect(bignum_mul("123456789012345678901234567890", "987654321098765432109876543210"),
        "121932631137021795226185032733622923332237463801111263526900");
}

Test(div, exact)
{
    expect(bignum_div("9", "3"), "3");
}

Test(div, truncates)
{
    expect(bignum_div("100", "7"), "14");
}

Test(div, negative)
{
    expect(bignum_div("-7", "2"), "-3");
}

Test(div, by_zero)
{
    cr_expect_null(bignum_div("1", "0"));
}

Test(errors, invalid_input)
{
    cr_expect_null(bignum_add("1", "abc"));
}

Test(evaluate, priorities)
{
    expect(bignum_evaluate("2 + 3 * 4"), "14");
}

Test(evaluate, division_before_addition)
{
    expect(bignum_evaluate("2 + 6 / 2"), "5");
}

Test(evaluate, parentheses)
{
    expect(bignum_evaluate("(2 + 3) * 4"), "20");
}

Test(evaluate, left_to_right)
{
    expect(bignum_evaluate("1 - 2 - 3"), "-4");
}

Test(evaluate, unary_minus)
{
    expect(bignum_evaluate("-(2 + 3) * 2"), "-10");
}

Test(evaluate, huge_chain)
{
    expect(bignum_evaluate("99999999999999999999 * 99999999999999999999 + 1"),
        "9999999999999999999800000000000000000002");
}

Test(evaluate, incomplete_expression)
{
    cr_expect_null(bignum_evaluate("2 +"));
}

Test(evaluate, missing_parenthesis)
{
    cr_expect_null(bignum_evaluate("(1 + 2"));
}

Test(evaluate, division_by_zero)
{
    cr_expect_null(bignum_evaluate("1 / (2 - 2)"));
}

Test(mod, simple)
{
    expect(bignum_mod("7", "3"), "1");
}

Test(mod, negative)
{
    expect(bignum_mod("-7", "2"), "-1");
}

Test(mod, by_zero)
{
    cr_expect_null(bignum_mod("1", "0"));
}

Test(pow, simple)
{
    expect(bignum_pow("2", "10"), "1024");
}

Test(pow, huge)
{
    expect(bignum_pow("2", "100"), "1267650600228229401496703205376");
}

Test(pow, negative_base)
{
    expect(bignum_pow("-2", "3"), "-8");
}

Test(pow, zero_exponent)
{
    expect(bignum_pow("5", "0"), "1");
}

Test(pow, negative_exponent)
{
    cr_expect_null(bignum_pow("2", "-1"));
}

Test(evaluate, power_right_to_left)
{
    expect(bignum_evaluate("2 ^ 3 ^ 2"), "512");
}

Test(evaluate, power_before_unary_minus)
{
    expect(bignum_evaluate("-2 ^ 2"), "-4");
}

Test(evaluate, power_before_multiplication)
{
    expect(bignum_evaluate("2 * 3 ^ 2"), "18");
}

Test(evaluate, modulo_left_to_right)
{
    expect(bignum_evaluate("10 % 4 * 3"), "6");
}
