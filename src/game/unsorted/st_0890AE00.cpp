// Structured rewrites of functions from 0890AE00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890AE00 {

using namespace gt::game::structured;

// Checks a stored checksum: 1 when the byte-swapped word at a0 equals the crc32 of the a2 (t0) bytes at a3, else 0.
void func_0890AE00(Runtime &rt, AllegrexContext &ctx) {
    const u32 checksum = argument(ctx, 0);
    const u32 data = argument(ctx, 3);
    const u32 length = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    const u32 stored = word(rt, checksum);
    const u32 seed = call(rt, ctx, guest::crc32, {0u, argument(ctx, 1), argument(ctx, 2)});
    const u32 crc = call(rt, ctx, guest::crc32, {seed, data, length});
    give(ctx, __builtin_bswap32(stored) == crc ? 1u : 0u);
}

// When a0 is 1 and a1 is 0xFFFF, constructs (0x08BDABCC) and then registers (0x08BDA64C) the static object at 0x08CDD7E8.
void func_0890B19C(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    if (priority != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    const u32 block = 0x08CDD7E8u;
    const u32 member = block + 8u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BDABCCu, {block, member, 0u});
    }
    tail_call(ctx, 0x08BDA64Cu, {block, member, block});
}

// Destructor-like cleanup of the object in a0: drops the shared block at +0x100, then releases the six (value, owner)
// pairs from +0x28 down to +0, calling the owner's virtual +0 with the value and clearing both words.
void func_0890B62C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0890B3D0u, {self});
    release_block(rt, ctx, word(rt, self + 0x100u));
    for (u32 offset = 0x28u; offset != 0u; offset -= 8u) {
        const u32 pair = self + offset;
        const u32 owner = word(rt, pair + 4u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, pair)});
            put(rt, pair + 4u, 0u);
            put(rt, pair, 0u);
        }
    }
    const u32 owner = word(rt, self + 4u);
    if (owner != 0u) {
        call_virtual(rt, ctx, owner, 0u, {owner, word(rt, self)});
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
    }
}

// When the words at +0xB8 / +0xBC of the object in a1 are not both zero, stores at a0+8 what 0x08ABC388 answers for the
// key {object+0xC8, object+0xB8} in the table 0x08CA1784.
void func_0890EF6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 field_B8 = word(rt, object + 0xB8u);
    const u32 either = field_B8 | word(rt, object + 0xBCu);
    if (either == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 field_C8 = word(rt, object + 0xC8u);
    put(rt, frame.at(4u), field_B8);
    put(rt, frame.at(0u), field_C8);
    put(rt, out + 8u, call(rt, ctx, 0x08ABC388u, {0x08CA1784u, frame.at(0u), field_B8}));
}

// Updates the state in a0 from the source object in a2 and pushes it to the target in a1: on a new source value (or a
// negative byte +0x28) resets the parameters at +8..+0x14, then hands the source's three vectors and +8 to the target.
void func_0890FAD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 value = call_virtual(rt, ctx, source, 0x24u, {source});
    const s32 state = s8_at(rt, object + 0x28u);
    const u32 previous = word(rt, object + 0x80u);
    put(rt, object + 0x80u, value);
    if (state < 0 || value != previous) {
        put8(rt, object + 0x28u, 0u);
        put8(rt, object + 0x29u, 0xFFu);
        const u32 kind = call_virtual(rt, ctx, source, 0x60u, {source});
        if (kind != 4u) {
            put_float(rt, object + 0x14u, 5.0f);
            put_float(rt, object + 8u, float_of(0x3DCCCCCDu));
            put_float(rt, object + 0x10u, 5.0f);
        }
        put_float(rt, object + 0xCu, 1.0f);
        call(rt, ctx, 0x08AB8720u, {target, 0u, object + 8u});
    }
    call_virtual(rt, ctx, source, 0x10u, {source, frame.at(0u)});
    call(rt, ctx, 0x08AB8A28u, {target, 0u, frame.at(0u)});
    call_virtual(rt, ctx, source, 0x14u, {source, frame.at(0xCu)});
    call(rt, ctx, 0x08AB8930u, {target, 0u, frame.at(0xCu)});
    call_virtual(rt, ctx, source, 0x18u, {source, frame.at(0u)});
    call(rt, ctx, 0x08AB8A04u, {target, 0u, frame.at(0u)});
    call(rt, ctx, 0x08AB897Cu, {target, 0u, 0u}, {float_at(rt, object + 8u)});
}

