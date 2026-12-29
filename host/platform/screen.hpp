// The screen and the graphics chip, as the game asks for them. Who draws is in gt_kernel.cpp and in the renderer.
#pragma once

#include "gt/memory.hpp"

namespace gt::host {

// Before the game starts: the screen is empty.
void start_screen();

struct Picture {
    u32 at{};      // in the console's memory
    u32 width{};   // of its rows, in pixels
    u32 format{};
    u32 when{};    // 0 now, 1 after the picture that is being shown
};

struct ScreenSize {
    u32 width{480u};
    u32 height{272u};
};
ScreenSize screen_size();

// ---- What gt_kernel.cpp does for this

void show(const Picture &picture);

// A list of orders for the graphics chip. It has an end when the game wants to know that it has been drawn, with a number for it.
struct Drawn {
    bool has_end{};
    u32 number{};
};
Drawn draw(u32 list);

// Until all the lists are drawn. `why`: 1 the game asks for all of them, 2 for one.
void wait_until_drawn(int why);

// The game's function, when this thread stops.
void call_when_drawn(s32 callback, u32 function, u32 number, u32 argument);

}  // namespace gt::host
