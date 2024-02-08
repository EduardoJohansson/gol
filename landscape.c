#include "landscape.h"
#include <stdlib.h>
#include <time.h>

void init_landscape(int maxrow, int maxcol, char* landscape, int centeringy, int centeringx)
{   
    srand(time(NULL));
    for (int i = 0; i < maxrow; i++)
    for (int j = 0; j < maxcol; j++)
    {   
        // Centralizing
        if (i < centeringy || 
            j < centeringx ||
            i > maxrow-centeringy || 
            j > maxcol-centeringx)
            {
                landscape[j+maxcol*i] = 0;    
            } 
            else 
            {
                int alive = rand() % 9;
                if (alive > 2)
                {
                    landscape[j+maxcol*i] = 1;
                } else {
                    landscape[j+maxcol*i] = 0;
                }
            }
    }
    return;
}

void print_landscape(int maxrow, int maxcol, char* landscape)
{
    for (int i = 0; i < maxrow; i++)
    for (int j = 0; j < maxcol; j++)
    {   
        if (landscape[j+maxcol*i])
        {
            mvaddch(i, j, ACS_BLOCK | A_STANDOUT);
        } else {
            mvaddch(i, j, 126 | A_DIM);
        }
    }
    refresh();
    return;
}

char check_square(int y, int x, char* landscape, int maxrow, int maxcol)
{
    // Counting neighbours
    int live_neighbours = 0;
    for (int i = -1; i < 2; i++)
    for (int j = -1; j < 2; j++)
    {   
        if ((j == 0 && i == 0) || 
            (x+j >= maxcol) || (x+j < 0) ||
            (y+i >= maxrow) || (y+i < 0))
            {
                continue;
            }
        if (landscape[(x+j)+maxcol*(y+i)]) live_neighbours++;
    }

    // Following the Rules
    int is_alive = landscape[x+maxcol*y];
    if (is_alive)
    {
        if (live_neighbours > 3 || live_neighbours < 2) return 0;
    } else {
        if (live_neighbours != 3) return 0;
    }
    
    return 1;
}