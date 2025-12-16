##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for my_printf.
##

SRC = lib/pool/diucso.c \
      lib/pool/xfnz.c \
      lib/pool/e.c \
      lib/pool/e2.c \
      lib/pool/a.c \
      lib/pool/a2.c \
      lib/pool/w_diucso.c \
      lib/pool/w_xfa.c \
      lib/pool/w_nz.c \
      lib/pool/my_printf.c \
      lib/functions.c \
      lib/flag_l.c \
      lib/flags.c \
      lib/check_flags.c \
      lib/file_specifiers.c \
      my_ls.c

OBJ = $(SRC:.c=.o)

NAME = libmy.a

all: $(NAME)

$(NAME): $(OBJ)
	ar rc $(NAME) $(OBJ)
	clang my_ls.c -L. -lmy -D_GNU_SOURCE -o my_ls

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	rm my_ls

re:     clean fclean all
