#ifndef GAME_HPP
#define GAME_HPP

// Whole file coded by Ian

#include <stdio.h>
#include <math.h>

#include "FEHLCD.h" // Drawing to screen
#include "FEHImages.h" // Drawing background

#include "player.hpp"

#ifndef GAME_SCREEN_WIDTH
#define GAME_SCREEN_WIDTH 320
#endif

#ifndef GAME_SCREEN_HEIGHT
#define GAME_SCREEN_HEIGHT 240
#endif

#ifndef GAME_CENTER_X
#define GAME_CENTER_X 160 // (320 / 2)
#endif

#ifndef GAME_CENTER_Y
#define GAME_CENTER_Y 120 // (240 / 2)
#endif

#define CENTER_POS_X(width) ((GAME_SCREEN_WIDTH / 2) - (width / 2)) // Returns the X coordinate for a width 
#define CENTER_POS_Y(height) ((GAME_SCREEN_HEIGHT / 2) - (height / 2))

typedef enum {
    Menu,
    Playing,
    Paused,
} GameState;

typedef enum {
    MainMenu,
    LevelSelect,
    Stats,
    Instructions,
    Credits,
} GameMenuState;

class Game {
private:
    FEHImage BG_image;
    PlayerStats player_stats;
public:
    Game();
    Game(unsigned int);

    GameState state;
    GameMenuState menu_state;
    unsigned int BG;
    unsigned int width;
    unsigned int height;

    int level_to_load;
    bool should_return_to_game;

    void drawMenu();
    void handleMenuActions(float, float, bool);

    void drawPauseMenu();
    void handlePauseMenuActions(float, float, bool);

    void updatePlayerStats(PlayerStats);
};

Game game = Game();

// Game constructors
Game::Game() {
    state = Menu;
    menu_state = MainMenu;
    BG = 0x000000;

    BG_image.Open("./Images/Title_BG.png");

    width = 320;
    height = 240;

    level_to_load = -1;
    should_return_to_game = false;
    player_stats = { 0, 0, 0.0, 1,{ false } };
}

Game::Game(unsigned int BG) {
    state = Menu;
    menu_state = MainMenu;
    BG = BG;

    BG_image.Open("./Images/Title_BG.png");

    width = 320;
    height = 240;

    level_to_load = -1;
    player_stats = { 0, 0, 0.0, 1,{ false } };
}

