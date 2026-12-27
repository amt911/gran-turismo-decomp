// Functions that share the helpers of this file.
#include "gt/functions/088C.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline void restore_floats(Game &game, const GuestFrame &frame, u32 offset, unsigned count) {
    auto &registers = (&game)->ctx;
    for (unsigned n = 0u; n < count; ++n) registers.fpr[20u + n] = float_at(game, frame.at(offset + 4u * n));
}

} // namespace

// Contact probe of the world object at self + 0xC, offered to the listener at self + 0x14 with up to three candidate pairs (low/high first).
// On acceptance out (and norm, when given) receive the hit; returns the last candidate pair in v0:v1.
GT_FUNCTION(0x088CA2BCu, func_088CA2BC, DoubleWord, (Game &game, u32 self, u32 kind, u32 low, u32 high, u32 out, u32 norm, float rad, float extra)) {
    Frame frame(game, 0xE0u);
    const SavedAndReloaded saved(game, frame, {{31u, 0xC4u}, {30u, 0xC0u}, {23u, 0xBCu}, {22u, 0xB8u}, {21u, 0xB4u},
                                              {20u, 0xB0u}, {19u, 0xACu}, {18u, 0xA8u}, {17u, 0xA4u}, {16u, 0xA0u}});
    save_floats(game, frame, 0xD0u, 4u);
    put(game, frame.at(0x38u), 3u);
    put(game, frame.at(0x3Cu), kind == 4u ? 2u : 0u);
    const u32 world = word(game, self + 0xCu);
    if (call_virtual(game, world, 0x18u, {world}).v0 != 0u) {
        const u32 queried = word(game, self + 0xCu);
        put(game, frame.at(0x40u), call_virtual(game, queried, 0x24u, {queried, kind}).v0);
    } else {
        put(game, frame.at(0x40u), 6u);
    }
    const u32 querier = word(game, self + 0xCu);
    put(game, frame.at(0x48u), bits_of(extra));
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x4Cu), 0u);
    const u32 helper = call_virtual(game, querier, 0x1Cu, {querier}).v0;
    call_virtual(game, helper, 8u, {helper, word(game, self + 0xCu), frame.at(0x38u)});
    const float y = -float_at(game, frame.at(0x64u));
    const float x = float_at(game, frame.at(0x60u));
    const float z = float_at(game, frame.at(0x68u));
    const u32 first_low = word(game, frame.at(0x50u));
    const u32 first_high = word(game, frame.at(0x54u));
    const u32 second_low = word(game, frame.at(0x58u));
    const u32 second_high = word(game, frame.at(0x5Cu));
    put(game, frame.at(0x90u), first_low);
    put(game, frame.at(0x94u), first_high);
    func_089545BC(game, frame.at(0u));
    put8(game, frame.at(0x2Cu), 1u);
    put_float(game, frame.at(4u), rad);
    put_float(game, out, x);
    put_float(game, out + 8u, y);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(8u), y);
    for (u32 attempt = 0u; attempt < 3u; ++attempt) {
        if (attempt == 1u) {
            put(game, frame.at(0x30u), second_low);
            put(game, frame.at(0x34u), second_high);
        } else if (attempt == 2u) {
            const u32 saved_low = word(game, frame.at(0x90u));
            const u32 saved_high = word(game, frame.at(0x94u));
            put(game, frame.at(0x30u), saved_low);
            put(game, frame.at(0x34u), saved_high);
        } else {
            put(game, frame.at(0x30u), low);
            put(game, frame.at(0x34u), high);
        }
        const u32 listener = word(game, self + 0x14u);
        if (listener != 0u) call_virtual(game, listener, 0x18u, {listener, frame.at(0u)});
        if (u8_at(game, frame.at(0x2Cu)) == 0u) {
            const u32 reflect_y = word(game, frame.at(0xCu));
            low = word(game, frame.at(0x30u));
            high = word(game, frame.at(0x34u));
            put(game, out + 4u, reflect_y);
            if (norm != 0u) {
                const u32 normal_y = word(game, frame.at(0x1Cu));
                const u32 normal_x = word(game, frame.at(0x18u));
                put(game, frame.at(0x3Cu), normal_y);
                const u32 normal_z = word(game, frame.at(0x20u));
                put(game, frame.at(0x38u), normal_x);
                put(game, frame.at(0x40u), normal_z);
                put(game, frame.at(0x44u), 0u);
                const float squared = func_08B4A744(game, frame.at(0x38u));
                const float scale = 1.0f / std::sqrt(squared);
                func_08B4A6A0(game, frame.at(0x38u), scale);
                const float unit_y = float_at(game, frame.at(0x3Cu));
                const float unit_z = float_at(game, frame.at(0x40u));
                const float unit_x = float_at(game, frame.at(0x38u));
                put_float(game, norm + 4u, unit_y);
                put_float(game, norm, unit_x);
                put_float(game, norm + 8u, unit_z);
            }
            break;
        }
        if (attempt == 2u) {
            put_float(game, out + 4u, z);
            if (norm != 0u) {
                put_float(game, norm + 4u, 1.0f);
                put(game, norm + 8u, 0u);
                put(game, norm, 0u);
            }
        }
    }
    restore_floats(game, frame, 0xD0u, 4u);
    return pair(low, high);
}

} // namespace gt::game
