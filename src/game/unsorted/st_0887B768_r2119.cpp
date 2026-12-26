// Structured rewrites of functions from 0887B768 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887B768_r2119 {

using namespace gt::game::structured;

namespace {

// The epilogue of 08891F04: s0-s6, fp and ra come back from their frame slots, whatever the callees left in them.
static void restore_saved_r2119(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (unsigned i = 0u; i < 7u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x10u + i * 4u));
    ctx.gpr[30] = word(rt, frame.at(0x2Cu));
    ctx.gpr[31] = word(rt, frame.at(0x30u));
}

} // namespace

} // namespace st_0887B768_r2119
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0887B768_r2119;

// Reserves the first free slot (below the pool's count at +0xC) of the pool at a0 for the argument a1, builds its handle
// through 0x088A26E0, marks the bit, bumps the pool's +0x24 counter and notifies the pool's virtuals (0x24, 0x30) and 0x088A1854.
// Returns the slot index, or -1 when the pool is full or the handle failed.
GT_FUNCTION(0x0887B768u, func_0887B768, Word, (Game &game, u32 pool, u32 source)) {
    Frame frame(game, 0x40u);
    const s32 count = s32_at(game, pool + 0xCu);
    if (count <= 0) {
        return 0xFFFFFFFFu;
    }
    const u32 bitmap = pool + 0x28u;
    u32 slot = 0u;
    for (;;) {
        if (slot == 0x18u) break;
        if ((word(game, bitmap + static_cast<u32>(slot >> 5) * 4u) & (1u << (slot & 31u))) == 0u) break;
        slot += 1u;
        if (slot == static_cast<u32>(count)) {
            return 0xFFFFFFFFu;
        }
    }
    const u32 scratch = frame.at(0xCu);
    func_088A79AC(game, scratch, 0u);
    func_088A5820(game, scratch, source);
    put(game, frame.at(0u), 0u);
    put8(game, frame.at(8u), 0u);
    put8(game, frame.at(9u), 1u);
    put(game, frame.at(4u), scratch);
    const u32 handle = func_088A26E0(game, word(game, pool), slot, frame.at(0u));
    const u32 record = pool + slot * 0x38u;
    put(game, record + 0x60u, handle);
    func_088A7548(game, scratch);
    if (word(game, record + 0x60u) == 0u) {
        return 0xFFFFFFFFu;
    }
    if (slot < 0x18u) {
        const u32 cell = bitmap + static_cast<u32>(slot >> 5) * 4u;
        put(game, cell, word(game, cell) | (1u << (slot & 31u)));
    }
    const u32 counter = word(game, pool + 0x24u);
    put(game, pool + 0x24u, with_bit_field(counter, (counter << 2 >> 2) + 1u, 0u, 30u));
    func_0887B40C(game, record + 0x2Cu, 0u, 0u);
    put(game, frame.at(0u), word(game, 0x08C89830u));
    put(game, frame.at(4u), word(game, 0x08C89830u + 4u));
    put(game, frame.at(8u), word(game, 0x08C89830u + 8u));
    put(game, frame.at(0xCu), word(game, 0x08C89824u));
    put(game, frame.at(0x10u), word(game, 0x08C89824u + 4u));
    put(game, frame.at(0x14u), word(game, 0x08C89824u + 8u));
    const u32 owner = word(game, pool);
    call_virtual(game, owner, 0x24u, {owner, slot, word(game, frame.at(0u)), owner, word(game, frame.at(4u)), word(game, frame.at(8u)), word(game, frame.at(0x14u))});
    const u32 reloaded = word(game, pool);
    call_virtual(game, reloaded, 0x30u, {reloaded, slot, frame.at(0u), scratch, 0u, 0u, 0u, word(game, pool + 8u)});
    func_088A1854(game, word(game, pool), slot, frame.at(0u), float_at(game, frame.at(0x10u)));
    return slot;
}

