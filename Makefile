NAME = push_swap
CC = cc
CCFLAGS = -Wall -Werror -Wextra
RM = rm -f

SOURCE = push_swap.c \
	stack_build.c \
	stack_parse_utils.c \
	simple.c \
	complex.c \
	bench.c \
	disorder_calculator.c \
	ps_push_functions.c \
	ps_rotate_functions.c \
	ps_rrotate_functions.c \
	ps_swap_functions.c \
	push_swap_utils1.c \
	push_swap_utils2.c \
	medium.c \
	bucket_sort_utils.c \
	bucket_sort_utils2.c

OBJS = $(SOURCE:.c=.o)

%.o: %.c
	$(CC) $(CCFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CCFLAGS) $(OBJS) -o $(NAME)

$(OBJS): push_swap.h

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re