/*
** EPITECH PROJECT, 2025
** printf
** File description:
** Makes a simple version of printf.
*/

#include <stdarg.h>
#include <unistd.h>
#include "my_printf.h"

static void print_zero(double n, int pre)
{
    int d = 0;

    while (n >= 1) {
        n /= 10;
        d++;
    }
    while (d < pre) {
        print_char('0');
        d++;
    }
}

int print_float(double nb, args_t *args)
{
    long int_part = (long)nb;
    double frac = nb - int_part;
    long temp;

    print_number(int_part);
    print_char('.');
    for (int i = 0; i < args->pre_f; i++) {
        frac *= 10;
    }
    temp = (long)(frac + 0.5);
    print_zero(temp, args->pre_f);
    print_number(temp);
    return 0;
}
