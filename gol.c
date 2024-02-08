#include <ncurses.h>
#include <unistd.h>
#include <string.h>
#include "landscape.h"
#include "help_win.h"


int main(int argc, char const *argv[])
{   
    int maxcol, maxrow, centeringy = 20, centeringx = 20;
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(0);
    
    getmaxyx(stdscr, maxrow, maxcol); // You do have LINES and COLS though
    char landscape[maxrow*maxcol];
    char new_landscape[maxrow*maxcol];

    init_landscape(maxrow,  maxcol, landscape, centeringy, centeringx);
    
    char run = 1;
    // action loop
    while (1)
    {   
        int command = getch();
        if (command == 'q') break;
        if (command == 'p') run = !run;
        if (command == 'r') 
        {
            init_landscape(maxrow,  maxcol, landscape, centeringy, centeringx);
            print_landscape(maxrow,  maxcol, landscape);
            
        }
        // Should set bounds on these TODO
        if (command == KEY_UP) centeringy--;
        if (command == KEY_DOWN) centeringy++;
        if (command == KEY_LEFT) centeringx++;
        if (command == KEY_RIGHT) centeringx--;
        if (command == 'h') 
        {
            run = 0;
            help_menu(LINES/2-20, COLS/2-20); // Do positioning TODO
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
