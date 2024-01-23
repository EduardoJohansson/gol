FLAGS = -lncurses -Wall

build: gol.c
	gcc -o gol gol.c $(FLAGS) 