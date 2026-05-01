##
## EPITECH PROJECT, 2025
## G-CCP-400-LIL-4-1-panoramix-10
## File description:
## Makefile
##

NAME	=	panoramix

CC		=	epiclang

RM		=	rm -f

SRCS	=	main.c \
			routines.c

OBJS	=	$(SRCS:.c=.o)

LDFLAGS	=	-lpthread

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) -o $(NAME) $(LDFLAGS)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re