# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/19 13:02:45 by alde-alm          #+#    #+#              #
#    Updated: 2025/05/12 23:55:06 by alde-alm         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compilador / flags / variaveis

NAME =	philo_bonus
CC =	cc
CFLAGS =	-Wall -Wextra -Werror -g
AR =	ar -rcs
RM =	rm -f
NORMINETTE =	norminette ./*.c ./*.h
VALGRIND =	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes
FSANITIZE = -fsanitize=thread -fsanitize=undefined -fno-omit-frame-pointer
GDB =	gdb -q --tui

# Arquivos de origem
SRCS =	philo_bonus.c parse_utils_bonus.c init_bonus.c simulation_bonus.c death_meals_check.c

# Arquivos de objeto
OBJS =	$(SRCS:.c=.o)

# Regra para compilar arquivos .c em .o
.c.o:
	@$(CC) $(CFLAGS) -c $< -o $@

# Regra para compilar a biblioteca principal
all:	$(NAME)

# Regra para criar a biblioteca 'push_swap.a'
$(NAME):	$(OBJS)
	@echo "\n--Compiling--"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "\033[32;1mPhilosophers_bonus Compiled.\033[0m\n"

norm:
	@$(NORMINETTE)

# Regra para executar e rodar o valgrind
val:	$(NAME)
	@$(VALGRIND) ./$(NAME) $(ARGS)

# Regra para executar e rodar o fsanitaze
fsa:	$(NAME)
	@$(CC) $(CFLAGS) $(FSANITIZE) $(OBJS) -o $(NAME)
	@./$(NAME) $(ARGS)

# Regra para abrir o gdb
gdb:	$(NAME)
	$(GDB) ./$(NAME)

# Limpeza dos arquivos objeto
clean:
	@${RM} $(OBJS)
	
# Limpeza completa, incluindo a biblioteca	
fclean:	clean
	@echo "\n--Deleting--"
	@$(RM) $(NAME)
	@echo "\033[91mEverything Deleted.\033[0m\n"
	
# Recompila tudo
re:	fclean all

# Marcas de alvo
.PHONY:	all clean fclean re
