#include "help_win.h"
#include <string.h>
#include <unistd.h>
#include <panel.h>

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
PANEL* help_menu(int starty, int startx)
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
    PANEL* help_panel = new_panel(help_win);
    return help_panel;
}

// Leaves traces, and breaks the program. Maybe try some other time TODO
void del_help_win(PANEL* help_panel)
{   
    // WINDOW* help_win = panel_window(help_panel);
    // // Come to think of it, you can probably get the cols and lines directly from the window ^^ TODO
    // // Also, the animation TODO
    // int offsetx = 2, offsety = 1;
    // int height = offsety + n_topics + 3;
    // int width = win_width(offsetx*2);

    // for (int i = 0; i < height; i++)
    // for (int j = 0; j < width; j++)
    // {
    //     mvwaddch(help_win, i, j, 126 | A_DIM);
    //     wrefresh(help_win);
    //     usleep(10000);
    // }

    hide_panel(help_panel);
}