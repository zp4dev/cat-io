CC = cc
CFLAGS = -Wall -Wextra -Iinclude
NAME = cat-io

SRC = main.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME)
debug:
	$(CC) -g $(CFLAGS) $(SRC) -o $(NAME)
clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
