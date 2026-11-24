# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/20 11:34:29 by moabdess          #+#    #+#              #
#    Updated: 2026/11/24 13:49:08 by moabdess         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libftprintf.a

FLAGS = -Wall -Werror -Wextra -I. -ILibft
LIBFT_DIR = Libft
LIBFT = $(LIBFT_DIR)/libft.a
HEADER = ft_printf.h
#BONUS_HEADER = 

SRCS = ft_printf.c

#BONUS_SRCS = 

OBJS = $(SRCS:.c=.o)

#BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(NAME)

.c.o:
	cc $(FLAGS) -c $< -o $(<:.c=.o)

$(NAME): $(OBJS)
	make -C $(LIBFT_DIR)
	ar rcs $(NAME) $(OBJS)

bonus: $(BONUS_OBJS)
	make -C $(LIBFT_DIR)
	ar rcs $(NAME) $(BONUS_OBJS)

clean:
	rm -rf $(OBJS)
	rm -rf $(BONUS_OBJS)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -rf $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re bonus