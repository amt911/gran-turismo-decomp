// Structured rewrites of functions from 0885F66C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Replaces a0 by a0->[0] and tail-calls the method at vtable slot 0x1C (v0 holds the vtable, as the asm leaves it).
GT_FUNCTION(0x08860058u, Organizer_start_game_object_loop, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x1Cu);
    call_address(game, target, {object});
}

// If block (a2) exists and its signed byte +3 is not -1, calls 0x08860AD0(self, a1, code); then tail-calls
// 0x088D7560(self->[0]->[0x5AC], a1, block).
GT_FUNCTION(0x08860AD8u, func_08860AD8, Void, (Game &game, u32 self, u32 arg, u32 block)) {
    {
        Frame frame(game, 0x10u);
        if (block != 0u) {
            const s32 code = s8_at(game, block + 3u);
            if (code != -1) func_08860AD0(game, self, arg, static_cast<u32>(code));
        }
        frame.close();
        func_088D7560(game, word(game, word(game, self) + 0x5ACu), arg, block);
    }
}

// Tail-calls 0x08861168 with the fifth argument cut to a byte.
GT_FUNCTION(0x088612B8u, func_088612B8, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    return func_08861168(game, a0, a1, a2, a3, a4 & 0xFFu);
}

// Copies the derived table of `base` into `out` (returns 0): if base+0x1C34 is set, marks out+0x1C34, runs 0x0888AF70 for
// each of the base+0xD70 words at base+0xD20, then for each of 0x088D9F80(self->[0x5AC]) rows: 0x0888A878 when the
// base row has byte +0x11 and the out row not, 0x0888AD94(out, row, base+0x12B8+0xA8*row), adds the two halfwords at
// base/out+0x1560+0x1B0*row and copies the 100 words at +0x1C.
GT_FUNCTION(0x08861538u, func_08861538, Void, (Game &game, u32 self, u32 out, u32 base)) {
    Frame frame(game, 0x30u);
    if (u8_at(game, base + 0x1C34u) == 0u) {
        return;
    }
    put8(game, out + 0x1C34u, 1u);
    if (s32_at(game, base + 0xD70u) > 0) {
        u32 index = 0u;
        do {
            const u32 value = word(game, base + 0xD20u + 4u * index);
            func_0888AF70(game, out, base + value * 168u);
            index += 1u;
        } while (static_cast<s32>(index) < s32_at(game, base + 0xD70u));
    }
    u32 row = 0u;
    u32 src_row = base + 0x1018u;
    u32 dst_row = out + 0x1018u;
    u32 aux = base + 0x12B8u;
    u32 offset = 0x1560u;
    for (;;) {
        const u32 rows = func_088D9F80(game, word(game, self + 0x5ACu));
        if (static_cast<s32>(row) >= static_cast<s32>(rows)) {
            return;
        }
        if (u8_at(game, src_row + 0x11u) != 0u && u8_at(game, dst_row + 0x11u) == 0u) {
            func_0888A878(game, dst_row, src_row);
        }
        func_0888AD94(game, out, row, aux);
        const u32 dst = out + offset;
        const u32 src = base + offset;
        put16(game, dst, u16_at(game, dst) + u16_at(game, src));
        put16(game, dst + 2u, u16_at(game, dst + 2u) + u16_at(game, src + 2u));
        for (u32 i = 0u; i < 100u; ++i) put(game, dst + 0x1Cu + 4u * i, word(game, src + 0x1Cu + 4u * i));
        row += 1u;
        src_row += 0xA8u;
        dst_row += 0xA8u;
        aux += 0xA8u;
        offset += 0x1B0u;
    }
}

