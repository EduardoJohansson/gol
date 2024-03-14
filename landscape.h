#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

void init_landscape(int maxrow, int maxcol, char* landscape, int centeringx, int centeringy);
void print_landscape(int maxrow, int maxcol, char* landscape);
char check_square(int y, int x, char* landscape, int maxrow, int maxcol);