/*
** EPITECH PROJECT, 2025
** printf
** File description:
** Makes a simple version of printf.
*/

#include <stdarg.h>
#include <unistd.h>
#include "my_printf.h"
#include <stdio.h>

int p_str(char *str, int len, int count)
{
    while (str[len] != '\0') {
        print_char(str[len]);
        len++;
        count++;
    }
    return count;
}

static int si_precision(char *str, int len, args_t *args, int count)
{
    while (str[len] && len < args->precision) {
        print_char(str[len]);
        len++;
        count++;
    }
    return count;
}

static int si_width(char *str, int nb, int count, int len)
{
    while (nb > my_strlen(str)) {
        write(1, " ", 1);
        count++;
        nb--;
    }
    p_str(str, len, count);
    return count;
}

int si_rev_width(char *str, int nb, int count, int len)
{
    p_str(str, len, count);
    while (nb > my_strlen(str)) {
        write(1, " ", 1);
        count++;
        nb--;
    }
    return count;
}

static int si_both(char *str, int len, args_t *args, int count)
{
    int nb = args->width;

    while (nb >= (my_strlen(str) - args->precision)) {
        write(1, " ", 1);
        count++;
        nb--;
    }
    while (str[len] && len < args->precision) {
        print_char(str[len]);
        len++;
        count++;
    }
    return count;
}

int si_tiret(char *str, int len, args_t *args, int count)
{
    int nb = args->width;

    while (str[len] && len < args->precision) {
        print_char(str[len]);
        len++;
        count++;
    }
    while (nb >= (my_strlen(str) - args->precision)) {
        write(1, " ", 1);
        count++;
        nb--;
    }
    return count;
}

int print_string(char *str, args_t *args)
{
    int len = 0;
    int count = 0;
    int nb = args->width;

    if (!str)
        str = "(null)";
    if (args->width && args->precision && args->moins == 0)
        return si_both(str, len, args, count);
    if (args->width && args->precision)
        return si_tiret(str, len, args, count);
    if (args->width && args->moins == 0)
        return si_width(str, nb, count, len);
    if (args->width)
        return si_rev_width(str, nb, count, len);
    if (args->precision) {
        return si_precision(str, nb, args, count);
    } else {
        return p_str(str, len, count);
    }
    return count;
}
