#include "help_win.h"
#include <string.h>
#include <unistd.h>

char* topics[] = {
    "[P]ause",
    "[R]andomize",
    "Arrows resize",
    "Mouse alters board",
    "[H]elp",
    "[Q]uit"
};
int n_topics = sizeof(topics) / sizeof(char*);

// Determine window width based off size of largest topic-string
// Offset arg determines extra space around x axle of topics
int win_width(int offset) 
{   
    int largest_string = 0;
    for (int i = 0; i < n_topics; i++)
    {        
        if (strlen(topics[i]) > largest_string) largest_string = strlen(topics[i]);   
    }
    
    return largest_string + offset;
}

// Wrapper to create help window
// Arguments determine position
WINDOW* help_menu(int starty, int startx)
{
    WINDOW* help_win;
    int offsetx = 2, offsety = 1, topicstart=offsety+2;
    int height = offsety + n_topics + 3;
    int width = win_width(offsetx*2);

    help_win = newwin(height, width, starty, startx);
    box(help_win, 0, 0);
    mvwprintw(help_win, offsety, offsetx, "Commands");

    for (int i = 0; i < n_topics; i++)
    {
        mvwprintw(help_win, topicstart+i, offsetx, "%s", topics[i]);
    }
    
    wrefresh(help_win);
    return help_win;
}

// Leaves traces, and breaks the program. Maybe try some other time TODO
void del_help_win(int starty, int startx, WINDOW*help_win)
{   
    if (!help_win) return;
    int offsetx = 2, offsety = 1;
    int height = offsety + n_topics + 3;
    int width = win_width(offsetx*2);

    for (int i = 0; i < height; i++)
    for (int j = 0; j < width; j++)
    {
        mvwaddch(help_win, i, j, 126 | A_DIM);
        wrefresh(help_win);
        usleep(10000);
    }

    delwin(help_win);
}