// Structured rewrites of functions from 08935640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08935640 {

using namespace gt::game::structured;

namespace {

// One FPU operation each, kept out of line so the original's `fs op ft` order decides which NaN comes out.
[[gnu::noinline]] static float mul_r157(float fs, float ft) { return psp_mul(fs, ft); }
[[gnu::noinline]] static float add_r157(float fs, float ft) { return fs + ft; }
[[gnu::noinline]] static float sub_r157(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float div_r157(float fs, float ft) { return fs / ft; }

} // namespace

} // namespace st_08935640
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08935640;

// Writes the text a2 into entry a1 of the table at owner (a0): the entry's word +0x10 (or -1 when out of range) is tried
// under the owner's lock (0x08B344E0) with 0x0893A61C; a zero answer copies the text and commits with 0x0893A4AC.
// Returns the table's writer handle at +0xC, or 0 when the index is past the count.
GT_FUNCTION(0x08938984u, func_08938984, Void, (Game &game, u32 owner, u32 index, u32 text)) {
    Frame frame(game, 0x20u);
    const u32 table = word(game, owner + 4u);
    const u32 count = word(game, table + 8u);
    if (index >= count) {
        return;
    }
    const u32 writer = word(game, table + 0xCu);
    u32 record = 0xFFFFFFFFu;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(count)) record = word(game, table + index * 8u + 0x10u);
    const u32 lock = owner + 0x3Cu;
    const u32 slot = owner + 0x28u;
    gt_libc_page_heap_heap_lock(game, lock);
    if (func_0893A61C(game, slot, record, index, text) == 0u) {
        const u32 table_now = word(game, owner + 4u);
        const u32 entry = table_now + index * 8u;
        const u32 target = word(game, owner + 0x24u) + word(game, entry + 0x14u);
        if ((u16_at(game, table_now + 4u) & 1u) != 0u) {
            func_08938940(game, owner, target, text);
        } else {
            gt_libc_memcpy(game, text, target, writer);
        }
        func_0893A4AC(game, slot, record, index, text);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Sets up the state (self+8) from the parameter table (self+0xC) at a scale (f12) capped by the table's float +0x1360:
// scaled vectors, a clamped rate and its angle, the four records of 0x08955300 and two more scaled floats.
GT_FUNCTION(0x08940610u, func_08940610, Void, (Game &game, u32 self, float requested)) {
    Frame frame(game, 0x40u);
    const u32 table = word(game, self + 0xCu);
    float scale = float_at(game, table + 0x1360u);
    const u32 state = word(game, self + 8u);
    if (!(scale < requested)) scale = requested;
    put(game, state + 0x6F8u, 0u);
    put(game, state + 0x6F0u, 0u);
    put(game, state + 0x6F4u, 0u);
    put(game, state + 0x6E4u, 0u);
    put(game, state + 0x6E8u, 0u);
    put(game, state + 0x6ECu, 0u);
    for (u32 axis = 0u; axis < 3u; ++axis) {
        put_float(game, state + 0x6CCu + axis * 4u, mul_r157(scale, float_at(game, state + 0x1Cu + axis * 4u)));
    }
    put(game, state + 0x6D8u, word(game, state + 0x704u));
    const u32 group = table + 0x270u;
    put_float(game, state + 0x6DCu, scale);
    func_0894020C(game, self, scale);
    const u32 handle = func_0895DD80(game, self, 0u, scale);
    func_0895DCAC(game, self, handle);

    const u32 kind = u8_at(game, state + 0x5F8u);
    const float ratio = float_at(game, table + 0x2F0u + kind * 4u);
    put_float(game, state + 0x5F0u, 1.0f);
    put_float(game, state + 0x590u, mul_r157(scale, ratio));
    func_0895BBD8(game, group, state + 0x590u, state + 0x5F0u);

    // Keep the rate between the table's two limits (rpm, turned into radians per second).
    const float per_rpm = float_of(0x3DD67750u);
    const u32 lower_rpm = u16_at(game, table + 0x23Eu);
    float rate = float_at(game, state + 0x590u);
    const float lower = static_cast<float>(signed_of(lower_rpm)) * per_rpm;
    if (rate < lower) {
        rate = lower;
        put_float(game, state + 0x590u, lower);
    } else {
        const float upper = static_cast<float>(signed_of(u16_at(game, table + 0x23Cu))) * per_rpm;
        if (upper < rate) {
            rate = upper;
            put_float(game, state + 0x590u, upper);
        }
    }
    put8(game, state + 0x57Au, 0u);
    const u32 rpm = static_cast<u32>(gt::trunc_word(mul_r157(rate, 60.0f) / float_of(0x40C90FDBu)));
    put16(game, state + 0x58Eu, rpm);
    if (!(float_at(game, table + 0x26Cu) == 0.0f)) {
        put16(game, state + 0x588u, rpm);
        if (0.0f < float_at(game, table + 0x258u)) put16(game, state + 0x58Au, rpm);
        const u32 current = static_cast<u32>(s16_at(game, state + 0x58Eu));
        const float curve = func_0894C240(game, table + 0x170u, current, current, frame.at(0u));
        const u32 current_half = u16_at(game, state + 0x58Eu);
        put_float(game, state + 0x5A4u, curve);
        put_float(game, state + 0x584u, 1.0f);
        put16(game, state + 0x58Cu, current_half);
        put_float(game, state + 0x5A0u, 0.0f);
        put_float(game, state + 0x59Cu, 1.0f);
        put8(game, state + 0x57Bu, 0u);
    }
    put8(game, state + 0x5F9u, 1u);
    put_float(game, state + 0x5ECu, 1.0f);
    put8(game, state + 0x732u, 0xFFFFFFFFu);
    put_float(game, state + 0x6C4u, scale);
    put(game, state + 0x6C8u, 0u);
    put8(game, state + 0x733u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 record = func_08955300(game, self, index);
        put_float(game, record + 0x30u, scale);
        put_float(game, record + 0x34u, scale);
    }
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 overridden = u8_at(game, group + 4u);
        float value = float_at(game, group + 0xB0u + index * 4u);
        if (overridden != 0u) value = float_at(game, group + u8_at(game, group + 2u) * 4u + 0xB0u);
        put_float(game, state + 0x5FCu + index * 4u, mul_r157(scale, value));
    }
    const u32 layout = u8_at(game, table + 0x52u);
    if (layout == 8u) func_08954AEC(game, self);
    func_08957B30(game, self);
    func_0895F41C(game, self);
}

} // namespace gt::game
