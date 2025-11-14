# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: burozdem <burozdem@student.42kocaeli.co    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/13 02:26:14 by burozdem          #+#    #+#              #
#    Updated: 2025/11/13 07:30:40 by burozdem         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC      = cc
CFLAGS  = -Wall -Wextra -Werror
RM      = rm -f

NAME_S  = server
NAME_C  = client

SRC_S   = server.c
SRC_C   = client.c

OBJ_S   = $(SRC_S:.c=.o)
OBJ_C   = $(SRC_C:.c=.o)

all: $(NAME_S) $(NAME_C)

$(NAME_S): $(OBJ_S)
	$(CC) $(CFLAGS) $(OBJ_S) -o $(NAME_S)

$(NAME_C): $(OBJ_C)
	$(CC) $(CFLAGS) $(OBJ_C) -o $(NAME_C)

clean:
	$(RM) $(OBJ_S) $(OBJ_C)

fclean: clean
	$(RM) $(NAME_S) $(NAME_C)

re: fclean all

.PHONY: all clean fclean re
