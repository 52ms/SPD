#ifndef GAME_HPP
#define GAME_HPP

#include "FEHLCD.h" // Drawing to screen
#include "FEHImages.h" // Drawing background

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

#define CENTER_POS_X(width) ((GAME_SCREEN_WIDTH / 2) - (width / 2))
#define CENTER_POS_Y(height) ((GAME_SCREEN_HEIGHT / 2) - (height / 2))

typedef enum {
    Menu,
    Playing,
    Paused,
} GameState;

class Game {
private:
    FEHImage BG_image;
public:
    Game();
    Game(unsigned int);

    GameState state;
    unsigned int BG;
    unsigned int width;
    unsigned int height;

    void drawMainMenu();
    void handleMainMenuActions(float, float, bool);

    void drawLevelSelect();
    void handleLevelSelectActions(float, float, bool);

    void drawPauseMenu();
    void handlePauseMenuActions(float, float, bool);
};

Game::Game() {
    state = Menu;
    BG = 0x000000;

    BG_image.Open("./Images/Title_BG.png");

    width = 320;
    height = 240;
}

Game::Game(unsigned int BG) {
    state = Menu;
    BG = BG;

    BG_image.Open("./Images/Title_BG.png");

    width = 320;
    height = 240;
}

void Game::drawMainMenu() {
    const int button_width = 160;
    const int button_height = 20;
    const int BUTTON_SPACING = GAME_SCREEN_HEIGHT / 6;

    // Draw Background
    this->BG_image.Draw(0, 0);

    // Play
    LCD.SetFontColor(0x00ff00);
    LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING, button_width, button_height);
    LCD.SetFontColor(0xaaaaf8);
    LCD.WriteAt("Play", CENTER_POS_X(button_width), BUTTON_SPACING);

    // Stats
    LCD.SetFontColor(0x00ff00);
    LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 2, button_width, button_height);
    LCD.SetFontColor(0xaaaaf8);
    LCD.WriteAt("View Stats", CENTER_POS_X(button_width), BUTTON_SPACING * 2);

    // Instructions
    LCD.SetFontColor(0x00ff00);
    LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 3, button_width, button_height);
    LCD.SetFontColor(0xaaaaf8);
    LCD.WriteAt("Instructions", CENTER_POS_X(button_width), BUTTON_SPACING * 3);

    // Credits
    LCD.SetFontColor(0x00ff00);
    LCD.FillRectangle(CENTER_POS_X(button_width), BUTTON_SPACING * 4, button_width, button_height);
    LCD.SetFontColor(0xaaaaf8);
    LCD.WriteAt("Credits", CENTER_POS_X(button_width), BUTTON_SPACING * 4);
}

void Game::handleMainMenuActions(float mouse_x, float mouse_y, bool is_mouse_down) {

}

void Game::drawLevelSelect() {

}

void Game::handleLevelSelectActions(float mouse_x, float mouse_y, bool is_mouse_down) {
    (void)mouse_x;
    (void)mouse_y;
    (void)is_mouse_down;
}

void Game::drawPauseMenu() {

}

void Game::handlePauseMenuActions(float mouse_x, float mouse_y, bool is_mouse_down) {
    (void)mouse_x;
    (void)mouse_y;
    (void)is_mouse_down;
}

#endif  // GAME_HPP