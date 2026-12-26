// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

float add_floats(float a, float b) {
    if (b != b) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    if (a != a) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    return a + b;
}

float div_floats(float a, float b) {
    if (a != a) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    if (b != b) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    return a / b;
}

u32 vcall(Game &game, u32 object, u32 offset, u32 argument) {
    return call_address(game, word(game, word(game, object) + offset), {object, argument}).v0;
}

} // namespace

GT_FUNCTION(0x088C22C8u, func_088C22C8, Void, (Game &game, u32 self)) {
    const u32 inner = self + 4u;
    Frame frame(game, 0x60u);
    func_088BCA5C(game, self);
    const u32 state = word(game, self + 0x24u);
    const u32 mode = u8_at(game, state + 0xA5u);
    if (mode == 7u || mode == 9u) {
        func_088BD0C4(game, self, 0.0f);
        return;
    }
    const s32 ending = static_cast<s8>(u8_at(game, word(game, inner + 4u) + 3u));
    if (ending != 0) {
        if (ending == 2) func_088C4BB0(game, self);
    } else if (mode == 0u) {
        if (u8_at(game, state + 0x10u) != 7u) {
            const u32 member = word(game, self + 0x1Cu);
            const u32 answer = vcall(game, member, 0x24u, 7u);
            if (answer != u8_at(game, state + 0x10u)) func_088BF94C(game, answer, self);
        }
    } else if (mode == 1u || mode == 2u || mode == 4u || mode == 5u) {
        const u32 countdown = u8_at(game, state + 0x52u);
        if (countdown != 0u) put8(game, state + 0x52u, countdown - 1u);
        const u32 entry = func_088DF13C(game, word(game, inner + 8u), word(game, inner + 0xCu));
        const u32 flags = u16_at(game, state + 2u);
        if (u8_at(game, entry + 0x25u) != 0u && (flags & 2u) == 0u) {
            put16(game, state + 2u, flags | 2u);
            put8(game, state + 0x52u, 0x78u);
            const u32 member = word(game, self + 0x1Cu);
            const u32 answer = func_088BF760(game, member, inner);
            const u32 reported = vcall(game, member, 0x24u, answer);
            func_088BF94C(game, reported, self);
        } else {
            const u32 kind = u8_at(game, word(game, self + 0x24u) + 0x10u);
            const u32 member = word(game, self + 0x1Cu);
            if (kind == 7u) {
                u32 answer;
                if (mode == 2u || mode == 4u) {
                    const u32 asked = vcall(game, member, 0x18u, 3u);
                    answer = vcall(game, member, 0x24u, asked != 0u ? 3u : 6u);
                    if (answer == 0xFFFFFFFFu) answer = 6u;
                } else {
                    const u32 index = func_088BF760(game, member, inner);
                    answer = vcall(game, member, 0x24u, index);
                }
                func_088BF94C(game, answer, self);
                if (answer != 3u) func_088BF978(game, 6u, 0u, self);
            } else if (vcall(game, member, 0x18u, 7u) == 0u && vcall(game, member, 0x18u, 3u) != 0u) {
                if (u8_at(game, word(game, inner + 4u) + 0x69Eu) == 4u && kind - 3u >= 2u)
                    func_088BF978(game, 3u, 1u, self);
            }
        }
    }
    const float answer_2 = func_088BEC3C(game, self);
    const float kept = answer_2;
    if (u8_at(game, word(game, self + 0x24u) + 0x12u) != 0u) {
        const u32 counter = word(game, self + 0x2Cu);
        put(game, counter, word(game, counter) & ~1u);
    }
    func_088BC21C(game, self);
    float total = 0.0f;
    for (u32 lane = 0u; lane != 4u; ++lane) {
        const u32 record = word(game, inner + 4u) + 0x70u + lane * 0x118u;
        const u32 element = func_0894268C(game, word(game, inner), lane, u8_at(game, record + 0xE9u));
        total = add_floats(total, float_at(game, element));
    }
    float ratio = div_floats(float_at(game, word(game, inner + 4u) + 0x720u), hot::psp_mul(total, 0.25f));
    if (ratio < 0.0f) ratio = -ratio;
    const u32 buffer = frame.at(4u);
    put_float(game, frame.at(0x18u), ratio);
    put(game, frame.at(0x1Cu), 0u);
    const u32 first = func_088BFE70(game, self, buffer);
    func_088C0738(game, self, buffer);
    const s32 tail = static_cast<s8>(u8_at(game, word(game, inner + 4u) + 3u));
    if (tail != 0) {
        if (tail == 4) return;
    } else if (mode == 0u) {
        return;
    }
    const u32 value = func_088B1A0C(game, word(game, self));
    u32 both = 0u;
    if (value - 2u < 2u) {
        const u32 found = func_088B29FC(game, word(game, self), word(game, inner + 0xCu));
        const u32 step = (u8_at(game, found + 0x3FCu) ^ 1u) != 0u ? 2u : 0u;
        const u32 base = word(game, inner + 4u) + step * 0x118u;
        if (((1u << (u8_at(game, base + 0x159u) & 31u)) & 0x2Cu) != 0u &&
            ((1u << (u8_at(game, base + 0x271u) & 31u)) & 0x2Cu) != 0u)
            both = 1u;
    }
    put(game, frame.at(0x20u), both);
    func_088C10B0(game, self, buffer);
    put(game, frame.at(0u), 0u);
    const float answer_3 = func_088BE248(game, self, buffer, frame.at(0u));
    const float scaled = answer_3;
    func_088BC000(game, self, scaled);
    func_088C12B0(game, self, buffer, first, kept, float_at(game, frame.at(0u)));
}

} // namespace gt::game