// Draw the main menu
void Game::drawMenu() {
    if (this->state != Menu) return;

    const int button_width = 160;
    const int button_height = 20;
    const int BUTTON_SPACING = GAME_SCREEN_HEIGHT / 6; // 40

    // Draw Background
    this->BG_image.Draw(0, 0);

    if (this->menu_state == MainMenu) {
        // Play
        LCD.SetFontColor(0x00ff00);
        LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING, button_width, button_height);
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Play", CENTER_POS_X(button_width), BUTTON_SPACING);

        // Stats
        LCD.SetFontColor(0x00ff00);
        LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 2, button_width, button_height);
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("View Stats", CENTER_POS_X(button_width), BUTTON_SPACING * 2);

        // Instructions
        LCD.SetFontColor(0x00ff00);
        LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 3, button_width, button_height);
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Instructions", CENTER_POS_X(button_width), BUTTON_SPACING * 3);

        // Credits
        LCD.SetFontColor(0x00ff00);
        LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 4, button_width, button_height);
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Credits", CENTER_POS_X(button_width), BUTTON_SPACING * 4);
    } else if (this->menu_state == LevelSelect) {
        // Levels
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Select a Level", 0, 0);

        // Total levels: 12
        const int levels_across = 6;
        const int levels_down = 2;

        const int level_button_width = GAME_SCREEN_WIDTH / (levels_across + 2);
        const int level_button_height = 30;
        const int level_button_radius = level_button_height / 2;

        for (int i = 0; i < levels_down; ++i) {
            for (int j = 0; j < levels_across; ++j) {
                int pos_x = (level_button_width) * (j + 1) + (level_button_width / 2);
                int pos_y = (60) + (level_button_height * i * 2) + (level_button_height / 2);

                int level_num = (levels_across * i) + (j + 1);
                char level_num_print[3];
                if (level_num < 10) {
                    level_num_print[0] = '0';
                    level_num_print[1] = level_num + '0';
                    level_num_print[2] = '\0';
                } else {
                    level_num_print[0] = (level_num / 10) + '0';
                    level_num_print[1] = (level_num % 10) + '0';
                    level_num_print[2] = '\0';

                    // printf("%c, %c\n", level_num_print[0], level_num_print[1]);
                }

                if (level_num <= player.stats.levels_unlocked) {
                    LCD.SetFontColor(0x00ff00);
                } else {
                    LCD.SetFontColor(0xaaaaaa);
                }
                LCD.FillCircle(pos_x, pos_y, level_button_radius);
                LCD.SetFontColor(0x006400);
                LCD.WriteAt(level_num_print, pos_x - (level_button_width / 2) + 8, pos_y - (level_button_height / 2) + 6);
            }
        }

        // Back Button
        LCD.SetFontColor(0x00ff00);
        LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 5, button_width, button_height);
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Back", CENTER_POS_X(button_width), BUTTON_SPACING * 5);
    } else if (this->menu_state == Stats) {
        // Stats
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Stats", 0, 0);

        LCD.SetFontScale(0.5);
        LCD.WriteRC("Times died: ", 2, 0);
        LCD.WriteRC(this->player_stats.times_died, 2, 17);
        LCD.WriteRC("Times jumped: ", 3, 0);
        LCD.WriteRC(this->player_stats.times_jumped, 3, 17);
        LCD.WriteRC("Time played (s): ", 4, 0);
        LCD.WriteRC(this->player_stats.time_played, 4, 17);
        LCD.WriteRC("Levels Unlocked: ", 5, 0);
        LCD.WriteRC(this->player_stats.levels_unlocked, 5, 17);
        LCD.WriteRC("/ 12", 5, 19);
        LCD.SetFontScale(1.0);

        // Back Button
        LCD.SetFontColor(0x00ff00);
        LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 5, button_width, button_height);
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Back", CENTER_POS_X(button_width), BUTTON_SPACING * 5);
    } else if (this->menu_state == Instructions) {
        // Instructions
        LCD.SetFontColor(0xffffff);
        LCD.FillRectangle(0, 0, GAME_SCREEN_WIDTH, 192);

        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Instructions: ", 0, 0);

        LCD.SetFontColor(0x006400);
        LCD.SetFontScale(0.5);
        LCD.WriteAt("WASD or Arrows to Move", 0, 20);
        LCD.WriteAt("W/Space is Jump", 0, 30);
        LCD.WriteAt("S helps you Fall Faster", 0, 40);
        LCD.WriteAt("Shift/Ctrl to Dash", 0, 50);

        LCD.WriteAt("Spikes kill you", 0, 70);
        LCD.WriteAt("Trash slows you", 0, 80);
        LCD.WriteAt("You fall through the polluted puddles", 0, 90);
        LCD.WriteAt("Try to get to the next level (the star)", 0, 100);

        LCD.WriteAt("You CANNOT walk through 2 block high gaps", 0, 120);
        LCD.WriteAt("(So dont even try it buster)", 0, 130);
        LCD.WriteAt("You cannot jump while inside of puddles", 0, 140);
        LCD.WriteAt("Note: Even if any part of your body is in the puddle,", 0, 150);
        LCD.WriteAt("then you won't be able to jump", 0, 160);

        LCD.WriteAt("The goal is to \"Climb\" the mountain", 0, 170);
        LCD.WriteAt("And to evade trash, spikes, and polluted puddles", 0, 180);

        LCD.SetFontScale(1.0);

        // Back Button
        LCD.SetFontColor(0x00ff00);
        LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 5, button_width, button_height);
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Back", CENTER_POS_X(button_width), BUTTON_SPACING * 5);
    } else if (this->menu_state == Credits) {
        // Credits
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Made by:", 0, 0);
        LCD.SetFontScale(0.5);
        LCD.WriteAt("Ian Bosinski and Ryan Willike", 0, 20);
        LCD.SetFontScale(1.0);

        // Back Button
        LCD.SetFontColor(0x00ff00);
        LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 5, button_width, button_height);
        LCD.SetFontColor(0x006400);
        LCD.WriteAt("Back", CENTER_POS_X(button_width), BUTTON_SPACING * 5);
    }
}

