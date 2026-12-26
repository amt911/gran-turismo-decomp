// Structured rewrites of functions from 088CF168 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CF168 {

using namespace gt::game::structured;

// (race): per-frame pass over the race's cars (0x2F8 bytes each) that fills the 0x38-byte record of the first car that qualifies.
// The second argument register is carried from each callee to the next call, as the original leaves it.
void func_088E1808(Runtime &rt, AllegrexContext &ctx) {
    const u32 race = argument(ctx, 0);
    const u32 incoming = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    GuestResult last = call_full(rt, ctx, 0x088E4AA8u, {word(rt, race + 0x640u), incoming});
    if (last.v0 == 0u) return;
    const s32 completed = signed_of(word(rt, race + 0x660u) - word(rt, race + 0x65Cu)) >> 4;
    last = call_full(rt, ctx, 0x088DAA8Cu, {race, last.a1});
    if (completed < signed_of(last.v0)) return;
    if (u8_at(rt, race + 0x5B5u) == 0u) last = call_full(rt, ctx, 0x088DC784u, {race, 1u});
    put8(rt, race + 0x5B5u, 1u);
    give(ctx, 1u);
    last = call_full(rt, ctx, 0x088D62FCu, {race + 4u, last.a1});
    last = call_full(rt, ctx, 0x088D9E58u, {race, last.a1});
    if (last.v0 != 0u) {
        const u32 session = word(rt, race + 0x130u);
        last = call_full(rt, ctx, 0x088D5ED0u, {race + 4u, last.a1, word(rt, session + 0x20u), word(rt, session + 0x24u), 0u});
    }
    last = call_full(rt, ctx, 0x088D9C70u, {race, last.a1});
    const u32 now_low = last.v0;
    const u32 now_high = last.v1;
    u32 carried = last.a1;
    for (s32 index = 0;; ++index) {
        last = call_full(rt, ctx, 0x088D9F80u, {race, carried});
        carried = last.a1;
        if (!(index < signed_of(last.v0))) {
            give(ctx, 0u);
            return;
        }
        const u32 number = static_cast<u32>(index);
        const u32 car = word(rt, race + 0xC0u) + number * 0x2F8u;
        if (word(rt, race + 0x640u) != 0u) {
            last = call_full(rt, ctx, 0x088D9E58u, {race, carried});
            carried = last.a1;
            if (last.v0 != 0u && word(rt, car + 0xCu) != 0u) {
                give(ctx, 1u);
                if (word(rt, car + 4u) == 1u) {
                    last = call_full(rt, ctx, 0x088E85E8u, {car, carried});
                    carried = last.a1;
                    if (last.v0 != 0u) {
                        last = call_full(rt, ctx, 0x088E4860u, {word(rt, race + 0x640u), number});
                        const u32 low = last.v0;
                        const u32 high = last.v1;
                        carried = high;
                        const bool started = signed_of(high) > 0 || (high == 0u && low != 0u);
                        if (started && (signed_of(high) < signed_of(now_high) || (high == now_high && low < now_low))) {
                            const u32 found = call(rt, ctx, 0x088E47B4u, {word(rt, race + 0x640u), number});
                            const u32 value = found != 0xFFFFFFFFu ? found : 0u;
                            last = call_full(rt, ctx, 0x088F8A84u, {word(rt, race + 0x14Cu), number, value});
                            const u32 produced = call(rt, ctx, 0x088E7F14u, {car, last.a1});
                            call(rt, ctx, 0x088DD714u, {race, number, produced});
                            carried = call_full(rt, ctx, 0x088E4804u, {word(rt, race + 0x640u), number}).a1;
                        }
                    }
                }
            }
        }
        const u32 state = word(rt, car + 0x1Cu);
        if (state != 1u) continue;
        last = call_full(rt, ctx, 0x088E8394u, {car, frame.at(0u)});
        carried = last.a1;
        if (last.v0 == 0u) continue;
        const u32 kind = word(rt, car + 4u);
        if (kind != 0u) {
            if (kind == 1u && word(rt, frame.at(0u)) == 0u) carried = call_full(rt, ctx, 0x088D6ECCu, {race, number}).a1;
            continue;
        }
        if (word(rt, frame.at(0u)) != state) continue;
        const u32 record = word(rt, race + 0x77Cu) + number * 0x38u;
        const u32 previous = word(rt, record + 0x20u);
        if (previous != 0xFFFFFFFFu) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        put(rt, record + 0x1Cu, car);
        const u32 field_118 = word(rt, race + 0x118u);
        put(rt, record + 0x30u, 0xFFFFFFFFu);
        put(rt, record + 0x34u, 0xFFFFFFFFu);
        put(rt, record + 0x24u, field_118);
        put(rt, record + 0x28u, race);
        put8(rt, record + 0x2Cu, 0u);
        put(rt, record, word(rt, car + 0x1Cu));
        put(rt, record + 4u, word(rt, race + 0x124u));
        put(rt, record + 8u, word(rt, car + 0x24u));
        put(rt, record + 0xCu, word(rt, car + 0x28u));
        const u32 field_2c = word(rt, car + 0x2Cu);
        put(rt, record + 0x10u, previous);
        put(rt, record + 0x14u, field_2c);
        const u32 mark = u8_at(rt, car + 0x19u);
        put8(rt, record + 0x18u, mark);
        put(rt, record + 0x20u, number);
        give(ctx, mark);
        return;
    }
}

} // namespace st_088CF168
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088CF168;

