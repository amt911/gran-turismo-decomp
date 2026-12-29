#include "platform/controls.hpp"

#include "platform/answers.hpp"
#include "platform/console.hpp"

#include <utility>

namespace gt {
namespace {

constexpr s32 kBadPointer = static_cast<s32>(0x80000103u);
constexpr s32 kBadMode = static_cast<s32>(0x80000107u);

u32 mode = 0u;   // 1: with the stick
u32 cycle = 0u;  // 0: once for each picture

struct Sample {
    u32 microsecond{};
    u32 held{};
    u8 stick_x{}, stick_y{}, second_stick_x{128u}, second_stick_y{128u};
    u32 unused{};
};
static_assert(sizeof(Sample) == 16u);

}  // namespace

s32 host::ctrl_set_sampling_mode(u32 wanted) { return wanted > 1u ? kBadMode : static_cast<s32>(std::exchange(mode, wanted)); }
s32 host::ctrl_set_sampling_cycle(u32 wanted) { return static_cast<s32>(std::exchange(cycle, wanted)); }

s32 host::write_buttons(u32 data, u32 count, Buttons buttons) {
    if (count == 0u) return 0;
    if (count > 64u || !memory().contains(data, count * sizeof(Sample))) return kBadPointer;
    const Sample sample{static_cast<u32>(microseconds()), buttons.held, buttons.stick_x, buttons.stick_y};
    for (u32 i = 0u; i < count; ++i) store(data + i * static_cast<u32>(sizeof sample), sample);
    return static_cast<s32>(count);
}

}  // namespace gt
