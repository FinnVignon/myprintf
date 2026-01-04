/*
** EPITECH PROJECT, 2025
** printf
** File description:
** Makes a simple version of printf.
*/

#include <stdarg.h>
#include <unistd.h>

int print_char(char c)
{
    return write(1, &c, 1);
}