// Takes the try-lock at self->[0]->[0x3FD4] (returns 1 when already held) and rebuilds the view state: stores the four
// byte flags (a2..t1) at +0x3FD8..+0x3FDA, updates the region/panel, redraws through the helpers, notifies and
// releases the lock. Returns 0x088D78EC's answer (1 when skipped).
GT_FUNCTION(0x08861CB0u, func_08861CB0, Word, (Game &game, u32 self, u32 rect, u32 a2, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0x40u);
    const u32 flag_a = a2 & 0xFFu;
    const u32 flag_b = a3 & 0xFFu;
    u32 flag_c = a4 & 0xFFu;
    const u32 flag_d = a5 & 0xFFu;
    u32 result = 1u;
    {
        const u32 lock = word(game, self) + 0x3FD4u;
        const u32 held = word(game, lock);
        if (held != 0u) {
            return result;
        }
        put(game, lock, 1u);
    }
    const u32 view = word(game, word(game, self) + 0x5ACu);
    func_088D65DC(game, frame.at(0u));
    u32 region;
    if (flag_a != 0u) {
        const u32 first = func_0885EE70(game, self);
        const u32 second = func_088915C8(game, first);
        func_08890478(game, second, frame.at(0u));
        region = frame.at(0u);
    } else {
        region = rect != 0u ? rect : view + 0xCu;
    }
    if (flag_d == 0u) {
        func_088D776C(game, view, 1u);
        func_08B1C3E4(game, 0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    func_0889365C(game, word(game, self) + 0x600u);
    put8(game, word(game, self) + 0x3FD8u, flag_a);
    put8(game, word(game, self) + 0x3FD9u, flag_b);
    put8(game, word(game, self) + 0x3FDAu, flag_c);
    u32 object;
    if (flag_c != 0u) {
        func_08918298(game, word(game, self) + 0x5CCu, 0u, 1u, 1u);
        func_08917AB0(game, word(game, self) + 0x5CCu);
        object = word(game, self);
    } else {
        object = word(game, self);
        if (u8_at(game, object + 0x5A9u) != 0u || u8_at(game, object + 0x5AAu) == 0u) {
            func_08918298(game, object + 0x5CCu, flag_a, flag_b, 0u);
            object = word(game, self);
        }
    }
    const u32 width = RaceParameter_start_type(game, region);
    const u32 panel = object + 0x5CCu;
    const u32 height = RaceParameter_online_on(game, region);
    func_08918170(game, panel, width, height);
    if (RaceParameter_online_on(game, region) != 0u) {
        put(game, word(game, word(game, self) + 0x5B8u) + 0x1Cu, 0u);
    } else {
        const u32 owner = word(game, self);
        const u32 table = word(game, owner + 0x5B8u);
        const u32 value = flag_a == 0u ? (flag_c == 0u ? 1u : 0u) : 2u;
        put(game, table + 0x1Cu, value);
    }
    const u32 shown = RaceParameter_online_on(game, region);
    put8(game, view + 0x624u, shown);
    const u32 mode = (flag_c != 0u || flag_a != 0u || flag_b != 0u) ? 1u : 0u;
    const u32 owner = word(game, self);
    flag_c = 1u;
    result = 1u;
    if (u8_at(game, owner + 0x5A9u) != 0u || u8_at(game, owner + 0x5AAu) == 0u) {
        const u32 answer = func_088D78EC(game, view, region, mode);
        result = answer;
        flag_c = answer;
    }
    func_088D776C(game, view, 0u);
    func_088D7744(game, view, 0u);
    func_088D6910(game);
    const u32 hook = word(game, word(game, self) + 0x3F9Cu);
    if (hook != 0u) func_0890F878(game, hook);
    const u32 result_cbfd4 = func_088CBFD4(game);
    const u32 result_edbc = func_0885EDBC(game, self);
    const u32 result_edd4 = func_0885EDD4(game, self);
    func_088CB958(game, result_cbfd4, result_edbc, result_edd4);
    const u32 result_ca548 = func_088CA548(game);
    const u32 result_da4b0 = func_088DA4B0(game, view);
    const u32 result_edbc_2 = func_0885EDBC(game, self);
    func_088CA2B0(game, result_ca548, result_da4b0, result_edbc_2);
    const u32 camera = func_08916474(game);
    func_08916188(game, camera, word(game, view + 0x61Cu));
    const u32 sky = func_088C7F64(game);
    func_088C95C4(game, sky, word(game, view + 0x61Cu), region);
    if (flag_c != 0u) put8(game, word(game, self) + 0x5A9u, 0u);
    func_088D5CF0(game, frame.at(0u));
    return result;
}

// Computes the two remaining extents (a0+0x68 - a0+0x6C*a1, a0+0x78 - a1*a0+0x7C) and tail-calls 0x08863348 with
// (self, first, second, a0+0x68) and t0 = a0+0x7C, t1 = a0+0x6C.
GT_FUNCTION(0x08863600u, func_08863600, Word, (Game &game, u32 self, u32 count)) {
    const u32 extent_a = word(game, self + 0x68u);
    const u32 step_a = word(game, self + 0x6Cu);
    const u32 extent_b = word(game, self + 0x78u);
    const u32 step_b = word(game, self + 0x7Cu);
    return func_08863348(game, self, extent_a - step_a * count, extent_b - count * step_b);
}

} // namespace gt::game
