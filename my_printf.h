/*
** EPITECH PROJECT, 2025
** mini_printf
** File description:
** Header file for the mini_printf function
*/

#include <stdbool.h>
#include <stdarg.h>

#ifndef MY_PRINTF_H_
    #define MY_PRINTF_H_

typedef struct args_s {
    int pre_f;
    int zero;
    int spaceplus;
    int moins;
    int hashtag;
    int precision;
    char specifier;
    int width;
} args_t;

int affiche_mon_binaire(int a);
int print_binaire(int a);
int initialize_struct(args_t *a);
int len_octal(int a);
int width_and_precision_octal(int width, int prec, int b);
int print_octal2(args_t *args, int b);
int len_hex_uper(int a);
int width_and_precision_hex_uper(int width, int prec, int b);
int print_hexa_uper(args_t *args, int b);
int len_hex_lower(int a);
int width_and_precision_hex(int width, int prec, int b);
int print_hexa(args_t *args, int b);
int len_number(int n);
int width_and_precision(int width, int prec, int b);
int complet(args_t *args, char *format, int i);
bool is_num(char a);
bool is_specifiers(char a);
int get_number(char *str);
int my_printf(char *format, ...);
int handle_hex(args_t *a, va_list ap);
int print_char(char c);
int print_number(int n);
int print_string(char *str, args_t *args);
int print_unsigned(int n);
int print_hex_lower(int a);
int affiche_mon_hexa_lower(int a);
int print_hex_uper(int a);
int affiche_mon_hexa_uper(int a);
int handle_format(args_t *args, va_list ap);
int my_strlen(char *str);
int affiche_mon_octal(int a);
int print_octal(int a);
int print_scientific(double nb, char specifier, args_t *args);
int print_pointer(void *ptr);
int print_int(args_t *args, int b);
int print_float(double nb, args_t *args);

#endif /* MY_PRINTF_H_ */
