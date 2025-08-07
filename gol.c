#include <ncurses.h>
#include <panel.h>
#include <unistd.h>
#include <string.h>
// #include <signal.h>
#include "landscape.h"
#include "help_win.h"

int MAXCOL, MAXROW;
char handle_input(char *run, int MAXROW, int MAXCOL, int *centeringy, int *centeringx, int *current_fom, char *landscape, PANEL* help_win);
void init_curses();
// void handle_resize(int sig);

int main(int argc, char const *argv[])
{   
    init_curses();
    // signal(SIGWINCH, handle_resize);
    getmaxyx(stdscr, MAXROW, MAXCOL); // You do have LINES and COLS though
    int centeringy = MAXROW/4, centeringx = MAXCOL/4;    
    char landscape[MAXROW*MAXCOL];
    char new_landscape[MAXROW*MAXCOL];
    init_landscape(MAXROW,  MAXCOL, landscape, centeringy, centeringx);
    // print_landscape(MAXROW, MAXCOL, landscape);
    // Start help
    PANEL* help_win = help_menu((MAXROW-15)/2, (MAXCOL-15)/2); // Would need width/height for proper pos but not important TODO
    sleep(2);
    del_help_win(help_win);

    char run = 1;
    int form = 1;
    int *curr_form = &form;
    // Hmm about these pointers
    char *r = &run;
    int *cy = &centeringy;
    int *cx = &centeringx;
    char quit = 0;
    // action loop
    while (!quit)
    {
        if (run)
        {   
            for (int i = 0; i < MAXROW; i++)
            for (int j = 0; j < MAXCOL; j++)
            {   
                new_landscape[j+MAXCOL*i] = check_square(i, j, landscape, MAXROW, MAXCOL);
            }
        
            print_landscape(MAXROW, MAXCOL, new_landscape);
            memcpy((void*)landscape, (void*)new_landscape, sizeof(char)*MAXCOL*MAXROW);
            usleep(100000);
        }
        quit = handle_input(r, MAXROW, MAXCOL, cy, cx, curr_form,landscape, help_win);
    }

    // delwin(help_win);
    endwin();
    return 0;
}

char handle_input(char *run, int MAXROW, int MAXCOL, int *centeringy, int *centeringx, int *curr_form, char *landscape, PANEL* help_win)
{   
    // Keystrokes
    int command = getch();
    if (command == 'q') return 1;
    if (command == 'p') 
    {
        *run = !*run;
        hide_panel(help_win);

    }
    if (command == 'r') 
    {
        init_landscape(MAXROW,  MAXCOL, landscape, *centeringy, *centeringx);
        print_landscape(MAXROW,  MAXCOL, landscape);
        
    }
    // if (command == 'c') init_landscape(MAXROW,  MAXCOL, landscape, *centeringy, *centeringx);
    // Should set bounds on these TODO
    if (command == KEY_UP) (*centeringy)--;
    if (command == KEY_DOWN) (*centeringy)++;
    if (command == KEY_LEFT) (*centeringx)++;
    if (command == KEY_RIGHT) (*centeringx)--;
    if (command == 'h') 
    {
        *run = 0;
        show_panel(help_win); // Do positioning TODO
        update_panels();
        doupdate();
    }
    if (command == '1') (*curr_form) = 1;
    if (command == '2') (*curr_form) = 2;

    // Mouse
    MEVENT event;
    if (command == KEY_MOUSE) 
    {
        if (getmouse(&event) == OK) {
            *run = 0;
            int mouse_y = event.y;
            int mouse_x = event.x;
            if (*curr_form == 1) // point
            {
            landscape[mouse_x + mouse_y*MAXCOL] = !landscape[mouse_x + mouse_y*MAXCOL];
            
            }
            if (*curr_form == 2) // glider
            {
                landscape[(mouse_x+1) + mouse_y*MAXCOL] = 1;
                landscape[(mouse_x+2) + (mouse_y+1)*MAXCOL] = 1;
                landscape[(mouse_x) + (mouse_y+2)*MAXCOL] = 1;
                landscape[(mouse_x+1) + (mouse_y+2)*MAXCOL] = 1;
                landscape[(mouse_x+2) + (mouse_y+2)*MAXCOL] = 1;
            }
            print_landscape(MAXROW,  MAXCOL, landscape);
        }
    }
    return 0;
}

void init_curses()
{
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    mousemask(BUTTON1_CLICKED, NULL);
    timeout(0);
    return;
}

// you need to resize the landscape arrays manually and maybe other things? TODO
// void handle_resize(int sig) 
// {
//     getmaxyx(stdscr, MAXROW, MAXCOL);
// }