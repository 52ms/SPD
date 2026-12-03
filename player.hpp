#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "FEHLCD.h"
// #include <stdbool.h> // Probably not needed

#define PLAYER_START_X 0
#define PLAYER_START_Y 80

#define SPRITE_WIDTH 34
#define SPRITE_HEIGHT 47

#define MOVESPEED 1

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
    int pos_x; // Left x pos
    int pos_y; // Feet pos
    int screen_x;  // Position on the screen -- because pos_x can go off screen, so we want the screen to scroll with the player as he moves
    int screen_y;
    int last_direction;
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
    int selected_sprite;

    void move(Direction);
    bool isInBounds();
    bool isOnGround();
    bool isOnWall();
    void drawPlayer(int desired_sprite);
    void updateAnimation();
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
    //opens every sprite image into the Sprites Array
    for (int i = 0;i < NUMOFSPRITES;i++) {
        Sprites[i].Open(spritePaths[i]);
    }

}

void Player::move(Direction dir) {
    switch (dir) {

    case UP:
        if (isOnGround()) {

            for (int i = 0;i < 3;i++) {
                //next animation step

                for (int j = 3;j >= 0;j--) {
                    pos_y -= MOVESPEED + i;
                    if (!isInBounds()) {
                        pos_y = 0;
                        break; }
                    if (last_direction==RIGHT) {
                        selected_sprite = JUMP_RIGHT; }
                    else {selected_sprite = JUMP_LEFT;}
                        
                }
            }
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


    case LEFT: //moves pos_x to the left, sets it as the last diretion moved, then if out out bounds, breaks execution
        if (isOnGround()) {
            selected_sprite = WALK1_LEFT; // if on ground choose walking animation
            last_direction = LEFT;
        }
        if (!isInBounds() && (last_direction == LEFT)) { // checks if can move left
            pos_x = 0; // moves back in bounds
            break;
        } else {
            pos_x -= MOVESPEED;
            last_direction = LEFT;
        } //move left

        break;


        // right
    case RIGHT:
        if (isOnGround()) {
            selected_sprite = WALK1_RIGHT; // if on ground choose walking animation
            last_direction = RIGHT;
        }
        if (!isInBounds() && (last_direction == RIGHT)) {
            pos_x = 319 - SPRITE_WIDTH; // moves back into bounds to prevent being stuck
            break; // check if can move right
        } else {
            pos_x += MOVESPEED;
            last_direction = RIGHT;
        } // move right by movespeed

        break;


    case STAND:
        if (last_direction == RIGHT) {
            selected_sprite = STAND_RIGHT;
        } else { selected_sprite = STAND_LEFT; }
        break;

        default:
        std::cout << "Error in move";

    }

}
bool Player::isInBounds() {
    if ((pos_x <= 320 - SPRITE_WIDTH) && (pos_x >= 0) && ((pos_y >= 0) && (pos_y <= 240 - SPRITE_HEIGHT))) {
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
    (Sprites[desired_sprite]).Draw(pos_x, pos_y); //draw in start position
}
#endif  // PLAYER_HPP