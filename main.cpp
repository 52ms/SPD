/*
                        __                         __                               ______                                    ____                                               __                                                __                 ____                                                 __      __            ___       ___              __
 /'\_/`\               /\ \                       /\ \                             /\__  _\                                  /\  _`\                     __                     /\ \         __                                   /\ \               /\  _`\                                              /\ \  __/\ \    __    /\_ \     /\_ \      __    /\ \
/\      \      __      \_\ \      __              \ \ \____   __  __               \/_/\ \/       __       ___               \ \ \L\ \    ___     ____  /\_\     ___      ____  \ \ \/'\    /\_\                 __       ___     \_\ \              \ \ \L\ \    __  __       __       ___               \ \ \/\ \ \ \  /\_\   \//\ \    \//\ \    /\_\   \ \ \/'\       __
\ \ \__\ \   /'__`\    /'_` \   /'__`\             \ \ '__`\ /\ \/\ \                 \ \ \     /'__`\   /' _ `\              \ \  _ <'  / __`\  /',__\ \/\ \  /' _ `\   /',__\  \ \ , <    \/\ \              /'__`\   /' _ `\   /'_` \              \ \ ,  /   /\ \/\ \    /'__`\   /' _ `\              \ \ \ \ \ \ \ \/\ \    \ \ \     \ \ \   \/\ \   \ \ , <     /'__`\
 \ \ \_/\ \ /\ \L\.\_ /\ \L\ \ /\  __/              \ \ \L\ \\ \ \_\ \                 \_\ \__ /\ \L\.\_ /\ \/\ \              \ \ \L\ \/\ \L\ \/\__, `\ \ \ \ /\ \/\ \ /\__, `\  \ \ \\`\   \ \ \            /\ \L\.\_ /\ \/\ \ /\ \L\ \              \ \ \\ \  \ \ \_\ \  /\ \L\.\_ /\ \/\ \              \ \ \_/ \_\ \ \ \ \    \_\ \_    \_\ \_  \ \ \   \ \ \\`\  /\  __/
  \ \_\\ \_\\ \__/.\_\\ \___,_\\ \____\              \ \_,__/ \/`____ \                /\_____\\ \__/.\_\\ \_\ \_\              \ \____/\ \____/\/\____/  \ \_\\ \_\ \_\\/\____/   \ \_\ \_\  \ \_\           \ \__/.\_\\ \_\ \_\\ \___,_\              \ \_\ \_\ \/`____ \ \ \__/.\_\\ \_\ \_\              \ `\___x___/  \ \_\   /\____\   /\____\  \ \_\   \ \_\ \_\\ \____\
   \/_/ \/_/ \/__/\/_/ \/__,_ / \/____/               \/___/   `/___/> \               \/_____/ \/__/\/_/ \/_/\/_/               \/___/  \/___/  \/___/    \/_/ \/_/\/_/ \/___/     \/_/\/_/   \/_/            \/__/\/_/ \/_/\/_/ \/__,_ /               \/_/\/ /  `/___/> \ \/__/\/_/ \/_/\/_/               '\/__//__/    \/_/   \/____/   \/____/   \/_/    \/_/\/_/ \/____/
                                                                  /\___/                                                                                                                                                                                              /\___/
                                                                  \/__/                                                                                                                                                                                               \/__/
*/

// Made by Ian Bosinski and Ryan Willike
// TO COMPILE:
// (1) mingw32-make
// (2) .\game.exe

/*
*****
TODO:
*****
1. Unlocking levels
2. Player stats
    - Include a stat about how many levels the player unlocked - i.e. 5/12 levels
3. Change button colors to something more readable
5. Finish making all levels
6. Change font colors for the instructions

*/

// ALL IMAGES AND SPRITES WERE MADE BY RYAN USING GEMINI


// Include standard headers
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// x limit: 0-319
// y limit 0-239

// Include all the feh libraries so graciusly given to us
#include "FEHKeyboard.h"
#include "FEHLCD.h"
#include "FEHRandom.h"
#include "FEHSound.h"
#include "FEHUtility.h"
#include "FEHImages.h"
#include "tigr.h"
// #include "tigr.h" // testing :D

