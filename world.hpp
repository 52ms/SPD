#ifndef WORLD_HPP
#define WORLD_HPP

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string>

#include "FEHLCD.h"

class World {
private:
    char** level_dat;
    // We want levels[y][x];
    unsigned int level_x_size;
    unsigned int level_y_size;

    // Remember:
    // names[10][20] has 10 names -- each name has 20 characters

    void free_level_mem();
public:
    World();
    ~World();
    void load_level(unsigned int);
    void draw();
};

World::World() {
    level_dat = NULL;
    level_x_size = 0;
    level_y_size = 0;
}

World::~World() {
    this->free_level_mem();;
}

void World::free_level_mem() {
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

void World::load_level(unsigned int level_num) {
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
        file_data[i] = (char)c;
        ++i;
    }

    // Free the old mem if needed
    this->free_level_mem();

    // Calculate the width and height of the level in the file
    bool did_find_new_line = false;
    for (uint32_t i = 0; i < bytes_amount; ++i) {
        if (file_data[i] == '\n') {
            ++this->level_y_size;
        } else {
            if (!did_find_new_line) ++this->level_x_size;
        }
    }
    ++this->level_y_size; // Because no newline character at the end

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
            this->free_level_mem();
            return;
        }
    }

    // Copy the level data
    // We want to inver the y axis
    uint32_t j = 0;
    // for (unsigned int y = this->level_y_size - 1; y >= 0; --y) {
    //     for (unsigned int x = 0; x < this->level_x_size; ++x) {
    //         this->level_dat[y][x] = file_data[j];
    //         ++j;
    //     }
    // }

    for (unsigned int y = 0; y < this->level_y_size; ++y) {
        for (unsigned int x = 0; x < this->level_x_size; ++x) {
            this->level_dat[y][x] = file_data[j];
            ++j;
        }
    }

    printf("First: %c\n", this->level_dat[0][0]);

    // Free the allocated memory
    free(file_data);
}

void World::draw() {

}

#endif  // WORLD_HPP