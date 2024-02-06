#include "help_win.h"
#include <string.h>

char* topics[] = {
    "[Q]uit",
    "[P]ause",
    "[R]andomize",
    "Arrow keys",
    "[H]elp"
};
int n_topics = sizeof(topics) / sizeof(char*);

int win_width(int offset) 
{   
    int largest_string = 0;
    for (int i = 0; i < n_topics; i++)
    {        
        if (strlen(topics[i]) > largest_string) largest_string = strlen(topics[i]);   
    }
    
    return largest_string + offset;
}

WINDOW* help_menu(int starty, int startx)
{
    WINDOW* help_win;
    int offsetx = 2, offsety = 1, topicstart=offsety+2;
    int height = offsety + n_topics + 3;
    int width = win_width(offsetx*2);

    help_win = newwin(height, width, starty, startx);
    box(help_win, 0, 0);
    mvwprintw(help_win, offsety, offsetx, "Help");

    for (int i = 0; i < n_topics; i++)
    {
        mvwprintw(help_win, topicstart+i, offsetx, "%s", topics[i]);
    }
    
    wrefresh(help_win);
    return help_win;
}