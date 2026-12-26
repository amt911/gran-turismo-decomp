// Structured rewrites of functions from 08A29724 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A29724 {

using namespace gt::game::structured;

// Fills the holder at frame+0x2C (0x08A98A70), stores it into `self` if different, lists up to 0x40 ids of wait
// records (0x08C7A8F0) into frame+0x30, builds a name string (0x08A6BA44) for each in an alloca'd array, looks up
// each record (0x08C7A8F8) and adds its fields to the list at frame+0x2C+0x14 as (key, integer object) entries
// through 0x08A6BBE8; stores the holder into `self` on success, frees the names, destroys the holder.
void func_08A2BDF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x120u);
    const u32 holder = frame.at(0x2Cu);
    put(rt, frame.at(0xD4u), frame.at(0x120u));  // the original stores sp before the alloca
    call(rt, ctx, 0x08A98A70u, {holder});
    const u32 initial = word(rt, holder);
    if (self != holder) call(rt, ctx, guest::holder_reset, {self, initial});

    const u32 ids = frame.at(0x30u);
    const s32 listed = signed_of(call(rt, ctx, 0x08C7A8F0u, {ids, 0x40u, frame.at(0x28u)}));
    u32 count = word(rt, frame.at(0x28u));
    if (listed >= 0) {
        const u32 names_bytes = (count - 1u) * 4u;
        put(rt, frame.at(0xD8u), names_bytes);
        const u32 names = frame.alloca_bytes(names_bytes, 0x22u, 4u);
        if (count != 0u) {
            u32 name = names;
            u32 built = 0u;
            do {
                call(rt, ctx, 0x08A6BA44u, {name});
                ++built;
                name += 4u;
            } while (count != built);
            count = word(rt, frame.at(0x28u));
        }

        bool failed = false;
        if (signed_of(count) > 0) {
            u32 id = ids;
            u32 name = names;
            put(rt, frame.at(0xD0u), 0u);
            do {
                put(rt, frame.at(0x70u), 0x60u);
                if (signed_of(call(rt, ctx, 0x08C7A8F8u, {word(rt, id), frame.at(0x70u)})) < 0) {
                    failed = true;
                    break;
                }
                const auto store = [&](u32 key, u32 slot, u32 value) {
                    const u32 field = call(rt, ctx, 0x08A6BBE8u, {name, key});
                    call(rt, ctx, guest::new_integer_object, {frame.at(slot), value});
                    if (field != frame.at(slot)) call(rt, ctx, guest::holder_reset, {field, word(rt, frame.at(slot))});
                    call(rt, ctx, guest::holder_destroy, {frame.at(slot)});
                };
                const u32 field_id = call(rt, ctx, 0x08A6BBE8u, {name, 0x08CAC04Cu});
                call(rt, ctx, guest::new_integer_object, {frame.at(0x24u), word(rt, id)});
                if (field_id != frame.at(0x24u)) call(rt, ctx, guest::holder_reset, {field_id, word(rt, frame.at(0x24u))});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x24u)});
                store(0x08CAC050u, 0x20u, static_cast<u32>(s8_at(rt, frame.at(0x74u))));
                store(0x08CAC058u, 0x1Cu, word(rt, frame.at(0x78u)));
                store(0x08CAC060u, 0x18u, word(rt, frame.at(0x7Cu)));
                store(0x08CAC068u, 0x14u, word(rt, frame.at(0x88u)));
                store(0x08CAC070u, 0x10u, word(rt, frame.at(0x8Cu)));
                store(0x08CAC078u, 0xCu, word(rt, frame.at(0xA4u)));
                store(0x08CAC080u, 0x8u, word(rt, frame.at(0xA8u)));
                store(0x08CAC088u, 0x4u, word(rt, frame.at(0xACu)));

                u32 list = word(rt, holder);
                if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC044u});
                list += 0x14u;
                call(rt, ctx, 0x08A76ABCu, {frame.at(0u), name});
                const u32 end = word(rt, list + 4u);
                if (end == word(rt, list + 8u)) {
                    call(rt, ctx, 0x08B8A03Cu, {list, end, frame.at(0u)});
                } else {
                    if (end != 0u) {
                        call(rt, ctx, 0x08A76ABCu, {end, frame.at(0u)});
                        put(rt, list + 4u, word(rt, list + 4u) + 4u);
                    } else {
                        put(rt, list + 4u, 4u);
                    }
                }
                call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
                const u32 index = word(rt, frame.at(0xD0u)) + 1u;
                put(rt, frame.at(0xD0u), index);
                id += 4u;
                name += 4u;
                if (!(signed_of(index) < signed_of(word(rt, frame.at(0x28u))))) break;
            } while (true);
        }

        if (!failed && self != holder) call(rt, ctx, guest::holder_reset, {self, word(rt, holder)});
        for (u32 name = names + names_bytes + 4u; name != names;) {
            name -= 4u;
            call(rt, ctx, guest::holder_destroy, {name});
        }
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_08A29724
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A29724;

