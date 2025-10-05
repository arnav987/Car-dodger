#include "splashkit.h"
#include <vector>
#include <cstdlib>
#include <fstream>
#include <string>
#include <algorithm>

// Constants
constexpr int SCREEN_WIDTH = 600;
constexpr int SCREEN_HEIGHT = 800;
constexpr int ROAD_LEFT = 100;
constexpr int ROAD_RIGHT = 500;
constexpr int NUM_LANES = 4;
constexpr int NUM_TRAFFIC = 5;
constexpr int PLAYER_WIDTH = 50;
constexpr int PLAYER_HEIGHT = 100;
constexpr double PLAYER_SPEED = 7.0;
constexpr int LANE_WIDTH = (ROAD_RIGHT - ROAD_LEFT) / NUM_LANES;

// Structs
struct Car
{
    double x, y;
    double width, height;
    double speed;
    color body_color;
};

enum PowerUpType { SLOW_MOTION, SHIELD, NO_POWER };

struct PowerUp
{
    double x, y;
    double size;
    PowerUpType type;
    bool active;
};

// Function prototypes
Car create_car(double y, color c, double speed);
void draw_car(const Car &c);
bool check_collision(const Car &a, const Car &b);
void draw_road();
void draw_UI(int score, int level, const std::string &hero_name);
int load_high_score();
void save_high_score(int score);
PowerUp generate_powerup();
void draw_powerup(const PowerUp &p);
bool check_powerup_collision(const Car &player, const PowerUp &p);

int main()
{
    // Ask hero name in console before window opens
    write("Enter your hero's name: ");
    string hero_name = read_line();
    if (trim(hero_name) == "") hero_name = "Hero";

    // Open game window
    open_window("Car Dodger", SCREEN_WIDTH, SCREEN_HEIGHT);

    // Welcome splash
    clear_screen(COLOR_BLACK);
    draw_text("HURRAY!!!", COLOR_YELLOW, "arial", 50, SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 - 50);
    draw_text(hero_name + " is playing!", COLOR_GREEN, "arial", 30, SCREEN_WIDTH/2 - 120, SCREEN_HEIGHT/2);
    refresh_screen(60);
    delay(2500);

    // Player car
    Car player{SCREEN_WIDTH/2 - PLAYER_WIDTH/2, SCREEN_HEIGHT - 100,
               PLAYER_WIDTH, PLAYER_HEIGHT, PLAYER_SPEED, COLOR_RED};

    // Traffic cars
    std::vector<Car> traffic;
    for(int i = 0; i < NUM_TRAFFIC; i++)
        traffic.push_back(create_car(-rand() % SCREEN_HEIGHT, COLOR_BLUE, 5 + rand()%3));

    // Power-up
    PowerUp current_powerup {0, -100, 30, NO_POWER, false};
    bool powerup_used_in_level = false;

    int score = 0;
    int level = 1;
    int cars_passed = 0;
    bool show_level_message = false;
    int level_message_timer = 0;
    bool game_over = false;
    bool slow_motion_active = false;
    int slow_motion_duration = 0;
    bool shield_active = false;

    int high_score = load_high_score();

    while (!window_close_requested("Car Dodger") && !game_over)
    {
        process_events();

        // Player movement
        if(key_down(LEFT_KEY) && player.x > ROAD_LEFT) player.x -= player.speed;
        if(key_down(RIGHT_KEY) && player.x < ROAD_RIGHT - player.width) player.x += player.speed;
        if(key_down(UP_KEY) && player.y > 0) player.y -= player.speed;
        if(key_down(DOWN_KEY) && player.y < SCREEN_HEIGHT - player.height) player.y += player.speed;

        // Move traffic
        for(auto &c : traffic)
        {
            double actual_speed = slow_motion_active ? c.speed / 2 : c.speed;
            c.y += actual_speed;

            if(c.y > SCREEN_HEIGHT)
            {
                c.y = -c.height;
                c.x = ROAD_LEFT + (rand() % NUM_LANES) * LANE_WIDTH;
                score++;
                cars_passed++;

                // Level up
                if(cars_passed % 10 == 0)
                {
                    level++;
                    show_level_message = true;
                    level_message_timer = 120;
                    for(auto &t : traffic) t.speed += 1 + (level / 5.0);

                    // Reset power-up for new level
                    powerup_used_in_level = false;
                    current_powerup.active = false;
                    current_powerup.y = -100;
                }
            }

            if(check_collision(player, c))
            {
                if(shield_active)
                    shield_active = false;
                else
                    game_over = true;
            }
        }

        // Power-up spawning
        if(!current_powerup.active)
        {
            // Guarantee one per level
            if(!powerup_used_in_level)
            {
                current_powerup = generate_powerup();
            }
            // Additional frequent random spawn
            else if(rand() % 10 < 2) // ~20% chance per frame
            {
                current_powerup = generate_powerup();
            }
        }

        // Power-up collision
        if(current_powerup.active && check_powerup_collision(player, current_powerup))
        {
            if(current_powerup.type == SLOW_MOTION)
            {
                slow_motion_active = true;
                slow_motion_duration = 300; // frames
            }
            else if(current_powerup.type == SHIELD)
            {
                shield_active = true;
            }
            current_powerup.active = false;
            powerup_used_in_level = true;
        }

        // Slow motion countdown
        if(slow_motion_active)
        {
            slow_motion_duration--;
            if(slow_motion_duration <= 0) slow_motion_active = false;
        }

        // Draw everything
        clear_screen(COLOR_BLACK);
        draw_road();
        draw_car(player);
        for(auto &c : traffic) draw_car(c);
        if(current_powerup.active) draw_powerup(current_powerup);
        draw_UI(score, level, hero_name);

        // Level message
        if(show_level_message)
        {
            color msg_color = (level % 2 == 0) ? COLOR_BLUE : COLOR_BLACK;
            draw_text("LEVEL " + std::to_string(level),
                      msg_color,
                      "arial",
                      80,
                      SCREEN_WIDTH/2 - 150,
                      SCREEN_HEIGHT/2 - 40);
            level_message_timer--;
            if(level_message_timer <= 0) show_level_message = false;
        }

        refresh_screen(60);
    }

    // Game Over
    high_score = std::max(high_score, score);
    save_high_score(high_score);

    clear_screen(COLOR_BLACK);
    draw_text("GAME OVER", COLOR_RED, "arial", 40, SCREEN_WIDTH/2 - 80, SCREEN_HEIGHT/2 - 40);
    draw_text(hero_name + " scored " + std::to_string(score), COLOR_WHITE, "arial", 25, SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2);
    draw_text("High Score: " + std::to_string(high_score), COLOR_WHITE, "arial", 25, SCREEN_WIDTH/2 - 80, SCREEN_HEIGHT/2 + 40);
    refresh_screen(60);
    delay(4000);

    return 0;
}

