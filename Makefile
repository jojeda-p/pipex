CC = cc
CFLAGS = -Wall -Wextra -Werror
SRCS = main.c ft_split.c utils.c path.c open_utils.c close_utils.c comands.c
OBJS = $(SRCS:.c=.o)
NAME = pipex
HEADER = pipex.h

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

