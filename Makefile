NAME	=	ft_ping
CC		=	clang
CFLAGS	=	-Wall -Wextra -Werror -g
IDIR	=	inc
SRCDIR	=	src
OBJDIR	=	bin
SRCS	=	$(addprefix $(SRCDIR)/,main.c utils.c arg_parser.c ping.c)
OBJS	=	$(addprefix $(OBJDIR)/, $(notdir $(SRCS:.c=.o)))
RM		=	rm -rf

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -I$(IDIR) -c $< -o $@

$(NAME):	$(OBJS)
	$(CC) $(CFLAGS) -lm $^ -o $(NAME)

all:		$(NAME)

clean:
	$(RM) $(OBJS)

fclean:		clean
	$(RM) $(NAME)

re:			fclean all

.PHONY:		all clean fclean re