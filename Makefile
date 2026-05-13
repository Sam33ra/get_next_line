# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: samudgal <samudgal@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/15 14:55:51 by samudgal          #+#    #+#              #
#    Updated: 2026/04/15 14:55:52 by samudgal         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= libftprintf.a
CC		= cc
CFLAGS 	= -Wall -Wextra -Werror
SRCS	= ft_printf.c \
ft_printf_hex.c \
ft_printf_str_char_int.c \
OBJS	= $(SRCS:.c=.o)

all:	$(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@	
re: fclean all
clean:
	rm -f $(OBJS)
fclean: clean
	rm -f $(NAME)

.PHONY: all re clean fclean