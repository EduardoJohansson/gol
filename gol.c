#include <ncurses.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

int COL = 128, ROW = 64, TIME = 1280;

// - Any live cell with fewer than 2 live neighbours die
// - Any live cell with 2 or 3 live neighbors live on
// - Any live cell with more than 3 neighbours die
// - Any dead cell with exactly three live neighbours begins to live 
char check_square(int y, int x, char* landscape) {
    // Counting neighbours
    int live_neighbours = 0;
    for (int i = -1; i < 2; i++)
    for (int j = -1; j < 2; j++)
    {   
        if ((j == 0 && i == 0) || 
            (x+j > COL-1) || (x+j < 0) ||
            (y+i > ROW) || (y+i < 0))
            {
                continue;
            }
        if (landscape[(x+j)+ROW*(y+i)]) live_neighbours++;
    }
    // Do better
    int is_alive = landscape[x+ROW*y];
    if (is_alive)
    {
        if (live_neighbours > 3 || live_neighbours < 2) return 0;
    } else {
        if (live_neighbours != 3) return 0;
    }
    
    return 1;
}

int main(int argc, char const *argv[])
{   
    int maxcol, maxrow;
    srand(time(NULL));
    char landscape[ROW*COL];
    char new_landscape[ROW*COL];
    // Init landscape
    for (int i = 0; i < ROW; i++)
    for (int j = 0; j < COL; j++)
    {   
        int deadoralive = rand() % 8;
        if (deadoralive < 2)
        {
            /* code */
        landscape[j+ROW*i] = deadoralive;
        } else {
            landscape[j+ROW*i] = 0;
        }
        
        

    }
    
    initscr();
    noecho();
    // for (int t = 0; t < TIME; t++)
    while (1)
    {
        for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL+1; j++)
        {   
            new_landscape[j+ROW*i] = check_square(i, j, landscape);
        }
    
    
        getmaxyx(stdscr, maxrow, maxcol);
        // Print landscape, should be in loop
        for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
        {   
            if (new_landscape[j+ROW*i])
            {
                mvaddch(i+(maxrow-ROW)/2, j+(maxcol-COL)/2, ACS_BLOCK | A_BOLD);
            } else {
                mvaddch(i+(maxrow-ROW)/2, j+(maxcol-COL)/2, 126 | A_DIM);
            }
             
            
        }
        refresh();
        memcpy((void*)landscape, (void*)new_landscape, sizeof(char)*COL*ROW);
        usleep(100000);
    }
    
    endwin();
        
    
    return 0;
}
