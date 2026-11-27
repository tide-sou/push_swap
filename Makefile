NAME = push_swap
CC = cc
CCFLAGS = -Wall -Werror -Wextra
AR = ar rcs
RM = rm -f

SOURCE =

OBJS: $(SOURCE:.c=.o)

%.o: %.c libft.h
	$(CC) $(CCFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re