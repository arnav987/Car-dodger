// Rocket Shooter - full game (SplashKit C++)
// Controls:
//   LEFT / RIGHT  -> move
//   SPACE         -> shoot
//   ENTER         -> play again (on game over screen)
//   ESCAPE        -> quit immediately

#include "splashkit.h"
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Player
{
    double x, y;
    int health;
    int score;
    int fire_cooldown;   // frames until next shot
};

struct Bullet
{
    double x, y;
    double vy;           // vertical speed (negative goes up)
    bool active;
};

struct Enemy
{
    double x, y;
    double speed;
    bool active;
};

const int   SCREEN_W = 900;
const int   SCREEN_H = 700;
const int   PLAYER_W = 40;
const int   PLAYER_H = 60;
const int   ENEMY_W  = 40;
const int   ENEMY_H  = 60;
const int   FIRE_COOLDOWN_FRAMES = 10;


void draw_player_rocket(const Player &p, timer tmr)
{
    // Body
    fill_rectangle(COLOR_BLUE, p.x, p.y, PLAYER_W, PLAYER_H);

    // Nose (upwards triangle)
    fill_triangle(COLOR_WHITE,
                  p.x,               p.y,
                  p.x + PLAYER_W/2.0, p.y - 30,
                  p.x + PLAYER_W,     p.y);

    // Wings
    fill_triangle(COLOR_RED, p.x - 15, p.y + 30, p.x, p.y + 20, p.x, p.y + PLAYER_H);
    fill_triangle(COLOR_RED, p.x + PLAYER_W + 15, p.y + 30, p.x + PLAYER_W, p.y + 20, p.x + PLAYER_W, p.y + PLAYER_H);

    // Thruster flame (animated flicker when moving or recently fired)
    bool moving = key_down(LEFT_KEY) || key_down(RIGHT_KEY);
    bool firing_recently = (p.fire_cooldown > 0);
    if (moving || firing_recently)
    {
        int frames = (int)(timer_ticks(tmr) / 60); // coarse frame step
        int f = frames % 3; // 0..2

        double base_y = p.y + PLAYER_H;
        if (f == 0)
            fill_triangle(COLOR_ORANGE, p.x + 10, base_y, p.x + 20, base_y + 26, p.x + 30, base_y);
        else if (f == 1)
            fill_triangle(COLOR_YELLOW, p.x + 12, base_y, p.x + 20, base_y + 30, p.x + 28, base_y);
        else
            fill_triangle(COLOR_RED, p.x + 14, base_y, p.x + 20, base_y + 22, p.x + 26, base_y);
    }
}

void draw_enemy_rocket(const Enemy &e)
{
    if (!e.active) return;

    // Body
    fill_rectangle(COLOR_GREEN, e.x, e.y, ENEMY_W, ENEMY_H);

    // Nose (downwards triangle)
    fill_triangle(COLOR_YELLOW,
                  e.x,              e.y + ENEMY_H,
                  e.x + ENEMY_W/2.0, e.y + ENEMY_H + 30,
                  e.x + ENEMY_W,     e.y + ENEMY_H);

    // Wings
    fill_triangle(COLOR_ORANGE, e.x - 15, e.y + 30, e.x, e.y + 40, e.x, e.y);
    fill_triangle(COLOR_ORANGE, e.x + ENEMY_W + 15, e.y + 30, e.x + ENEMY_W, e.y + 40, e.x + ENEMY_W, e.y);
}

void draw_bullet(const Bullet &b)
{
    if (!b.active) return;
    fill_circle(COLOR_YELLOW, b.x, b.y, 4);
}

void update_player(Player &p)
{
    if (key_down(LEFT_KEY))  p.x -= 17;
    if (key_down(RIGHT_KEY)) p.x += 17;

    // Keep on screen
    if (p.x < 0) p.x = 0;
    if (p.x > SCREEN_W - PLAYER_W) p.x = SCREEN_W - PLAYER_W;

    if (p.fire_cooldown > 0) p.fire_cooldown--;
}

void shoot_bullet(vector<Bullet> &bullets, Player &p)
{
    if (p.fire_cooldown > 0) return; // still cooling down
    Bullet b;
    b.x = p.x + PLAYER_W/2.0;
    b.y = p.y - 12;
    b.vy = -14;
    b.active = true;
    bullets.push_back(b);
    p.fire_cooldown = FIRE_COOLDOWN_FRAMES;
}

void update_bullets(vector<Bullet> &bullets)
{
    for (Bullet &b : bullets)
    {
        if (!b.active) continue;
        b.y += b.vy;
        if (b.y < -20) b.active = false;
    }
}

void spawn_enemy(vector<Enemy> &enemies, int level)
{
    Enemy e;
    e.x = rnd(SCREEN_W - ENEMY_W);
    e.y = -ENEMY_H - 10;
    e.speed = 2.5 + rnd(level) * 0.7;     // scale with level
    e.active = true;
    enemies.push_back(e);
}

void update_enemies(vector<Enemy> &enemies, Player &p)
{
    for (Enemy &e : enemies)
    {
        if (!e.active) continue;
        e.y += e.speed;

        // If enemy reaches bottom, damage player
        if (e.y > SCREEN_H)
        {
            e.active = false;
            p.health -= 1;
        }
    }
}

