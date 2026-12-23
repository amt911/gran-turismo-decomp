// Structured rewrites of functions from 08A29724 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A29724 {

using namespace gt::game::structured;

// Tail call with a0 = 0 and a1 = 0xFFFF (the script destructor for the low-priority slot).
void func_08A29724(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A29688u, {0u, 0xFFFFu});
}

// Registers the script class `self`: makes a string at frame+0, builds a 0x38-byte block for it, hands it to
// 0x08A76AB4(self, frame+4) and frees the string; then for each of nine (name, handler) pairs checks self[0] and
// calls 0x08B86FB0(self[0], name, handler). Returns self in v0.
void func_08A2982C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CABA2Cu});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {block, frame.at(0u)});
    put(rt, frame.at(4u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(4u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    struct Pair {
        u32 name, handler;
    };
    static constexpr Pair kPairs[9] = {
        {0x08CABA4Cu, 0x08A29A4Cu}, {0x08CABA64u, 0x08A29A94u}, {0x08CABA6Cu, 0x08A29AD8u},
        {0x08CABA74u, 0x08A29730u}, {0x08CABA8Cu, 0x08A29FD8u}, {0x08CABAA4u, 0x08A29C9Cu},
        {0x08CABAB4u, 0x08A29BECu}, {0x08CABAC4u, 0x08A29780u}, {0x08CABAE0u, 0x08A29B1Cu},
    };
    for (const Pair &pair : kPairs) {
        const u32 target = word(rt, self);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CABA44u});
        call(rt, ctx, 0x08B86FB0u, {target, pair.name, pair.handler});
    }
    give(ctx, self);
}

// Tail call with a0 = 1 and a1 = 0xFFFF (the script initializer for the low-priority slot).
void func_08A2A20C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A2A1BCu, {1u, 0xFFFFu});
}

// Tail call 0x08A2A50C with the global object at 0x08CF6580; v0 holds 0x08CF0000 on entry to the callee.
void func_08A2A5EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08CF6580u);
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A2A50Cu, {object});
}

// Loops on 0x08ACBA58(object) until it is non-zero, calling 0x08B2E2B8(1000) then 0x08B1A844() each round; when
// 0x08B1A844 returns non-zero, tail-calls 0x08ACBBF4(object). Returns when 0x08ACBA58 is non-zero.
void func_08A2AA84(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (;;) {
        if (call(rt, ctx, 0x08ACBA58u, {object}) != 0u) return;
        call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
        if (call(rt, ctx, 0x08B1A844u) != 0u) break;
    }
    tail_call(ctx, 0x08ACBBF4u, {object});
}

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

// Tail call with a0 = 1 and a1 = 0xFFFF.
void func_08A2D1AC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A2D15Cu, {1u, 0xFFFFu});
}

// Combines `value` with `self` through 0x08B0979C, builds a handle at frame+0 (0x08A2D338, checked with
// 0x08CAC2A8), reads its object (0x08A2D1B8), merges (0x08B0A034), stores a bool object into frame+4
// (0x08A97A6C), resets `self` to it if different, then destroys both; returns the last destroy's v0.
void func_08A2D434(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 handle = frame.at(0u);
    const u32 record = frame.at(4u);
    const u32 resolved = call(rt, ctx, 0x08B0979Cu, {self, value});
    call(rt, ctx, 0x08A2D338u, {handle, value});
    const u32 holder = word(rt, handle);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC2A8u});
    const u32 inner = call(rt, ctx, 0x08A2D1B8u, {holder});
    const u32 built = call(rt, ctx, 0x08B0A034u, {resolved, inner});
    call(rt, ctx, guest::new_bool_object, {record, built});
    if (self != record) call(rt, ctx, guest::holder_reset, {self, word(rt, record)});
    call(rt, ctx, guest::holder_destroy, {record});
    call(rt, ctx, guest::holder_destroy, {handle});
}

// Tail call 0x08A2D610 with the global object at 0x08CF6624; v0 holds 0x08CF0000 on entry to the callee.
void func_08A2D758(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08CF6624u);
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A2D610u, {object});
}

// Tail call 0x08B0939C with the global object at 0x08CF6648; v0 holds 0x08CF0000 on entry to the callee.
void func_08A2DFCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08CF6648u);
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08B0939Cu, {object});
}

// Tail call 0x08B09448 with the global object at 0x08CF6648; v0 holds 0x08CF0000 on entry to the callee.
void func_08A2DFD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08CF6648u);
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08B09448u, {object});
}

} // namespace st_08A29724
} // namespace gt::game

GT_DECOMP(0x08A29724u, gt::game::st_08A29724::func_08A29724, gt::ReturnKind::Word);
GT_DECOMP(0x08A2982Cu, gt::game::st_08A29724::func_08A2982C, gt::ReturnKind::Word);
GT_DECOMP(0x08A2A20Cu, gt::game::st_08A29724::func_08A2A20C, gt::ReturnKind::Word);
GT_DECOMP(0x08A2A5ECu, gt::game::st_08A29724::func_08A2A5EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A2AA84u, gt::game::st_08A29724::func_08A2AA84, gt::ReturnKind::Word);
GT_DECOMP(0x08A2BDF0u, gt::game::st_08A29724::func_08A2BDF0, gt::ReturnKind::Void);
GT_DECOMP(0x08A2D1ACu, gt::game::st_08A29724::func_08A2D1AC, gt::ReturnKind::Word);
GT_DECOMP(0x08A2D434u, gt::game::st_08A29724::func_08A2D434, gt::ReturnKind::Word);
GT_DECOMP(0x08A2D758u, gt::game::st_08A29724::func_08A2D758, gt::ReturnKind::Word);
GT_DECOMP(0x08A2DFCCu, gt::game::st_08A29724::func_08A2DFCC, gt::ReturnKind::Word);
GT_DECOMP(0x08A2DFD8u, gt::game::st_08A29724::func_08A2DFD8, gt::ReturnKind::Word);
