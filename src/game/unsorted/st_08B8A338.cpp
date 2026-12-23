// Structured rewrites of functions from 08B8A338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8A338 {

using namespace gt::game::structured;

namespace {

// Order of the (float key, signed tag) records at two addresses: by key, then by tag.
static bool record_less_430(Runtime &rt, u32 left, u32 right) {
    const float left_key = float_at(rt, left), right_key = float_at(rt, right);
    if (left_key < right_key) return true;
    if (right_key < left_key) return false;
    return s32_at(rt, left + 4u) < s32_at(rt, right + 4u);
}

} // namespace

// Tears down the object in a1 (null: nothing): 0x0881A774, then 0x088A7548 on its thirty 8-byte slots from +0x43C downwards,
// then the tail call 0x08B64654(object).
void func_08B8A338(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0881A774u, {object});
        const u32 slots = object + 0x354u;
        const u32 slots_end = object + 0x444u;
        give(ctx, slots);
        if (slots != 0u) {
            u32 slot = slots_end - 8u;
            for (u32 i = 0u; i < 30u; ++i, slot -= 8u) call(rt, ctx, 0x088A7548u, {slot});
        }
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Writes `size` (t0) bytes from `source` (a3) at `offset` (a1) into the buffer of a0, after 0x08B8634C(a0, offset, a2, size) has
// made room. Returns a0.
void func_08B8A43C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    const u32 range = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B8634Cu, {object, offset, range, size, size});
    if (size != 0u) {
        const u32 destination = word(rt, object) + offset;
        if (size == 1u) {
            put8(rt, destination, u8_at(rt, source));
        } else {
            call(rt, ctx, guest::memcpy, {destination, source, size});
        }
    }
    give(ctx, object);
}

// For each 24-byte record in [a0, a1): 0x08B8A644(begin of its buffer +8, end +0xC, a frame slot), then the buffer (when there is
// one) is freed with 0x08A5BC54(buffer, capacity end +0x10 - buffer rounded down to even, 4).
void func_08B8A9E0(Runtime &rt, AllegrexContext &ctx) {
    u32 record = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    for (; record != end; record += 0x18u) {
        call(rt, ctx, 0x08B8A644u, {word(rt, record + 8u), word(rt, record + 0xCu), frame.at(0u)});
        const u32 buffer = word(rt, record + 8u);
        const u32 bytes = (word(rt, record + 0x10u) - buffer) & ~1u;
        give(ctx, buffer);
        if (buffer != 0u) call(rt, ctx, 0x08A5BC54u, {buffer, bytes, 4u});
    }
}

// Makes a 0x18-byte object (vtable 0x08CBEB68, +0x14 = a3), wraps it in a smart pointer on the frame, hands that to
// 0x08A7C5C8(a0, pointer) and destroys the pointer.
void func_08B8D470(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08A69B3Cu, {name});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A98220u, {object, name});
    put(rt, object, 0x08CBEB68u);
    put(rt, object + 0x14u, value);
    give(ctx, 0x08CBEB68u);
    call(rt, ctx, 0x08A69D68u, {name});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {holder, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {owner, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Deleting destructor of a0: calls virtual +4 of the child at +0x38 (when set), runs the base destructor 0x08A7D4E4 and frees the
// 0x3C bytes with 0x08A5BC54.
void func_08B8E0D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 child = word(rt, object + 0x38u);
        put(rt, object, 0x08CBEDF8u);
        if (child != 0u) call_virtual(rt, ctx, child, 4u, {child});
        put(rt, object, 0x08CB7440u);
        give(ctx, 0x08CB7440u);
        call(rt, ctx, 0x08A7D4E4u, {object});
    }
    tail_call(ctx, 0x08A5BC54u, {object, 0x3Cu, 4u});
}

// Erases from a vector (a0, end at +4) of 8-byte elements: moves [a2, end) down to a1, calls 0x08B90DA0 on what is left over and
// pulls the end back. Returns a1.
void func_08B90DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = signed_of(word(rt, vector + 4u) - last) >> 3;
    u32 destination = first;
    u32 source = last;
    for (s32 i = 0; i < count; ++i, source += 8u, destination += 8u) {
        const u32 low = word(rt, source), high = word(rt, source + 4u);
        put(rt, destination, low);
        put(rt, destination + 4u, high);
    }
    call(rt, ctx, 0x08B90DA0u, {destination, word(rt, vector + 4u), frame.at(0u)});
    put(rt, vector + 4u, word(rt, vector + 4u) - ((last - first) & ~7u));
    give(ctx, first);
}

