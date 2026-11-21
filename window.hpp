#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <stdint.h>  // More precise memory allocation
#include "FEHKeyboard.h"
#include "FEHLCD.h"

// BG is just stuff like #define BLACK 0x000000
// Basically a 24 bit color - 8 bits per Red, green, or blue value

class Window {
   private:
    int BG;

   public:
    Window();
    Window(unsigned int);

    void update();
};

Window::Window() {
    BG = BLACK;
}

Window::Window(unsigned int color) {
    BG = color;
    // note color is a 24 bit hex value like 0xFF00FF or 0xAABBCC
}

void Window::update() {
    LCD.Clear(BG);
}

#endif  // WINDOW_HPP