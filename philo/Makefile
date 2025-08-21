# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kforfoli <kforfoli@student.42berlin.de>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/26 17:44:06 by kforfoli          #+#    #+#              #
#    Updated: 2024/12/26 20:35:23 by kforfoli         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

GREEN = \033[0;32m
CYAN = \033[0;36m
YELLOW = \033[0;33m
RED = \033[0;31m
RESET = \033[0m

CC = cc
CC_FLAGS = -Wall -Wextra -Werror -g -fsanitize=thread
OBJDIR = obj
HEADER = philosophers.h
INFILES = helper_funcs.c \
          i_hate_norm.c \
          philo_extra.c \
          philo_push_norm.c \
          utils_norm.c

OBJFILES = $(INFILES:%.c=$(OBJDIR)/%.o)

NAME = philo

all: bull $(NAME)
	@echo "${GREEN}[INFO] Build complete!${RESET}"

$(NAME): $(OBJFILES) $(HEADER)
	@echo "${CYAN}[INFO] Linking object files...${RESET}"
	@$(CC) $(CC_FLAGS) $(OBJFILES) -o $(NAME) -pthread
	@echo "${GREEN}[INFO] Executable $(NAME) created.${RESET}"

$(OBJDIR)/%.o: %.c
	@echo "${YELLOW}[INFO] Compiling $<...${RESET}"
	@mkdir -p $(OBJDIR)
	@$(CC) $(CC_FLAGS) -c $< -o $@ -pthread

bull:
	@echo "${CYAN}[INFO] Setting up object directory...${RESET}"
	@mkdir -p $(OBJDIR)

clean:
	@echo "${RED}[INFO] Removing object files...${RESET}"
	@rm -f $(OBJFILES)
	@rm -r -f $(OBJDIR)

fclean: clean
	@echo "${RED}[INFO] Removing executable...${RESET}"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean setup re
