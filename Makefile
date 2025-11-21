NAME = philo

CC = cc

FLAGS = -Wall -Werror -Wextra

RM = rm -f

SRC = main.c \
	 init.c \
	 time_utils.c\
	 parser_utils.c \
	 mutex.c \
	 routines_utils.c \
	 routines.c \
	 frees.c \

all: $(NAME)

$(NAME): $(SRC)
		$(CC) $(FLAGS) $(SRC) -o philo


clean:
	$(RM) $(OBJS)


fclean: clean
	$(RM) $(NAME)


re: fclean all
