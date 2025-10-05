#include "splashkit.h"
using namespace std;



int read_integer(string prompt)
{
    string input = "";
    write(prompt);
    input = read_line();
    while (!is_integer(input))
    {
        write_line("Please enter a whole number");
        write(prompt);
        input = read_line();
    }
    return stoi(input);
}

// Drawing a green health bar showing how many targets are left
void draw_health_bar(int remaining, int total)
{
    int bar_width = 300;
    int bar_height = 30;
    int x = 250, y = 20;

    // background of bar
    fill_rectangle(COLOR_GRAY, x, y, bar_width, bar_height);

    // filled part of bar
    double percent = (double)remaining / total;
    fill_rectangle(COLOR_GREEN, x, y, bar_width * percent, bar_height);

    // border of bar
    draw_rectangle(COLOR_BLACK, x, y, bar_width, bar_height);
}

// random x position afte tapping
int random_x()
{
    return rnd(50, 750);
}

// random y posirion after tapping
int random_y()
{
    return rnd(100, 550);
}

// To check if mouse clicked in the circle or out of it
bool target_clicked(int target_x, int target_y, int radius)
{
    int mx = mouse_x();
    int my = mouse_y();

    int dx = mx - target_x;
    int dy = my - target_y;
    double distance = sqrt(dx*dx + dy*dy);

    return distance <= radius;
}


void play_game(int target_score)
{
    int remaining = target_score;

    int target_x = random_x();
    int target_y = random_y();
    int radius = 30;

    while (remaining > 0)
    {
        process_events();
        clear_screen(COLOR_WHITE);

        
        draw_text("Click " + to_string(target_score) + " targets to win!", COLOR_BLACK, 200, 60);
        draw_text("Targets Remaining: " + to_string(remaining), COLOR_BLACK, 10, 10);
        draw_health_bar(remaining, target_score);

        
        fill_circle(COLOR_RED, target_x, target_y, radius);

        
        if (mouse_clicked(LEFT_BUTTON))
        {
            if (target_clicked(target_x, target_y, radius))
            {
                remaining--;
                target_x = random_x();
                target_y = random_y();
            }
        }

        refresh_screen(60);
    }

   
    clear_screen(COLOR_WHITE);
    draw_text("Well done! You hit all the targets!", COLOR_GREEN, 200, 300);
    refresh_screen();
    delay(3000);
}


int main()
{
    write_line("Welcome to Target Click!");

    // Ask question in terminal FIRST
    int target_score = read_integer("What is your target score: ");

    // Then open window
    open_window("Target Click Game", 800, 600);

    play_game(target_score);

    return 0;
}
