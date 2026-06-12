WARNINGS = -Wall -Wextra -Wpedantic -Wno-strict-prototypes


# FLAGS =  $(WARNINGS) -DNDEBUG -O0 -fsanitize=undefined -fsanitize=address -g
FLAGS = $(WARNINGS) -O3 -ffast-math

C_PHILS = $(wildcard src/*.c)
O_PHILS = $(patsubst src/%.c, Build/%.o, $(C_PHILS))

main : $(O_PHILS)
# 	clang $^ -fsanitize=address -fsanitize=undefined -o $@
	clang $^ -o $@

Build/%.o : src/%.c
	clang $(FLAGS) -c $< -o $@

clean:
	-rm Build/*.o
	-rm main
