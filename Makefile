NAME = container

CXX = c++

CXXFLAGS = -Wextra -Wall -Werror -g3 -O3

SRC = $(wildcard *.cpp)

OBJ = $(SRC:.cpp=.o)

all : $(NAME)

$(NAME) : $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)
clean : 
	rm -rf $(OBJ)
fclean : clean 
	rm -rf $(NAME)