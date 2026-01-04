/*
** EPITECH PROJECT, 2025
** printf
** File description:
** Makes a simple version of printf.
*/

#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>
#include "my_printf.h"

static void hashtag_for_o(void)
{
    print_char('0');
}

static void hashtag_for_x(char c)
{
    print_char('0');
    print_char(c);
}

int handle_hex(args_t *a, va_list ap)
{
    if (a->specifier == 'x' && a->hashtag == 1) {
        hashtag_for_x(a->specifier);
        return print_hexa(a, va_arg(ap, int));
    } else if (a->specifier == 'x')
        return print_hexa(a, va_arg(ap, int));
    if (a->specifier == 'X' && a->hashtag == 1) {
        hashtag_for_x(a->specifier);
        return print_hexa_uper(a, va_arg(ap, int));
    } else if (a->specifier == 'X')
        return print_hexa_uper(a, va_arg(ap, int));
    if (a->specifier == 'o' && a->hashtag == 1) {
        hashtag_for_o();
        return print_octal2(a, va_arg(ap, int));
    } else if (a->specifier == 'o')
        return print_octal2(a, va_arg(ap, int));
    if (a->specifier == 'p')
        return print_pointer(va_arg(ap, void *));
    return print_char(a->specifier);
}

int handle_float(char specifier, va_list ap, args_t *args)
{
    if (specifier == 'f' || specifier == 'F')
        return print_float(va_arg(ap, double), args);
    if (specifier == 'e' || specifier == 'E')
        return print_scientific(va_arg(ap, double), specifier, args);
    return print_char(specifier);
}

static int handle_format_bis(args_t *args, va_list ap)
{
    if (args->specifier == 'x' || args->specifier == 'X' ||
        args->specifier == 'o' || args->specifier == 'p')
        return handle_hex(args, ap);
    if (args->specifier == 'f' || args->specifier == 'F')
        return handle_float(args->specifier, ap, args);
    if (args->specifier == 'e' || args->specifier == 'E')
        return handle_float(args->specifier, ap, args);
    if (args->specifier == '%')
        return print_char('%');
    return print_char(args->specifier);
}

int handle_format(args_t *args, va_list ap)
{
    if (args->spaceplus == 2)
        write(1, " ", 1);
    if (args->specifier == 'd' || args->specifier == 'i')
        return print_int(args, va_arg(ap, int));
    if (args->specifier == 'u')
        return print_unsigned(va_arg(ap, int));
    if (args->specifier == 's')
        return print_string(va_arg(ap, char *), args);
    if (args->specifier == 'c')
        return print_char((char)va_arg(ap, int));
    return handle_format_bis(args, ap);
}
