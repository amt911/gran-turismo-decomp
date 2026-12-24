// Structured rewrites of functions from 08BFA3E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFA3E0_r2267 {

using namespace gt::game::structured;

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer: a half that fits is
// parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated, the left side merged by recursion
// and the right side by going round again.
void func_08BFA3E0(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    u32 middle = argument(ctx, 1);
    u32 last = argument(ctx, 2);
    s32 len1 = signed_of(argument(ctx, 3));
    s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const u32 size = argument(ctx, 6);
    u32 extra = argument(ctx, 7);
    for (;;) {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(4u), last);
        if (len2 < len1) {
            if (signed_of(size) >= len2) {
                u32 parked_end = buffer;
                const s32 count = signed_of(last - middle) >> 3;
                for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                    const u32 low = word(rt, middle + i * 8u), high = word(rt, middle + i * 8u + 4u);
                    put(rt, parked_end, low);
                    put(rt, parked_end + 4u, high);
                }
                tail_call(ctx, 0x08BF9C34u, {first, middle, buffer, parked_end, word(rt, frame.at(4u)), buffer, size, extra});
                return;
            }
        } else if (signed_of(size) >= len1) {
            u32 parked_end = buffer;
            const s32 count = signed_of(middle - first) >> 3;
            for (s32 i = 0; i < count; ++i, parked_end += 8u) {
                const u32 low = word(rt, first + i * 8u), high = word(rt, first + i * 8u + 4u);
                put(rt, parked_end, low);
                put(rt, parked_end + 4u, high);
            }
            give(ctx, buffer);
            tail_call(ctx, 0x08BF9DBCu, {buffer, parked_end, middle, word(rt, frame.at(4u)), first, buffer, size, extra});
            return;
        }
        u32 first_cut;
        s32 left1, left2;
        if (len2 < len1) {
            left1 = len1 / 2;
            first_cut = first + left1 * 8u;
            const u32 found = call(rt, ctx, 0x08BFA370u, {middle, word(rt, frame.at(4u)), first_cut});
            put(rt, frame.at(0u), found);
            left2 = signed_of(found - middle) >> 3;
        } else {
            left2 = len2 / 2;
            const u32 cut = middle + left2 * 8u;
            put(rt, frame.at(0u), cut);
            first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, cut});
            left1 = signed_of(first_cut - first) >> 3;
        }
        const u32 new_middle =
            call(rt, ctx, 0x08BFA134u,
                 {first_cut, middle, word(rt, frame.at(0u)), static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
        const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                               {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
        // The right side: the original jumps back to its own entry.
        first = moved;
        middle = word(rt, frame.at(0u));
        last = word(rt, frame.at(4u));
        len1 -= left1;
        len2 -= left2;
        extra = moved;
    }
}

// Reserves room for a1 words in the vector a0 {begin, end, capacity end}: more than 0x3FFFFFFF reports through 0x08B5ADDC;
// when the capacity is smaller it moves the elements to a new block, destroys and frees the old one and stores the new pointers.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x3FFFFFFFu < count) {
        // Should the report return, the count is what it left in a1.
        count = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u}).a1;
    }
    const u32 limit = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(limit - begin) >> 2);
    give(ctx, capacity < count ? 1u : 0u);
    if (!(capacity < count)) return;
    const u32 end = word(rt, vector + 4u);
    const u32 bytes = count * 4u;
    const u32 size_words = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    const u32 old_words = static_cast<u32>(signed_of(word(rt, vector + 8u) - old) >> 2);
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, old_words * 4u, 4u});
    const u32 new_end = fresh + size_words * 4u;
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
}

// vector<char>::insert(vector, position, pointer to the byte): vector is {begin, end, capacity end}. With room the tail
// moves up by one in place; without it the buffer is doubled, copied around the new byte and the old one freed.
void func_08C24AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        u32 old_end = 0u;
        if (end != 0u) {
            put8(rt, end, u8_at(rt, end - 1u));
            end = word(rt, vector + 4u);
            old_end = end;
        }
        put(rt, vector + 4u, end + 1u);
        const u32 count = old_end - 1u - position;
        const u32 byte = u8_at(rt, source);
        call(rt, ctx, guest::memmove, {old_end - count, position, count});
        put8(rt, position, byte);
        return;
    }
    u32 size = end - word(rt, vector);
    if (size == 0xFFFFFFFFu) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB09FCu});
        size = argument(ctx, 0);  // the original goes on with whatever the callee left in a0
    }
    u32 bytes = 1u;
    if (size != 0u) {
        bytes = size << 1;
        if (bytes < size) bytes = 0xFFFFFFFFu;
    }
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08C24A38u, {word(rt, vector), position, buffer, frame.at(2u)});
    if (gap != 0u) put8(rt, gap, u8_at(rt, source));
    const u32 new_end = call(rt, ctx, 0x08C24A38u, {position, word(rt, vector + 4u), gap + 1u, frame.at(1u)});
    call(rt, ctx, 0x08C24A18u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 old_capacity_end = word(rt, vector + 8u);
    if (old_buffer != 0u) call(rt, ctx, 0x08A5BC54u, {old_buffer, old_capacity_end - old_buffer, 4u});
    give(ctx, buffer + bytes);
    put(rt, vector + 8u, buffer + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
}

// reserve(vector {begin, end, capacity end}, wanted) for 16-byte elements: moves them to new storage when the capacity
// is below `wanted`; more than 0x0FFFFFFF elements raises the length error 0x08B5ADDC. Returns 0 when nothing changed,
// else the new end pointer.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        wanted = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu}).a1;
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    give(ctx, capacity < wanted ? 1u : 0u);
    if (!(capacity < wanted)) return;
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    if (old_storage != 0u) call(rt, ctx, 0x08B35254u, {old_storage});
    const u32 new_end = storage + size * 16u;
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, new_end);
}

// (a0 = this, a1 = a signed byte): the object at +0x7C holds a 256-byte table at +0x1D and a flag at +0x1C (0 empty, 1 built,
// 2 mismatch). An empty table is filled 0..255, built by the virtual at +0x1C, compared with memcmp, then the virtual
// at +0x18 is called with the byte; a built one reads the table entry. Without an object it calls 0x08B5A9FC.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {self, byte});
        call(rt, ctx, 0x08C54880u);
        return;
    }
    if (s8_at(rt, object + 0x1Cu) != 0) {
        give(ctx, static_cast<u32>(static_cast<s32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu)))));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, frame.at(0u) + i, i);
    const u32 table = object + 0x1Du;
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, frame.at(0u), frame.at(0x100u), table});
    put8(rt, object + 0x1Cu, 1u);
    const u32 mismatch = call(rt, ctx, guest::memcmp, {frame.at(0u), table, 0x100u});
    if (mismatch != 0u) put8(rt, object + 0x1Cu, 2u);
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, byte});
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s8>(given(ctx)))));
}

} // namespace st_08BFA3E0_r2267
} // namespace gt::game

GT_DECOMP(0x08BFA3E0u, gt::game::st_08BFA3E0_r2267::func_08BFA3E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08BFA3E0_r2267::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08BFA3E0_r2267::func_08C24AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08BFA3E0_r2267::func_08C4F32C, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08BFA3E0_r2267::func_08C5477C, gt::ReturnKind::Word);