// Unguarded insertion into an ascending run of (float key, signed tag) records that ends at a0: the larger records move up one
// place and the record at a1 goes into the hole.
void func_08B92A3C(Runtime &rt, AllegrexContext &ctx) {
    u32 hole = argument(ctx, 0);
    const float key = float_at(rt, argument(ctx, 1));
    const u32 tag = word(rt, argument(ctx, 1) + 4u);
    for (;;) {
        const u32 previous = hole - 8u;
        const float previous_key = float_at(rt, previous);
        u32 previous_tag;
        if (key < previous_key) {
            previous_tag = word(rt, previous + 4u);
        } else {
            if (previous_key < key) break;
            previous_tag = word(rt, previous + 4u);
            if (signed_of(tag) >= signed_of(previous_tag)) {
                give(ctx, 0u);
                break;
            }
        }
        const u32 previous_bits = word(rt, previous);
        put(rt, hole + 4u, previous_tag);
        put(rt, hole, previous_bits);
        give(ctx, previous_bits);
        hole = previous;
    }
    put_float(rt, hole, key);
    put(rt, hole + 4u, tag);
}

// Quicksort partition of the (float key, signed tag) records in [a0, a1) around the pivot record at a2. Returns the cut.
void func_08B92AA4(Runtime &rt, AllegrexContext &ctx) {
    u32 up = argument(ctx, 0);
    u32 down = argument(ctx, 1);
    const float pivot_key = float_at(rt, argument(ctx, 2));
    const s32 pivot_tag = s32_at(rt, argument(ctx, 2) + 4u);
    for (;;) {
        float up_key = float_at(rt, up);
        while (up_key < pivot_key || (!(pivot_key < up_key) && s32_at(rt, up + 4u) < pivot_tag)) {
            up += 8u;
            up_key = float_at(rt, up);
        }
        for (;;) {
            down -= 8u;
            const float down_key = float_at(rt, down);
            if (pivot_key < down_key) continue;
            if (down_key < pivot_key || pivot_tag >= s32_at(rt, down + 4u)) break;
        }
        if (up >= down) break;
        const u32 low = word(rt, down), high = word(rt, down + 4u);
        const u32 up_tag = word(rt, up + 4u);
        put(rt, up, low);
        put(rt, up + 4u, high);
        up += 8u;
        put(rt, down + 4u, up_tag);
        put_float(rt, down, up_key);
    }
    give(ctx, up);
}

// Insertion sort of the (float key, signed tag) records in [a0, a1): a record below the first one shifts the whole run up and
// goes to the front, any other is inserted by 0x08B92A3C.
void func_08B92C28(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (first == end) return;
    for (u32 next = first + 8u; next != end; next += 8u) {
        const float key = float_at(rt, next);
        const float first_key = float_at(rt, first);
        const u32 tag = word(rt, next + 4u);
        bool to_front = key < first_key;
        if (!to_front && !(first_key < key)) {
            to_front = signed_of(tag) < s32_at(rt, first + 4u);
            if (!to_front) give(ctx, 0u);
        }
        if (to_front) {
            give(ctx, next + 8u);
            const s32 count = signed_of(next - first) >> 3;
            u32 source = next;
            for (s32 i = 0; i < count; ++i) {
                source -= 8u;
                const u32 low = word(rt, source), high = word(rt, source + 4u);
                put(rt, source + 8u, low);
                put(rt, source + 12u, high);
                give(ctx, low);
            }
            put(rt, first + 4u, tag);
            put_float(rt, first, key);
        } else {
            put(rt, frame.at(4u), tag);
            put_float(rt, frame.at(0u), key);
            call(rt, ctx, 0x08B92A3Cu, {next, frame.at(0u)});
        }
    }
}

// Final insertion sort of [a0, a1): up to 16 records go straight to 0x08B92C28; otherwise the first 16 are sorted by it and each
// later one is inserted with 0x08B92A3C.
void func_08B92D1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        if ((signed_of(end - first) >> 3) >= 17) {
            const u32 middle = first + 0x80u;
            give(ctx, 0u);
            call(rt, ctx, 0x08B92C28u, {first, middle});
            for (u32 next = middle; next != end; next += 8u) {
                const u32 high = word(rt, next + 4u), low = word(rt, next);
                put(rt, frame.at(0u), low);
                put(rt, frame.at(4u), high);
                give(ctx, low);
                call(rt, ctx, 0x08B92A3Cu, {next, frame.at(0u)});
            }
            return;
        }
    }
    give(ctx, 1u);
    tail_call(ctx, 0x08B92C28u, {first, end});
}

