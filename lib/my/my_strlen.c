/*
** EPITECH PROJECT, 2025
** printf
** File description:
** Displays, one-by-one, the characters of a string.
*/

#include <unistd.h>

int my_strlen(char const *str)
{
    int i = 0;

    while (str[i] != '\0') {
        i++;
    }
    return i;
}
