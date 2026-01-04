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

int my_printf(char *format, ...)
{
    va_list ap;
    int i = 0;
    int count = 0;
    args_t a;

    if (!format)
        return -1;
    va_start(ap, format);
    while (format[i]) {
        if (format[i] == '%' && format[i + 1]) {
            i++;
            i = complet(&a, format, i);
            handle_format(&a, ap);
        } else
            count += print_char(format[i]);
        i++;
    }
    va_end(ap);
    return count;
}
