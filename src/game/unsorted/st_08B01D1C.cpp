// Structured rewrites of functions from 08B01D1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B01D1C {

using namespace gt::game::structured;

// (container, out, key, group, t0, t1, position, kind; on the stack two words and two more vectors): gets or creates the group's
// entry in *out, then finds or builds the element for the key in it and writes its three vectors. Returns the element or 0.
void func_08B01D1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 group = argument(ctx, 3);
    const u32 first_word = argument(ctx, 4);
    const u32 second_word = argument(ctx, 5);
    const u32 position = argument(ctx, 6);
    const u32 kind = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    u32 entry = word(rt, out);
    const u32 first_vector = frame.at(0x48u);
    put(rt, frame.at(0u), key);
    const u32 second_vector = frame.at(0x4Cu);
    if (entry == 0u) {
        entry = call(rt, ctx, 0x08B01804u, {container, group, kind});
        put(rt, out, entry);
        if (entry != 0u) {
            if ((u16_at(rt, entry) & 1u) == 0u) {
                call(rt, ctx, 0x08B01154u, {entry, container});
                entry = word(rt, out);
            }
        } else {
            entry = call(rt, ctx, 0x08B01934u, {container, group, kind});
            put(rt, out, entry);
            if (entry == 0u) {
                give(ctx, 0u);
                return;
            }
            const u32 base = word(rt, container) + group * 240u;
            put16(rt, entry + 6u, u16_at(rt, base + 0xECu));
            const s32 entry_index = signed_of(word(rt, out) - word(rt, container + 0x44u)) >> 3;
            put16(rt, base + 0xECu, static_cast<u32>(entry_index));
            entry = word(rt, out);
        }
    }
    u32 element = call(rt, ctx, 0x08B011F0u,
                       {entry, container, word(rt, frame.at(0u)), first_word, second_word, word(rt, frame.at(0x40u)),
                        word(rt, frame.at(0x44u))});
    if (element == 0u) {
        element = call(rt, ctx, 0x08B01B2Cu,
                       {container, word(rt, frame.at(0u)), first_word, second_word, word(rt, frame.at(0x40u)),
                        word(rt, frame.at(0x44u))});
        if (element == 0u) {
            give(ctx, 0u);
            return;
        }
        // The new element goes at the head of the entry's chain.
        const u32 head_entry = word(rt, out);
        put16(rt, element + 0x52u, u16_at(rt, head_entry + 4u));
        const u32 pool = word(rt, container + 0x60u);
        const u32 offset = static_cast<u32>(signed_of(element - pool) >> 2);
        put16(rt, head_entry + 4u, static_cast<u32>(signed_of(offset) / 21));
    }
    put8(rt, element + 0x51u, 1u);
    // Copy the three vectors: first_vector/second_vector go to +0xC/+0x18, the position to +0.
    put(rt, element + 0xCu, word(rt, first_vector));
    put(rt, element + 0x10u, word(rt, first_vector + 4u));
    put(rt, element + 0x14u, word(rt, first_vector + 8u));
    put(rt, element + 0x18u, word(rt, second_vector));
    put(rt, element + 0x1Cu, word(rt, second_vector + 4u));
    put(rt, element + 0x20u, word(rt, second_vector + 8u));
    put(rt, element + 0u, word(rt, position));
    put(rt, element + 4u, word(rt, position + 4u));
    put(rt, element + 8u, word(rt, position + 8u));
    give(ctx, element);
}

// a0 = pointer to an object o: resets each of o's four tables that is full (its count word equals the number of
// elements between begin and end: 240-byte elements at [o+0, o+4) against o+0x10, 8-byte at [o+0x44, o+0x48) against
// o+0x54, 84-byte at [o+0x60, o+0x64) against o+0x70 and 6-byte at [o+0x7C, o+0x80) against o+0x8C), writing 0xFFFF in
// the halfwords at group + 2 and group + 0 and 0 in the count at group + 4 (groups at o+0xC, o+0x50, o+0x6C, o+0x88),
// then runs the table's callee: 0x08C49A28, 0x08C49B00, 0x08C49C28, and 0x08C49D08 as a tail call for the last.
void func_08B03A48(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, pointer);
        const s32 first_begin = signed_of(word(rt, object) - word(rt, object + 4u));
        const u32 first_count = static_cast<u32>(first_begin >> 4) * 0xEEEEEEEFu;
        if (word(rt, object + 0x10u) == first_count) {
            put16(rt, object + 0xEu, 0xFFFFu);
            put(rt, object + 0x10u, 0u);
            put16(rt, object + 0xCu, 0xFFFFu);
            call(rt, ctx, 0x08C49A28u, {object, word(rt, object), word(rt, object + 4u)});
        }
        const s32 second_begin = signed_of(word(rt, object + 0x44u) - word(rt, object + 0x48u));
        if (word(rt, object + 0x54u) == static_cast<u32>(second_begin >> 3)) {
            put16(rt, object + 0x52u, 0xFFFFu);
            put(rt, object + 0x54u, 0u);
            put16(rt, object + 0x50u, 0xFFFFu);
            call(rt, ctx, 0x08C49B00u, {object + 0x44u, word(rt, object + 0x44u), word(rt, object + 0x48u)});
        }
        const s32 third_begin = signed_of(word(rt, object + 0x60u) - word(rt, object + 0x64u));
        const u32 third_count = static_cast<u32>(third_begin >> 2) * 0x3CF3CF3Du;
        if (word(rt, object + 0x70u) == third_count) {
            put16(rt, object + 0x6Eu, 0xFFFFu);
            put(rt, object + 0x70u, 0u);
            put16(rt, object + 0x6Cu, 0xFFFFu);
            call(rt, ctx, 0x08C49C28u, {object + 0x60u, word(rt, object + 0x60u), word(rt, object + 0x64u)});
        }
        const s32 fourth_begin = signed_of(word(rt, object + 0x7Cu) - word(rt, object + 0x80u));
        const u32 fourth_count = static_cast<u32>(fourth_begin >> 1) * 0xAAAAAAABu;
        if (word(rt, object + 0x8Cu) == fourth_count) {
            put16(rt, object + 0x8Au, 0xFFFFu);
            put(rt, object + 0x8Cu, 0u);
            put16(rt, object + 0x88u, 0xFFFFu);
            give(ctx, fourth_count);  // v0 still holds the count multiplier 0xAAAAAAAB
            tail_call(ctx, 0x08C49D08u, {object + 0x7Cu, word(rt, object + 0x7Cu), word(rt, object + 0x80u)});
            return;
        }
        give(ctx, 0xAAAAAAABu);  // the failed fourth test leaves the multiplier in v0
    }
}

// (self): tail-calls the virtual method at slot +0x20 of `self` with self; v0 keeps self's table for the jump.
void func_08B40148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x20u), {self});
}

} // namespace st_08B01D1C
} // namespace gt::game

GT_DECOMP(0x08B01D1Cu, gt::game::st_08B01D1C::func_08B01D1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B03A48u, gt::game::st_08B01D1C::func_08B03A48, gt::ReturnKind::Word);
GT_DECOMP(0x08B40148u, gt::game::st_08B01D1C::func_08B40148, gt::ReturnKind::Word);
