# ============================================================================#
# 									Makefile								  #
# ============================================================================#

# --- Couleurs ANSI -----------------------------------------------------------
RED				:= \033[0;31m
GREEN			:= \033[0;32m
YELLOW			:= \033[0;33m
BLUE			:= \033[0;34m
NC				:= \033[0m # No Color

# --- Configuration -----------------------------------------------------------
NAME   			:= philo
NAME_BONUS	 	:= philo_bonus
CC				:= cc
CFLAGS			:= -Wall -Wextra -Werror $(INCDIR)

# --- Chemins -----------------------------------------------------------------
SRCDIR			:= src
INCDIR			:= header
OBJDIR			:= obj
OBJDIR_BONUS	:= obj_BONUS

# --- Sources et objets -------------------------------------------------------
SRCS :=	src/main.c \
		src/pars.c \
		src/minilib.c \
		src/init.c \
		src/routine.c \
		src/monitoring.c \
		src/fork.c \

SRCS_BONUS :=	src_bonus/main_bonus.c \
				src_bonus/pars_bonus.c \
				src_bonus/minilib_bonus.c \
				src_bonus/init_bonus.c \
				src_bonus/routine_bonus.c \
				src_bonus/monitoring_bonus.c \

OBJS		:= $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
OBJS_BONUS	:= $(SRCS_BONUS:$(SRCDIR_BONUS)/%.c=$(OBJDIR_BONUS)/%.o)

# --- Commandes utiles --------------------------------------------------------
RM			:= rm -rf
MKDIR		:= mkdir -p

# --- Phony targets -----------------------------------------------------------
.PHONY: all clean fclean re run help bonus

# --- Règles ------------------------------------------------------------------
all: $(NAME)
bonus: $(NAME_BONUS)

$(NAME): $(OBJS)
	@printf "$(BLUE)🔗 Linking $@...$(NC)\n"
	@$(CC) $(CFLAGS) $(OBJS) -o $@
	@printf "$(GREEN)✅ Built $@$(NC)\n"

$(NAME_BONUS): $(OBJS_BONUS)
	@printf "$(BLUE)🔗 Linking $@...$(NC)\n"
	@$(CC) $(CFLAGS) $(OBJS_BONUS) -o $@
	@printf "$(GREEN)✅ Built $@$(NC)\n"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@$(MKDIR) $(dir $@)
	@printf "$(YELLOW)🔨 Compiling $< -> $@$(NC)\n"
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR_BONUS)/%.o: $(SRCDIR_BONUS)/%.c
	@$(MKDIR) $(dir $@)
	@printf "$(YELLOW)🔨 Compiling $< -> $@$(NC)\n"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@printf "$(RED)🧹 Cleaning objects...$(NC)\n"
	@$(RM) $(OBJDIR) $(OBJDIR_BONUS)

fclean: clean
	@$(RM) $(NAME) $(NAME_BONUS)

re: fclean all

run: re
	$(shell valgrind --show-leak-kinds=all --leak-check=full ./philo 1 4 2 3)

help:
	@echo "$(BLUE)=== Makefile Help ===$(NC)"
	@echo "$(BLUE)NAME:$(NC) $(NAME)"
	@echo "$(BLUE)SRCS:$(NC) $(SRCS)"
	@echo "$(BLUE)OBJS:$(NC) $(OBJS)"
	@echo "$(BLUE)LIB:$(NC) $(LIB)"