// Heap sort of the (float key, tag) records in [a0, a1): the top goes to the end and 0x08B92850 sifts the record it displaced
// into the smaller heap.
void func_08B92DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    s32 bytes = signed_of(last - first);
    if ((bytes >> 3) < 2) {
        give(ctx, 1u);
        return;
    }
    s32 count;
    do {
        last -= 8u;
        const u32 tag = word(rt, last + 4u);
        const float key = float_at(rt, last);
        const u32 top_low = word(rt, first);
        put(rt, frame.at(4u), tag);
        put_float(rt, frame.at(0u), key);
        const u32 top_high = word(rt, first + 4u);
        put(rt, last, top_low);
        put(rt, last + 4u, top_high);
        bytes -= 8;
        count = bytes >> 3;
        give(ctx, top_high);
        call(rt, ctx, 0x08B92850u, {first, 0u, static_cast<u32>(count), frame.at(0u)});
    } while (count >= 2);
}

// Introsort loop over the (float key, signed tag) records in [a0, a1) with depth limit a2: median-of-three pivot, partition by
// 0x08B92AA4, recurse on the right part and loop on the left; out of depth, tail call 0x08B92E58 (heap sort).
void func_08B92F48(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    const u32 depth_limit = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x30u);
        s32 count = signed_of(last - first) >> 3;
        if (count < 17) {
            give(ctx, last - first);
            return;
        }
        if (depth_limit == 0u) {
            give(ctx, last - first);
        } else {
            u32 depth = depth_limit;
            u32 rounds = 0u;
            for (;;) {
                const u32 middle = first + static_cast<u32>(count / 2) * 8u;
                const u32 final = last - 8u;
                --depth;
                u32 pivot;
                if (record_less_430(rt, first, middle)) {
                    if (record_less_430(rt, middle, final)) pivot = middle;
                    else pivot = record_less_430(rt, first, final) ? final : first;
                } else {
                    if (record_less_430(rt, first, final)) pivot = first;
                    else pivot = record_less_430(rt, middle, final) ? final : middle;
                }
                const u32 high = word(rt, pivot + 4u), low = word(rt, pivot);
                put(rt, frame.at(4u), high);
                put(rt, frame.at(0u), low);
                const u32 cut = call(rt, ctx, 0x08B92AA4u, {first, last, frame.at(0u)});
                call(rt, ctx, 0x08B92F48u, {cut, last, depth});
                last = cut;
                count = signed_of(last - first) >> 3;
                if (count < 17) {
                    give(ctx, last - first);
                    return;
                }
                if (++rounds == depth_limit) {
                    give(ctx, 0u);
                    break;
                }
            }
        }
    }
    tail_call(ctx, 0x08B92E58u, {first, last, last});
}

} // namespace st_08B8A338
} // namespace gt::game

GT_DECOMP(0x08B8A338u, gt::game::st_08B8A338::func_08B8A338, gt::ReturnKind::Word);
GT_DECOMP(0x08B8A43Cu, gt::game::st_08B8A338::func_08B8A43C, gt::ReturnKind::Word);
GT_DECOMP(0x08B8A9E0u, gt::game::st_08B8A338::func_08B8A9E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B8D470u, gt::game::st_08B8A338::func_08B8D470, gt::ReturnKind::Word);
GT_DECOMP(0x08B8E0D8u, gt::game::st_08B8A338::func_08B8E0D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B90DB0u, gt::game::st_08B8A338::func_08B90DB0, gt::ReturnKind::Word);
GT_DECOMP(0x08B92A3Cu, gt::game::st_08B8A338::func_08B92A3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B92AA4u, gt::game::st_08B8A338::func_08B92AA4, gt::ReturnKind::Word);
GT_DECOMP(0x08B92C28u, gt::game::st_08B8A338::func_08B92C28, gt::ReturnKind::Word);
GT_DECOMP(0x08B92D1Cu, gt::game::st_08B8A338::func_08B92D1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B92DB0u, gt::game::st_08B8A338::func_08B92DB0, gt::ReturnKind::Word);
GT_DECOMP(0x08B92F48u, gt::game::st_08B8A338::func_08B92F48, gt::ReturnKind::Word);
