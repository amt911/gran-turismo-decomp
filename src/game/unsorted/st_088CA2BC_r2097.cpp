// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CA2BC_r2097 {

using namespace gt::game::structured;

// Contact probe of the world object at self + 0xC, offered to the listener at self + 0x14 with up to three candidate pairs (low/high first).
// On acceptance point_out (and normal_out, when given) receive the hit; returns the last candidate pair in v0:v1.
void func_088CA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    u32 low = argument(ctx, 2);
    u32 high = argument(ctx, 3);
    const float radius = float_argument(ctx, 0);
    const float extra = float_argument(ctx, 1);
    const u32 point_out = argument(ctx, 4);
    const u32 normal_out = argument(ctx, 5);
    GuestFrame frame(ctx, 0xE0u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0xC4u}, {30u, 0xC0u}, {23u, 0xBCu}, {22u, 0xB8u}, {21u, 0xB4u}, {20u, 0xB0u},
                       {19u, 0xACu}, {18u, 0xA8u}, {17u, 0xA4u}, {16u, 0xA0u}});
    // The caller's f20-f23 (float argument n is f12 + n), saved in the frame.
    put_float(rt, frame.at(0xD0u), float_argument(ctx, 8u));
    put_float(rt, frame.at(0xD4u), float_argument(ctx, 9u));
    put_float(rt, frame.at(0xD8u), float_argument(ctx, 10u));
    put_float(rt, frame.at(0xDCu), float_argument(ctx, 11u));
    put(rt, frame.at(0x38u), 3u);
    put(rt, frame.at(0x3Cu), kind == 4u ? 2u : 0u);
    const u32 world = word(rt, self + 0xCu);
    if (call_virtual(rt, ctx, world, 0x18u, {world}) != 0u) {
        const u32 queried = word(rt, self + 0xCu);
        put(rt, frame.at(0x40u), call_virtual(rt, ctx, queried, 0x24u, {queried, kind}));
    } else {
        put(rt, frame.at(0x40u), 6u);
    }
    const u32 querier = word(rt, self + 0xCu);
    put(rt, frame.at(0x48u), bits_of(extra));
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x4Cu), 0u);
    const u32 helper = call_virtual(rt, ctx, querier, 0x1Cu, {querier});
    call_virtual(rt, ctx, helper, 8u, {helper, word(rt, self + 0xCu), frame.at(0x38u)});
    const float y = -float_at(rt, frame.at(0x64u));
    const float x = float_at(rt, frame.at(0x60u));
    const float z = float_at(rt, frame.at(0x68u));
    const u32 first_low = word(rt, frame.at(0x50u));
    const u32 first_high = word(rt, frame.at(0x54u));
    const u32 second_low = word(rt, frame.at(0x58u));
    const u32 second_high = word(rt, frame.at(0x5Cu));
    put(rt, frame.at(0x90u), first_low);
    put(rt, frame.at(0x94u), first_high);
    call(rt, ctx, 0x089545BCu, {frame.at(0u)});
    put8(rt, frame.at(0x2Cu), 1u);
    put_float(rt, frame.at(4u), radius);
    put_float(rt, point_out, x);
    put_float(rt, point_out + 8u, y);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(8u), y);
    for (u32 attempt = 0u; attempt < 3u; ++attempt) {
        if (attempt == 1u) {
            put(rt, frame.at(0x30u), second_low);
            put(rt, frame.at(0x34u), second_high);
        } else if (attempt == 2u) {
            const u32 saved_low = word(rt, frame.at(0x90u));
            const u32 saved_high = word(rt, frame.at(0x94u));
            put(rt, frame.at(0x30u), saved_low);
            put(rt, frame.at(0x34u), saved_high);
        } else {
            put(rt, frame.at(0x30u), low);
            put(rt, frame.at(0x34u), high);
        }
        const u32 listener = word(rt, self + 0x14u);
        if (listener != 0u) call_virtual(rt, ctx, listener, 0x18u, {listener, frame.at(0u)});
        if (u8_at(rt, frame.at(0x2Cu)) == 0u) {
            const u32 reflect_y = word(rt, frame.at(0xCu));
            low = word(rt, frame.at(0x30u));
            high = word(rt, frame.at(0x34u));
            put(rt, point_out + 4u, reflect_y);
            if (normal_out != 0u) {
                const u32 normal_y = word(rt, frame.at(0x1Cu));
                const u32 normal_x = word(rt, frame.at(0x18u));
                put(rt, frame.at(0x3Cu), normal_y);
                const u32 normal_z = word(rt, frame.at(0x20u));
                put(rt, frame.at(0x38u), normal_x);
                put(rt, frame.at(0x40u), normal_z);
                put(rt, frame.at(0x44u), 0u);
                const float squared = call_float(rt, ctx, 0x08B4A744u, {frame.at(0x38u)});
                const float scale = 1.0f / std::sqrt(squared);
                call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x38u)}, {scale});
                const float unit_y = float_at(rt, frame.at(0x3Cu));
                const float unit_z = float_at(rt, frame.at(0x40u));
                const float unit_x = float_at(rt, frame.at(0x38u));
                put_float(rt, normal_out + 4u, unit_y);
                put_float(rt, normal_out, unit_x);
                put_float(rt, normal_out + 8u, unit_z);
            }
            break;
        }
        if (attempt == 2u) {
            put_float(rt, point_out + 4u, z);
            if (normal_out != 0u) {
                put_float(rt, normal_out + 4u, 1.0f);
                put(rt, normal_out + 8u, 0u);
                put(rt, normal_out, 0u);
            }
        }
    }
    give_pair(ctx, low, high);
}

