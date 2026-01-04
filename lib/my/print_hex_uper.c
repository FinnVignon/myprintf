/*
** EPITECH PROJECT, 2025
** print_hex_uper
** File description:
** print_hex_uper.c
*/

#include <unistd.h>
#include "my_printf.h"

int affiche_mon_hexa_uper(int a)
{
    char *hexa = "0123456789ABCDEF";
    int index = 0;

    while (hexa[index] != '\0'){
        if (index == a) {
            write(1, &hexa[index], 1);
        }
        index++;
    }
    return index;
}

int print_hex_uper(int a)
{
    if (a <= 15) {
        return affiche_mon_hexa_uper(a % 16);
    } else {
        print_hex_uper(a / 16);
        return affiche_mon_hexa_uper(a % 16);
    }
}

int len_hex_uper(int a)
{
    int len = 0;

    if (a <= 15) {
        len += 1;
        return len;
    } else {
        len++;
        len += len_hex_uper(a / 16);
        return len;
    }
}

static int precision_hex_uper(int n, int precision)
{
    int b = precision - len_hex_uper(n);

    while (b > 0) {
        print_char('0');
        b--;
    }
    print_hex_uper(n);
    return precision;
}

static int width_hex_uper(int n, int width)
{
    int b = width - len_hex_uper(n);

    while (b > 0) {
        print_char(' ');
        b--;
    }
    print_hex_uper(n);
    return width;
}

static int width_hex_uper_with_moins(int n, int width, int p)
{
    int b = width - len_number(n) - p;

    precision_hex_uper(n, p);
    while (b > 0) {
        print_char(' ');
        b--;
    }
    return width;
}

static int width_hex_uper2(int width)
{
    while (width > 0) {
        print_char(' ');
        width--;
    }
    return width;
}

int width_and_precision_hex_uper(int width, int prec, int b)
{
    int len = width - prec;

    width_hex_uper2(len);
    precision_hex_uper(b, prec);
    return 0;
}

int print_hexa_uper(args_t *args, int b)
{
    if (args->moins == 1 && args->width >= args->precision) {
        width_hex_uper_with_moins(b, args->width, args->precision);
        return 0;
    }
    if (args->precision != 0 && args->width <= args->precision) {
        precision_hex_uper(b, args->precision);
        return 0;
    }
    if (args->width != 0 && args->precision == 0) {
        width_hex_uper(b, args->width);
        return 0;
    }
    if (args->width >= args->precision) {
        width_and_precision_hex_uper(args->width, args->precision, b);
        return 0;
    }
    return 0;
}
