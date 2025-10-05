#include "splashkit.h"
#include <vector>
#include <cstdlib>

struct Car
{
    double x, y;
    double width, height;
    double speed;
    color col;
};

// Draw a car
void draw_car(Car &c)
{
    fill_rectangle(c.col, c.x, c.y, c.width, c.height);
}

// Collision detection
bool check_collision(Car &a, Car &b)
{
    return !(a.x + a.width < b.x || a.x > b.x + b.width ||
             a.y + a.height < b.y || a.y > b.y + b.height);
}

int main()
{
    open_window("Complex Car Racing Game", 600, 800);

    // Player car
    Car player {275, 700, 50, 100, 7, COLOR_RED};

    // Traffic cars
    std::vector<Car> traffic;
    int num_traffic = 5;
    for(int i = 0; i < num_traffic; i++)
    {
        Car c;
        c.width = 50;
        c.height = 100;
        c.x = 100 + (rand() % 4) * 100; // random lane
        c.y = - (rand() % 800);
        c.speed = 5 + rand() % 3;
        c.col = COLOR_BLUE;
        traffic.push_back(c);
    }

    int score = 0;
    int level = 1;
    int cars_passed = 0;
    bool show_level_message = false;
    double level_message_timer = 0;

    bool game_over = false;

    while (!window_close_requested("Complex Car Racing Game") && !game_over)
    {
        process_events();

        // Player controls
        if(key_down(LEFT_KEY) && player.x > 100) player.x -= player.speed;
        if(key_down(RIGHT_KEY) && player.x < 450) player.x += player.speed;
        if(key_down(UP_KEY) && player.y > 0) player.y -= player.speed;
        if(key_down(DOWN_KEY) && player.y < 700) player.y += player.speed;

        // Move traffic cars
        for(auto &c : traffic)
        {
            c.y += c.speed;
            if(c.y > 800)
            {
                c.y = -100;
                c.x = 100 + (rand() % 4) * 100;
                score++;
                cars_passed++;

                // Level up every 10 cars passed
                if(cars_passed % 10 == 0)
                {
                    level++;
                    show_level_message = true;
                    level_message_timer = 120; // show for 2 seconds
                    // Increase speed of traffic cars
                    for(auto &t : traffic)
                        t.speed += 1 + (level / 5.0);
                }
            }

            if(check_collision(player, c))
                game_over = true;
        }

        // Draw everything
        clear_screen(COLOR_BLACK);

        // Draw road
        fill_rectangle(COLOR_GRAY, 100, 0, 400, 800);

        // Draw grass
        fill_rectangle(COLOR_GREEN, 0, 0, 100, 800);
        fill_rectangle(COLOR_GREEN, 500, 0, 100, 800);

        // Draw lane lines
        for(int i = 0; i < 800; i += 40)
            fill_rectangle(COLOR_WHITE, 295, i, 10, 20);

        // Draw player and traffic
        draw_car(player);
        for(auto &c : traffic) draw_car(c);

        // Draw score and level
        draw_text("Score: " + std::to_string(score), COLOR_WHITE, 10, 10);
        draw_text("Level: " + std::to_string(level), COLOR_WHITE, 500, 10);

        // Show level-up message
        if(show_level_message)
        {
            draw_text("LEVEL " + std::to_string(level), COLOR_YELLOW, 250, 400);
            level_message_timer--;
            if(level_message_timer <= 0) show_level_message = false;
        }

        refresh_screen(60);
    }

    // Game over screen
    clear_screen(COLOR_BLACK);
    draw_text("GAME OVER! Score: " + std::to_string(score) + " Level: " + std::to_string(level), COLOR_WHITE, 100, 400);
    refresh_screen(60);
    delay(3000);

    return 0;
}
