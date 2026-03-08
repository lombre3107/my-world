##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile
##

SRC = 	src/main.c	\
	src/show_window.c	\
	src/bootstrap.c	\
	src/data_management.c	\
	src/manage_key.c	\
	src/texture.c	\
	src/tiles.c	\
	src/resize_map.c \
	src/write_file.c \
	src/load_map.c

OBJ = $(SRC:.c=.o)

CC = clang

NAME = my_world

CFLAGS = -iquote./include/

all: $(NAME) 

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm

clean :
	rm -f $(OBJ)

fclean : clean
	rm -f $(NAME)

re :	fclean all
