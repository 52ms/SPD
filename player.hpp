#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "FEHLCD.h"
// #include <stdbool.h> // Probably not needed

#define PLAYER_START_X 0
#define PLAYER_START_Y 0

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    // No front or back moving bc this is 2d, not 3d
} Direction;

typedef struct {
    int times_died;
    int times_jumped;
    double time_to_complete;
    int enemies_killed;
} PlayerStats;

class Player {
private:
    int pos_x;
    int pos_y;

    int screen_x;  // Position on the screen -- because pos_x can go off screen, so we want the screen to scroll with the player as he moves
    int screen_y;

   

    PlayerStats stats;
public:
    Player();
    FEHImage player_image; // main player sprite, public to be able to call anywhere.
    void move(Direction);
    bool isOnGround();
    bool isOnWall();
    void drawPlayer(FEHImage *animation_State);
    void handleCollisions();
};

Player::Player() {
    pos_x = PLAYER_START_X;
    pos_y = PLAYER_START_Y;
    screen_x = 0;
    screen_y = 0;
    player_image.Open("./Images/stand_right.png"); //open main sprite
    stats = { 0 };
}

void Player::move(Direction dir) {
    switch (dir) {
        case UP:
        if (isOnGround()) {
            for (int i=0;i<6;i++) {
                for (int j=5;j>=0;j--) {
                pos_y -= j;
                }
            }
        }
        else if (!isOnGround()) {
           //does nothing
           player.drawPlayer(&player.player_image);
        }
        break;
        case DOWN:
        pos_y += 2;
        break;
        case LEFT:
        pos_x -= 2;
        break;
        case RIGHT:
        pos_x += 2;
        break;
    }

}
bool Player::isOnGround() {
    
}
bool Player::isOnWall() {

}
// drawPlayer takes the FEH image pointer for the animation state to draw the character as.
// it then draws it at the class variable x_pos and y_pos 
void Player::drawPlayer(FEHImage *animation_State) {
    (*animation_State).Draw(pos_x,pos_y); //draw in start position
}
#endif  // PLAYER_HPP