// Functions
Car create_car(double y, color c, double speed)
{
    Car car;
    car.width = PLAYER_WIDTH;
    car.height = PLAYER_HEIGHT;
    car.x = ROAD_LEFT + (rand() % NUM_LANES) * LANE_WIDTH;
    car.y = y;
    car.speed = speed;
    car.body_color = c;
    return car;
}

void draw_car(const Car &c)
{
    fill_rectangle(c.body_color, c.x, c.y, c.width, c.height);
    fill_triangle(c.body_color,
                  c.x + c.width*0.2, c.y,
                  c.x + c.width*0.8, c.y,
                  c.x + c.width*0.5, c.y - c.height*0.4);
    fill_circle(COLOR_BLACK, c.x + c.width*0.2, c.y + c.height, c.width*0.2);
    fill_circle(COLOR_BLACK, c.x + c.width*0.8, c.y + c.height, c.width*0.2);
    fill_rectangle(COLOR_BLUE, c.x + c.width*0.35, c.y - c.height*0.35, c.width*0.3, c.height*0.25);
    fill_circle(COLOR_YELLOW, c.x + c.width*0.05, c.y + c.height*0.2, c.width*0.08);
    fill_circle(COLOR_YELLOW, c.x + c.width*0.95, c.y + c.height*0.2, c.width*0.08);
    fill_rectangle(COLOR_RED, c.x + c.width*0.3, c.y + c.height - 5, c.width*0.4, 5);
}

bool check_collision(const Car &a, const Car &b)
{
    return !(a.x + a.width < b.x || a.x > b.x + b.width ||
             a.y + a.height < b.y || a.y > b.y + b.height);
}

void draw_road()
{
    fill_rectangle(COLOR_GRAY, ROAD_LEFT, 0, ROAD_RIGHT - ROAD_LEFT, SCREEN_HEIGHT);
    fill_rectangle(COLOR_GREEN, 0, 0, ROAD_LEFT, SCREEN_HEIGHT);
    fill_rectangle(COLOR_GREEN, ROAD_RIGHT, 0, ROAD_LEFT, SCREEN_HEIGHT);

    for(int i = 0; i < SCREEN_HEIGHT; i += 40)
        fill_rectangle(COLOR_WHITE, SCREEN_WIDTH/2 - 5, i, 10, 20);
}

void draw_UI(int score, int level, const std::string &hero_name)
{
    draw_text("Hero: " + hero_name, COLOR_WHITE, "arial", 18, 10, 30);
    draw_text("Score: " + std::to_string(score), COLOR_WHITE, "arial", 18, 10, 10);
    draw_text("Level: " + std::to_string(level), COLOR_WHITE, "arial", 18, SCREEN_WIDTH - 100, 10);
}

int load_high_score()
{
    std::ifstream file("highscore.txt");
    int score = 0;
    if(file.is_open()) file >> score;
    return score;
}

void save_high_score(int score)
{
    std::ofstream file("highscore.txt");
    if(file.is_open()) file << score;
}

PowerUp generate_powerup()
{
    PowerUp p;
    p.x = ROAD_LEFT + rand() % (ROAD_RIGHT - ROAD_LEFT - 30);
    p.y = -30;
    p.size = 30;
    p.type = (rand()%2 == 0) ? SLOW_MOTION : SHIELD;
    p.active = true;
    return p;
}

void draw_powerup(const PowerUp &p)
{
    color c = (p.type == SLOW_MOTION) ? COLOR_CYAN : COLOR_YELLOW;
    fill_circle(c, p.x + p.size/2, p.y + p.size/2, p.size/2);
}

bool check_powerup_collision(const Car &player, const PowerUp &p)
{
    if(!p.active) return false;
    return !(player.x + player.width < p.x || player.x > p.x + p.size ||
             player.y + player.height < p.y || player.y > p.y + p.size);
}
