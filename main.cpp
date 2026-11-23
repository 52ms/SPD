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

// Include standard headers
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// x limit: 0-319
// y limit 0-239

// Include all the feh libraries so graciusly given to us
#include "FEHImages.h"
#include "FEHKeyboard.h"
#include "FEHLCD.h"
#include "FEHRandom.h"
#include "FEHSound.h"
#include "FEHUtility.h"
// #include "tigr.h" // testing :D

// Include the custom libraries
#include "game.hpp"
// Contains information about the game
// i.e. is the game paued? Are we on the main menu?
#include "player.hpp"
// Player control: wall jumping, etc.
#include "world.hpp"
// The obstacles and terrain for the player

void updateWindow();  // Used for clearing every frame so we can properly draw to the screen
void updateWindow();  //

int main() {
    // Window window = Window();
    // Create a blank window
    LCD.WriteLine("Hello Wolrd");
    while (1) {
        // window.update();
        LCD.Update();
    }

    return 0;
}

void updateWindow() {
    // LCD.Clear(game.BG);
}