/*
** EPITECH PROJECT, 2025
** printf
** File description:
** Makes a simple version of printf.
*/

#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>
#include "my_printf.h"

int print_number(int n)
{
    int count = 0;
    long nb = n;

    if (nb < 0) {
        count += print_char('-');
        nb = -nb;
    }
    if (nb >= 10)
        count += print_number(nb / 10);
    count += print_char((nb % 10) + '0');
    return count;
}

int len_number(int n)
{
    int count = 0;
    long nb = n;

    if (nb < 0)
        nb = -nb;
    while (nb > 0) {
        nb = nb / 10;
        count += 1;
    }
    return count;
}

static int precision_d(int n, int precision)
{
    int b = precision - len_number(n);

    while (b > 0) {
        print_char('0');
        b--;
    }
    print_number(n);
    return precision;
}

static int width_d(int n, int width)
{
    int b = width - len_number(n);

    while (b > 0) {
        print_char(' ');
        b--;
    }
    print_number(n);
    return width;
}

static int width_d_with_moins(int n, int width, int p)
{
    int b = width - len_number(n);

    precision_d(n, p);
    while (b > 0) {
        print_char(' ');
        b--;
    }
    return width;
}

static int width_d2(int width)
{
    while (width > 0) {
        print_char(' ');
        width--;
    }
    return width;
}

int width_and_precision(int width, int prec, int b)
{
    int len = width - prec;

    width_d2(len);
    precision_d(b, prec);
    return 0;
}

int print_int(args_t *args, int b)
{
    if (args->moins == 1 && args->width >= args->precision) {
        width_d_with_moins(b, args->width, args->precision);
        return 0;
    }
    if (args->precision != 0 && args->width <= args->precision) {
        precision_d(b, args->precision);
        return 0;
    }
    if (args->width != 0 && args->precision == 0) {
        width_d(b, args->width);
        return 0;
    }
    if (args->width >= args->precision) {
        width_and_precision(args->width, args->precision, b);
        return 0;
    }
    return 0;
}
