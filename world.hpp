#ifndef WORLD_HPP
#define WORLD_HPP

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string>
#include <math.h>

#include "Player.hpp" // Getting player position for offsetting the drawing of blocks
#include "FEHLCD.h" // Drawing
#include "FEHImages.h"
#include "game.hpp"

#ifndef GAME_SCREEN_WIDTH
#define GAME_SCREEN_WIDTH 320
#endif

#ifndef GAME_SCREEN_HEIGHT
#define GAME_SCREEN_HEIGHT 240
#endif

#ifndef NUM_LEVELS
#define NUM_LEVELS 12
#endif

class World {
private:
    // Coded by Ian
    char** level_dat;
    // We want levels[y][x];
    unsigned int level_x_size;
    unsigned int level_y_size;

    int level_num_copy;
    // Coded by Ryan
    const char* level_paths[NUM_LEVELS] = { // array of all level image paths
        "./Images/level_01.png",
        "./Images/level_02.png",
        "./Images/level_03.png",
        "./Images/level_04.png",
        "./Images/level_05.png",
        "./Images/level_06.png",
        "./Images/level_07.png",
        "./Images/level_08.png",
        "./Images/level_09.png",
        "./Images/level_10.png",
        "./Images/level_11.png",
        "./Images/level_12.png"
    };

    FEHImage level_backgrounds[NUM_LEVELS];


    // Remember:
    // names[10][20] has 10 names -- each name has 20 characters

    // Coded by Ian
    FEHImage ground;
    FEHImage platform;
    FEHImage platform_snowy;
    FEHImage spike;
    FEHImage puddle;
    FEHImage trash;
    FEHImage next_level;

    void freeLevelMem();
public:
    World();
    ~World();
    void loadLevel(unsigned int);
    void draw();
};

World world = World();

// Coded by Ian and Ryan
World::World() {
    level_dat = NULL;
    level_x_size = 0;
    level_y_size = 0;
    //load all backgrounds? maybe switch to only one if performance issues.
    for (int i = 0;i < NUM_LEVELS;i++) {
        level_backgrounds[i].Open(level_paths[i]);
    }

    // Open starter images  
    ground.Open("./Images/ground.png");
    platform.Open("./Images/platform.png");
    platform_snowy.Open("./Images/platform_snowy.png");
    spike.Open("./Images/spike.png");
    puddle.Open("./Images/puddle.png");
    trash.Open("./Images/trash.png");
    next_level.Open("./Images/star.png");
}

// Coded by Ian
World::~World() {
    this->freeLevelMem();;
}

// Coded by Ian
void World::freeLevelMem() {
    if (this->level_dat == NULL) return;

    for (unsigned int i = 0; i < level_y_size; ++i) {
        if (this->level_dat[i] == NULL) continue;

        free(this->level_dat[i]);
        this->level_dat[i] = NULL;
    }

    this->level_x_size = 0;
    this->level_y_size = 0;

    free(this->level_dat);
    this->level_dat = NULL;
}

