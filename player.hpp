#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "FEHLCD.h"
#include "delta_time.hpp"
#include "FEHKeyboard.h"
// #include <stdbool.h> // Probably not needed

#define PLAYER_START_X 80.0f
#define PLAYER_START_Y 100.0f

#define SPRITE_WIDTH 34
#define SPRITE_HEIGHT 47

// #define HITBOX_WIDTH 25
// #define HITBOX_HEIGHT 47

#define MOVESPEEDMULTIPLIER 75.0f
#define SPRINTCONSTANT 2.0f

#define GRAVITY 28*-9.8f

// Remember the screen is 320 x 240
#define MIN_PLAYER_X 30.0f
#define MAX_PLAYER_X 160.0f

#define MIN_PLAYER_Y 200.0f // BOTTOM OF THE SCREEN - INVERTED Y AXIS
#define MAM_PLAYER_Y 40.0f // TOP OF THE SCREEN
#define PLAYER_SCROLL_Y_HEIGHT 120.0f

#define NUMOFSPRITES 12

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
} spriteIndex; //makes each sprite version callable by name

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STAND,
    // No front or back moving bc this is 2d, not 3d
} Direction;

#ifndef NUM_LEVELS
#define NUM_LEVELS 12
#endif

typedef struct {
    int times_died;
    int times_jumped;
    double time_played;
    int levels_unlocked;
    bool completed_levels[NUM_LEVELS];
} PlayerStats;

// Coded by Ryan
class Player {
private:
    float MOVESPEED;
    float pos_x_initial;
    float pos_y_initial;

    int last_direction;
    float timeNow;
    float timeStart;
    int animationCount;

    int dir_copy;

