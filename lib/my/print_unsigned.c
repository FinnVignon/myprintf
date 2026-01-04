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

int print_unsigned(int n)
{
    int count = 0;
    long nb = n;

    if (nb < 0) {
        nb = 4294967296 + nb;
    }
    if (nb >= 10)
        count += print_number(nb / 10);
    count += print_char((nb % 10) + '0');
    return count;
}
