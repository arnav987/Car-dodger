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
constexpr double PLAYER_SPEED = 10.0;  // increased speed for smoother movement
constexpr int LANE_WIDTH = (ROAD_RIGHT - ROAD_LEFT) / NUM_LANES;

// Structs
struct Car
{
    double x, y;
    double width, height;
    double speed;
    color body_color;
    bool zigzag = false;     // Zigzag behavior flag
    int zigzag_dir = 1;      // 1 = moving right, -1 = moving left
};

// Function prototypes
Car create_car(double y, color c, double speed);
void draw_car(const Car &c);
bool check_collision(const Car &a, const Car &b);
void draw_road();
void draw_UI(int score, int level, int lives, int high_score, bool high_score_broken, int high_score_broken_timer, const std::string &hero_name);
int load_high_score();
void save_high_score(int score);

int main()
{
    // Ask hero name
    write("Enter your hero's name: ");
    string hero_name = read_line();
    if (trim(hero_name) == "") hero_name = "Hero";

    open_window("Car Dodger", SCREEN_WIDTH, SCREEN_HEIGHT);

    clear_screen(COLOR_BLACK);
    draw_text("HURRAY!!!", COLOR_YELLOW, "arial", 40, SCREEN_WIDTH/2 - 80, SCREEN_HEIGHT/2 - 40);
    draw_text(hero_name + " is playing!", COLOR_GREEN, "arial", 25, SCREEN_WIDTH/2 - 120, SCREEN_HEIGHT/2);
    refresh_screen(60);
    delay(2500);

    Car player{SCREEN_WIDTH/2 - PLAYER_WIDTH/2, SCREEN_HEIGHT - 100, PLAYER_WIDTH, PLAYER_HEIGHT, PLAYER_SPEED, COLOR_RED};

    std::vector<Car> traffic;
    for(int i = 0; i < NUM_TRAFFIC; i++)
        traffic.push_back(create_car(-rand() % SCREEN_HEIGHT, COLOR_BLUE, 8 + rand() % 5)); // faster cars now

    int score = 0;
    int level = 1;
    int cars_passed = 0;
    bool show_level_message = false;
    int level_message_timer = 0;
    bool game_over = false;

    int lives = 3;  // now 3 lives

    int high_score = load_high_score();
    bool high_score_broken = false;
    int high_score_broken_timer = 0;

    bool paused = false;  // Pause flag

    while (!window_close_requested("Car Dodger") && !game_over)
    {
        process_events();

        // Toggle pause when P key typed
        if (key_typed((key_code) 'p')) 


            paused = !paused;

        if (!paused)
        {
            // Player movement
            if(key_down(LEFT_KEY) && player.x > ROAD_LEFT) player.x -= player.speed;
            if(key_down(RIGHT_KEY) && player.x < ROAD_RIGHT - player.width) player.x += player.speed;
            if(key_down(UP_KEY) && player.y > 0) player.y -= player.speed;
            if(key_down(DOWN_KEY) && player.y < SCREEN_HEIGHT - player.height) player.y += player.speed;

            // Traffic movement
            for(auto &c : traffic)
            {
                c.y += c.speed;

                if (c.zigzag)
                {
                    c.x += c.zigzag_dir * 2;  // Zigzag horizontal speed

                    // Bounce back at road edges
                    if (c.x < ROAD_LEFT) c.zigzag_dir = 1;
                    if (c.x > ROAD_RIGHT - c.width) c.zigzag_dir = -1;
                }

                if(c.y > SCREEN_HEIGHT)
                {
                    c.y = -c.height;
                    c.x = ROAD_LEFT + (rand() % NUM_LANES) * LANE_WIDTH;
                    score++;
                    cars_passed++;

                    if(score > high_score)
                    {
                        high_score_broken = true;
                        high_score_broken_timer = 180; // show message for 3 seconds (60 FPS)
                    }

                    if(cars_passed % 10 == 0)
                    {
                        level++;
                        show_level_message = true;
                        level_message_timer = 120;
                        for(auto &t : traffic) t.speed += 1 + (level / 5.0);
                    }
                }

                if(check_collision(player, c))
                {
                    lives--;
                    c.y = -c.height; // reset the car after collision
                    c.x = ROAD_LEFT + (rand() % NUM_LANES) * LANE_WIDTH;

                    if(lives <= 0)
                        game_over = true;
                }
            }

            if(high_score_broken)
            {
                high_score_broken_timer--;
                if(high_score_broken_timer <= 0)
                    high_score_broken = false;
            }
        }

        clear_screen(COLOR_BLACK);
        draw_road();
        draw_car(player);
        for(auto &c : traffic) draw_car(c);
        draw_UI(score, level, lives, high_score, high_score_broken, high_score_broken_timer, hero_name);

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

        if (paused)
        {
            draw_text("PAUSED", COLOR_YELLOW, "arial", 60, SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 - 30);
        }

        refresh_screen(60);
    }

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

// ----------------- Supporting Functions -------------------

Car create_car(double y, color c, double speed)
{
    Car car;
    car.width = PLAYER_WIDTH;
    car.height = PLAYER_HEIGHT;
    car.x = ROAD_LEFT + (rand() % NUM_LANES) * LANE_WIDTH;
    car.y = y;
    car.speed = speed;
    car.body_color = c;

    // 30% chance car zigzags
    car.zigzag = (rand() % 10) < 3;
    car.zigzag_dir = (rand() % 2) == 0 ? 1 : -1;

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

void draw_UI(int score, int level, int lives, int high_score, bool high_score_broken, int high_score_broken_timer, const std::string &hero_name)
{
    draw_text("Player: " + hero_name, COLOR_WHITE, "arial", 18, 10, 10);
    draw_text("Score: " + std::to_string(score), COLOR_WHITE, "arial", 18, 10, 40);
    draw_text("Level: " + std::to_string(level), COLOR_WHITE, "arial", 18, 10, 70);
    draw_text("Lives: " + std::to_string(lives), COLOR_RED, "arial", 18, 10, 100);

    // High score on right side
    draw_text("High Score: " + std::to_string(high_score), COLOR_YELLOW, "arial", 18, SCREEN_WIDTH - 180, 10);

    // Show high score broken message if active
    if(high_score_broken && high_score_broken_timer > 0)
    {
        draw_text("HIGH SCORE BROKEN!", COLOR_ORANGE, "arial", 30, SCREEN_WIDTH/2 - 140, SCREEN_HEIGHT/4);
    }
}

// Load high score from file
int load_high_score()
{
    std::ifstream file("high_score.txt");
    int score = 0;
    if (file.is_open())
    {
        file >> score;
        file.close();
    }
    return score;
}

// Save high score to file
void save_high_score(int score)
{
    std::ofstream file("high_score.txt");
    if (file.is_open())
    {
        file << score;
        file.close();
    }
}
