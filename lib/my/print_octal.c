/*
** EPITECH PROJECT, 2025
** print_octal
** File description:
** print_octal.c
*/

#include <unistd.h>
#include <stdio.h>
#include "my_printf.h"

int affiche_mon_octal(int a)
{
    char *hexa = "01234567";
    int index = 0;

    while (hexa[index] != '\0'){
        if (index == a) {
            write(1, &hexa[index], 1);
        }
        index++;
    }
    return index;
}

int print_octal(int a)
{
    if (a <= 7) {
        return affiche_mon_octal(a);
    } else {
        print_octal(a / 8);
        return affiche_mon_octal(a % 8);
    }
}

int len_octal(int a)
{
    int len = 0;

    if (a <= 15) {
        len += 1;
        return len;
    } else {
        len++;
        len += len_octal(a / 16);
        return len;
    }
}

static int precision_octal(int n, int precision)
{
    int b = precision - len_octal(n);

    while (b > 0) {
        print_char('0');
        b--;
    }
    print_octal(n);
    return precision;
}

static int width_octal(int n, int width)
{
    int b = width - len_octal(n);

    while (b > 0) {
        print_char(' ');
        b--;
    }
    print_octal(n);
    return width;
}

static int width_octal_with_moins(int n, int width, int p)
{
    int b = width - len_octal(n) - p;

    precision_octal(n, p);
    while (b > 0) {
        print_char(' ');
        b--;
    }
    return width;
}

static int width_octal2(int width)
{
    while (width > 0) {
        print_char(' ');
        width--;
    }
    return width;
}

int width_and_precision_octal(int width, int prec, int b)
{
    int len = width - prec;

    width_octal2(len);
    precision_octal(b, prec);
    return 0;
}

int print_octal2(args_t *args, int b)
{
    if (args->moins == 1 && args->width >= args->precision) {
        width_octal_with_moins(b, args->width + 1, args->precision - 1);
        return 0;
    }
    if (args->precision != 0 && args->width <= args->precision) {
        precision_octal(b, args->precision - 1);
        return 0;
    }
    if (args->width != 0 && args->precision == 0) {
        width_octal(b, args->width - 1);
        return 0;
    }
    if (args->width >= args->precision) {
        width_and_precision_octal(args->width - 1, args->precision - 1, b);
        return 0;
    }
    return 0;
}
