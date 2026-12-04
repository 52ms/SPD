#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "FEHLCD.h"
#include "delta_time.hpp"
// #include <stdbool.h> // Probably not needed

#define PLAYER_START_X 0.0f
#define PLAYER_START_Y 80.0f

#define SPRITE_WIDTH 34
#define SPRITE_HEIGHT 47

#define MOVESPEED 25.0f

#define GRAVITY -9.8f

typedef enum {
    STAND_LEFT,
    STAND_RIGHT,
    WALK1_LEFT,
    WALK1_RIGHT,
    WALK2_LEFT,
    WALK2_RIGHT,
    WALK3_LEFT,
    WALK3_RIGHT,
    JUMP_LEFT,
    JUMP_RIGHT,
    FALL_LEFT,
    FALL_RIGHT,
    NUMOFSPRITES
} spriteIndex;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STAND,
    // No front or back moving bc this is 2d, not 3d
} Direction;

typedef struct {
    int times_died;
    int times_jumped;
    double time_to_complete;
    int enemies_killed;
    int levels_unlocked;
} PlayerStats;

class Player {
private:
    float pos_x; // Left x pos
    float pos_y; // Feet pos

    float vel_y; // Y velocity

    int screen_x;  // Position on the screen -- because pos_x can go off screen, so we want the screen to scroll with the player as he moves
    int screen_y;
    int last_direction;
    float timeNow;
    float timeStart;
    int animationCount;

    int dir_copy;

    const char* spritePaths[NUMOFSPRITES] = {
        "./Images/stand_left.png",
        "./Images/stand_right.png",
        "./Images/walk1_left.png",
        "./Images/walk1_right.png",
        "./Images/walk2_left.png",
        "./Images/walk2_right.png",
        "./Images/walk3_left.png",
        "./Images/walk3_right.png",
        "./Images/jump_left.png",
        "./Images/jump_right.png",
        "./Images/fall_left.png",
        "./Images/fall_right.png"
    };


    PlayerStats stats;
public:
    Player();
    FEHImage Sprites[NUMOFSPRITES];

    int animationDirection;
    int walk_Left_animations[4] = { WALK1_LEFT, WALK2_LEFT,  WALK3_LEFT,  WALK2_LEFT };
    int walk_Right_animations[4] = { WALK1_RIGHT, WALK2_RIGHT, WALK3_RIGHT, WALK2_RIGHT };
    int selected_sprite;


    void move(Direction);
    bool isInBounds();
    bool isOnGround();
    bool isOnWall();
    void drawPlayer(int desired_sprite);
    void updateAnimation(float timeNow);
    void handleCollisions();
};

Player::Player() {
    pos_x = PLAYER_START_X;
    pos_y = PLAYER_START_Y;
    screen_x = 0;
    screen_y = 0;
    stats = { 0 };
    selected_sprite = 0;
    last_direction = RIGHT;
    timeStart = 0;
    timeNow = 0;
    animationCount = 0;
    vel_y = 0;


    //opens every sprite image into the Sprites Array
    for (int i = 0;i < NUMOFSPRITES;i++) {
        Sprites[i].Open(spritePaths[i]);
    }

}

void Player::move(Direction dir) {
    dir_copy = dir;
    switch (dir) {

    case UP:
        if (isOnGround()) {

            // for (int i = 3;i > 0;i--) {
            //     //next animation step

            //     for (int j = 2;j >= 0;j--) {
            //         pos_y -= MOVESPEED + i;
            //         if (pos_y < 0) {
            //             pos_y = 0;
            //             break;
            //         }
            //         if (last_direction == RIGHT) {
            //             selected_sprite = JUMP_RIGHT;
            //         } else { selected_sprite = JUMP_LEFT; }

            //     }
            // }

            this->vel_y = 3.1f;
            if (last_direction == RIGHT) {
                selected_sprite = JUMP_RIGHT;
            } else { selected_sprite = JUMP_LEFT; }
        } else if (!isOnGround()) {
            //does nothing

        }
        break;
    case DOWN: // checks if player is on the ground, if not, increases fall speed (this + gravity) and chooses the correct animation to display (left or right fall).
        if (!isOnGround()) { // if not on ground, allow movement
            pos_y += MOVESPEED; //move down

            if (last_direction == LEFT) {
                selected_sprite = FALL_LEFT;
            } // choose falling animation
            else { selected_sprite = FALL_RIGHT; }
        }
        break;


    case LEFT: // moves pos_x to the left and clamps to the left edge
        if (isOnGround()) {
            // Only update animation when player is on ground
            updateAnimation(timeNow); // if on ground choose walking animation
        } else {
            selected_sprite = FALL_LEFT;
        }
        pos_x -= MOVESPEED * DeltaTime.dt;
        if (pos_x < 0.0f) {
            pos_x = 0.0f;
        }
        last_direction = LEFT;
        break;


        // right
    case RIGHT: // moves pos_x to the right and clamps to the right edge
        if (isOnGround()) {
            updateAnimation(timeNow); // if on ground choose walking animation
        } else {
            selected_sprite = FALL_RIGHT;
        }
        pos_x += MOVESPEED * DeltaTime.dt;
        if (pos_x > 320.0f - SPRITE_WIDTH) { // keeps playr on screen
            pos_x = 320.0f - SPRITE_WIDTH;
        }
        last_direction = RIGHT;
        break;


    case STAND:
        if (last_direction == RIGHT) {
            selected_sprite = STAND_RIGHT;
        } else { selected_sprite = STAND_LEFT; }
        break;

    default:
        std::cout << "Error in move";
        break;

    }

}
bool Player::isInBounds() {
    if ((pos_x <= 320.0f - SPRITE_WIDTH) && (pos_x >= 0.0f) && ((pos_y >= 0.0f) && (pos_y <= 240.0f - SPRITE_HEIGHT))) {
        return true;
    } else { return false; }
}



bool Player::isOnGround() {


    return true; // testing purposes

}
bool Player::isOnWall() {
    return false;
}
// drawPlayer takes the FEH image for the animation state to draw the character as.
// it then draws it at the class variable x_pos and y_pos 
void Player::drawPlayer(int desired_sprite) {
    // this->pos_y -= this->vel_y * DeltaTime.dt * MOVESPEED; // doing -= because inverted y
    // if (!this->isOnGround()) {
    // this->vel_y += GRAVITY * DeltaTime.dt * MOVESPEED; // doing += because inverted y
    // }

    (Sprites[desired_sprite]).Draw((int)pos_x, (int)pos_y); //draw in start position
}

void Player::updateAnimation(float startTime) {
    if (dir_copy != animationDirection) { animationCount = 0, timeNow = TimeNowMSec(); } // if movement changes direction, reset animation count (start at walk)
    switch (dir_copy) {
    case LEFT:
        selected_sprite = walk_Left_animations[animationCount];
        break;
    case RIGHT:
        selected_sprite = walk_Right_animations[animationCount];
        break;
    }
    if (TimeNowMSec() - startTime >= 100) {
        animationCount++;
        if (animationCount == 4) { animationCount = 0; }
        timeNow = TimeNowMSec();
    }
}



#endif  // PLAYER_HPP