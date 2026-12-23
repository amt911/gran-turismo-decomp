// Structured rewrites of functions from 08B32EC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B32EC4 {

using namespace gt::game::structured;

// Constructor of `self` (a0): runs 0x08B219B0 on it, sets the vtable 0x08CDA840, then tail-calls 0x08B34DA8(self + 4).
void func_08B32EC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B219B0u, {self});
        put(rt, self, 0x08CDA840u);
    }
    give(ctx, 0x08CDA840u);
    tail_call(ctx, 0x08B34DA8u, {self + 4u});
}

// (kind, value): for kind 0 or 1 with value 0xFFFF, runs that kind's setup call and tail-calls its second step. Returns what
// that leaves; otherwise 0xFFFF (kind 0 or 1) or 1 (other kinds).
void func_08B33328(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 result = 1u;
    if (kind == 1u) {
        result = 0xFFFFu;
        if (value == 0xFFFFu) {
            {
                GuestFrame frame(ctx, 0x10u);
                give(ctx, result);
                call(rt, ctx, 0x08C19CECu, {0x08D691F0u, 0x08CB54C0u, 0u});
            }
            tail_call(ctx, 0x08B331B0u, {0x08D691D8u});
            return;
        }
    } else if (kind == 0u) {
        result = 0xFFFFu;
        if (value == 0xFFFFu) {
            {
                GuestFrame frame(ctx, 0x10u);
                give(ctx, result);
                call(rt, ctx, 0x08B34DA0u, {0x08D691D8u});
            }
            tail_call(ctx, 0x08C19DB8u, {0x08D691F0u});
            return;
        }
    }
    give(ctx, result);
}

// Removes the entry `object` (a0) from the table at 0x08D6921C: finds its index with 0x08B33898, drops the count at
// 0x08D6925C and shifts the later entries down. Returns 1 when the index was not negative, else 0.
void func_08B33950(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34D40u, {0x08D69214u});
    const u32 found = call(rt, ctx, 0x08B33898u, {object});
    const s32 index = signed_of(found);
    u32 kept = 0u;
    if (index >= 0) {
        kept = 1u;
        const u32 count = word(rt, 0x08D6925Cu);
        const s32 remaining = signed_of(count - 1u);
        put(rt, 0x08D6925Cu, count - 1u);
        if (index < remaining) {
            for (s32 i = 0; i < remaining - index; ++i) {
                const u32 from = 0x08D6921Cu + static_cast<u32>(index + i + 1) * 4u;
                const u32 to = 0x08D6921Cu + static_cast<u32>(index + i) * 4u;
                put(rt, to, word(rt, from));
            }
        }
    }
    call(rt, ctx, 0x08B34D80u, {0x08D69214u});
    give(ctx, kept);
}

// Reallocate (block a0, size a1): gets a new block from 0x08B35DA0(size, size); when both are non-null copies `size` bytes
// from the old one. A non-null old block is then freed, even if the allocation failed. Returns the new block.
void func_08B35E3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 old_block = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08B35DA0u, {size, size});
    if (block != 0u && old_block != 0u) call(rt, ctx, guest::memcpy, {block, old_block, size});
    if (old_block != 0u) call(rt, ctx, guest::free, {old_block});
    give(ctx, block);
}

// (object): finds the first set flag byte in +0x20.. within count +0x24 and, if there is one, walks the list at
// object + 4*index, calling 0x08B2CE7C(word +0x2C, ...) on each node's first word and on the node; then zeroes the
// words and flags +0..+0x2B. Returns object + 0x10.
void func_08B3EBFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, object + 0x24u);
    u32 index = 0u;
    while (index < count && u8_at(rt, object + 0x20u + index) == 0u) ++index;
    if (index < count) {
        u32 node = word(rt, object + index * 4u);
        while (node != 0u) {
            const u32 first = word(rt, node);
            if (first != 0u) call(rt, ctx, 0x08B2CE7Cu, {word(rt, object + 0x2Cu), first});
            const u32 next = word(rt, node + 8u);
            call(rt, ctx, 0x08B2CE7Cu, {word(rt, object + 0x2Cu), node});
            node = next;
        }
    }
    const u32 table = object + 0x10u;
    const u32 flags = object + 0x20u;
    put(rt, table, 0u);
    put8(rt, flags, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, table + 0xCu, 0u);
    put8(rt, flags + 3u, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, table + 4u, 0u);
    put(rt, table + 8u, 0u);
    put8(rt, flags + 1u, 0u);
    put8(rt, flags + 2u, 0u);
    give(ctx, table);
}

// (self, key): finds the first set flag byte in self+0x20.. within count +0x24, then walks the chain at self[index] calling
// 0x08B3F9E0(record + 0x12, key) on each node's record until one answers non-zero; returns that record, or 0.
void func_08B3F144(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, self + 0x24u);
    u32 index = 0u;
    while (index < count && u8_at(rt, self + 0x20u + index) == 0u) ++index;
    if (index < count) {
        for (u32 node = word(rt, self + index * 4u); node != 0u; node = word(rt, node + 8u)) {
            const u32 record = word(rt, node);
            if (call(rt, ctx, 0x08B3F9E0u, {record + 0x12u, key}) != 0u) {
                give(ctx, record);
                return;
            }
        }
    }
    give(ctx, 0u);
}

} // namespace st_08B32EC4
} // namespace gt::game

GT_DECOMP(0x08B32EC4u, gt::game::st_08B32EC4::func_08B32EC4, gt::ReturnKind::Word);
GT_DECOMP(0x08B33328u, gt::game::st_08B32EC4::func_08B33328, gt::ReturnKind::Word);
GT_DECOMP(0x08B33950u, gt::game::st_08B32EC4::func_08B33950, gt::ReturnKind::Word);
GT_DECOMP(0x08B35E3Cu, gt::game::st_08B32EC4::func_08B35E3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B3EBFCu, gt::game::st_08B32EC4::func_08B3EBFC, gt::ReturnKind::Word);
GT_DECOMP(0x08B3F144u, gt::game::st_08B32EC4::func_08B3F144, gt::ReturnKind::Word);
