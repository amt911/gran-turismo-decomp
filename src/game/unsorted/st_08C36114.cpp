// Structured rewrites of functions from 08C36114 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C36114 {

using namespace gt::game::structured;

// Heap sift-down over 12-byte elements { value, string holder, flag byte }, then 0x08C35F34 sifts a copy of *a3 up.
// a0 = heap array, a1 = hole index, a2 = element count, a3 = the element being placed.
void func_08C36114(Runtime &rt, AllegrexContext &ctx) {
    const u32 heap = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 input = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), start);
    put(rt, frame.at(0x14u), input);
    u32 hole = start;
    u32 child = start * 2u + 2u;
    while (signed_of(child) < signed_of(count)) {
        const u32 right = heap + child * 12u;
        const u32 left_index = child - 1u;
        const u32 left = heap + left_index * 12u;
        u32 right_string = word(rt, right + 4u);
        if (right_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        const u32 left_string = word(rt, left + 4u);
        if (left_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        const s32 right_length = s32_at(rt, right_string + 0x14u);
        const s32 left_length = s32_at(rt, left_string + 0x14u);
        u32 chosen_index = left_index;
        u32 chosen = left;
        u32 value;
        if (right_length < left_length) {
            value = word(rt, left);
        } else {
            const u32 right_again = word(rt, right + 4u);
            if (right_again == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
            const u32 left_again = word(rt, left + 4u);
            if (left_again == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
            const s32 right_again_length = s32_at(rt, right_again + 0x14u);
            const s32 left_again_length = s32_at(rt, left_again + 0x14u);
            if (left_again_length < right_again_length) {
                value = word(rt, right);
                chosen_index = child;
                chosen = right;
            } else {
                const u32 right_value = word(rt, right);
                const u32 left_value = word(rt, left);
                if (signed_of(call(rt, ctx, guest::strcmp, {right_value, left_value})) < 0) {
                    value = left_value;
                } else {
                    value = right_value;
                    chosen_index = child;
                    chosen = right;
                }
            }
        }
        const u32 target = heap + hole * 12u;
        put(rt, target, value);
        if (target + 4u != chosen + 4u) call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, chosen + 4u)});
        put8(rt, target + 8u, u8_at(rt, chosen + 8u));
        hole = chosen_index;
        child = chosen_index * 2u + 2u;
    }
    if (count == child) {
        const u32 last_index = child - 1u;
        const u32 last = heap + last_index * 12u;
        const u32 target = heap + hole * 12u;
        put(rt, target, word(rt, last));
        if (target + 4u != last + 4u) call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, last + 4u)});
        put8(rt, target + 8u, u8_at(rt, last + 8u));
        hole = last_index;
    }
    const u32 copy = frame.at(0u);
    const u32 copy_string = frame.at(4u);
    put(rt, frame.at(0u), word(rt, input));
    call(rt, ctx, 0x08AAE214u, {copy_string, input + 4u});
    put8(rt, frame.at(8u), u8_at(rt, input + 8u));
    call(rt, ctx, 0x08C35F34u, {heap, hole, start, copy, copy_string});
    call(rt, ctx, guest::holder_destroy, {copy_string});
}

// Partial sort of the 8-byte pairs: heaps [first a0, middle a1), swaps into it every later pair up to last (a2) that orders
// before the top, then sorts the heap with 0x08C3E450. 0x08C3E380 sifts one pair down.
void func_08C3E4E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    u32 cursor = 0u;  // the original leaves the caller's s0 here when both loops are skipped
    {
        GuestFrame frame(ctx, 0x30u);
        const s32 bytes = signed_of(middle - first);
        const u32 count = static_cast<u32>(bytes >> 3);
        if (bytes >= 16) {
            const s32 last_parent = static_cast<s32>(count - 2u) / 2;
            cursor = first + static_cast<u32>(last_parent) * 8u;
            for (s32 index = last_parent; index >= 0; --index) {
                const u32 low = word(rt, cursor), high = word(rt, cursor + 4u);
                call(rt, ctx, 0x08C3E380u, {first, static_cast<u32>(index), count, 0u, low, high, cursor});
                cursor -= 8u;
            }
        }
        if (middle < last) {
            cursor = middle;
            while (cursor < last) {
                const s32 high = s32_at(rt, cursor + 4u);
                const s32 top_high = s32_at(rt, first + 4u);
                if (top_high < high || (high == top_high && word(rt, first) < word(rt, cursor))) {
                    const u32 top_low = word(rt, first);
                    const u32 top_word = word(rt, first + 4u);
                    const u32 low = word(rt, cursor);
                    const u32 value_high = word(rt, cursor + 4u);
                    put(rt, cursor, top_low);
                    put(rt, cursor + 4u, top_word);
                    call(rt, ctx, 0x08C3E380u, {first, 0u, count, static_cast<u32>(high), low, value_high, cursor});
                }
                cursor += 8u;
            }
        }
    }
    tail_call(ctx, 0x08C3E450u, {first, middle, cursor});
}

