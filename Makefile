##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile
##

SRC	=	lib/my/complet_stuct.c lib/my/handle_format.c lib/my/my_printf.c lib/my/my_strlen.c lib/my/print_char.c lib/my/print_float.c lib/my/print_hex_lower.c lib/my/print_hex_uper.c lib/my/print_number.c lib/my/print_octal.c lib/my/print_pointer.c lib/my/print_scientific.c lib/my/print_string.c lib/my/print_unsigned.c

OBJ	=	$(SRC:.c=.o)

NAME	=	test

TARGET = libmy.a

TESTS = tests/test_my_printf.c

CRITERION_FLAGS = --coverage -lcriterion

all:	$(NAME)

$(NAME): $(OBJ)
	ar cr $(TARGET) $(OBJ)

clean:
	rm -f ./lib/my/*.o

fclean: clean
	rm -f $(TARGET)

re:	fclean all

unit_tests: re
	clang --coverage -lcriterion -o unittest $(OBJ) $(TESTS) -lgcov

tests_run: unit_tests
	./unittest

tests_clean: fclean
	rm *.gcda *.gcno
