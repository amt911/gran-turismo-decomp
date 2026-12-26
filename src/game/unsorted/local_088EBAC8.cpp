// Functions that share the helpers of this file.
#include "gt/functions/088E.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call(Game &game, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_address(game, target, arguments, {});
    return (result.v0);
}

// 0x08C24358 and its siblings: allocates a 0x24-byte record, constructs it at a1, fills the vtable and the
// four words read from a2/a3, then 0x08A5D414(local, record), 0x08A7C5C8(a0, local) and releases the local.
void construct_record(Game &game, u32 out, u32 argument_value, u32 left, u32 right, u32 vtable) {
    Frame frame(game, 0x30u);
    const u32 local = frame.at(4u);
    const u32 right_first = word(game, right);
    const u32 left_first = word(game, left);
    const u32 right_second = word(game, right + 4u);
    const u32 left_second = word(game, left + 4u);
    const u32 memory = own_call(game, 0x08A5BC20u, {0x24u, 4u});
    own_call(game, 0x08A80214u, {memory, argument_value});
    put(game, memory, vtable);
    put(game, memory + 0x18u, left_second);
    put(game, memory + 0x14u, left_first);
    put(game, memory + 0x20u, right_second);
    put(game, memory + 0x1Cu, right_first);
    put(game, frame.at(0u), memory);
    own_call(game, 0x08A5D414u, {local, frame.at(0u)});
    own_call(game, 0x08A7C5C8u, {out, local});
    own_call(game, 0x08A5B9ECu, {local});
}

} // namespace

// 0x088EBAC8: 0x08B08754(device, 0x088EE14C), the device's virtual slot 0xD4, and when the flag at +0x521
// is set the owner's slot 0x10, three device resets, slot 0xF8, the four reset words, then a tail call to
// the device's slot 0xD8.
GT_FUNCTION(0x088EBAC8u, func_088EBAC8, Word, (Game &game, u32 self)) {
    u32 target = 0u;
    u32 argument_value = 0u;
    {
        Frame frame(game, 0x10u);
        own_call(game, 0x08B08754u, {word(game, self + 0x538u), 0x088EE14Cu});
        own_call(game, word(game, word(game, word(game, self + 0x538u)) + 0xD4u), {word(game, self + 0x538u)});
        if (u8_at(game, self + 0x521u) != 0u) {
            own_call(game, word(game, word(game, self) + 0x10u), {self});
            own_call(game, 0x08B08544u, {word(game, self + 0x538u), 0u, 0u});
            own_call(game, 0x08B0859Cu, {word(game, self + 0x538u), 0u, 0u});
            own_call(game, 0x08B085F4u, {word(game, self + 0x538u), 0u, 0u});
            own_call(game, word(game, word(game, word(game, self + 0x538u)) + 0xF8u), {word(game, self + 0x538u), 0u, 0u});
            put(game, self + 0x580u, 0xFFFFFFFFu);
            put(game, self + 0x578u, 0xFFFFFFFFu);
            put(game, self + 0x57Cu, 0xFFFFFFFFu);
            put8(game, self + 0x588u, 0u);
        }
        argument_value = word(game, self + 0x538u);
        target = word(game, word(game, argument_value) + 0xD8u);
    }
    return call_address(game, target, {argument_value}).v0;
}

// 0x08C2B76C: uninitialised copy of 0xC-byte elements into a2: 0x08A6972C(dest, src), the word at +4, then
// 0x08A76ABC(dest+8, src+8); v0 is the final destination.
GT_FUNCTION(0x08C2B76Cu, func_08C2B76C, Word, (Game &game, u32 source, u32 last, u32 dest)) {
    Frame frame(game, 0x20u);
    while (source != last) {
        if (dest != 0u) {
            own_call(game, 0x08A6972Cu, {dest, source});
            const u32 tail = word(game, source + 4u);
            put(game, dest + 4u, tail);
            own_call(game, 0x08A76ABCu, {dest + 8u, source + 8u});
        }
        source += 0x0Cu;
        dest += 0x0Cu;
    }
    return dest;
}

GT_FUNCTION(0x08C2DA9Cu, func_08C2DA9C, Void, (Game &game, u32 out, u32 argument_value, u32 left, u32 right)) {
    construct_record(game, out, argument_value, left, right, 0x08CD46E8u);
}

GT_FUNCTION(0x08C37934u, func_08C37934, Void, (Game &game, u32 out, u32 argument_value, u32 left, u32 right)) {
    construct_record(game, out, argument_value, left, right, 0x08CD5720u);
}

} // namespace gt::game
