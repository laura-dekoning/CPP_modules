NAME		:=	btc

CC			:=	c++
FLAGS		:=	-Wall -Wextra -Werror -std=c++11

INCL		:=	incl
INCLUDES	:=	-I $(INCL)

SRC_DIR		:=	src
SRC_FILES	:=	main.cpp \
				BitcoinExchange.cpp

SRC			:=	$(addprefix $(SRC_DIR)/, $(SRC_FILES))

OBJ_DIR		:=	obj
OBJ_FILES	:=	$(SRC_FILES:.cpp=.o)
OBJ			:=	$(addprefix $(OBJ_DIR)/, $(OBJ_FILES))

all : $(NAME)

$(NAME) : $(OBJ)
	@ echo "${BLUE}$(NAME) compiling...${RESET}"
	 $(CC) $^ $(FLAGS) $(INCLUDES) -o $(NAME)
	@ echo "${GREEN}$(NAME) made!${RESET}"

$(OBJ_DIR):
	@ echo "${PURPLE}Making object directories${RESET}"
	mkdir -p $(OBJ_DIR)
	@ echo "${GREEN}Completed${RESET}"

$(OBJ_DIR)/%.o:$(SRC_DIR)/%.cpp | $(OBJ_DIR)
	 $(CC) $(FLAGS) $(INCLUDES) -c $< -o $@

test : $(NAME)
	@ ./$(NAME) test_input.txt > out.txt 2>&1; \
	if diff out.txt expected.txt > /dev/null; then \
		echo "$(GREEN)All tests passed!$(RESET)"; \
	else \
		echo "$(RED)Not all tests passed:$(RESET)"; \
		diff out.txt expected.txt; \
	fi
	@rm -f out.txt

clean :
	@ rm -rf $(OBJ)
	@ echo "${CYAN}Objects removed.${RESET}"

fclean : clean
	@ rm -rf $(OBJ_DIR)
	@ echo "${BLUE}Object folder removed.${RESET}"
	@ rm -f $(NAME)
	@ echo "${YELLOW}$(NAME) fcleaned!${RESET}"

re : fclean all

.PHONY: all clean fclean re

## Colours ##
RESET		:= \033[0m
RED			:= \033[1;91m
GREEN		:= \033[1;92m
YELLOW		:= \033[1;93m
BLUE		:= \033[1;94m
PURPLE		:= \033[1;95m
CYAN		:= \033[1;96m
WHITE		:= \033[1;97m
BLACK		:= \033[1;90m