/*
** EPITECH PROJECT, 2025
** print_hex_lower
** File description:
** print_hex_lower.c
*/

#include <unistd.h>
#include <stdio.h>
#include "my_printf.h"

int affiche_mon_hexa_lower(int a)
{
    char *hexa = "0123456789abcdef";
    int index = 0;

    while (hexa[index] != '\0'){
        if (index == a) {
            write(1, &hexa[index], 1);
        }
        index++;
    }
    return index;
}

int print_hex_lower(int a)
{
    if (a <= 15) {
        return affiche_mon_hexa_lower(a % 16);
    } else {
        print_hex_lower(a / 16);
        return affiche_mon_hexa_lower(a % 16);
    }
}

int len_hex_lower(int a)
{
    int len = 0;

    if (a <= 15) {
        len += 1;
        return len;
    } else {
        len++;
        len += len_hex_lower(a / 16);
        return len;
    }
}

static int precision_hex(int n, int precision)
{
    int b = precision - len_hex_lower(n);

    while (b > 0) {
        print_char('0');
        b--;
    }
    print_hex_lower(n);
    return precision;
}

static int width_hex(int n, int width)
{
    int b = width - len_hex_lower(n);

    while (b > 0) {
        print_char(' ');
        b--;
    }
    print_hex_lower(n);
    return width;
}

static int width_hex_with_moins(int n, int width, int p)
{
    int b = width - len_number(n) - p;

    precision_hex(n, p);
    while (b > 0) {
        print_char(' ');
        b--;
    }
    return width;
}

static int width_hex2(int width)
{
    while (width > 0) {
        print_char(' ');
        width--;
    }
    return width;
}

int width_and_precision_hex(int width, int prec, int b)
{
    int len = width - prec;

    width_hex2(len);
    precision_hex(b, prec);
    return 0;
}

int print_hexa(args_t *args, int b)
{
    if (args->moins == 1 && args->width >= args->precision) {
        width_hex_with_moins(b, args->width, args->precision);
        return 0;
    }
    if (args->precision != 0 && args->width <= args->precision) {
        precision_hex(b, args->precision);
        return 0;
    }
    if (args->width != 0 && args->precision == 0) {
        width_hex(b, args->width);
        return 0;
    }
    if (args->width >= args->precision) {
        width_and_precision_hex(args->width, args->precision, b);
        return 0;
    }
    return 0;
}