// Detect and handle clicks on the menu accordingly
void Game::handleMenuActions(float mouse_x, float mouse_y, bool is_mouse_down) {
    // Handle button clicks on the menus
    if (this->state != Menu) return;

    if (is_mouse_down) {
        const int button_width = 160;
        const int button_height = 20;
        const int BUTTON_SPACING = GAME_SCREEN_HEIGHT / 6; // 40

        const int min_button_x = CENTER_POS_X(button_width);
        const int max_button_x = CENTER_POS_X(button_width) + button_width;

        if (this->menu_state == MainMenu) {
            if (mouse_x >= min_button_x && mouse_y <= max_button_x) {
                // Detect clicks for:
                if (mouse_y >= BUTTON_SPACING && mouse_y <= BUTTON_SPACING + button_height) {
                    // Play Button
                    this->menu_state = LevelSelect;
                } else if (mouse_y >= BUTTON_SPACING * 2 && mouse_y <= BUTTON_SPACING * 2 + button_height) {
                    // Stats
                    this->menu_state = Stats;
                } else if (mouse_y >= BUTTON_SPACING * 3 && mouse_y <= BUTTON_SPACING * 3 + button_height) {
                    // Instructions
                    this->menu_state = Instructions;
                } else if (mouse_y >= BUTTON_SPACING * 4 && mouse_y <= BUTTON_SPACING * 4 + button_height) {
                    // Credits
                    this->menu_state = Credits;
                }
            }
        } else if (this->menu_state == LevelSelect) {
            if (mouse_x >= min_button_x && mouse_y <= max_button_x) {
                // Back button
                if (mouse_y >= BUTTON_SPACING * 5 && mouse_y <= BUTTON_SPACING * 5 + button_height) {
                    this->menu_state = MainMenu;
                }
            }

            const int levels_across = 6;
            const int levels_down = 2;

            const int level_button_width = GAME_SCREEN_WIDTH / (levels_across + 2);
            const int level_button_height = 30;
            const int level_button_radius = level_button_height / 2;

            // Detect which level is being clicked
            const int min_button_x_pos = level_button_width + level_button_radius / 4;
            const int max_button_x_pos = level_button_width * 7 - level_button_radius / 4;

            const int min_button_y_pos = (60);
            const int max_button_y_pos = (60) + (3 * level_button_height);

            // Skip out of bounds
            if (mouse_x < min_button_x_pos || mouse_x > max_button_x_pos) return;
            if (mouse_y < min_button_y_pos || mouse_y > max_button_y_pos) return;

            float exact_button_num_x = (mouse_x - (level_button_width)) / level_button_width;
            float remainder_x = fmodf(exact_button_num_x, 1.0);
            // Skip middle part between buttons
            if (remainder_x < 0.125f || remainder_x > 0.9f) return;
            int button_num_x = exact_button_num_x + 1;

            float exact_button_num_y = (mouse_y - 60 - (level_button_height / 2)) / (2 * level_button_height) + 0.25f;
            int button_num_y = 0;
            if (exact_button_num_y >= 0.0f && exact_button_num_y < 0.5f) {
                button_num_y = 1;
            } else if (exact_button_num_y >= 1.0f && exact_button_num_y <= 1.5f) {
                button_num_y = 2;
            } else {
                return;
            }

            int button_num = button_num_x + (levels_across * (button_num_y - 1));

            if (button_num <= player.stats.levels_unlocked) {
                this->level_to_load = button_num;
                this->state = Playing;
            }

            // printf("Button num: %d\n", button_num);
        } else if (this->menu_state == Stats) {
            if (mouse_x >= min_button_x && mouse_y <= max_button_x) {
                // Back button
                if (mouse_y >= BUTTON_SPACING * 5 && mouse_y <= BUTTON_SPACING * 5 + button_height) {
                    this->menu_state = MainMenu;
                }
            }
        } else if (this->menu_state == Instructions) {
            if (mouse_x >= min_button_x && mouse_y <= max_button_x) {
                // Back button
                if (mouse_y >= BUTTON_SPACING * 5 && mouse_y <= BUTTON_SPACING * 5 + button_height) {
                    this->menu_state = MainMenu;
                }
            }
        } else if (this->menu_state == Credits) {
            if (mouse_x >= min_button_x && mouse_y <= max_button_x) {
                // Back button
                if (mouse_y >= BUTTON_SPACING * 5 && mouse_y <= BUTTON_SPACING * 5 + button_height) {
                    this->menu_state = MainMenu;
                }
            }
        }
    }
}

