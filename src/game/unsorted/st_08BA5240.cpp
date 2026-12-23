// Structured rewrites of functions from 08BA5240 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA5240 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 8-byte shared pointers {object, control block} of [source, end) into out (a null out slot is skipped); returns the output end.
static u32 copy_shared_pointers_877(Runtime &rt, AllegrexContext &ctx, u32 source, u32 end, u32 out) {
    for (; source != end; source += 8u, out += 8u) {
        if (out == 0u) continue;
        put(rt, out, word(rt, source));
        const u32 block = word(rt, source + 4u);
        put(rt, out + 4u, block);
        retain_block(rt, ctx, block);
    }
    return out;
}

// Writes the vtable 0x08CC1AA8 at +0xA4 of every 0xAC-byte record in [first, end).
static void set_record_vtables_877(Runtime &rt, AllegrexContext &ctx, u32 first, u32 end) {
    if (first == end) {
        give(ctx, 0x08CC0000u);  // the high half of the address, loaded before the test
        return;
    }
    for (u32 record = first; record != end; record += 0xACu) put(rt, record + 0xA4u, 0x08CC1AA8u);
    give(ctx, 0x08CC1AA8u);
}

} // namespace

// Fills the words (floats) of [first, end) with the one at `value`.
void func_08BA5240(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 value = word(rt, argument(ctx, 2));
    if (first == end) return;
    for (u32 cursor = first; cursor != end; cursor += 4u) put(rt, cursor, value);
    give(ctx, end);
}

// Copies the words of [source, end) to out (a null out slot is skipped); returns the output end.
void func_08BA5264(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 1);
    u32 out = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != end; source += 4u, out += 4u) {
        if (out != 0u) put(rt, out, word(rt, source));
    }
    give(ctx, out);
}

// Copies the words of [source, end) to out (a null out slot is skipped); returns the output end.
void func_08BA52B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 1);
    u32 out = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != end; source += 4u, out += 4u) {
        if (out != 0u) put(rt, out, word(rt, source));
    }
    give(ctx, out);
}

// Destroys and frees the object in the second argument, if any: 0x088829A0 and then 0x08B64654.
void func_08BA542C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088829A0u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// vector<4-byte item>::insert(position, count, *value); the vector is {begin, end, capacity end}. With room the tail moves up
// and the gap is filled; otherwise max(size, count) more items are allocated and the parts copied around the gap.
void func_08BA5470(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 end = word(rt, vector + 4u);
    if (static_cast<u32>(signed_of(capacity_end - end) >> 2) >= count) {
        const u32 value_word = word(rt, value);
        const u32 after = end - position;
        const u32 tail = static_cast<u32>(signed_of(after) >> 2);
        put(rt, frame.at(8u), value_word);
        give(ctx, after);
        if (count < tail) {
            call(rt, ctx, 0x08BA5264u, {end - count * 4u, end, end, frame.at(6u)});
            const u32 bytes = word(rt, frame.at(0x10u)) * 4u;
            const u32 old_end = word(rt, vector + 4u);
            const u32 moved = (end - bytes - position) & ~3u;
            put(rt, vector + 4u, old_end + bytes);
            give(ctx, bytes);
            call(rt, ctx, guest::memmove, {end - moved, position, moved});
            call(rt, ctx, 0x08BA5240u, {position, position + word(rt, frame.at(0x10u)) * 4u, frame.at(8u)});
        } else {
            call(rt, ctx, 0x08BA52E8u, {end, count - tail, frame.at(8u), frame.at(5u)});
            const u32 extra = (word(rt, frame.at(0x10u)) - tail) * 4u;
            const u32 gap_end = word(rt, vector + 4u) + extra;
            put(rt, vector + 4u, gap_end);
            give(ctx, extra);
            call(rt, ctx, 0x08BA52B8u, {position, end, gap_end, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + tail * 4u);
            give(ctx, tail * 4u);
            call(rt, ctx, 0x08BA5240u, {position, end, frame.at(8u)});
        }
        return;
    }
    u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    put(rt, frame.at(8u), size);
    if (0x3FFFFFFFu - size < count) call(rt, ctx, 0x08B5ADDCu, {0x08CA0570u});
    const u32 grow = word(rt, size < count ? frame.at(0x10u) : frame.at(8u));
    const u32 capacity = size + grow;
    const bool overflow = capacity < size;
    const u32 new_bytes = overflow ? 0xFFFFFFFCu : capacity * 4u;
    u32 buffer = 0u;
    if (overflow || capacity != 0u) {
        buffer = call(rt, ctx, guest::malloc, {new_bytes});
        begin = word(rt, vector);
    }
    give(ctx, buffer);
    const u32 gap = call(rt, ctx, 0x08B9A594u, {begin, position, buffer, frame.at(3u)});
    call(rt, ctx, 0x08BA5290u, {gap, word(rt, frame.at(0x10u)), value, frame.at(2u)});
    const u32 inserted = word(rt, frame.at(0x10u));
    const u32 old_end = word(rt, vector + 4u);
    const u32 new_end = call(rt, ctx, 0x08B9A594u, {position, old_end, inserted * 4u + gap, frame.at(1u)});
    const u32 old_begin = word(rt, vector);
    call(rt, ctx, 0x08B9A574u, {old_begin, word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    if (old_buffer != 0u) call(rt, ctx, guest::free, {old_buffer});
    const u32 new_capacity_end = buffer + new_bytes;
    put(rt, vector + 8u, new_capacity_end);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
    give(ctx, new_capacity_end);
}

// Sets the object's two vtable pointers (thunk for the base at -4).
void func_08BA57B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CBF428u);
    put(rt, object + 4u, 0x08CC16A0u);
    give(ctx, 0x08CBF428u);
}

// Sets the object's two vtable pointers.
void func_08BA58F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CBF428u);
    put(rt, object + 4u, 0x08CC16A0u);
    give(ctx, 0x08CBF428u);
}