// Tail call with a0 = 0 and a1 = 0xFFFF (the script destructor for the low-priority slot).
GT_FUNCTION(0x08A29724u, func_08A29724, Word, (Game &game)) {
    return func_08A29688(game, 0u, 0xFFFFu);
}

// Registers the script class `self`: makes a string at frame+0, builds a 0x38-byte block for it, hands it to
// 0x08A76AB4(self, frame+4) and frees the string; then for each of nine (name, handler) pairs checks self[0] and
// calls 0x08B86FB0(self[0], name, handler). Returns self in v0.
GT_FUNCTION(0x08A2982Cu, func_08A2982C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_08A69B3C(game, frame.at(0u), 0x08CABA2Cu);
    const u32 block = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, block, frame.at(0u));
    put(game, frame.at(4u), block);
    func_08A76AB4(game, self, frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    struct Pair {
        u32 name, handler;
    };
    static constexpr Pair kPairs[9] = {
        {0x08CABA4Cu, 0x08A29A4Cu}, {0x08CABA64u, 0x08A29A94u}, {0x08CABA6Cu, 0x08A29AD8u},
        {0x08CABA74u, 0x08A29730u}, {0x08CABA8Cu, 0x08A29FD8u}, {0x08CABAA4u, 0x08A29C9Cu},
        {0x08CABAB4u, 0x08A29BECu}, {0x08CABAC4u, 0x08A29780u}, {0x08CABAE0u, 0x08A29B1Cu},
    };
    for (const Pair &pair : kPairs) {
        const u32 target = word(game, self);
        if (target == 0u) gt_core_null_object_check(game);
        func_08B86FB0(game, target, pair.name, pair.handler);
    }
}

// Tail call with a0 = 1 and a1 = 0xFFFF (the script initializer for the low-priority slot).
GT_FUNCTION(0x08A2A20Cu, func_08A2A20C, Word, (Game &game)) {
    return func_08A2A1BC(game, 1u, 0xFFFFu);
}

// Tail call 0x08A2A50C with the global object at 0x08CF6580; v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A2A5ECu, func_08A2A5EC, Word, (Game &game)) {
    const u32 object = word(game, 0x08CF6580u);
    return func_08A2A50C(game, object);
}

// Loops on 0x08ACBA58(object) until it is non-zero, calling 0x08B2E2B8(1000) then 0x08B1A844() each round; when
// 0x08B1A844 returns non-zero, tail-calls 0x08ACBBF4(object). Returns when 0x08ACBA58 is non-zero.
GT_FUNCTION(0x08A2AA84u, func_08A2AA84, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    for (;;) {
        if ((result = func_08ACBA58(game, object)) != 0u) return result;
        func_08B2E2B8(game, 0x3E8u);
        if (func_08B1A844(game) != 0u) break;
    }
    frame.close();
    return func_08ACBBF4(game, object);
}

// Tail call with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A2D1ACu, func_08A2D1AC, Word, (Game &game)) {
    return func_08A2D15C(game, 1u, 0xFFFFu);
}

// Combines `value` with `self` through 0x08B0979C, builds a handle at frame+0 (0x08A2D338, checked with
// 0x08CAC2A8), reads its object (0x08A2D1B8), merges (0x08B0A034), stores a bool object into frame+4
// (0x08A97A6C), resets `self` to it if different, then destroys both; returns the last destroy's v0.
GT_FUNCTION(0x08A2D434u, MPDINetworkUserId_isMe, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 handle = frame.at(0u);
    const u32 record = frame.at(4u);
    const u32 resolved = func_08B0979C(game);
    func_08A2D338(game, handle, value);
    const u32 holder = word(game, handle);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 inner = func_08A2D1B8(game, holder);
    const u32 built = func_08B0A034(game, resolved, inner);
    adhoc_new_bool_object(game, record, built);
    if (self != record) gt_core_holder_reset(game, self, word(game, record));
    gt_core_holder_destroy(game, record);
    return gt_core_holder_destroy(game, handle);
}

// Tail call 0x08A2D610 with the global object at 0x08CF6624; v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A2D758u, func_08A2D758, Word, (Game &game)) {
    const u32 object = word(game, 0x08CF6624u);
    return func_08A2D610(game, object);
}

// Tail call 0x08B0939C with the global object at 0x08CF6648; v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A2DFCCu, MPDINetwork_finalize, Void, (Game &game)) {
    func_08B0939C(game);
}

// Tail call 0x08B09448 with the global object at 0x08CF6648; v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A2DFD8u, MPDINetwork_startUpdate, Word, (Game &game)) {
    const u32 object = word(game, 0x08CF6648u);
    return func_08B09448(game, object);
}

} // namespace gt::game

GT_DECOMP(0x08A2BDF0u, gt::game::st_08A29724::func_08A2BDF0, gt::ReturnKind::Void);
