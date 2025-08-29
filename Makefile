# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: tgremond <tgremond@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/27 17:19:07 by tgremond          #+#    #+#              #
#    Updated: 2025/07/28 21:14:41 by tgremond         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# **************************************************************************** #
#                               VARIABLES                                      #
# **************************************************************************** #

NAME		= pipex
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRC_DIR		= srcs
SRCS		= $(addprefix $(SRC_DIR)/, \
			  main.c \
			  open_file.c \
			  utils.c)

OBJ_DIR		= objs
OBJS		= $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

# Couleurs
YELLOW		= \033[1;33m
GREEN		= \033[1;32m
RED			= \033[1;31m
NC			= \033[0m

# **************************************************************************** #
#                               RULES                                          #
# **************************************************************************** #

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)
	@echo "$(GREEN)[✓] $(NAME) compiled successfully$(NC)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) -Iincludes -I$(LIBFT_DIR) -c $< -o $@
	@echo "$(GREEN)[✓] Compiled $<$(NC)"

$(LIBFT):
	@echo "$(YELLOW)[!] Compiling libft...$(NC)"
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

bonus: all

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@rm -rf $(OBJ_DIR)
	@echo "$(RED)[✗] Removed object files$(NC)"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@echo "$(RED)[✗] Removed $(NAME) and libft.a$(NC)"

re: fclean all

.PHONY: all clean fclean re bonus