// Uninitialized copy of the shared pointers [source, end) to out; returns the output end.
void func_08BA7FD4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_shared_pointers_877(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

// Uninitialized copy of the shared pointers [source, end) to out; returns the output end.
void func_08BA90B8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_shared_pointers_877(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

// Sets the vtable of the member at +0xA4 in each 0xAC-byte record of [first, end).
void func_08BAA4E0(Runtime &rt, AllegrexContext &ctx) {
    set_record_vtables_877(rt, ctx, argument(ctx, 0), argument(ctx, 1));
}

// Sets the vtable of the member at +0xA4 in each 0xAC-byte record of [first, end).
void func_08BAAD78(Runtime &rt, AllegrexContext &ctx) {
    set_record_vtables_877(rt, ctx, argument(ctx, 0), argument(ctx, 1));
}

// Tail call to 0x08894CC8 with the difference of two byte values (third minus second argument).
void func_08BABC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 from = argument(ctx, 1) & 0xFFu;
    const u32 to = argument(ctx, 2) & 0xFFu;
    tail_call(ctx, 0x08894CC8u, {argument(ctx, 0), to - from, to});
}

} // namespace st_08BA5240
} // namespace gt::game

GT_DECOMP(0x08BA5240u, gt::game::st_08BA5240::func_08BA5240, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5264u, gt::game::st_08BA5240::func_08BA5264, gt::ReturnKind::Word);
GT_DECOMP(0x08BA52B8u, gt::game::st_08BA5240::func_08BA52B8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA542Cu, gt::game::st_08BA5240::func_08BA542C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5470u, gt::game::st_08BA5240::func_08BA5470, gt::ReturnKind::Word);
GT_DECOMP(0x08BA57B4u, gt::game::st_08BA5240::func_08BA57B4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA58F4u, gt::game::st_08BA5240::func_08BA58F4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7FD4u, gt::game::st_08BA5240::func_08BA7FD4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA90B8u, gt::game::st_08BA5240::func_08BA90B8, gt::ReturnKind::Word);
GT_DECOMP(0x08BAA4E0u, gt::game::st_08BA5240::func_08BAA4E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BAAD78u, gt::game::st_08BA5240::func_08BAAD78, gt::ReturnKind::Word);
GT_DECOMP(0x08BABC90u, gt::game::st_08BA5240::func_08BABC90, gt::ReturnKind::Word);
