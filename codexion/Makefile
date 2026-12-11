SRC =	codexion.c			\
		src/parsing.c		\
		src/init.c			\
		src/threads.c		\
		src/routine.c		\
		src/logging.c		\
		src/utils.c			\
		src/dongles.c		\
		src/monitor.c		\
		src/actions.c		\
		src/cleanup.c		\
		src/scheduler.c		\
		src/heap_push.c		\
		src/heap_remove.c	\

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
OBJ = $(SRC:.c=.o)
NAME = codexion

all : $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -I includes -c $< -o $@

clean :
	rm -rf $(OBJ)

fclean : clean
	rm -rf $(NAME)

re: fclean all

.PHONY : all clean fclean re
