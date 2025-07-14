NAME = philo
CC = cc
CFLAGS = -Wall -Wextra -Werror
HEADER = include/philo.h
SRCS = philo.c check_input.c init.c init_mutexes.c print.c routine.c clean.c \
		helper_functions.c monitor.c utils.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
