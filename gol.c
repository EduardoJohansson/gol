#include <ncurses.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>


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

void init_landscape(int maxrow, int maxcol, char* landscape, int centering)
{
    for (int i = 0; i < maxrow; i++)
    for (int j = 0; j < maxcol; j++)
    {   
        // Centralizing
        if (i < centering || 
            j < centering ||
            i > maxrow-centering || 
            j > maxcol-centering)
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

WINDOW* help_menu(int height, int width, int starty, int startx) {
    WINDOW* help_win;
    int maxcol, maxrow;

    help_win = newwin(height, width, starty, startx);
    box(help_win, 0, 0);
    wprintw(help_win, "Here it is");
    wrefresh(help_win);
    return help_win;
}

int main(int argc, char const *argv[])
{   
    int maxcol, maxrow, centering = 20;
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(0);
    srand(time(NULL));
    getmaxyx(stdscr, maxrow, maxcol); // You do have LINES and COLS though
    char landscape[maxrow*maxcol];
    char new_landscape[maxrow*maxcol];

    init_landscape(maxrow,  maxcol, landscape, centering);
    
    char run = 1;
    // action loop
    while (1)
    {   
        int command = getch();
        if (command == 'q') break;
        if (command == 'p') run = !run;
        if (command == 'r') 
        {
            init_landscape(maxrow,  maxcol, landscape, centering);
            print_landscape(maxrow,  maxcol, landscape);
            
        }
        // Should set bounds on these TODO
        if (command == KEY_UP) centering--;
        if (command == KEY_DOWN) centering++;
        if (command == 'h') 
        {
            run = 0;
            help_menu(20,20, LINES/2-20, COLS/2-20);
        }
        
        if (run)
        {
            for (int i = 0; i < maxrow; i++)
            for (int j = 0; j < maxcol; j++)
            {   
                new_landscape[j+maxcol*i] = check_square(i, j, landscape, maxrow, maxcol);
            }
        
            print_landscape(maxrow, maxcol, new_landscape);
            memcpy((void*)landscape, (void*)new_landscape, sizeof(char)*maxcol*maxrow);
            usleep(100000);
        }
    }
    
    endwin();
    return 0;
}
