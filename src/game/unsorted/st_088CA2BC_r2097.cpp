// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CA2BC_r2097 {

using namespace gt::game::structured;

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

GT_DECOMP(0x088D5028u, gt::game::st_088CA2BC_r2097::func_088D5028, gt::ReturnKind::Word);
GT_DECOMP(0x088D61C4u, gt::game::st_088CA2BC_r2097::func_088D61C4, gt::ReturnKind::Word);
GT_DECOMP(0x088DB2E4u, gt::game::st_088CA2BC_r2097::func_088DB2E4, gt::ReturnKind::Word);
GT_DECOMP(0x088DC1F0u, gt::game::st_088CA2BC_r2097::func_088DC1F0, gt::ReturnKind::Word);
