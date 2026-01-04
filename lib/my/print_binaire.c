/*
** EPITECH PROJECT, 2025
** print_binaire
** File description:
** print_binaire.c
*/

#include "my_printf.h"

static int affiche_mon_binaire(int a)
{
    if (a == 0) {
        print_char('0');
    } else {
        print_char('1');
    }
    return 0;
}

int print_binaire(int a)
{
    if (a <= 1) {
        return affiche_mon_binaire(a % 2);
    } else {
        print_hex_lower(a / 2);
        return affiche_mon_binaire(a % 2);
    }
    return 0;
}