// (self, destination): size = 0x088D4808(self); when size is above 0x60 the destination is zeroed over size bytes; then the 0x60
// bytes at *(self) are copied there, 16 at a time, at any alignment. v0 = destination + size.
void func_088D5028(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = call(rt, ctx, 0x088D4808u, {self});
    if (signed_of(size - 0x60u) > 0) call(rt, ctx, guest::memset, {destination, 0u, size});
    const u32 source = word(rt, self);
    const bool unaligned = ((source | destination) & 3u) != 0u;
    for (u32 offset = 0u; offset < 0x60u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 from = source + offset + i * 4u;
            block[i] = unaligned ? unaligned_word(rt, from) : word(rt, from);
        }
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 to = destination + offset + i * 4u;
            if (unaligned) {
                put_unaligned(rt, to, block[i]);
            } else {
                put(rt, to, block[i]);
            }
        }
    }
    give(ctx, destination + size);
}

// Returns the byte-swapped halfword at +0x66 of the table behind object a0, at entry a1, sign-extended.
void func_088D61C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 entry = table + argument(ctx, 1) * 2u;
    const u32 halfword = u16_at(rt, entry + 0x66u);
    const u32 swapped = ((halfword & 0xFFu) << 8) | (halfword >> 8);
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s16>(swapped))));
}

// Scans the indices below the count 0x088D9F80(self) returns (asked again before each check) for the first one
// 0x088DB2C8(self, index) accepts; returns that index, or -1 when the count runs out first.
void func_088DB2E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (s32 index = 0;; ++index) {
        const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        if (index >= count) break;
        if (call(rt, ctx, 0x088DB2C8u, {self, static_cast<u32>(index)}) != 0u) {
            give(ctx, static_cast<u32>(index));
            return;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Returns 1 when the object's slot at +0x640 is already set. Otherwise the slot is refilled from +0x63C under the heap lock;
// when it is then set, 0x088E58DC(slot) decides: 0 releases the slot (result 0), else it is finished and set up (result 1).
void func_088DC1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 pending = object + 0xC8u;
    u32 result = 1u;
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, object + 0x640u) == 0u) {
        put8(rt, object + 0x5BCu, 1u);
        put(rt, object + 0x5B0u, 0u);
        call(rt, ctx, 0x088E412Cu, {1u});
        call(rt, ctx, 0x08B344E0u, {pending});
        const u32 loaded = word(rt, object + 0x63Cu);
        put(rt, object + 0x640u, loaded);
        call(rt, ctx, 0x08B3457Cu, {pending});
        call(rt, ctx, 0x088E4160u, {});
        const u32 slot = word(rt, object + 0x640u);
        result = 0u;
        if (slot != 0u) {
            if (call(rt, ctx, 0x088E58DCu, {slot}) == 0u) {
                const u32 owner = word(rt, object + 0x148u);
                const u32 released = word(rt, object + 0x640u);
                const u32 value = call_virtual(rt, ctx, owner, 0x70u, {owner});
                call(rt, ctx, 0x088E49D0u, {released, value});
                put(rt, object + 0x640u, 0u);
            } else {
                call(rt, ctx, 0x088E4B08u,
                     {word(rt, object + 0x640u), 0x088DE6F8u, 0x088DB990u, 0x088E15BCu, object, word(rt, object + 0x124u)});
                call(rt, ctx, 0x088E4B34u, {word(rt, object + 0x640u), 0x088DC128u, object});
                const u32 owner = word(rt, object + 0x148u);
                const u32 finished = word(rt, object + 0x640u);
                const u32 value = call_virtual(rt, ctx, owner, 0x70u, {owner});
                call(rt, ctx, 0x088E49C8u, {finished, value});
                call(rt, ctx, 0x088E5148u, {word(rt, object + 0x640u), 0u, 0u});
                call(rt, ctx, 0x088E4718u, {word(rt, object + 0x640u), 0x088DCBD4u, object});
                result = 1u;
            }
        }
    }
    give(ctx, result);
}

} // namespace st_088CA2BC_r2097
} // namespace gt::game

GT_DECOMP(0x088CA2BCu, gt::game::st_088CA2BC_r2097::func_088CA2BC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088D5028u, gt::game::st_088CA2BC_r2097::func_088D5028, gt::ReturnKind::Word);
GT_DECOMP(0x088D61C4u, gt::game::st_088CA2BC_r2097::func_088D61C4, gt::ReturnKind::Word);
GT_DECOMP(0x088DB2E4u, gt::game::st_088CA2BC_r2097::func_088DB2E4, gt::ReturnKind::Word);
GT_DECOMP(0x088DC1F0u, gt::game::st_088CA2BC_r2097::func_088DC1F0, gt::ReturnKind::Word);
