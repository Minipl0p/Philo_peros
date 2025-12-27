# ============================================================================#
# 									Makefile								  #
# ============================================================================#

# --- Couleurs ANSI -----------------------------------------------------------
RED   := \033[0;31m
GREEN := \033[0;32m
YELLOW:= \033[0;33m
BLUE  := \033[0;34m
NC    := \033[0m # No Color

# --- Configuration -----------------------------------------------------------
NAME   := philo
CC     := cc
CFLAGS := -Wall -Wextra -Werror -g $(INCDIR)

# --- Chemins -----------------------------------------------------------------
SRCDIR := src
INCDIR := header
OBJDIR := obj

# --- Sources et objets -------------------------------------------------------
SRCS :=	src/main.c \
		src/pars.c \
		src/minilib.c \
		src/init.c \
		src/routine.c \
		src/monitoring.c \


OBJS := $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# --- Commandes utiles --------------------------------------------------------
RM      := rm -rf
MKDIR   := mkdir -p

# --- Phony targets -----------------------------------------------------------
.PHONY: all clean fclean re run help

# --- Règles ------------------------------------------------------------------
all: $(NAME)

$(NAME): $(OBJS) $(LIB)
	@printf "$(BLUE)🔗 Linking $@...$(NC)\n"
	@$(CC) $(CFLAGS) $(OBJS) -L$(LIBDIR) -l:$(LIBNAME) -o $@
	@printf "$(GREEN)✅ Built $@$(NC)\n"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@$(MKDIR) $(dir $@)
	@printf "$(YELLOW)🔨 Compiling $< -> $@$(NC)\n"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@printf "$(RED)🧹 Cleaning objects...$(NC)\n"
	@$(RM) $(OBJDIR)

fclean: clean
	@printf "$(RED)🗑️ Removing binary $(NAME) and library $(LIBNAME)...$(NC)\n"
	@$(RM) $(NAME) $(LIB)

re: fclean all

run: re
	$(shell valgrind --show-leak-kinds=all --leak-check=full ./philo 1 4 2 3)

help:
	@echo "$(BLUE)=== Makefile Help ===$(NC)"
	@echo "$(BLUE)NAME:$(NC) $(NAME)"
	@echo "$(BLUE)SRCS:$(NC) $(SRCS)"
	@echo "$(BLUE)OBJS:$(NC) $(OBJS)"
	@echo "$(BLUE)LIB:$(NC) $(LIB)"
