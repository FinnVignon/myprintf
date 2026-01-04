/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** Global unit tests for my_printf project
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../my_printf.h"

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

/* ────────────────────── BASIC OUTPUT ────────────────────── */

Test(my_printf, simple_string, .init = redirect_all_std)
{
    my_printf("Hello World!");
    cr_assert_stdout_eq_str("Hello World!");
}

Test(my_printf, string_with_newline, .init = redirect_all_std)
{
    my_printf("Hello\nWorld!");
    cr_assert_stdout_eq_str("Hello\nWorld!");
}

/* ────────────────────── CHAR AND STRING ────────────────────── */

Test(my_printf, print_char, .init = redirect_all_std)
{
    my_printf("C:%c", 'A');
    cr_assert_stdout_eq_str("C:A");
}

Test(my_printf, print_string, .init = redirect_all_std)
{
    my_printf("%s", "Epitech");
    cr_assert_stdout_eq_str("Epitech");
}

Test(my_printf, print_null_string, .init = redirect_all_std)
{
    my_printf("%s", NULL);
    cr_assert_stdout_eq_str("(null)");
}

/* ────────────────────── INTEGERS ────────────────────── */

Test(my_printf, print_integer_positive, .init = redirect_all_std)
{
    my_printf("%d", 42);
    cr_assert_stdout_eq_str("42");
}

Test(my_printf, print_integer_negative, .init = redirect_all_std)
{
    my_printf("%i", -987);
    cr_assert_stdout_eq_str("-987");
}

Test(my_printf, print_unsigned, .init = redirect_all_std)
{
    my_printf("%u", 4294967295u);
    cr_assert_stdout_eq_str("4294967295");
}

/* ────────────────────── FLAGS ────────────────────── */

Test(my_printf, flag_plus, .init = redirect_all_std)
{
    my_printf("%+d", 12);
    cr_assert_stdout_eq_str("+12");
}

Test(my_printf, flag_space, .init = redirect_all_std)
{
    my_printf("% d", 12);
    cr_assert_stdout_eq_str(" 12");
}

Test(my_printf, flag_hashtag_hex, .init = redirect_all_std)
{
    my_printf("%#x", 255);
    cr_assert_stdout_eq_str("0xff");
}

Test(my_printf, flag_hashtag_oct, .init = redirect_all_std)
{
    my_printf("%#o", 10);
    cr_assert_stdout_eq_str("012");
}

Test(my_printf, flag_minus_width, .init = redirect_all_std)
{
    my_printf("%-6d", 42);
    cr_assert_stdout_eq_str("42    ");
}

Test(my_printf, flag_zero_width, .init = redirect_all_std)
{
    my_printf("%06d", 42);
    cr_assert_stdout_eq_str("000042");
}

/* ────────────────────── WIDTH AND PRECISION ────────────────────── */

Test(my_printf, width_integer, .init = redirect_all_std)
{
    my_printf("%5d", 12);
    cr_assert_stdout_eq_str("   12");
}

Test(my_printf, precision_integer, .init = redirect_all_std)
{
    my_printf("%.5d", 42);
    cr_assert_stdout_eq_str("00042");
}

Test(my_printf, width_and_precision, .init = redirect_all_std)
{
    my_printf("%8.4d", 12);
    cr_assert_stdout_eq_str("    0012");
}

/* ────────────────────── HEXADECIMAL ────────────────────── */

Test(my_printf, print_hex_lower, .init = redirect_all_std)
{
    my_printf("%x", 255);
    cr_assert_stdout_eq_str("ff");
}

Test(my_printf, print_hex_upper, .init = redirect_all_std)
{
    my_printf("%X", 255);
    cr_assert_stdout_eq_str("FF");
}

/* ────────────────────── OCTAL ────────────────────── */

Test(my_printf, print_octal, .init = redirect_all_std)
{
    my_printf("%o", 64);
    cr_assert_stdout_eq_str("100");
}

/* ────────────────────── POINTER ────────────────────── */

Test(my_printf, print_pointer_non_null, .init = redirect_all_std)
{
    int x = 123;
    my_printf("%p", &x);
    // only check prefix because address can change
    cr_assert(strncmp(cr_get_redirected_stdout(), "0x", 2) == 0);
}

Test(my_printf, print_pointer_null, .init = redirect_all_std)
{
    my_printf("%p", NULL);
    cr_assert_stdout_eq_str("(nil)");
}

/* ────────────────────── FLOATS ────────────────────── */

Test(my_printf, float_default_precision, .init = redirect_all_std)
{
    my_printf("%f", 3.14);
    cr_assert_stdout_eq_str("3.140000");
}

Test(my_printf, float_custom_precision, .init = redirect_all_std)
{
    my_printf("%.2f", 3.14159);
    cr_assert_stdout_eq_str("3.14");
}

Test(my_printf, float_plus_flag, .init = redirect_all_std)
{
    my_printf("%+f", 1.23);
    cr_assert_stdout_eq_str("+1.230000");
}

Test(my_printf, float_scientific_lower, .init = redirect_all_std)
{
    my_printf("%e", 1234.56);
    cr_assert_stdout_eq_str("1.234560e+03");
}

Test(my_printf, float_scientific_upper, .init = redirect_all_std)
{
    my_printf("%E", 0.000123);
    cr_assert_stdout_eq_str("1.230000E-04");
}

Test(my_printf, float_general_lower, .init = redirect_all_std)
{
    my_printf("%g", 123.456);
    cr_assert_stdout_eq_str("123.456");
}

/* ────────────────────── OTHER SPECIFIERS ────────────────────── */

Test(my_printf, percent_sign, .init = redirect_all_std)
{
    my_printf("%%");
    cr_assert_stdout_eq_str("%");
}

Test(my_printf, binary_bonus, .init = redirect_all_std)
{
    my_printf("%b", 5);
    cr_assert_stdout_eq_str("101");
}

Test(my_printf, big_string_bonus, .init = redirect_all_std)
{
    my_printf("%S", "Hello\tWorld");
    cr_assert_stdout_eq_str("Hello\\011World");
}

/* ────────────────────── COMBINED TEST ────────────────────── */

Test(my_printf, combined_complex, .init = redirect_all_std)
{
    my_printf("Int:%+6.3d Hex:%#X Float:%.2f",
        12, 255, 3.14);
    cr_assert_stdout_neq_str("");
}
