/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** print_scientific
*/

#include <unistd.h>
#include "my_printf.h"

static int print_scientific_bis(char specifier, int len, int exp)
{
    len += print_char(specifier);
    len += print_char(exp >= 0 ? '+' : '-');
    if (exp < 0)
        exp = -exp;
    if (exp < 10)
        len += print_char('0');
    len += print_number(exp);
    return len;
}

int print_scientific(double nb, char specifier, args_t *args)
{
    int len = 0;
    int exp = 0;

    if (nb < 0) {
        len += print_char('-');
        nb = -nb;
    }
    while (nb >= 10.0) {
        nb /= 10.0;
        exp++;
    }
    while (nb > 0 && nb < 1.0) {
        nb *= 10.0;
        exp--;
    }
    len += print_float(nb, args);
    return print_scientific_bis(specifier, len, exp);
}
