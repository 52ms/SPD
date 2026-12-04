#ifndef WORLD_HPP
#define WORLD_HPP

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string>

#include "FEHLCD.h" // Drawing

class World {
private:
    char** level_dat;
    // We want levels[y][x];
    unsigned int level_x_size;
    unsigned int level_y_size;

    // Remember:
    // names[10][20] has 10 names -- each name has 20 characters

    void freeLevelMem();
public:
    World();
    ~World();
    void loadLevel(unsigned int);
    void draw();
};

World::World() {
    level_dat = NULL;
    level_x_size = 0;
    level_y_size = 0;
}

World::~World() {
    this->freeLevelMem();;
}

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

// Note when loading levels, the width of the level depends on the number of characters in the first line
void World::loadLevel(unsigned int level_num) {
    // Clamp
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
            printf("Found end of file at i = %d\n", i);
            break;
        }
    }
    ++this->level_y_size; // Because no newline character at the end
    // Now we scan for the width of the bottom line
    this->level_x_size = index_end - (last_index_update + 1);

    printf("Level size x: %d\n", this->level_x_size);
    printf("Level size y: %d\n", this->level_y_size);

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
    uint32_t j = 0; // i is already used

    for (unsigned int y = 0; y < this->level_y_size; ++y) {
        for (unsigned int x = 0; x < this->level_x_size; ++x) {
            if (file_data[j] == '\n') {
                ++j;
                // Fill the rest of the X row with 
                while (x < this->level_x_size) {
                    this->level_dat[y][x] = ' ';
                    ++x;
                }
            } else {
                this->level_dat[y][x] = file_data[j];
                // printf("%c", this->level_dat[x][y]);
                ++j;
            }
        }
    }

    // printf("First: %c\n", this->level_dat[0][0]);

    // Free the allocated memory
    free(file_data);
}

#define BLOCK_SIZE_X 20 // 32 across
#define BLOCK_SIZE_Y 20 // 24 up

typedef enum {
    Platform,
    Spike,
    Puddle,
    Trash,
} BlockType;

BlockType asciiToBlock(char letter) {
    switch (letter) {
    case '#':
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
    }
}

void World::draw() {
    if (this->level_dat == NULL) {
        printf("Error: In function World::draw: level data not loaded\n");
        return;
    }

    for (unsigned int i = 0; i < this->level_y_size; ++i) {
        for (unsigned int j = 0; j < this->level_y_size; ++j) {
            switch (asciiToBlock(this->level_dat[i][j])) {
            case Platform:
                // printf("Placing platform at (%d, %d)\n", j * BLOCK_SIZE_X, i * BLOCK_SIZE_Y);
                LCD.SetFontColor(0x00aa00);
                LCD.FillRectangle(j * BLOCK_SIZE_X, i * BLOCK_SIZE_Y, BLOCK_SIZE_X, BLOCK_SIZE_Y);
                break;
            case Spike:
                break;
            case Puddle:
                break;
            case Trash:
                break;
            }
        }
    }

    // Read the data
    LCD.SetFontColor(0xaaaaf8);
    LCD.FillRectangle(0, 230, 100, 10);
}

#endif  // WORLD_HPP