##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Compiles the setting_up project
##

SRC	=	src/get_min.c \
		src/verify_map.c \
		src/get_largest_square.c \
		src/setting_up.c \
		src/main.c

OBJ	=	$(SRC:.c=.o)

NAME	=	setting_up

all:	$(NAME)

$(NAME):	$(OBJ)
	make -C lib/my
	clang -o $(NAME) $(OBJ) -Llib/my -lmy

clean:
	make -C lib/my clean
	rm -f $(OBJ)

fclean: clean
	make -C lib/my fclean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re
