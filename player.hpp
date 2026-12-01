#ifndef PLAYER_HPP
#define PLAYER_HPP

// #include <stdbool.h> // Probably not needed

#define PLAYER_START_X 0.0
#define PLAYER_START_Y 0.0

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
    double pos_x;
    double pos_y;

    double screen_x;  // Position on the screen -- because pos_x can go off screen, so we want the screen to scroll with the player as he moves
    double screen_y;

    PlayerStats stats;
public:
    Player();

    void move(Direction);
    bool isOnGround();
    bool isOnWall();

    void handleCollisions();
};

Player::Player() {
    pos_x = PLAYER_START_X;
    pos_y = PLAYER_START_Y;

    screen_x = 0;
    screen_y = 0;

    stats = { 0 };
}

void Player::move(Direction dir) {
    (void)dir;
}

#endif  // PLAYER_HPP