// Fetches the current node of the source in a3 (its first child if it has children), updates the state a0 / target a1
// from it (0x0890FAD0, f12 passed on), then sets the target's mode and two factors according to the node's kind.
void func_0890FC28(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 source = argument(ctx, 3);
    const float scale = float_argument(ctx, 0);
    float factor = 2.0f;
    float last = 10.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 node = call_virtual(rt, ctx, source, 0xCu, {source, 0u, 0u});
        if (node != 0u) {
            if (signed_of(call_virtual(rt, ctx, node, 8u, {node})) > 0) {
                node = call_virtual(rt, ctx, node, 0xCu, {node, 0u});
            } else {
                node = 0u;
            }
        }
        call(rt, ctx, 0x0890FAD0u, {state, target, node}, {scale});
        const u32 mode = call_virtual(rt, ctx, node, 0x60u, {node});
        call(rt, ctx, 0x08AB8774u, {target, mode == 1u ? 2u : 0u});
        const s32 flag = s8_at(rt, state + 0x28u);
        const u32 info = call_virtual(rt, ctx, node, 0x74u, {node});
        if (call_virtual(rt, ctx, info, 0x18u, {info}) == 0u) {
            if (call_virtual(rt, ctx, info, 0x1Cu, {info}) != 0u) {
                factor = 1.5f;
            } else if (call_virtual(rt, ctx, info, 0x20u, {info}) != 0u) {
                factor = 1.5f;
            } else {
                factor = 1.0f;
                last = 30.0f;
            }
        }
        call(rt, ctx, 0x08AB8970u, {target, static_cast<u32>(flag)}, {factor});
    }
    call(rt, ctx, 0x08AB8768u, {target}, {last});
}

// Pushes the 3-float sample slot of the history at a1 (count byte +0x1AC, capped at 0x80; 12-byte entries at +0x1B0) and
// writes to the vector a0 the average: sums the entries from the top down while shifting them up one. Returns a0.
void func_08911594(Runtime &rt, AllegrexContext &ctx) {
    const u32 sum = argument(ctx, 0);
    const u32 history = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    s32 top = static_cast<s32>(u8_at(rt, history + 0x1ACu));
    s32 count = top + 1;
    u32 stored = static_cast<u32>(count) & 0xFFu;
    if (count >= 0x81) {
        count = 0x80;
        stored = 0x80u;
        top = 0x7F;
    }
    put8(rt, history + 0x1ACu, stored);
    put(rt, sum, 0u);
    put(rt, sum + 4u, 0u);
    put(rt, sum + 8u, 0u);
    for (s32 index = top; index >= 0; --index) {
        const u32 entry = history + 0x1B0u + static_cast<u32>(index) * 12u;
        call(rt, ctx, 0x08B4AA34u, {sum, sum, entry});
        if (index < 0x7F) {
            const u32 x = word(rt, entry), y = word(rt, entry + 4u), z = word(rt, entry + 8u);
            put(rt, entry + 0xCu, x);
            put(rt, entry + 0x10u, y);
            put(rt, entry + 0x14u, z);
        }
    }
    call(rt, ctx, 0x08B4A5E8u, {sum}, {1.0f / static_cast<float>(count)});
    give(ctx, sum);
}

// Calls 0x08911D88(a0, a1, a2), then tail-calls virtual +8 of the object *a1 with (object, 0, a2) when there is one.
void func_08911F48(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08911D88u, {argument(ctx, 0), holder, extra});
    }
    const u32 object = word(rt, holder);
    if (object == 0u) return;
    const u32 method = word(rt, word(rt, object) + 8u);
    give(ctx, method);
    tail_call(ctx, method, {object, 0u, extra});
}

