/*
** EPITECH PROJECT, 2025
** printf
** File description:
** %p.
*/

#include <unistd.h>
#include <stdarg.h>
#include <stdlib.h>
#include "my_printf.h"

static int puthex(unsigned long long n)
{
    char *hex = "0123456789abcdef";
    char buffer[17];
    int i = 0;
    int len = 0;

    if (n == 0)
        return (write(1, "0", 1));
    while (n) {
        i++;
        buffer[i] = hex[n % 16];
        n /= 16;
    }
    len = i;
    while (i) {
        i--;
        print_char(buffer[i]);
    }
    return (len);
}

int print_pointer(void *ptr)
{
    unsigned long long addr;
    int len = 0;

    if (!ptr)
        return (write(1, "(nil)", 5));
    addr = (unsigned long long)ptr;
    len += write(1, "0x", 2);
    len += puthex(addr);
    return (len);
}
