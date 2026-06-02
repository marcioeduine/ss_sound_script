# **************************************************************************** # 
#                                                                              # 
#                                                        ::::::::   ::::::::   # 
#     main.cpp                                         :+:    :+: :+:    :+:   # 
#                                                     +:+        +:+           # 
#     By: Ser Superior <marcioeduine@gmail.com>      +#++:++#++ +#++:++#++     # 
#                                                          +#+        +#+      # 
#     Created: 2026/06/02 21:45:53 by Ser Superior #+#    #+# #+#    #+#       # 
#     Updated: 2026/06/02 21:45:53 by Ser Superior ########   ########         # 
#                                                                              # 
# **************************************************************************** # 

NAME		= ss_sound_script.a
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98 -Iincludes
HEADER		= includes/SoundScript.hpp includes/miniaudio.h includes/Sample.hpp
OBJ			= srcs/SoundScript.o srcs/Sample.o

all: $(NAME)
	@make -C samples

$(NAME): $(OBJ)
	@ar rcs $(NAME) $(OBJ)

$(OBJ): $(HEADER)

clean:
	@rm -f $(OBJ)
	@make clean -C samples

fclean: clean
	@rm -f $(NAME)
	@make fclean -C samples

re: fclean all

main: all
	$(CXX) $(CXXFLAGS) main.cpp $(NAME) && clear && ./a.out

.PHONY: main all clean fclean re