bool rect_point_hit(double rx, double ry, double rw, double rh, double px, double py)
{
    return (px >= rx && px <= rx + rw && py >= ry && py <= ry + rh);
}

void check_collisions(vector<Bullet> &bullets, vector<Enemy> &enemies, Player &p)
{
    for (Bullet &b : bullets)
    {
        if (!b.active) continue;

        for (Enemy &e : enemies)
        {
            if (!e.active) continue;

            // Use a simple hitbox: enemy rocket rectangle
            if (rect_point_hit(e.x, e.y, ENEMY_W, ENEMY_H, b.x, b.y))
            {
                b.active = false;
                e.active = false;
                p.score += 10;
                break;
            }
        }
    }
}

// Remove inactive items to keep vectors small
template <typename T>
void remove_inactive(vector<T> &items)
{
    vector<T> kept;
    kept.reserve(items.size());
    for (const T &it : items)
        if (it.active) kept.push_back(it);
    items.swap(kept);
}

int main()
{
    open_window("Rocket Shooter", SCREEN_W, SCREEN_H);

    // seed random
    srand((unsigned)time(nullptr));

    // Timer for animations
    timer anim_timer = create_timer("anim_timer");
    start_timer(anim_timer);

    int previous_score = 0;
    bool quit_program = false;

    while (!quit_program && !quit_requested())
    {
        // Reset per-play variables
        Player player = { SCREEN_W/2.0 - PLAYER_W/2.0, SCREEN_H - 120.0, 3, 0, 0 };
        vector<Bullet> bullets;
        vector<Enemy>  enemies;

        int spawn_timer = 0;
        int level = 1;

        // Main play loop
        while (player.health > 0 && !quit_program && !quit_requested())
        {
            process_events();

            // Input actions
            if (key_typed(SPACE_KEY)) shoot_bullet(bullets, player);
            if (key_down(ESCAPE_KEY)) { quit_program = true; break; }

            // Updates
            update_player(player);
            update_bullets(bullets);
            update_enemies(enemies, player);
            check_collisions(bullets, enemies, player);

            // Level progression: every 150 points, increase level
            if (player.score >= level * 150) level++;

            // Spawn logic
            spawn_timer++;
            int spawn_rate = 55 - level * 3;
            if (spawn_rate < 18) spawn_rate = 18;
            if (spawn_timer > spawn_rate)
            {
                spawn_enemy(enemies, level);
                spawn_timer = 0;
            }

            // Clean-up occasionally
            if ((int)bullets.size() > 200) remove_inactive(bullets);
            if ((int)enemies.size() > 200) remove_inactive(enemies);

            // Drawing
            clear_screen(COLOR_BLACK);

            // Simple starfield background
            for (int i = 0; i < 80; ++i)
            {
                double sx = fmod(i * 111.0 + (timer_ticks(anim_timer) / 5.0), SCREEN_W);
                double sy = fmod(i * 73.0 + (timer_ticks(anim_timer) / 6.0), SCREEN_H);
                draw_pixel(COLOR_GRAY, sx, sy);
            }

            // HUD
            draw_text("Score: " + to_string(player.score), COLOR_WHITE, 15, 15);
            draw_text("Health: " + to_string(player.health), COLOR_WHITE, 15, 40);
            draw_text("Level: " + to_string(level), COLOR_WHITE, 15, 65);
            draw_text("LEFT/RIGHT to move   SPACE to shoot   ESC to quit", COLOR_SILVER, 15, SCREEN_H - 30);

            // Entities
            draw_player_rocket(player, anim_timer);
            for (const Bullet &b : bullets) draw_bullet(b);
            for (const Enemy  &e : enemies) draw_enemy_rocket(e);

            refresh_screen(60);
        }

        // store previous score
        previous_score = player.score;

        // Game over / play again screen (unless user quit)
        if (quit_program || quit_requested()) break;

        // Show game over UI
        clear_screen(COLOR_BLACK);
        draw_text("GAME OVER", COLOR_RED, SCREEN_W/2 - 120, SCREEN_H/2 - 60);
        draw_text("Final Score: " + to_string(player.score), COLOR_WHITE, SCREEN_W/2 - 110, SCREEN_H/2 - 20);
        draw_text("Previous Score: " + to_string(previous_score), COLOR_WHITE, SCREEN_W/2 - 110, SCREEN_H/2 + 10);
        draw_text("Press ENTER to Play Again, SPACE to Exit", COLOR_GRAY, SCREEN_W/2 - 210, SCREEN_H/2 + 50);
        refresh_screen();

        // Wait for player decision
        bool decided = false;
        while (!decided && !quit_program && !quit_requested())
        {
            process_events();
            if (key_typed(RETURN_KEY)) { decided = true; }   // Play again
            else if (key_typed(SPACE_KEY)) { quit_program = true; decided = true; } // Exit
            else if (key_typed(ESCAPE_KEY)) { quit_program = true; decided = true; }
            delay(10);
        }
    }

    return 0;
}