// (self, other): counts over other's entries the non-zero answers of its virtuals +0x9C/+0x90/+0x94/+0x98 (each one gets the previous answer
// as a flag) and returns 0, 1 or 2; the last test compares self's floats at +0x28 and +0x140.
GT_FUNCTION(0x088CF168u, func_088CF168, Word, (Game &game, u32 self, u32 other)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const s32 count = signed_of(call_virtual(game, other, 0x8Cu, {other, other}).v0);
    if (count <= 0) {
        return 1u;
    }
    s32 index = 0;
    u32 total_9c = 0u, total_90 = 0u, total_94 = 0u, total_98 = 0u;
    do {
        const u32 entry = static_cast<u32>(index);
        const u32 flag_9c = call_virtual(game, other, 0x9Cu, {other, entry}).v0 != 0u;
        total_9c += flag_9c;
        const u32 flag_90 = call_virtual(game, other, 0x90u, {other, entry, flag_9c}).v0 != 0u;
        total_90 += flag_90;
        const u32 flag_94 = call_virtual(game, other, 0x94u, {other, entry, flag_90}).v0 != 0u;
        total_94 += flag_94;
        total_98 += call_virtual(game, other, 0x98u, {other, entry, flag_94}).v0 != 0u;
        ++index;
    } while (index != count);
    const u32 all = static_cast<u32>(count);
    if (total_9c == 0u) {
        return 1u;
    } else if (signed_of((result = call_virtual(game, other, 0x88u, {other}).v0)) > 0) {
        return 2u;
    } else if (all == total_90 || all == total_94) {
        return 2u;
    } else if (all == total_98) {
        // v0 stays what the virtual +0x88 returned.
    } else {
        return float_at(game, self + 0x28u) <= float_at(game, self + 0x140u) ? 2u : 0u;
    }
    return result;
}

// (object: owner at +0, member at +4): clears it, drops the owner's child at +0xA4, calls the member's virtual +4 and
// ends in the owner's virtual +4; returns 0 when there is no owner.
GT_FUNCTION(0x088E5A34u, func_088E5A34, Void, (Game &game, u32 object)) {
    u32 owner_table = 0u;
    u32 target = 0u;
    u32 owner = 0u;
    {
        Frame frame(game, 0x10u);
        func_088E59A0(game, object);
        func_088E57CC(game, object);
        const u32 first_owner = word(game, object);
        const u32 first_child = word(game, first_owner + 0xA4u);
        if (first_child != 0u) {
            func_08B2E2B8(game, 0x4E20u);
            u32 holder = word(game, object);
            const u32 child = word(game, holder + 0xA4u);
            if (child != 0u) {
                const u32 table = word(game, child);
                const u32 method = word(game, table + 0x2Cu);
                low_word_before(game, table);
                call_address(game, method, {child});
                put(game, word(game, object) + 0xA4u, 0u);
                holder = word(game, object);
            }
            put(game, holder + 0xA4u, 0u);
        }
        const u32 member = word(game, object + 4u);
        if (member != 0u) {
            const u32 table = word(game, member);
            const u32 method = word(game, table + 4u);
            low_word_before(game, table);
            call_address(game, method, {member});
        }
        owner = word(game, object);
        if (owner == 0u) {
            return;
        }
        owner_table = word(game, owner);
        target = word(game, owner_table + 4u);
    }
    call_address(game, target, {owner});
}

} // namespace gt::game

GT_DECOMP(0x088E1808u, gt::game::st_088CF168::func_088E1808, gt::ReturnKind::Word);
