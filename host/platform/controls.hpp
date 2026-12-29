#pragma once

#include "gt/memory.hpp"

namespace gt::host {

// The buttons that are held, as the PSP numbers them, and where the stick is: 128 in the middle.
struct Buttons {
    u32 held{};
    u8 stick_x{128u};
    u8 stick_y{128u};
};

// Writes them `count` times into `data`, for sceCtrlReadBufferPositive. Returns `count` or an error.
s32 write_buttons(u32 data, u32 count, Buttons buttons);

}  // namespace gt::host