// Draw the pause menu
void Game::drawPauseMenu() {
    if (this->state != Paused) return;

    const int pause_menu_width = 240;
    const int pause_menu_height = 180;

    const int button_width = 160;
    const int button_height = 20;
    const int BUTTON_SPACING = GAME_SCREEN_HEIGHT / 6; // 40

    // Draw pause menu rectange
    LCD.SetFontColor(0x006400);
    LCD.FillRectangle(CENTER_POS_X(pause_menu_width), CENTER_POS_Y(pause_menu_height) - 10, pause_menu_width, pause_menu_height);

    // Resume button
    LCD.SetFontColor(0x00ff00);
    LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING, button_width, button_height);
    LCD.SetFontColor(0x006400);
    LCD.WriteAt("Resume", CENTER_POS_X(button_width), BUTTON_SPACING);

    // Stats
    LCD.SetFontColor(0x00ff00);
    LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 2, button_width, button_height);
    LCD.SetFontColor(0x006400);
    LCD.WriteAt("View Stats", CENTER_POS_X(button_width), BUTTON_SPACING * 2);

    // Stats
    LCD.SetFontColor(0x00ff00);
    LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 3, button_width, button_height);
    LCD.SetFontColor(0x006400);
    LCD.WriteAt("Defenestrate", CENTER_POS_X(button_width), BUTTON_SPACING * 3);

    // Main Menu
    LCD.SetFontColor(0x00ff00);
    LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 4, button_width, button_height);
    LCD.SetFontColor(0x006400);
    LCD.WriteAt("Main Menu", CENTER_POS_X(button_width), BUTTON_SPACING * 4);
}

// Detect and handle clicks on the pause menu
void Game::handlePauseMenuActions(float mouse_x, float mouse_y, bool is_mouse_down) {
    if (this->state != Paused) return;

    if (is_mouse_down) {
        const int button_width = 160;
        const int button_height = 20;
        const int BUTTON_SPACING = GAME_SCREEN_HEIGHT / 6; // 40

        const int min_button_x = CENTER_POS_X(button_width);
        const int max_button_x = CENTER_POS_X(button_width) + button_width;

        if (mouse_x >= min_button_x && mouse_y <= max_button_x) {
            if (mouse_y >= BUTTON_SPACING && mouse_y <= BUTTON_SPACING + button_height) {
                // Resume
                this->state = Playing;
            } else if (mouse_y >= BUTTON_SPACING * 2 && mouse_y <= BUTTON_SPACING * 2 + button_height) {
                // Stats
                this->menu_state = Stats;
                this->state = Menu;
            } else if (mouse_y >= BUTTON_SPACING * 3 && mouse_y <= BUTTON_SPACING * 3 + button_height) {
                // Defenestrate

                // Crash program :p
                int* jumpoffabridge = NULL;
                *jumpoffabridge = 0;
            } else if (mouse_y >= BUTTON_SPACING * 4 && mouse_y <= BUTTON_SPACING * 4 + button_height) {
                // Main Menu
                this->menu_state = MainMenu;
                this->state = Menu;
            }
        }
    }
    this->drawMenu();

    // Wait for mouse to unclick
    int click_x, click_y;
    while (LCD.Touch(&click_x, &click_y));
}

// Player stats stuff Ian
void Game::updatePlayerStats(PlayerStats stats) {
    // Copy the player stats so we can draw the stats menu with ease
    this->player_stats.times_died = stats.times_died;
    this->player_stats.times_jumped = stats.times_jumped;
    this->player_stats.time_played = stats.time_played;
    this->player_stats.levels_unlocked = stats.levels_unlocked;
}

#endif  // GAME_HPP