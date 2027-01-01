// Unit tests for what the game asks of the screen and of the graphics chip (host/platform/screen.cpp). Plain executable, run by CTest.
#include "platform/answers.hpp"
#include "platform/screen.hpp"
#include "platform_stand_in.hpp"
#include "test_runtime.hpp"

#include <cstdio>

namespace {

namespace host = gt::host;
using gt::s32;
using gt::u32;

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr s32 error(u32 code) { return static_cast<s32>(code); }
constexpr s32 kWrongValue = error(0x80000107u), kWrongNumber = error(0x80000100u), kWrongAddress = error(0x800200D3u);
constexpr u32 kFunctions = 0x08900000u, kList = 0x08910000u, kNowhere = 0x10u;

void screen() {
    check(host::screen_size().width == 480u && host::screen_size().height == 272u, "its size before the game says");
    check(host::display_set_mode(1, 480, 272) == kWrongValue && host::display_set_mode(0, 0, 272) == kWrongValue && host::display_set_mode(0, 481, 272) == kWrongValue && host::display_set_mode(0, 480, 0) == kWrongValue &&
              host::display_set_mode(0, 480, 273) == kWrongValue && host::display_set_mode(0, -1, 272) == kWrongValue && host::display_set_mode(0, 480, -1) == kWrongValue && host::screen_size().width == 480u,
          "a size that it cannot have");
    check(host::display_set_mode(0, 368, 207) == 0 && host::screen_size().width == 368u && host::screen_size().height == 207u && host::display_set_mode(0, 480, 272) == 0 && host::screen_size().height == 272u, "its size");

    check(host::display_set_frame_buf(kNowhere, 512, 3, 1) == kWrongAddress && host::display_set_frame_buf(0x04000000u, 512, 4, 1) == kWrongValue && host::display_set_frame_buf(0x04000000u, 512, -1, 1) == kWrongValue &&
              host::display_set_frame_buf(0x04000000u, 512, 3, 2) == kWrongValue && host::display_set_frame_buf(0x04000000u, 512, 3, -1) == kWrongValue && shown.empty(),
          "a picture that is not one");
    check(host::display_set_frame_buf(0x04088000u, 512, 3, 1) == 0 && shown.size() == 1u && shown[0].at == 0x04088000u && shown[0].width == 512u && shown[0].format == 3u && shown[0].when == 1u, "a picture");
    check(host::display_set_frame_buf(0u, 0, 0, 0) == 0 && shown.size() == 2u && shown[1].at == 0u, "or none");
}

void lists_of_orders() {
    check(host::ge_edram_get_addr() == 0x04000000u && host::ge_edram_get_size() == 0x00200000u, "the memory of the graphics chip");
    check(host::ge_list_enqueue(kList, 0u, -1, 0u) == 1 && lists == std::vector<u32>{kList} && called.empty(), "a list");

    for (u32 i = 0u; i < 4u; ++i) host::memory().store32(kFunctions + i * 4u, 0x100u + i);
    host::memory().store32(kFunctions + 0x18u, 0u);
    check(host::ge_set_callback(0u) == kWrongAddress && host::ge_set_callback(kNowhere) == kWrongAddress, "functions that are nowhere");
    const s32 callback = host::ge_set_callback(kFunctions), silent = host::ge_set_callback(kFunctions + 0x10u);
    check(callback == 0x700 && silent == 0x701, "the functions that want to know");
    host::memory().store32(kFunctions + 8u, 0x999u);  // the console has its own copy

    check(host::ge_list_enqueue(kList, 0u, callback, 0u) == 2 && called.empty(), "a list without an end");
    drawn = {true, 0x55u};
    check(host::ge_list_enqueue(kList, 0u, silent, 0u) == 3 && host::ge_list_enqueue(kList, 0u, -1, 0u) == 4 && called.empty(), "nobody wants to know");
    check(host::ge_list_enqueue(kList, 0u, callback, 0u) == 5 && called.size() == 1u && called[0] == std::array<u32, 4>{0x700u, 0x102u, 0x55u, 0x103u}, "the function, the number of the list's end and its argument");
    check(host::ge_unset_callback(0x700u) == 0 && host::ge_unset_callback(0x700u) == kWrongNumber && host::ge_list_enqueue(kList, 0u, callback, 0u) == 6 && called.size() == 1u, "it does not want to know any more");

    check(host::ge_list_sync(6u, 0u) == 0 && host::ge_draw_sync(0u) == 0 && waited == std::vector<int>{2, 1}, "until it is drawn");
    const s32 forgotten = host::ge_set_callback(kFunctions);
    host::display_set_mode(0, 368, 207);
    host::start_screen();
    check(host::ge_list_enqueue(kList, 0u, forgotten, 0u) == 1 && called.size() == 1u && host::ge_set_callback(kFunctions) == 0x700 && host::screen_size().width == 480u, "a new start");
}

}  // namespace

int main() {
    gt::TestRuntime runtime;
    host::start_console(runtime);
    host::start_screen();
    screen();
    lists_of_orders();
    if (failures == 0) std::puts("platform_screen: ok");
    return failures == 0 ? 0 : 1;
}