// out (a0) = in (a2) * matrix (a1), 3x3 floats. When out and in alias it computes all three components first, stores
// them and returns the bits of out.x; otherwise it writes the three components in order.
void func_08C468E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 in = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (out == in) {
        const float x = float_at(rt, out);
        const float y = float_at(rt, out + 4u);
        const float z = float_at(rt, out + 8u);
        const float new_x = x * float_at(rt, matrix) + 0.0f
            + y * float_at(rt, matrix + 0xCu) + z * float_at(rt, matrix + 0x18u);
        const float new_y = x * float_at(rt, matrix + 4u) + 0.0f
            + y * float_at(rt, matrix + 0x10u) + z * float_at(rt, matrix + 0x1Cu);
        const float new_z = x * float_at(rt, matrix + 8u) + 0.0f
            + y * float_at(rt, matrix + 0x14u) + z * float_at(rt, matrix + 0x20u);
        put(rt, frame.at(0x18u), bits_of(new_x));
        put(rt, frame.at(0x1Cu), bits_of(new_y));
        put(rt, frame.at(0x20u), bits_of(new_z));
        put_float(rt, out, new_x);
        put_float(rt, out + 8u, new_z);
        put_float(rt, out + 4u, new_y);
        give(ctx, bits_of(new_x));
        return;
    }
    const float x = float_at(rt, in);
    const float y = float_at(rt, in + 4u);
    const float z = float_at(rt, in + 8u);
    put_float(rt, out, x * float_at(rt, matrix) + 0.0f + y * float_at(rt, matrix + 0xCu) + z * float_at(rt, matrix + 0x18u));
    put_float(rt, out + 4u, x * float_at(rt, matrix + 4u) + 0.0f + y * float_at(rt, matrix + 0x10u) + z * float_at(rt, matrix + 0x1Cu));
    put_float(rt, out + 8u, x * float_at(rt, matrix + 8u) + 0.0f + y * float_at(rt, matrix + 0x14u) + z * float_at(rt, matrix + 0x20u));
}

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end} a0: moves them to a new block
// and frees the old one. A negative count raises the length error 0x08B5ADDC; no allocation is made for a count of 0.
void func_08C4A4AC(Runtime &rt, AllegrexContext &ctx) {
    u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) < 0) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu});
        vector = argument(ctx, 0);
        count = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 1);
    if (!(capacity < count)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 1);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, vector);
    if (old_block != 0u) {
        give(ctx, size * 2u);
        call(rt, ctx, guest::free, {old_block});
    }
    const u32 new_end = block + size * 2u;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, new_end);
}

// reserve(vector {begin, end, capacity end}, wanted) for 16-byte elements: moves them to new storage when the capacity
// is below `wanted`; more than 0x0FFFFFFF elements raises the length error 0x08B5ADDC.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    u32 vector = argument(ctx, 0);
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});
        vector = argument(ctx, 0);
        wanted = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < wanted)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    if (old_storage != 0u) {
        give(ctx, size * 16u);
        call(rt, ctx, guest::free, {old_storage});
    }
    const u32 new_end = storage + size * 16u;
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, new_end);
}

// (a0 = this, a1 = a signed byte): the object at +0x7C holds a 256-byte table at +0x1D and a flag at +0x1C (0 empty, 1 built,
// 2 mismatch). An empty table is filled 0..255, built by the virtual at +0x1C, compared with guest::memcmp, then the virtual
// at +0x18 is called with the byte; a built one reads the table entry. Without an object it calls 0x08B5A9FC.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {self, byte});
        call(rt, ctx, 0x08C54880u);  // the original runs on into the next function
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

} // namespace st_08C36114
} // namespace gt::game

GT_DECOMP(0x08C36114u, gt::game::st_08C36114::func_08C36114, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E4E8u, gt::game::st_08C36114::func_08C3E4E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C468E4u, gt::game::st_08C36114::func_08C468E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C4A4ACu, gt::game::st_08C36114::func_08C4A4AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08C36114::func_08C4F32C, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08C36114::func_08C5477C, gt::ReturnKind::Word);