// Include the custom libraries
#include "game.hpp"
// Contains information about the game
// i.e. is the game paued? Are we on the main menu?
#include "player.hpp"
// Player control: wall jumping, etc.
#include "world.hpp"
// Includes loading levels
// The obstacles and terrain for the player
#include "delta_time.hpp"

void updateMouse();  // Used for clearing every frame so we can properly draw to the screen

float mouse_x = 0, mouse_y = 0;
bool is_mouse_down = false;

// test
// We want the main() function to be as debloated as possible
int main() {
    init_DeltaTime();

    while (1) {
        LCD.Clear(); // First clear the window so everything can be drawn properly

        // --------------------------------------------------------
        // WARNING: LCD.Touch IS A VERY SLOW AND EXPENSIVE FUNCTION
        // --------------------------------------------------------

        if (game.state == Menu) {
            game.drawMenu();
            updateMouse();
            game.handleMenuActions(mouse_x, mouse_y, is_mouse_down);
        } else if (game.state == Playing || game.state == Paused) {
            if (game.level_to_load > 0) {
                world.loadLevel(game.level_to_load);
                player.resetPos();
                game.level_to_load = -1;
            }

            static bool is_esc_pressed = false;
            if (Keyboard.isPressed(KEY_ESCAPE) && !is_esc_pressed) {
                // Coded by Ryan
                // Swap paused and playing
                if (game.state == Playing) {
                    game.state = Paused;
                } else if (game.state == Paused) {
                    game.state = Playing;
                }

                // Wait till unpressed
                is_esc_pressed = true;
            } else if (!Keyboard.isPressed(KEY_ESCAPE)) {
                // Coded by Ian
                is_esc_pressed = false;
            }
            // prevents movement glitches from running 2 ways at once.
            if (game.state != Paused) {
                // Coded by Ryan
                bool up = (Keyboard.isPressed(KEY_W) || Keyboard.isPressed(KEY_SPACE) || Keyboard.isPressed(KEY_UP));
                bool left = (Keyboard.isPressed(KEY_A) || Keyboard.isPressed(KEY_LEFT));
                bool down = (Keyboard.isPressed(KEY_S) || Keyboard.isPressed(KEY_DOWN));
                bool right = (Keyboard.isPressed(KEY_D) || Keyboard.isPressed(KEY_RIGHT));

                if (Keyboard.isPressed({ KEY_CONTROL }) || Keyboard.isPressed({ KEY_SHIFT })) {
                    printf("Control or Shift pressed!\n");
                }

                if (up) {
                    player.move(UP);
                    player.animationDirection = UP; //used for reseting movement on jumps
                }
                if (down) {
                    player.move(DOWN);
                    //player.animationDirection = DOWN;
                }
                if (left && !right) {
                    player.move(LEFT);
                    player.animationDirection = LEFT;
                } else if (right && !left) {
                    player.move(RIGHT);
                    player.animationDirection = RIGHT;
                } else if (!up && !down) {
                    player.move(STAND);
                }
            }

            // NOTE: world.draw() also detects collisions with the player
            world.draw();

            // Want to draw the player before the pause 
            if (game.state != Paused) {
                player.update();
            }
            player.drawPlayer((player.selected_sprite));

            // Coded by Ian
            calcFPS(game.state == Playing); // the true is to show the FPS
            if (game.state == Playing) {
                player.stats.time_played += DeltaTime.dt;
                game.updatePlayerStats(player.stats);
            }

            if (game.state == Paused) {
                game.drawPauseMenu();
                updateMouse();
                game.handlePauseMenuActions(mouse_x, mouse_y, is_mouse_down);
            }
        }

        LCD.Update();
    }

    return 0;
}

// Coded by Ian
// Update the mouse position and whether the mouse is being clicked
void updateMouse() {
    if (LCD.Touch(&mouse_x, &mouse_y)) {
        is_mouse_down = true;
    } else {
        is_mouse_down = false;
    }
}