// self = manager, key, ids = u16 id list, count, mode, flag: when 0x088D4C50(word(self+4)+4) is zero, activates the listed
// objects (flag picks the second virtual slot); then for each id (stopping after the first report) resolves a code through
// 0x088D6204 and the 0x0889410C limits and posts a 0x0D record through 0x088936A4(word(self+0x18)).
GT_FUNCTION(0x0888C750u, func_0888C750, Word, (Game &game, u32 self, u32 key, u32 ids, u32 given_count, u32 a4, u32 a5)) {
    u32 result = 0u;
    const u32 given_mode = a4 & 0xFFu;
    const u32 flag = a5 & 0xFFu;
    Frame frame(game, 0xE0u);
    put(game, frame.at(0xA0u), key);
    put(game, frame.at(0xA4u), given_count);
    put(game, frame.at(0xA8u), given_mode);
    const u32 checked = RaceParameter_endless(game, word(game, self + 4u) + 4u);
    const s32 count = s32_at(game, frame.at(0xA4u));
    if (count <= 0) return static_cast<u32>(count);
    if (checked == 0u) {
        u32 cursor = ids;
        s32 i = 0;
        do {
            const u32 object = func_088DA588(game, word(game, self + 4u), u16_at(game, cursor));
            if (object != 0u) {
                call_virtual(game, object, 0x1Cu, {object, 1u});
                if (flag != 0u) {
                    call_virtual(game, object, 0x18u, {object, 1u, 0x50u});
                } else {
                    call_virtual(game, object, 0x14u, {object, 1u});
                }
            }
            ++i;
            cursor += 2u;
        } while (i != s32_at(game, frame.at(0xA4u)));
    }
    u32 cursor = ids;
    s32 done = 0;
    for (;;) {
        const u32 id = u16_at(game, cursor);
        const u32 first_entry = func_088DA788(game, word(game, self + 4u), id);
        const u32 entry = func_088DA1C8(game, word(game, self + 4u), id);
        const u32 resolved = RaceParameter_finish_type(game, word(game, frame.at(0xA0u)));
        u32 code = entry;
        bool report = false;
        u32 report_flag = 0u;
        if (resolved == 0u) {
            if (func_088DB2C8(game, word(game, self + 4u), id) != 0u) {
                report = true;
                code = 0xFFFFFFFFu;
                report_flag = 0u;
                if (word(game, frame.at(0xA8u)) == 0u) {
                    code = func_088DA1C8(game, word(game, self + 4u), id);
                    const u32 limits = func_0889410C(game, word(game, self + 0xCu));
                    const u32 kind = word(game, limits);
                    report_flag = 1u;
                    if (kind == 1u) {
                        const u32 bound = word(game, first_entry + 0x74u);
                        if (!(word(game, limits + 4u) < bound)) code = 0x23u;
                        else if (!(word(game, limits + 8u) < bound)) code = 0x24u;
                        else if (!(word(game, limits + 0xCu) < bound)) code = 0x25u;
                    } else if (kind == 2u) {
                        const s32 bound = static_cast<s32>(func_088DA1C8(game, word(game, self + 4u), id)) + 1;
                        if (!(static_cast<s32>(word(game, limits + 4u)) < bound)) code = 0x23u;
                        else if (!(static_cast<s32>(word(game, limits + 8u)) < bound)) code = 0x24u;
                        else if (!(static_cast<s32>(word(game, limits + 0xCu)) < bound)) code = 0x25u;
                    } else if (kind == 4u) {
                        s32 bound = 0;
                        const u32 source = word(game, word(game, self + 4u) + 0x628u);
                        if (source != 0u) bound = static_cast<s32>(func_088CEF68(game, source));
                        if (!(bound < static_cast<s32>(word(game, limits + 4u)))) code = 0x23u;
                        else if (!(bound < static_cast<s32>(word(game, limits + 8u)))) code = 0x24u;
                        else if (!(bound < static_cast<s32>(word(game, limits + 0xCu)))) code = 0x25u;
                    }
                }
            }
        } else if (resolved == 1u) {
            report = true;
            code = 0xFFFFFFFFu;
            report_flag = 0u;
            if (word(game, frame.at(0xA8u)) == 0u) {
                report_flag = 1u;
                code = func_088DA1C8(game, word(game, self + 4u), id);
            }
        }
        if (report) {
            func_08917AB0(game, word(game, self + 8u));
            const u32 owner = word(game, self + 4u);
            const u32 value = RaceParameter_time_to_finish(game, word(game, frame.at(0xA0u)));
            func_088D6FD4(game, owner, value, report_flag, code);
        }
        const u32 manager = word(game, self + 4u);
        put(game, frame.at(0u), 0xDu);
        ++done;
        put(game, frame.at(0xCu), code);
        put(game, frame.at(8u), id);
        const u32 mode = word(game, frame.at(0xA8u));
        put8(game, frame.at(0x10u), mode);
        const u32 status = func_088DB2C8(game, manager, id);
        put8(game, frame.at(0x11u), status);
        result = func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
        if (s32_at(game, frame.at(0xA4u)) == done || report) return result;
        cursor += 2u;
    }
}

} // namespace gt::game
