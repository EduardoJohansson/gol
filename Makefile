FLAGS = -lpanel -lncurses -Wall
FILES = gol.c landscape.c help_win.c
# Yeah, you did the target confusion again
build: gol.c landscape.c
	gcc -o gol $(FILES) $(FLAGS) 