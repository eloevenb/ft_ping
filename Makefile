NAME	=	ft_ping
CC		=	clang
CFLAGS	=	-Wall -Wextra -g -lm
SRCS	=	main.c utils.c arg_parser.c ping.c
OBJS	=	$(SRCS:.c=.o)
RM		=	rm -rf

.c.o:
	$(CC) $(CFLAGS) -c $< -o $(<:.c=.o)

$(NAME):	$(OBJS)
	$(CC) $(CFLAGS) $^ -o $(NAME)

all:		$(NAME)

clean:
	$(RM) $(OBJS)

fclean:		clean
	$(RM) $(NAME)

re:			fclean all

.PHONY:		all clean fclean re