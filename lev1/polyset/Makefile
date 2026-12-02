NAME = polyset

SRC = array_bag.cpp main.cpp searchable_array_bag.cpp searchable_tree_bag.cpp set.cpp tree_bag.cpp
OBJ = ${SRC:.cpp=.o}
CC = clang++
CFLAGS = -Wall -Wextra -Werror -std=c++98
RM = rm -f

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re