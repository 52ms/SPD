#ifndef DELTA_TIME_HPP
#define DELTA_TIME_HPP

#include "tigr.h"
#include "FEHLCD.h"
#include <string>

struct {
    int FPS;
    float dt;
} DeltaTime;

void init_DeltaTime() {
    DeltaTime.FPS = 0;
    DeltaTime.dt = 0.0f;
}

void calcFPS(bool print_fps) {
    DeltaTime.dt = tigrTime();
    DeltaTime.FPS = (int)(1 / DeltaTime.dt);

    if (print_fps) {
        std::string FPS_print = "FPS: " + std::to_string(DeltaTime.FPS);

        LCD.SetFontColor(0xffffff);
        LCD.FillRectangle(0, 0, 80, 10);
        LCD.SetFontScale(0.5);
        LCD.SetFontColor(0x000000);
        LCD.WriteAt(FPS_print.c_str(), 0, 0);
        LCD.SetFontScale(1.0);
    }
}

#endif // DELTA_TIME_HPP