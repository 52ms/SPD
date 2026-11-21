#ifndef GAME_HPP
#define GAME_HPP

typedef enum {
    Menu,
    Playing,
    Paused,
} GameState;

// class Game {

// }

class Game {
   private:
    GameState state;
    unsigned int BG;

   public:
    Game();
    Game(unsigned int);

    void drawMainMenu();
    void drawPauseMenu();
};

Game::Game() {
    state = Menu;
    BG = 0x000000;
}

Game::Game(unsigned int BG) {
    this->BG = BG;
}

void Game::drawMainMenu() {
}

void Game::drawPauseMenu() {
}

#endif  // GAME_HPP