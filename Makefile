# --- Couleurs ---
GREEN       = \033[1;32m
RED         = \033[1;31m
BLUE        = \033[1;34m
YELLOW      = \033[1;33m
RESET       = \033[0m
#---------------------`

NAME = ircserv
CFLAGS = c++ -Werror -Wall -Wextra -std=c++98 -Iinclude -g3

OBJ_DIR = objs/
SRC_DIR = src/

SRC_FILES = main.cpp parsing.cpp server.cpp client.cpp server_net.cpp \
			Message.cpp Commands.cpp Commands_utils.cpp Channel.cpp

OBJS = $(addprefix $(OBJ_DIR), $(SRC_FILES:.cpp=.o))

all : $(NAME)

$(NAME) : $(OBJS)
									@printf "$(GREEN)[IRC] Linking...$(RESET)\n"
									@$(CFLAGS) $(OBJS) -o $(NAME)
									@printf "$(GREEN)[IRC] $(NAME) compilation success!$(RESET)\n\n"
									$(HEADER)

$(OBJ_DIR)%.o : $(SRC_DIR)%.cpp
									@mkdir -p $(OBJ_DIR)
									@printf "$(YELLOW)[IRC] Compiling : $< $(RESET)\n"
									@$(CFLAGS) -c $< -o $@

test:
	c++ -Wall -Wextra -Werror -std=c++98 -Iinclude src/tests/test_client.cpp src/client.cpp -o src/tests/test_client

clean :
									@rm -rf $(OBJ_DIR)
									@printf "$(RED)[IRC] Object files cleaned!$(RESET)\n"

fclean : clean
									@rm -f $(NAME)
									@rm -f src/tests/test_client
									@printf "$(RED)[IRC] Executable $(NAME) cleaned.$(RESET)\n"

re  : fclean all

.PHONY : fclean re clean test%  