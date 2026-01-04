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
#include <stdbool.h>
static int complet_2(char a, args_t *args)
{
    if (a == '+')
        args->spaceplus = 1;
    if (a == '-')
        args->moins = 1;
    if (a == '#')
        args->hashtag = 1;
    if (a == '0')
        args->zero = 1;
    if (a == ' ')
        args->spaceplus = 2;
    return 0;
}

int initialize_struct(args_t *a)
{
    a->pre_f = 6;
    a->spaceplus = 0;
    a->moins = 0;
    a->hashtag = 0;
    a->precision = 0;
    a->width = 0;
    return 0;
}

int get_number(char *str)
{
    int i = 0;
    int result = 0;

    while (str[i] != '\0' && (str[i] < '0' || str[i] > '9')) {
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result;
}

bool is_specifiers(char a)
{
    if (a == 'd' || a == 'i' || a == 'o' ||
        a == 'u' || a == 'x' || a == 'X' ||
        a == 'e' || a == 'E' || a == 'f' ||
        a == 'F' || a == 'G' || a == 'g' ||
        a == 'c' || a == 's' || a == 'p' ||
        a == 'n' || a == 'm' || a == '%' ||
        a == 'a' || a == 'b')
        return true;
    return false;
}

bool is_num(char a)
{
    bool test = false;

    if (a >= '0' && a <= '9') {
        test = true;
    }
    return test;
}

int complet(args_t *args, char *format, int i)
{
    int t = 0;

    initialize_struct(args);
    while (format[i] != '\0') {
        complet_2(format[i], args);
        if (is_num(format[i]) == true && format[i - 1] != '.' && t == 0) {
            args->width = get_number(&format[i]);
            t++;
        }
        if (format[i] == '.' && is_num(format[i + 1]) == true) {
            args->precision = get_number(&format[i + 1]);
            args->pre_f = get_number(&format[i + 1]);
        }
        if (is_specifiers(format[i]) == true) {
            args->specifier = format[i];
            break;
        }
        i++;
    }
    return i;
}
