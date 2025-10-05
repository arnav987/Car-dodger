#include "splashkit.h"
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// ------------------- STRUCTS -------------------
struct Player
{
    double x, y;
    int health;
    int score;
};

struct Bullet
{
    double x, y;
    bool active;
};

struct Enemy
{
    double x, y;
    double speed;
    bool active;
};

// ------------------- DRAWING -------------------
void draw_player(const Player &p)
{
    // body
    fill_rectangle(COLOR_BLUE, p.x, p.y, 40, 60);

    // nose (triangle)
    fill_triangle(COLOR_WHITE,
                  p.x, p.y,
                  p.x + 20, p.y - 30,
                  p.x + 40, p.y);

    // wings
    fill_triangle(COLOR_RED, p.x - 15, p.y + 30, p.x, p.y + 20, p.x, p.y + 60);
    fill_triangle(COLOR_RED, p.x + 55, p.y + 30, p.x + 40, p.y + 20, p.x + 40, p.y + 60);

    // flame animation
  timer my_timer = create_timer("game_timer");
start_timer(my_timer);

// later in your loop:
int t = (int)(timer_ticks(my_timer) / 50) % 3;



    if (t == 0) fill_triangle(COLOR_ORANGE, p.x + 10, p.y + 60, p.x + 20, p.y + 80, p.x + 30, p.y + 60);
    if (t == 1) fill_triangle(COLOR_YELLOW, p.x + 12, p.y + 60, p.x + 20, p.y + 75, p.x + 28, p.y + 60);
    if (t == 2) fill_triangle(COLOR_RED, p.x + 15, p.y + 60, p.x + 20, p.y + 70, p.x + 25, p.y + 60);
}

void draw_bullet(const Bullet &b)
{
    if (b.active)
        fill_rectangle(COLOR_YELLOW, b.x, b.y, 5, 10);
}

void draw_enemy(const Enemy &e)
{
    if (!e.active) return;

    // body
    fill_rectangle(COLOR_GREEN, e.x, e.y, 40, 60);

    // nose (triangle pointing down)
    fill_triangle(COLOR_YELLOW,
                  e.x, e.y + 60,
                  e.x + 20, e.y + 90,
                  e.x + 40, e.y + 60);

    // wings
    fill_triangle(COLOR_ORANGE, e.x - 15, e.y + 30, e.x, e.y + 40, e.x, e.y);
    fill_triangle(COLOR_ORANGE, e.x + 55, e.y + 30, e.x + 40, e.y + 40, e.x + 40, e.y);
}

// ------------------- UPDATE -------------------
void update_player(Player &p)
{
    if (key_down(LEFT_KEY)) p.x -= 7;
    if (key_down(RIGHT_KEY)) p.x += 7;

    // keep player on screen
    if (p.x < 0) p.x = 0;
    if (p.x > screen_width() - 50) p.x = screen_width() - 50;
}

void shoot_bullet(vector<Bullet> &bullets, const Player &p)
{
    Bullet b;
    b.x = p.x + 20;
    b.y = p.y - 10;
    b.active = true;
    bullets.push_back(b);
}

void update_bullets(vector<Bullet> &bullets)
{
    for (Bullet &b : bullets)
    {
        if (b.active)
        {
            b.y -= 12;
            if (b.y < 0) b.active = false;
        }
    }
}

void update_enemies(vector<Enemy> &enemies, Player &p)
{
    for (Enemy &e : enemies)
    {
        if (e.active)
        {
            e.y += e.speed;
            if (e.y > screen_height())
            {
                e.active = false;
                p.health -= 1; // lose health if enemy passes
            }
        }
    }
}

void check_collisions(vector<Bullet> &bullets, vector<Enemy> &enemies, Player &p)
{
    for (Bullet &b : bullets)
    {
        if (!b.active) continue;
        for (Enemy &e : enemies)
        {
            if (!e.active) continue;

            if (b.x > e.x && b.x < e.x + 40 &&
                b.y > e.y && b.y < e.y + 60)
            {
                b.active = false;
                e.active = false;
                p.score += 10;
            }
        }
    }
}

void spawn_enemy(vector<Enemy> &enemies, int level)
{
    Enemy e;
    e.x = rnd(screen_width() - 40);
    e.y = 0;
    e.active = true;
    e.speed = 2 + rnd(level); // harder levels → faster enemies
    enemies.push_back(e);
}

// ------------------- MAIN GAME -------------------
int main()
{
    open_window("Rocket Shooter", 800, 600);
    srand(time(NULL));

    Player player = {375, 500, 3, 0};
    vector<Bullet> bullets;
    vector<Enemy> enemies;

    int spawn_timer = 0;
    int level = 1;

    while (not quit_requested())
    {
        process_events();

        // --- UPDATE ---
        update_player(player);
        update_bullets(bullets);
        update_enemies(enemies, player);
        check_collisions(bullets, enemies, player);

        if (key_typed(SPACE_KEY)) shoot_bullet(bullets, player);

        // spawn enemies
        spawn_timer++;
        if (spawn_timer > 50 - level * 3)
        {
            spawn_enemy(enemies, level);
            spawn_timer = 0;
        }

        // level up every 100 points
        if (player.score > level * 100) level++;

        // --- DRAW ---
        clear_screen(COLOR_BLACK);
        draw_player(player);
        for (Bullet &b : bullets) draw_bullet(b);
        for (Enemy &e : enemies) draw_enemy(e);

        draw_text("Score: " + to_string(player.score), COLOR_WHITE, 10, 10);
        draw_text("Health: " + to_string(player.health), COLOR_WHITE, 10, 30);
        draw_text("Level: " + to_string(level), COLOR_WHITE, 10, 50);

        refresh_screen(60);

        // game over
        if (player.health <= 0)
        {
            clear_screen(COLOR_BLACK);
            draw_text("GAME OVER", COLOR_RED, 320, 250);
            draw_text("Final Score: " + to_string(player.score), COLOR_WHITE, 310, 280);
            draw_text("Press any key to exit...", COLOR_GRAY, 300, 320);
            refresh_screen();

            // wait until key is pressed
            while (!quit_requested() && !key_typed(SPACE_KEY))
            {
                process_events();
                delay(10);
            }

            break;
        }
    }

    return 0;
}
