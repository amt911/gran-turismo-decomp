// What the game asks of the screen and of the graphics chip. Codes: PPSSPP v1.20.4, Core/HLE/ErrorCodes.h.
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/screen.hpp"

#include <map>

namespace gt {
namespace {

using host::load;
using host::memory;

constexpr s32 kWrongValue = static_cast<s32>(0x80000107u), kWrongNumber = static_cast<s32>(0x80000100u), kWrongAddress = static_cast<s32>(0x800200D3u);
constexpr u32 kGraphicsMemory = 0x04000000u, kGraphicsMemoryBytes = 0x00200000u;

// The functions of the game that want to know of a list, as the game gives them.
struct Callbacks {
    u32 signal{};
    u32 signal_argument{};
    u32 end{};
    u32 end_argument{};
};

host::ScreenSize size;
std::map<s32, Callbacks> callbacks;
s32 next_callback{0x700};
s32 next_list{1};

}  // namespace

void host::start_screen() {
    size = {};
    callbacks.clear();
    next_callback = 0x700;
    next_list = 1;
}

host::ScreenSize host::screen_size() { return size; }

s32 host::display_set_mode(s32 mode, s32 width, s32 height) {
    if (mode != 0 || width <= 0 || width > 480 || height <= 0 || height > 272) return kWrongValue;
    size = {static_cast<u32>(width), static_cast<u32>(height)};
    return 0;
}

s32 host::display_set_frame_buf(u32 buffer, s32 buffer_width, s32 format, s32 sync) {
    if (buffer != 0u && !memory().contains(buffer, 4u)) return kWrongAddress;
    if (format < 0 || format > 3 || sync < 0 || sync > 1) return kWrongValue;
    show({buffer, static_cast<u32>(buffer_width), static_cast<u32>(format), static_cast<u32>(sync)});
    return 0;
}

u32 host::ge_edram_get_addr() { return kGraphicsMemory; }
u32 host::ge_edram_get_size() { return kGraphicsMemoryBytes; }

s32 host::ge_set_callback(u32 functions) {
    if (functions == 0u || !memory().contains(functions, sizeof(Callbacks))) return kWrongAddress;
    callbacks[next_callback] = load<Callbacks>(functions);
    return next_callback++;
}

s32 host::ge_unset_callback(u32 callback) { return callbacks.erase(static_cast<s32>(callback)) == 1u ? 0 : kWrongNumber; }

s32 host::ge_list_enqueue(u32 list, u32, s32 callback, u32) {
    const Drawn drawn = draw(list);
    if (const auto wanted = callbacks.find(callback); wanted != callbacks.end() && wanted->second.end != 0u && drawn.has_end)
        call_when_drawn(callback, wanted->second.end, drawn.number, wanted->second.end_argument);
    return next_list++;
}

s32 host::ge_list_sync(u32, u32) {
    wait_until_drawn(2);
    return 0;
}

s32 host::ge_draw_sync(u32) {
    wait_until_drawn(1);
    return 0;
}

}  // namespace gt
