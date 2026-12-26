// Structured rewrites of functions from 08B32EC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of `self` (a0): runs 0x08B219B0 on it, sets the vtable 0x08CDA840, then tail-calls 0x08B34DA8(self + 4).
GT_FUNCTION(0x08B32EC4u, func_08B32EC4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B219B0(game, self);
        put(game, self, 0x08CDA840u);
    }
    func_08B34DA8(game, self + 4u);
}

// (kind, value): for kind 0 or 1 with value 0xFFFF, runs that kind's setup call and tail-calls its second step. Returns what
// that leaves; otherwise 0xFFFF (kind 0 or 1) or 1 (other kinds).
GT_FUNCTION(0x08B33328u, func_08B33328, Void, (Game &game, u32 kind, u32 value)) {
    if (kind == 1u) {
        if (value == 0xFFFFu) {
            {
                Frame frame(game, 0x10u);
                func_08C19CEC(game, 0x08D691F0u, 0x08CB54C0u, 0u);
            }
            func_08B331B0(game, 0x08D691D8u);
            return;
        }
    } else if (kind == 0u) {
        if (value == 0xFFFFu) {
            {
                Frame frame(game, 0x10u);
                func_08B34DA0(game);
            }
            func_08C19DB8(game, 0x08D691F0u);
            return;
        }
    }
}

// Removes the entry `object` (a0) from the table at 0x08D6921C: finds its index with 0x08B33898, drops the count at
// 0x08D6925C and shifts the later entries down. Returns 1 when the index was not negative, else 0.
GT_FUNCTION(0x08B33950u, func_08B33950, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08B34D40(game, 0x08D69214u);
    const u32 found = func_08B33898(game, object);
    const s32 index = signed_of(found);
    u32 kept = 0u;
    if (index >= 0) {
        kept = 1u;
        const u32 count = word(game, 0x08D6925Cu);
        const s32 remaining = signed_of(count - 1u);
        put(game, 0x08D6925Cu, count - 1u);
        if (index < remaining) {
            for (s32 i = 0; i < remaining - index; ++i) {
                const u32 from = 0x08D6921Cu + static_cast<u32>(index + i + 1) * 4u;
                const u32 to = 0x08D6921Cu + static_cast<u32>(index + i) * 4u;
                put(game, to, word(game, from));
            }
        }
    }
    func_08B34D80(game, 0x08D69214u);
    return kept;
}

// Reallocate (block a0, size a1): gets a new block from 0x08B35DA0(size, size); when both are non-null copies `size` bytes
// from the old one. A non-null old block is then freed, even if the allocation failed. Returns the new block.
GT_FUNCTION(0x08B35E3Cu, gt_libc_realloc, Word, (Game &game, u32 old_block, u32 size)) {
    Frame frame(game, 0x20u);
    const u32 block = static_cast<u32>(gt_libc_malloc(game, size));
    if (block != 0u && old_block != 0u) gt_libc_memcpy(game, block, old_block, size);
    if (old_block != 0u) gt_libc_free(game, old_block);
    return block;
}

// (object): finds the first set flag byte in +0x20.. within count +0x24 and, if there is one, walks the list at
// object + 4*index, calling 0x08B2CE7C(word +0x2C, ...) on each node's first word and on the node; then zeroes the
// words and flags +0..+0x2B. Returns object + 0x10.
GT_FUNCTION(0x08B3EBFCu, func_08B3EBFC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 count = word(game, object + 0x24u);
    u32 index = 0u;
    while (index < count && u8_at(game, object + 0x20u + index) == 0u) ++index;
    if (index < count) {
        u32 node = word(game, object + index * 4u);
        while (node != 0u) {
            const u32 first = word(game, node);
            if (first != 0u) func_08B2CE7C(game, word(game, object + 0x2Cu), first);
            const u32 next = word(game, node + 8u);
            func_08B2CE7C(game, word(game, object + 0x2Cu), node);
            node = next;
        }
    }
    const u32 table = object + 0x10u;
    const u32 flags = object + 0x20u;
    put(game, table, 0u);
    put8(game, flags, 0u);
    put(game, object + 0x28u, 0u);
    put(game, table + 0xCu, 0u);
    put8(game, flags + 3u, 0u);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    put(game, table + 4u, 0u);
    put(game, table + 8u, 0u);
    put8(game, flags + 1u, 0u);
    put8(game, flags + 2u, 0u);
    return table;
}

// (self, key): finds the first set flag byte in self+0x20.. within count +0x24, then walks the chain at self[index] calling
// 0x08B3F9E0(record + 0x12, key) on each node's record until one answers non-zero; returns that record, or 0.
GT_FUNCTION(0x08B3F144u, func_08B3F144, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 count = word(game, self + 0x24u);
    u32 index = 0u;
    while (index < count && u8_at(game, self + 0x20u + index) == 0u) ++index;
    if (index < count) {
        for (u32 node = word(game, self + index * 4u); node != 0u; node = word(game, node + 8u)) {
            const u32 record = word(game, node);
            if (func_08B3F9E0(game, record + 0x12u, key) != 0u) {
                return record;
            }
        }
    }
    return 0u;
}

} // namespace gt::game