// Coded by Ian
// Note when loading levels, the width of the level depends on the number of characters in the first line
void World::loadLevel(unsigned int level_num) {
    // Clamp
    level_num_copy = level_num;
    if (level_num < 1) level_num = 1;
    if (level_num > 12) level_num = 12;

    std::string file_path = "./Levels/lvl" + std::to_string(level_num) + ".txt";
    FILE* file = fopen(file_path.c_str(), "r");

    if (file == NULL) {
        printf("Error: In function World::load_level: Unable to upen file %s\n", file_path.c_str());
        return;
    }

    // Load the file
    const uint32_t bytes_amount = 1024 * 512;
    char* file_data = (char*)malloc(sizeof(char) * bytes_amount); // 512kb
    if (file_data == NULL) {
        printf("Error: In function World::load_level: Unable to allocate memory for file_data\n");
        return;
    }

    int c;
    uint32_t i = 0;
    while ((c = getc(file)) != EOF) {
        if (c == '\r') continue; // Skip the nasty carraige return letter

        if (i == bytes_amount - 1) {
            ++i;
            break;
        }
        file_data[i] = (char)c;
        ++i;
    }
    file_data[i] = '\0'; // Marker of the end

    // Free the old mem if needed
    this->freeLevelMem();

    // Calculate the width and height of the level in the file
    // We want to calculate the width of the "ground" aka the bottom line of chars
    uint32_t last_index_update = 0;
    uint32_t index_end = 0;
    for (uint32_t i = 0; i < bytes_amount; ++i) {
        if (file_data[i] == '\n') {
            ++this->level_y_size;
            last_index_update = i;
        } else if (file_data[i] == '\0') {
            index_end = i;
            // printf("Found end of file at i = %d\n", i);
            break;
        }
    }
    ++this->level_y_size; // Because no newline character at the end
    // Now we scan for the width of the bottom line
    this->level_x_size = index_end - (last_index_update + 1);

    printf("Level size x: %u\n", this->level_x_size);
    printf("Level size y: %u\n", this->level_y_size);

    // Allocate the level data
    this->level_dat = (char**)malloc(sizeof(char*) * this->level_y_size);
    if (this->level_dat == NULL) {
        printf("Error: In function World::load_level: Unable to allocate memory for level_dat\n");
        free(file_data);
        return;
    }
    for (unsigned int i = 0; i < this->level_y_size; ++i) {
        this->level_dat[i] = (char*)malloc(sizeof(char) * this->level_x_size);
        if (this->level_dat[i] == NULL) {
            printf("Error: In function World::load_level: Unable to allocate memory for level_dat[%d]\n", i);
            free(file_data);
            this->freeLevelMem();
            return;
        }
    }

    // Copy the level data
    // This is all good
    unsigned int level_dat_x = 0;
    unsigned int level_dat_y = 0;
    for (uint32_t j = 0; j < index_end; ++j) {
        if (file_data[j] == '\n') {
            if (level_dat_x < this->level_x_size) {
                while (level_dat_x < this->level_x_size) {
                    this->level_dat[level_dat_y][level_dat_x] = ' ';
                    ++level_dat_x;
                }
            }
            ++level_dat_y;
            level_dat_x = 0;
            continue;
        }
        this->level_dat[level_dat_y][level_dat_x] = file_data[j];
        ++level_dat_x;
    }

    // printf("Printing level:\n");
    // for (unsigned int y = 0; y < this->level_y_size; ++y) {
    //     for (unsigned int x = 0; x < this->level_x_size; ++x) {
    //         printf("%c, ", this->level_dat[y][x]);
    //     }
    //     printf("\n");
    // }

    // Free the allocated memory
    free(file_data);
}

// The rest is coded by Ian
typedef enum {
    Ground,
    Platform,
    Spike,
    Puddle,
    Trash,
    NextLevel,
} BlockType;

BlockType asciiToBlock(char letter) {
    switch (letter) {
    case '#':
        return Ground;
        break;
    case 'X':
        return Platform;
        break;
    case '^':
        return Spike;
        break;
    case 'P':
        return Puddle;
        break;
    case 'T':
        return Trash;
        break;
    case 'N':
        return NextLevel;
        break;
    }
}

// https://dev.to/pratyush_mohanty_6b8f2749/the-math-behind-bounding-box-collision-detection-aabb-vs-obbseparate-axis-theorem-1gdn
bool isColliding(float min_x1, float max_x1, float min_y1, float max_y1, float min_x2, float max_x2, float min_y2, float max_y2) {
    // # --------- X+
    // |
    // |
    // |
    // Y+
    return ((min_x1 <= max_x2 && max_x1 >= min_x2) && (min_y1 <= max_y2 && max_y1 >= min_y2));
    // return ((min_x1 <= max_x2 && max_x1 >= min_x2) && (min_y2 <= max_y1 && max_y2 <= min_y1));
}

