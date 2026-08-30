SRC = main.c
NAME = cat-io
OBJ = $(SRC:.c=.o)
CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude

debug:
	$(CC) -g $(CFLAGS) $(SRC) -o $(NAME) 