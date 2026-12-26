// Functions that share the helpers of this file.
#include "gt/functions/08B0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}

} // namespace

GT_FUNCTION(0x08B07ACCu, func_08B07ACC, Void, (Game &game, u32 self, u32 record, u32 list, float f0)) {
    float kept_f21 = 0.0f;
    float kept_f20 = 0.0f;
    Frame frame(game, 0xF0u);
    const float scale = psp_div(1.0f, f0);
    const float step = hot::psp_mul(scale, float_at(game, self + 0x4Cu));
    const s32 limit = signed_of(((static_cast<u32>(signed_of((word(game, self + 4u) - word(game, self))) >> 4)) * 0xB6DB6DB7u) - 6u);
    // The prologue's float spills are ordinary stores (the memory check at a call compares them): f21 and f20 are
    // saved before the body renames them.
    put_float(game, frame.at(0xE4u), kept_f21);
    put_float(game, frame.at(0xE0u), kept_f20);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    // A byte stored into the frame and read back as a word: the call's first argument word carries the stack's stale
    // upper bytes, as the original's does. put8 truncates 0xB6DB6DB7 to its low byte 0xB7, as the asm's `sb` does.
    put8(game, frame.at(0x40u), 0xB6DB6DB7u);
    const u32 leader = word(game, frame.at(0x40u));
    u32 element_base = word(game, self + 0xCu);
    u32 accumulator = word(game, self);
    u32 exported = word(game, self + 0x18u);
    u32 entry = word(game, record) + static_cast<u32>(s16_at(game, list)) * 0xF0u;
    // The original's frame copies (the cursors it keeps of the tables it walks), in its order.
    put(game, frame.at(0x9Cu), static_cast<u32>(limit));
    put(game, frame.at(0x90u), element_base);
    put(game, frame.at(0x98u), self + 0xCu);
    put(game, frame.at(0x94u), self + 0x18u);
    put(game, frame.at(0xA4u), record + 0x44u);
    put(game, frame.at(0x60u), leader);
    put(game, frame.at(0x68u), entry);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x48u), entry);
    put(game, frame.at(0x44u), record);
    put(game, frame.at(0x50u), leader);
    put(game, frame.at(0x54u), record);
    put(game, frame.at(0x58u), entry);
    put(game, frame.at(0x5Cu), 0u);
    put(game, frame.at(0x64u), record);
    put(game, frame.at(0x6Cu), 0u);
    while (entry != 0u) {
        const s32 first_child = s16_at(game, entry + 0xECu);
        if (first_child >= 0) {
            put16(game, entry + 0xE2u, u16_at(game, entry + 0xE2u) & ~4u);
            const u32 magic = ((static_cast<u32>(signed_of((entry - word(game, record))) >> 4)) * 0xEEEEEEEFu);
            u32 writer = func_08B05788(game, self, entry, magic);
            u32 node = word(game, record + 0x44u) + (static_cast<u32>(first_child) << 3);
            {
                const u32 stale = word(game, frame.at(0x20u));  // read before anything of this function writes it
                put(game, frame.at(0x2Cu), 0u);
                put(game, frame.at(0x70u), stale);
                put(game, frame.at(0x28u), node);
                put(game, frame.at(0x24u), record + 0x44u);
                put(game, frame.at(0x30u), stale);
                put(game, frame.at(0x34u), record + 0x44u);
                put(game, frame.at(0x38u), node);
                put(game, frame.at(0x3Cu), 0u);
                put(game, frame.at(0x74u), record + 0x44u);
                put(game, frame.at(0x78u), node);
                put(game, frame.at(0x7Cu), 0u);
            }
            while (node != 0u) {
                u32 element = word(game, record + 0x60u) + static_cast<u32>(s16_at(game, node + 4u)) * 84u;
                {
                    const u32 stale = word(game, frame.at(0u));
                    put(game, frame.at(0x80u), stale);
                    put(game, frame.at(0x0Cu), 0u);
                    put(game, frame.at(0x08u), element);
                    put(game, frame.at(0x04u), record + 0x60u);
                    put(game, frame.at(0x10u), stale);
                    put(game, frame.at(0x14u), record + 0x60u);
                    put(game, frame.at(0x18u), element);
                    put(game, frame.at(0x1Cu), 0u);
                    put(game, frame.at(0x84u), record + 0x60u);
                    put(game, frame.at(0x88u), element);
                    put(game, frame.at(0x8Cu), 0u);
                }
                while (element != 0u) {
                    const s32 target = s16_at(game, node + 2u);
                    const u32 kind = u8_at(game, element + 0x50u);
                    u32 result;
                    if (target >= 0) {
                        const u32 item = word(game, record) + static_cast<u32>(target) * 0xF0u;
                        const u32 previous = func_08B05788(game, self, item, static_cast<u32>(target));
                        if (kind == 4u) {
                            result = func_08B06C10(game, accumulator, element_base, element, entry, item, writer, previous, step, float_at(game, self + 0x54u));
                        } else if (kind == 5u) {
                            result = func_08B07048(game, accumulator, element_base, element, entry, item, writer, previous, step, float_at(game, self + 0x54u));
                        } else {
                            result = func_08B07630(game, accumulator, element_base, element, entry, item, writer, previous, word(game, self + 0x3Cu), step, float_at(game, self + 0x50u));
                        }
                    } else if (kind == 4u) {
                        result = func_08B063FC(game, accumulator, element_base, element, entry, writer, step, float_at(game, self + 0x54u));
                    } else {
                        result = func_08B066B8(game, accumulator, element_base, element, entry, writer, word(game, self + 0x3Cu), step, float_at(game, self + 0x50u));
                    }
                    put16(game, exported + 2u, result);
                    put16(game, exported, ((static_cast<u32>(signed_of((element - word(game, record + 0x60u))) >> 2)) * 0x3CF3CF3Du));
                    accumulator += result * 112u;
                    exported += 4u;
                    const s32 accumulated = signed_of(result + word(game, self + 0x3Cu));
                    put(game, self + 0x38u, word(game, self + 0x38u) + 1u);
                    put(game, self + 0x3Cu, static_cast<u32>(accumulated));
                    if (!(accumulated < limit) ||
                        !(signed_of(word(game, self + 0x34u)) < signed_of(word(game, self + 0x30u)))) {
                        func_08B05D24(game, self, record, scale);
                        element_base = word(game, self + 0xCu);
                        exported = word(game, self + 0x18u);
                        put(game, self + 0x34u, 0u);
                        put(game, self + 0x38u, 0u);
                        put(game, self + 0x3Cu, 0u);
                        accumulator = word(game, self);
                        writer = func_08B05788(game, self, entry, magic);
                    }
                    const s32 next_element = s16_at(game, element + 0x52u);
                    element = next_element < 0 ? 0u : word(game, record + 0x60u) + static_cast<u32>(next_element) * 84u;
                }
                const s32 next_node = s16_at(game, node + 6u);
                node = next_node < 0 ? 0u : word(game, record + 0x44u) + (static_cast<u32>(next_node) << 3);
            }
        }
        put(game, frame.at(0x6Cu), entry);  // the delay slot's store, before the call
        const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s16>(func_08C46D74(game, entry, frame.at(0x60u), self))));
        entry = signed_of(next) < 0 ? 0u : word(game, record) + next * 0xF0u;
    }
    func_08B05D24(game, self, record, scale);
}

} // namespace gt::game