#define BLOCK_SIZE_X 20 // 32 across
#define BLOCK_SIZE_Y 20 // 24 up

// Coded by Ian
void World::draw() {
    level_backgrounds[level_num_copy - 1].Draw(0, 0);

    if (this->level_dat == NULL) {
        printf("Error: In function World::draw: level data not loaded\n");
        return;
    }

    player.is_on_ground = false; // Then detect if the player is touching a block
    player.is_on_wall = false;
    player.environmental_speed_modifier_x = 1.0f;
    player.environmental_speed_modifier_y = 1.0f;
    player.should_fall_through_puddle = false;

    for (unsigned int i = 0; i < this->level_y_size; ++i) {
        for (unsigned int j = 0; j < this->level_x_size; ++j) {

            // Get absolute position
            const int block_x = j * BLOCK_SIZE_X;
            const int block_y = (GAME_SCREEN_HEIGHT - BLOCK_SIZE_Y) - ((this->level_y_size - i - 1) * BLOCK_SIZE_Y);

            // Start from bottom then build up
            int place_block_x = block_x - player.offset_x;
            int place_block_y = block_y + player.offset_y;

            int draw_width = BLOCK_SIZE_X;
            int draw_height = BLOCK_SIZE_Y;

            // Is the clipping > or < 0
            int clip_x_info = 0;
            int clip_y_info = 0;

            // Clip x
            if (place_block_x + BLOCK_SIZE_X > GAME_SCREEN_WIDTH) {
                if (GAME_SCREEN_WIDTH - place_block_x > 0) {
                    draw_width = GAME_SCREEN_WIDTH - place_block_x;
                    clip_x_info = 1;
                } else {
                    continue; // Skip; Off screen
                }
            } else if (place_block_x < 0) {
                if (place_block_x + BLOCK_SIZE_X > 0) {
                    draw_width = place_block_x + BLOCK_SIZE_X;
                    place_block_x = 0; // Have to move the start draw spot too
                    clip_x_info = -1;
                } else {
                    continue; // Skip; Off screen
                }
            }

            // Clip Y
            if (place_block_y + BLOCK_SIZE_Y > GAME_SCREEN_HEIGHT) {
                if (GAME_SCREEN_HEIGHT - place_block_y > 0) {
                    draw_height = GAME_SCREEN_HEIGHT - place_block_y;
                    clip_y_info = 1;
                } else {
                    continue; // Skip; Off Screen
                }
            } else if (place_block_y < 0) {
                if (place_block_y + BLOCK_SIZE_Y > 0) {
                    draw_height = place_block_y + BLOCK_SIZE_Y;
                    place_block_y = 0; // Have to move the start draw spot too
                    clip_y_info = -1;
                } else {
                    continue; // Skip; Off screen
                }
            }


            const BlockType block = asciiToBlock(this->level_dat[i][j]);
            const float min_player_x = player.pos_x + 5.0f;
            const float max_player_x = player.pos_x + player.width - 5.0f;
            const float min_player_y = player.pos_y - player.height; // Head pos -- has LESS y value than the feet
            const float max_player_y = player.pos_y; // Feet pos -- has GREATER y value than the feet

            const float min_block_x = block_x;
            const float max_block_x = block_x + BLOCK_SIZE_X;
            // const float min_block_y = block_y - BLOCK_SIZE_Y;
            // const float max_block_y = block_y;
            const float min_block_y = block_y;
            const float max_block_y = block_y + BLOCK_SIZE_Y;

            if (block == Platform || block == Ground) {
                // printf("Placing platform at (%d, %d)\n", j * BLOCK_SIZE_X, i * BLOCK_SIZE_Y);
                // Detect collsiosns with player
                // # --------- X+
                // |
                // |
                // |
                // Y+

                int sx = 0;
                int sy = 0;
                if (clip_x_info < 0) {
                    sx = BLOCK_SIZE_X - draw_width;
                    // cropped_draw_width -= sx;
                }
                if (clip_y_info < 0) {
                    sy = BLOCK_SIZE_Y - draw_height;
                    printf("sy: %d\n", sy);
                    // cropped_draw_height -= sy;
                }

                // Added my own custom function to FEHImages.h to crop images
                if (block == Platform) {
                    if (this->level_num_copy <= 10) {
                        this->platform.DrawCropped(place_block_x, place_block_y, sx, sy, draw_width, draw_height);
                    } else if (this->level_num_copy == 11 || this->level_num_copy == 12) {
                        this->platform_snowy.DrawCropped(place_block_x, place_block_y, sx, sy, draw_width, draw_height);
                    }
                } else {
                    this->ground.DrawCropped(place_block_x, place_block_y, sx, sy, draw_width, draw_height);
                }
                // this->platform.DrawCropped(place_block_x, place_block_x, 5, 5, 5, 5);
                // LCD.SetFontColor(0x00aa00);
                // LCD.FillRectangle(place

                if (isColliding(min_player_x, max_player_x, min_player_y, max_player_y, min_block_x, max_block_x, min_block_y, max_block_y)) {
                    // printf("Colliding\n");

                    // Detect whether to kick the player out on the X or Y direction
                    // I HAVE A WHOLE NOTESHEET OUTLINING THE COLLISION CODE IF ANY OF YALL TA'S WANT TO SEE
                    float collision_x = fminf(max_player_x - min_block_x, max_block_x - min_player_x);
                    float collision_y = fminf(max_player_y - min_block_y, max_block_y - min_player_y);
                    // float collision_y = fminf(min_player_y - max_block_y, max_player_y - min_block_y);

                    if (collision_y < collision_x) {
                        // Detect top of bottom of block
                        if (max_player_y - min_block_y < max_block_y - min_player_y) {
                            // Player on top of block
                            player.is_on_ground = true;
                            player.pos_y = min_block_y; // Set feet at top of block
                        } else {
                            // Player on bottom of block
                            player.pos_y = max_block_y + player.height; // Set head at bottom of block 
                            player.vel_y = 0.0f;
                        }
                    } else {
                        // Detect left or right collision
                        if (max_player_x - min_block_x < max_block_x - min_player_x) {
                            // Collision on left side of block

                            // player.pos_x + player.width = block.x
                            player.pos_x = min_block_x - player.width + 5.0f; // set player right to left side of block
                        } else {
                            player.pos_x = max_block_x - 5.0f; // Set player left side to right side of block
                        }
                    }

                }
            } else if (block == Spike) {
                int sx = 0;
                int sy = 0;
                if (clip_x_info < 0) {
                    sx = BLOCK_SIZE_X - draw_width;
                    // cropped_draw_width -= sx;
                }

                if (clip_y_info < 0) {
                    sy = BLOCK_SIZE_Y - draw_height;
                    // draw_height = 
                    // cropped_draw_height -= sy;
                }

                this->spike.DrawCropped(place_block_x, place_block_y, sx, sy, draw_width, draw_height);
                // LCD.SetFontColor(0x444444);
                // LCD.FillRectangle(place_block_x, place_block_y, draw_width, draw_height);

                // "Kill the player"
                if (isColliding(min_player_x, max_player_x, min_player_y, max_player_y, min_block_x + 5.0f, max_block_x - 5.0f, min_block_y + 3.0f, max_block_y + 0.0f)) {
                    // Restart Level
                    player.stats.times_died++;
                    player.resetPos();
                    ++player.stats.times_died;
                }
            } else if (block == Puddle) {
                int sx = 0;
                int sy = 0;
                if (clip_x_info < 0) {
                    sx = BLOCK_SIZE_X - draw_width;
                    // cropped_draw_width -= sx;
                }
                if (clip_y_info < 0) {
                    sy = BLOCK_SIZE_Y - draw_height;
                    // cropped_draw_height -= sy;
                }

                this->puddle.DrawCropped(place_block_x, place_block_y, sx, sy, draw_width, draw_height);
                // LCD.SetFontColor(0x0000ff);
                // LCD.FillRectangle(place_block_x, place_block_y, draw_width, draw_height);

                // Prevent jumping on Y axis and slow down X axis
                if (isColliding(min_player_x + 2.5f, max_player_x - 2.5f, min_player_y, max_player_y, min_block_x + 5.0f, max_block_x - 5.0f, min_block_y + 0.0f, max_block_y - 0.0f)) {
                    player.should_fall_through_puddle = true;
                    player.environmental_speed_modifier_x = 0.5f;
                    player.environmental_speed_modifier_y = 0.0f;
                }
            } else if (block == Trash) {
                int sx = 0;
                int sy = 0;
                if (clip_x_info < 0) {
                    sx = BLOCK_SIZE_X - draw_width;
                    // cropped_draw_width -= sx;
                }
                if (clip_y_info < 0) {
                    sy = BLOCK_SIZE_Y - draw_height;
                    // cropped_draw_height -= sy;
                }
                this->trash.DrawCropped(place_block_x, place_block_y, sx, sy, draw_width, draw_height);
                // LCD.SetFontColor(0x00ff00);
                // LCD.FillRectangle(place_block_x, place_block_y, draw_width, draw_height);

                // if (player.should_fall_through_puddle) continue;
                // Slow the player down
                if (isColliding(min_player_x, max_player_x, min_player_y, max_player_y, min_block_x + 15.0f, max_block_x - 15.0f, min_block_y + 0.0f, max_block_y - 0.0f)) {
                    player.environmental_speed_modifier_x = 0.25f;
                    player.environmental_speed_modifier_y = 0.25f;
                }
            } else if (block == NextLevel) {
                // Self explanatory -- move player to next level
                // LCD.SetFontColor(0xffde21);
                // LCD.FillRectangle(place_block_x, place_block_y, draw_width, draw_height);

                int sx = 0;
                int sy = 0;
                if (clip_x_info < 0) {
                    sx = BLOCK_SIZE_X - draw_width;
                    // cropped_draw_width -= sx;
                }
                if (clip_y_info < 0) {
                    sy = BLOCK_SIZE_Y - draw_height;
                    // cropped_draw_height -= sy;
                }
                this->next_level.DrawCropped(place_block_x, place_block_y, sx, sy, draw_width, draw_height);

                if (isColliding(min_player_x, max_player_x, min_player_y, max_player_y, min_block_x + 5.0f, max_block_x - 5.0f, min_block_y + 0.0f, max_block_y - 0.0f)) {
                    LCD.SetFontScale(0.5);
                    std::string to_write = "Completed Level " + std::to_string(this->level_num_copy);
                    LCD.WriteAt(to_write.c_str(), 100, 0);
                    if (this->level_num_copy < 12) {
                        LCD.WriteAt("Moving onto next level", 100, 10);
                    }
                    LCD.SetFontScale(1.0);
                    Sleep(2.0f);
                    player.resetPos();
                    int level_idx = this->level_num_copy - 1;
                    if (level_idx >= 0 && level_idx < NUM_LEVELS && !player.stats.completed_levels[level_idx]) {
                        player.stats.completed_levels[level_idx] = true;
                        if (player.stats.levels_unlocked < NUM_LEVELS) {
                            player.stats.levels_unlocked++;
                        }
                    }

                    // Update player stats
                    // Only increment the levels unlocked if the player is playing the lastest level
                    if (player.stats.levels_unlocked == this->level_num_copy) {
                        ++player.stats.levels_unlocked;
                    }
                    game.updatePlayerStats(player.stats);

                    // Send to next level
                    if (this->level_num_copy < 12) {
                        this->loadLevel(this->level_num_copy + 1);
                    } else {
                        game.state = Menu;
                        game.menu_state = MainMenu;
                        // int touch_x, touch_y;
                        // while (LCD.Touch(&touch_x, &touch_y)); // Wait for mouse release
                    }
                }
            }
        }
    }
}

#endif  // WORLD_HPP