// Per-frame smoothing of the value of a0 under its lock (+0x38): reads the new target from the source (+4) into +0x10,
// moves +0x18 one step towards it when far enough, blends 8% of the remaining gap, then applies it (0x089167B4).
void func_089167E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 lock = object + 0x38u;
    {
        GuestFrame frame(ctx, 0x30u);
        if (word(rt, object + 4u) == 0u) {
            give(ctx, 0u);
            return;
        }
        if (u8_at(rt, object + 8u) == 0u) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, guest::heap_lock, {lock});
        const float current = float_at(rt, object + 0x10u);
        const float target = call_float(rt, ctx, 0x088D2BC8u, {word(rt, object + 4u)}, {current});
        const float previous = float_at(rt, object + 0x18u);
        const u32 source = word(rt, object + 4u);
        put_float(rt, object + 0x10u, target);
        const float gap = std::fabs(target - previous);
        const float half_step = call_float(rt, ctx, 0x088D2C28u, {source}) * 0.5f;
        if (half_step < gap) {
            const u32 again = word(rt, object + 4u);
            const float goal = float_at(rt, object + 0x10u);
            const float limit = call_float(rt, ctx, 0x088D2C28u, {again}) * 0.5f;
            const bool below = goal < limit;
            const u32 third = word(rt, object + 4u);
            const float base = float_at(rt, object + 0x18u);
            const float step = call_float(rt, ctx, 0x088D2C28u, {third});
            put_float(rt, object + 0x18u, below ? base - step : base + step);
        }
        const float value = float_at(rt, object + 0x18u);
        const GuestResult wide_value = call_full(rt, ctx, 0x08B70F28u, {}, {value});
        const u32 value_low = wide_value.v0, value_high = wide_value.v1;
        const float difference = float_at(rt, object + 0x10u) - value;
        const GuestResult wide_difference = call_full(rt, ctx, 0x08B70F28u, {}, {difference});
        // 0x3FB47AE147AE147B is the double 0.08
        const u64 scaled = call_wide(rt, ctx, 0x08B71394u,
                                     {wide_difference.v0, wide_difference.v1, 0x47AE147Bu, 0x3FB47AE1u});
        const u64 sum = call_wide(rt, ctx, 0x08B71328u,
                                  {value_low, value_high, static_cast<u32>(scaled), static_cast<u32>(scaled >> 32)});
        const float result = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(sum), static_cast<u32>(sum >> 32)});
        put_float(rt, object + 0x18u, result);
        call(rt, ctx, 0x089167B4u, {object});
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Resets the object in a0: 0x0890B2F4 on its member at +4, then clears the byte +0x14 and the word +0x10.
void func_08916A50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0890B2F4u, {object + 4u});
    put8(rt, object + 0x14u, 0u);
    put(rt, object + 0x10u, 0u);
}

// Forwards to 0x089280D8 with element a1 of the pointer array at a0+8 and the argument a2.
void func_08917E30(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 element = word(rt, table + index * 4u + 8u);
    tail_call(ctx, 0x089280D8u, {element, argument(ctx, 2)});
}

// Forwards to 0x089272FC with element a1 of the pointer array at a0+8 and the argument a2.
void func_08917E5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 element = word(rt, table + index * 4u + 8u);
    tail_call(ctx, 0x089272FCu, {element, argument(ctx, 2)});
}

} // namespace st_0890AE00
} // namespace gt::game

GT_DECOMP(0x0890AE00u, gt::game::st_0890AE00::func_0890AE00, gt::ReturnKind::Word);
GT_DECOMP(0x0890B19Cu, gt::game::st_0890AE00::func_0890B19C, gt::ReturnKind::Word);
GT_DECOMP(0x0890B62Cu, gt::game::st_0890AE00::func_0890B62C, gt::ReturnKind::Word);
GT_DECOMP(0x0890EF6Cu, gt::game::st_0890AE00::func_0890EF6C, gt::ReturnKind::Word);
GT_DECOMP(0x0890FAD0u, gt::game::st_0890AE00::func_0890FAD0, gt::ReturnKind::Word);
GT_DECOMP(0x0890FC28u, gt::game::st_0890AE00::func_0890FC28, gt::ReturnKind::Word);
GT_DECOMP(0x08911594u, gt::game::st_0890AE00::func_08911594, gt::ReturnKind::Word);
GT_DECOMP(0x08911F48u, gt::game::st_0890AE00::func_08911F48, gt::ReturnKind::Word);
GT_DECOMP(0x089167E8u, gt::game::st_0890AE00::func_089167E8, gt::ReturnKind::Word);
GT_DECOMP(0x08916A50u, gt::game::st_0890AE00::func_08916A50, gt::ReturnKind::Word);
GT_DECOMP(0x08917E30u, gt::game::st_0890AE00::func_08917E30, gt::ReturnKind::Word);
GT_DECOMP(0x08917E5Cu, gt::game::st_0890AE00::func_08917E5C, gt::ReturnKind::Word);
