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

NAME		= ss_samples.a
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98 -I../includes
XXD			= xxd -i
HEADER		= ../includes/SoundScript.hpp ../includes/Sample.hpp ../includes/miniaudio.h
OBJ			= sample_main.o

BIN			= sample_main

WAVS		= snare.wav kick.wav clap.wav hat.wav drum.wav open_hat.wav crash.wav rim.wav cowbell.wav conga.wav shaker.wav piano.wav bass.wav
HEADERS		= $(WAVS:.wav=.h)

all: $(NAME)

$(OBJ): $(HEADER)

$(BIN): $(OBJ) ../ss_sound_script.a
	@$(CXX) $(CXXFLAGS) $^ -o $@ -lpthread -ldl

wavs.stamp: $(BIN)
	@./$(BIN)
	@touch $@

$(WAVS): wavs.stamp

%.h: %.wav
	@$(XXD) $< > $@

$(NAME): $(HEADERS)
	@ar rcs $@ $^

clean:
	@rm -f $(OBJ) $(BIN) $(HEADERS) $(WAVS) wavs.stamp

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
