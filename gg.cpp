#include "splashkit.h"
#include "utilities.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <cmath>

string read_string(string prompt)
{
    write(prompt);
    return read_line();
}

const int SCREEN_W = 800;
const int SCREEN_H = 600;
const int MAX_ROCKS = 100;
const int STARTING_LIVES = 3;
const double PLAYER_RADIUS = 25.0;
const double PLAYER_Y_OFFSET = 50.0;
const double PLAYER_SPEED = 3.0;

struct Rock
{
    double x;
    double y;
    double size;
    double speed;
    bool active;
};

struct Game
{
    Rock rocks[MAX_ROCKS];
    int rock_count;
    double player_x;
    double player_y;
    long long next_rock_time;
    int lives;
    long long score;
    std::string player_name;
};

// random integer in range
static int rand_int(int a, int b)
{
    return a + (std::rand() % (b - a + 1));
}

void init_game(Game &game, const std::string &name)
{
    game.rock_count = 0;
    for (int i = 0; i < MAX_ROCKS; ++i) game.rocks[i].active = false;
    game.player_x = SCREEN_W / 2.0;
    game.player_y = SCREEN_H - PLAYER_Y_OFFSET;
    game.next_rock_time = current_ticks() + rand_int(1000, 6000);
    game.lives = STARTING_LIVES;
    game.score = 0;
    game.player_name = name;
}

void add_rock(Game &game)
{
    int idx = -1;
    for (int i = 0; i < MAX_ROCKS; ++i)
    {
        if (!game.rocks[i].active)
        {
            idx = i;
            break;
        }
    }
    if (idx == -1) return;

    double size = (double)rand_int(20, 200);
    double x = (double)rand_int(0, SCREEN_W);
    double y = -size;
    double speed = (double)rand_int(1, 5);

    game.rocks[idx].x = x;
    game.rocks[idx].y = y;
    game.rocks[idx].size = size;
    game.rocks[idx].speed = speed;
    game.rocks[idx].active = true;
    game.rock_count++;

    game.score += 1;
    game.next_rock_time = current_ticks() + rand_int(1000, 6000);
}

void remove_rock(Game &game, int i)
{
    if (i < 0 || i >= MAX_ROCKS) return;
    if (game.rocks[i].active)
    {
        game.rocks[i].active = false;
        game.rock_count--;
    }
}

bool circle_collision(double x1, double y1, double r1,
                      double x2, double y2, double r2)
{
    double dx = x1 - x2;
    double dy = y1 - y2;
    double dist2 = dx * dx + dy * dy;
    double rsum = r1 + r2;
    return dist2 <= (rsum * rsum);
}

void update_game(Game &game)
{
    long long now = current_ticks();

    if (now >= game.next_rock_time)
    {
        add_rock(game);
    }

    for (int i = 0; i < MAX_ROCKS; ++i)
    {
        if (!game.rocks[i].active) continue;

        Rock &r = game.rocks[i];
        r.y += r.speed;

        if (circle_collision(r.x, r.y, r.size,
                             game.player_x, game.player_y, PLAYER_RADIUS))
        {
            remove_rock(game, i);
            game.lives -= 1;
            continue;
        }

        if (r.y - r.size > SCREEN_H)
        {
            game.score += (long long)r.size;
            remove_rock(game, i);
        }
    }
}

void handle_input(Game &game)
{
    if (key_down(LEFT_KEY) || key_down(A_KEY))
    {
        game.player_x -= PLAYER_SPEED;
        if (game.player_x - PLAYER_RADIUS < 0) game.player_x = PLAYER_RADIUS;
    }
    if (key_down(RIGHT_KEY) || key_down(D_KEY))
    {
        game.player_x += PLAYER_SPEED;
        if (game.player_x + PLAYER_RADIUS > SCREEN_W)
            game.player_x = SCREEN_W - PLAYER_RADIUS;
    }
}

void draw_game(Game &game)
{
    clear_screen(COLOR_WHITE);

    draw_text("Player: " + game.player_name, COLOR_BLACK, 10, 10);
    draw_text("Score: " + std::to_string(game.score), COLOR_BLACK, 10, 30);
    draw_text("Lives: " + std::to_string(game.lives), COLOR_BLACK, 10, 50);

    fill_circle(COLOR_BLUE, game.player_x, game.player_y, PLAYER_RADIUS);

    for (int i = 0; i < MAX_ROCKS; ++i)
    {
        if (!game.rocks[i].active) continue;
        Rock &r = game.rocks[i];
        fill_circle(COLOR_GRAY, r.x, r.y, r.size);
    }

    if (game.lives <= 0)
    {
        draw_text("GAME OVER - press Esc or close window to exit",
                  COLOR_RED, SCREEN_W / 2 - 200, SCREEN_H / 2);
    }

    refresh_screen(60);
}

int main()
{
    std::srand((unsigned)std::time(nullptr));

    // Use utilities to get player name
    std::string player_name = read_string("Enter your name: ");

    open_window("Rock Dodge", SCREEN_W, SCREEN_H);

    Game game;
    init_game(game, player_name);

    while (!quit_requested() && game.lives > 0)
    {
        process_events();
        handle_input(game);
        update_game(game);
        draw_game(game);
    }

    // final screen
    long long end_time = current_ticks() + 2000;
    while (!quit_requested() && current_ticks() < end_time)
    {
        process_events();
        draw_game(game);
    }

    close_window("Rock Dodge");

    // Print final score using utilities
    write_line(player_name + ", your final score was " + std::to_string(game.score));

    return 0;
}
