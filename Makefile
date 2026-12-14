NAME = ircserv

SRCS = main.cpp \
		Server_parse.cpp \
		Server.cpp \
		Client.cpp \
		Utils1.cpp

OBJS = $(SRCS:.cpp=.o)

HEADERS = Client.hpp \
			Server.hpp \
			Utils.hpp

CC = c++

FLAGS = -Wall -Wextra -Werror -std=c++98 -g3

$(NAME): $(OBJS) $(HEADERS)
	$(CC) $(FLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CC) $(FLAGS) -c $< -o $@

all: $(NAME)

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