    const char* spritePaths[NUMOFSPRITES] = { // has to match the load order I think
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

public:
    Player();
    PlayerStats stats;
    FEHImage Sprites[NUMOFSPRITES];

    int animationDirection;
    int walk_Left_animations[4] = { WALK1_LEFT, WALK2_LEFT,  WALK3_LEFT,  WALK2_LEFT }; // used for animation cycles
    int walk_Right_animations[4] = { WALK1_RIGHT, WALK2_RIGHT, WALK3_RIGHT, WALK2_RIGHT };
    int selected_sprite;

    float pos_x; // Left x pos
    float pos_y; // FEET pos -- remember: this position is MORE than the head position
    float offset_x; // How far away the player player position is from the max screen position
    float offset_y;
    int draw_x; // Where to draw the player on the screen
    int draw_y;

    int width;
    int height;

    float vel_y; // Y velocity

    float environmental_speed_modifier_x;
    float environmental_speed_modifier_y;

    bool is_on_ground;
    bool is_on_wall;
    bool should_fall_through_puddle;

    void move(Direction);
    bool isInBounds();
    bool isOnGround();
    bool isOnWall();
    void drawPlayer(int desired_sprite);
    void updateAnimation(float timeNow);
    void update();
    void resetPos();
};

Player player = Player();

// Coded by Ryan
// Player constructor
Player::Player() {
    pos_x = PLAYER_START_X;
    pos_y = PLAYER_START_Y;
    draw_x = PLAYER_START_X;
    draw_y = PLAYER_START_Y;
    offset_x = 0.0f;
    offset_y = 0.0f;
    stats = { 0 };
    stats.levels_unlocked = 1;
    selected_sprite = 0;
    last_direction = RIGHT;
    timeStart = 0;
    timeNow = 0;
    animationCount = 0;
    vel_y = 0;
    MOVESPEED = MOVESPEEDMULTIPLIER;

    width = SPRITE_WIDTH;
    height = SPRITE_HEIGHT;
    // width = HITBOX_WIDTH;
    // height = HITBOX_HEIGHT;

    is_on_ground = false;
    is_on_wall = false;
    should_fall_through_puddle = false;

    environmental_speed_modifier_x = 1.0f;

    //opens every sprite image into the Sprites Array
    for (int i = 0;i < NUMOFSPRITES;i++) {
        Sprites[i].Open(spritePaths[i]);
    }

}

// Coded by Ryan
// Moves player according to which direction is input from main
void Player::move(Direction dir) {
    dir_copy = dir;
    //movespeed logic before direction                                                                                                                                                K
    if (Keyboard.isPressed({ KEY_SHIFT,KEY_A }) || Keyboard.isPressed({ KEY_SHIFT,KEY_D }) || Keyboard.isPressed({ KEY_CONTROL,KEY_A }) || Keyboard.isPressed({ KEY_CONTROL,KEY_D }) || Keyboard.isPressed({ KEY_SHIFT,KEY_LEFT }) || Keyboard.isPressed({ KEY_SHIFT,KEY_RIGHT }) || Keyboard.isPressed({ KEY_CONTROL,KEY_LEFT }) || Keyboard.isPressed({ KEY_CONTROL,KEY_RIGHT })) {
        MOVESPEED = MOVESPEEDMULTIPLIER * SPRINTCONSTANT;
    } else if (Keyboard.isPressed({ KEY_SHIFT,KEY_S }) || Keyboard.isPressed({ KEY_CONTROL,KEY_S }) || Keyboard.isPressed({ KEY_SHIFT,KEY_DOWN }) || Keyboard.isPressed({ KEY_CONTROL,KEY_DOWN })) {
        MOVESPEED = 2.0 * MOVESPEEDMULTIPLIER * SPRINTCONSTANT;
    } else {
        MOVESPEED = MOVESPEEDMULTIPLIER;
    }

    // We want to have the player move until he reaches a position on scren
    // Then we keep the player stationary and move everything else so it gives the illusion of movement

    switch (dir) {

    case UP:
        if ((isOnGround() || isOnWall()) && !should_fall_through_puddle) { // if on the ground, allows jump. add OR is on wall/can double jump

            this->vel_y = (3.1f - (0.65 * GRAVITY)) * this->environmental_speed_modifier_y; // increases upwards velocity instantly, this is then calculated into position along with gravity when the player is drawn
            stats.times_jumped++;
            if (last_direction == RIGHT) { //  direction last moved sprite
                selected_sprite = JUMP_RIGHT;
            } else { selected_sprite = JUMP_LEFT; }
        } else if (!isOnGround()) {
            //does nothing
            //IDK if theres anything to add, besides double jump
            // if (isOnWall()) {}
            //
        }
        break;


    case DOWN: // checks if player is on the ground, if not, increases fall speed (this + gravity) and chooses the correct animation to display (left or right fall).
        if (!isOnGround()) { // if not on ground, allow extra downward movement
            vel_y -= MOVESPEED * DeltaTime.dt * this->environmental_speed_modifier_y; //decreases upward velocity

            if ((vel_y < 0) && (last_direction == LEFT)) { // only does falling animations when going down.
                selected_sprite = FALL_LEFT;
            } // choose falling animation
            else if ((vel_y < 0) && (last_direction == RIGHT))
            {
                selected_sprite = FALL_RIGHT;
            }
        }
        break;


    case LEFT: // moves pos_x to the left and clamps to the left edge if trying to go past
        if (isOnGround()) {
            // Only update animation when player is on ground
            updateAnimation(timeNow); // only if on ground choose walking animation
        } else if (vel_y > 0) {
            selected_sprite = JUMP_LEFT;
        } else { selected_sprite = FALL_LEFT; }


        // this->offset_x = this->pos_x - MIN_PLAYER_X;
        if (this->pos_x > MIN_PLAYER_X) {
            pos_x -= MOVESPEED * DeltaTime.dt * this->environmental_speed_modifier_x;
        } else {
            // player.offset_x = 0;
            player.pos_x = MIN_PLAYER_X;
            // player.draw_x = PLAYER_START_X;
        }
        // if (pos_x < 0.0f) {
        //     pos_x = 0.0f;
        // }
        last_direction = LEFT;
        break;


        // right
    case RIGHT: // moves pos_x to the right and clamps to the right edge
        if (isOnGround()) {
            updateAnimation(timeNow);
        } // if on ground choose walking animation
        else if (vel_y > 0) {
            selected_sprite = JUMP_RIGHT;
        } // if not on ground, youre in the air going right

        else { selected_sprite = FALL_RIGHT; }

        pos_x += MOVESPEED * DeltaTime.dt * this->environmental_speed_modifier_x; // calculates and updates how much youve moved based on time, not fps
        // if (pos_x > 320.0f - SPRITE_WIDTH) {
        //     pos_x = 320.0f - SPRITE_WIDTH; // keeps playr on screen
        // }
        last_direction = RIGHT; // sets to right for sprite selections 
        break;


    case STAND: // chooses which sprite to use based on last movement
        if (isOnGround()) {
            if (last_direction == RIGHT) {
                selected_sprite = STAND_RIGHT;
            } else { selected_sprite = STAND_LEFT; }
        }
        break;

    default:
        std::cout << "Error in move";
        break;

    }

}

// Coded by Ryan, adjusted by Ian
bool Player::isInBounds() { // might be useless... maybe adjust to being within the whole level
    if ((draw_x <= 320.0f - SPRITE_WIDTH) && (draw_x >= 0.0f) && ((draw_y >= 0.0f) && (draw_y <= 240.0f + SPRITE_HEIGHT))) {
        return true;
    } else { return false; }
}


// Coded by Ian
// Returns in player is on ground
bool Player::isOnGround() {
    return this->is_on_ground;
}

// Returns if player is on wall -- wall jumping
bool Player::isOnWall() {
    return this->is_on_wall;
}


// Coded by Ryan and Ian
// Update things like the y position (from gravity)
// Handle collisions
void Player::update() {
    if (!isInBounds()) {
        stats.times_died++;
        resetPos();
    }

    if (!isOnGround()) {
        vel_y += GRAVITY * DeltaTime.dt; // doing += because inverted y -- Gravity is negative
    } else if (vel_y < 0.0f) {
        vel_y = 0.0f; // when on the ground with a negitive velocity, resets it.
    }
    pos_y -= vel_y * DeltaTime.dt; // moves up according to speed, kept constant with frame time doing -= because inverted y

    // Clamp X
    this->draw_x = (int)this->pos_x;
    if (this->pos_x < MIN_PLAYER_X) {
        // Negative offset
        this->offset_x = this->pos_x - MIN_PLAYER_X;
        this->draw_x = MIN_PLAYER_X;
    } else if (this->pos_x > MAX_PLAYER_X) {
        // Positive offset
        this->offset_x = this->pos_x - MAX_PLAYER_X;
        this->draw_x = MAX_PLAYER_X;
    }

    // Clamp Y
    if (this->pos_y > PLAYER_SCROLL_Y_HEIGHT) {
        this->draw_y = (int)this->pos_y;
    } else {
        this->draw_y = PLAYER_SCROLL_Y_HEIGHT;
        this->offset_y = PLAYER_SCROLL_Y_HEIGHT - this->pos_y; // Inverted Y axis
    }
}

// Coded by Ryan
// drawPlayer takes the FEH image for the animation state to draw the character as.
// it then draws it at the class variable x_pos and y_pos 
// const int diff_x = SPRITE_WIDTH - HITBOX_WIDTH;
void Player::drawPlayer(int desired_sprite) {
    (Sprites[desired_sprite]).Draw(draw_x, draw_y - player.height); //draw in start position
    // LCD.FillRectangle(this->draw_x, this->draw_y - this->height, this->width, this->height);
}

// Coded by Ryan
void Player::updateAnimation(float startTime) {
    if (dir_copy != animationDirection) { animationCount = 0, timeNow = TimeNowMSec(); } // if movement changes direction, reset animation count (start at walk 1)
    switch (dir_copy) { //checks which direction the player is moving this frame.
    case LEFT:
        selected_sprite = walk_Left_animations[animationCount]; // selects a walking left animation based on the time since the last switch
        break;
    case RIGHT:
        selected_sprite = walk_Right_animations[animationCount]; // selects a walking right animation based on the time since the last switch
        break;
    }
    if (TimeNowMSec() - startTime >= 120) { // after 120ms have passsed since the last animation state, increments it to the next, creates walking animation
        animationCount++;
        if (animationCount == 4) { animationCount = 0; } // resets loop once max number is hit
        timeNow = TimeNowMSec(); // resets clock so the timer can count again.
    }
}

// Coded by Ryan
void Player::resetPos() {
    pos_x = PLAYER_START_X;
    pos_y = PLAYER_START_Y;
    draw_x = PLAYER_START_X;
    draw_y = PLAYER_START_Y;
    offset_x = 0.0f;
    offset_y = 0.0f;
    vel_y = 0.0f;
}

#endif  // PLAYER_HPP