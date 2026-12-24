// Structured rewrites of functions from 08BDA9C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDA9C8 {

using namespace gt::game::structured;

namespace {

// Copies `count` 2-byte elements byte by byte, front to back.
static void copy_halfwords_147(Runtime &rt, u32 to, u32 from, s32 count) {
    for (s32 index = 0; index != count; ++index, from += 2u, to += 2u) {
        put8(rt, to, u8_at(rt, from));
        put8(rt, to + 1u, u8_at(rt, from + 1u));
    }
}

// Assignment of a vector (begin, end, capacity end) of 2-byte elements; returns `object`.
static void assign_halfword_vector_147(Runtime &rt, AllegrexContext &ctx, u32 construct_copy, u32 destroy, u32 destroy_tail) {
    const u32 object = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (other != object) {
        const u32 capacity_end = word(rt, object + 8u);
        const u32 source_end = word(rt, other + 4u);
        const u32 source = word(rt, other);
        const u32 begin = word(rt, object);
        const s32 count = signed_of(source_end - source) >> 1;
        const s32 capacity = signed_of(capacity_end - begin) >> 1;
        if (static_cast<u32>(capacity) < static_cast<u32>(count)) {
            u32 bytes = 0u;
            u32 storage = 0u;
            if (count != 0) {
                bytes = static_cast<u32>(count) * 2u;
                storage = call(rt, ctx, guest::malloc, {bytes});
            }
            call(rt, ctx, construct_copy, {source, source_end, storage, frame.at(0u)});
            const u32 old_begin = word(rt, object);
            const u32 old_end = word(rt, object + 4u);
            call(rt, ctx, destroy, {old_begin, old_end, frame.at(3u)});
            const u32 old_storage = word(rt, object);
            if (old_storage != 0u) call(rt, ctx, guest::free, {old_storage});
            put(rt, object + 8u, storage + bytes);
            put(rt, object, storage);
            put(rt, object + 4u, word(rt, object) + bytes);
        } else {
            const u32 end = word(rt, object + 4u);
            const s32 size = signed_of(end - begin) >> 1;
            if (static_cast<u32>(size) >= static_cast<u32>(count)) {
                u32 cursor = begin;
                if (count > 0) {
                    copy_halfwords_147(rt, begin, source, count);
                    cursor += static_cast<u32>(count) * 2u;
                }
                const u32 old_end = word(rt, object + 4u);
                call(rt, ctx, destroy_tail, {cursor, old_end, frame.at(2u)});
            } else {
                if (size > 0) copy_halfwords_147(rt, begin, source, size);
                const u32 from = word(rt, other);
                const u32 from_end = word(rt, other + 4u);
                const u32 new_begin = word(rt, object);
                const u32 new_end = word(rt, object + 4u);
                const u32 prefix = (new_end - new_begin) & ~1u;
                call(rt, ctx, construct_copy, {from + prefix, from_end, new_end, frame.at(1u)});
            }
            put(rt, object + 4u, word(rt, object) + static_cast<u32>(count) * 2u);
        }
    }
    give(ctx, object);
}

// Copy-constructs the 16-byte records of [a0, a1) at a2 onward: a halfword key and a vector of words at +4.
// Returns the destination past the last record.
static void construct_records_147(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (; source != last; source += 0x10u, destination += 0x10u) {
        if (destination == 0u) continue;
        put16(rt, destination, u16_at(rt, source));
        const u32 source_begin = word(rt, source + 4u);
        const u32 source_end = word(rt, source + 8u);
        put(rt, destination + 4u, 0u);
        const s32 count = signed_of(source_end - source_begin) >> 2;
        put(rt, destination + 8u, 0u);
        put(rt, destination + 0xCu, 0u);
        u32 block = 0u;
        u32 bytes = 0u;
        if (count != 0) {
            bytes = static_cast<u32>(count) * 4u;
            block = call(rt, ctx, guest::malloc, {bytes});
        }
        put(rt, destination + 8u, block);
        put(rt, destination + 4u, block);
        const u32 end = word(rt, source + 8u);
        const u32 begin = word(rt, source + 4u);
        put(rt, destination + 0xCu, block + bytes);
        const u32 copied_end = call(rt, ctx, 0x08BDEAD8u, {begin, end, block, frame.at(0u)});
        put(rt, destination + 8u, copied_end);
    }
    give(ctx, destination);
}

} // namespace

// Heap sort of the 8-byte pairs in [first, last): the top goes to the end and 0x08BDA87C sifts the pair it displaced into the smaller heap.
void func_08BDA9C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    s32 bytes = signed_of(last - first);
    while (bytes >= 16) {
        const u32 top_low = word(rt, first);
        const u32 top_high = word(rt, first + 4u);
        last -= 8u;
        const u32 low = word(rt, last);
        const u32 high = word(rt, last + 4u);
        put(rt, last, top_low);
        put(rt, last + 4u, top_high);
        bytes -= 8;
        put(rt, frame.at(4u), high);
        put(rt, frame.at(0u), low);
        call(rt, ctx, 0x08BDA87Cu, {first, 0u, static_cast<u32>(bytes >> 3), frame.at(0u), last + 4u, high, low});
    }
    give(ctx, 1u);
}

// Sifts the pair (a2 = low, a3 = high) up from the slot a0: earlier pairs that are greater (high signed, then low) move up one slot.
void func_08BDB52C(Runtime &rt, AllegrexContext &ctx) {
    u32 hole = argument(ctx, 0);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    while (true) {
        const u32 previous_high = word(rt, hole - 4u);
        const u32 previous_low = word(rt, hole - 8u);
        const bool before = signed_of(high) < signed_of(previous_high) || (high == previous_high && low < previous_low);
        if (!before) break;
        put(rt, hole, previous_low);
        put(rt, hole + 4u, previous_high);
        hole -= 8u;
    }
    put(rt, hole, low);
    put(rt, hole + 4u, high);
    give(ctx, 0u);
}

// Insertion sort of the 8-byte pairs in [first, last), ordered by the high word (signed), then the low word.
void func_08BDB8A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (first == last) return;
    for (u32 current = first + 8u; current != last; current += 8u) {
        const u32 high = word(rt, current + 4u);
        const u32 first_high = word(rt, first + 4u);
        const u32 span = (current - first) & ~7u;
        const u32 low = word(rt, current);
        if (signed_of(high) < signed_of(first_high) || (first_high == high && low < word(rt, first))) {
            call(rt, ctx, guest::memmove, {current + 8u - span, first, span});
            put(rt, first, low);
            put(rt, first + 4u, high);
        } else {
            call(rt, ctx, 0x08BDB52Cu, {current, first, low, high});
        }
    }
}

// Partial sort of the pairs in [first, last) up to middle: a heap of [first, middle) keeps the smallest, then is sorted.
void func_08BDBA80(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08BDB740u, {first, middle, last});
        if (middle < last) {
            const s32 count = signed_of(middle - first) >> 3;
            for (u32 current = middle; current < last; current += 8u) {
                const u32 high = word(rt, current + 4u);
                const u32 top_high = word(rt, first + 4u);
                const u32 low = word(rt, current);
                const u32 top_low = word(rt, first);
                if (signed_of(high) < signed_of(top_high) || (high == top_high && low < top_low)) {
                    put(rt, current, top_low);
                    put(rt, current + 4u, top_high);
                    call(rt, ctx, 0x08BDB668u, {first, 0u, static_cast<u32>(count), 0u, low, high});
                }
            }
        }
    }
    give(ctx, 0u);
    tail_call(ctx, 0x08BDB9ECu, {first, middle});
}

// Copy-constructs the shared pointers (value, block) of [a0, a1) at a2 onward; returns the destination past the last.
void func_08BDBFE0(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (; source != last; source += 8u, destination += 8u) {
        if (destination == 0u) continue;
        put(rt, destination, word(rt, source));
        const u32 block = word(rt, source + 4u);
        put(rt, destination + 4u, block);
        retain_block(rt, ctx, block);
    }
    give(ctx, destination);
}

// Fills the shared pointers (value, block) of [a0, a1) with the one at a2.
void func_08BDC228(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 current = first; current != last; current += 8u) {
        const u32 value = word(rt, source);
        const u32 old_block = word(rt, current + 4u);
        put(rt, current, value);
        give(ctx, value);
        const u32 block = word(rt, source + 4u);
        if (block != old_block) {
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, current + 4u));
            put(rt, current + 4u, block);
        }
    }
}

// Assigns the vector of 2-byte elements at a1 to the one at a0; returns a0.
void func_08BDDFDC(Runtime &rt, AllegrexContext &ctx) {
    assign_halfword_vector_147(rt, ctx, 0x08BDD8D8u, 0x08BDD7B8u, 0x08B8CF98u);
}

// Assigns the vector of 2-byte elements at a1 to the one at a0 (second element type); returns a0.
void func_08BDEC3C(Runtime &rt, AllegrexContext &ctx) {
    assign_halfword_vector_147(rt, ctx, 0x08BDD910u, 0x08BDD7C8u, 0x08B8CFE0u);
}

// Fills the 0x1C-byte records of [a0, a1) with the one at a2: a word and two vectors at +4 and +0x10.
void func_08BDEDEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 record = first; record != last; record += 0x1Cu) {
        put(rt, record, word(rt, source));
        call(rt, ctx, 0x08BDDFDCu, {record + 4u, source + 4u});
        call(rt, ctx, 0x08BDEC3Cu, {record + 0x10u, source + 0x10u});
    }
}

// Copy-constructs the 16-byte records (halfword key, vector of words) of [a0, a1) at a2; returns the destination end.
void func_08BDEF64(Runtime &rt, AllegrexContext &ctx) {
    construct_records_147(rt, ctx);
}

// Same as 0x08BDEF64 for another record type: copy-constructs [a0, a1) at a2; returns the destination end.
void func_08BDF054(Runtime &rt, AllegrexContext &ctx) {
    construct_records_147(rt, ctx);
}

// Fills the 16-byte records of [a0, a1) with the one at a2: a halfword key and the member at +4 (assigned by 0x08BDF848).
void func_08BDFB18(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 record = first; record != last; record += 0x10u) {
        const u32 key = u16_at(rt, source);
        put16(rt, record, key);
        give(ctx, key);
        call(rt, ctx, 0x08BDF848u, {record + 4u, source + 4u});
    }
}

} // namespace st_08BDA9C8
} // namespace gt::game

GT_DECOMP(0x08BDA9C8u, gt::game::st_08BDA9C8::func_08BDA9C8, gt::ReturnKind::Word);
GT_DECOMP(0x08BDB52Cu, gt::game::st_08BDA9C8::func_08BDB52C, gt::ReturnKind::Word);
GT_DECOMP(0x08BDB8A0u, gt::game::st_08BDA9C8::func_08BDB8A0, gt::ReturnKind::Word);
GT_DECOMP(0x08BDBA80u, gt::game::st_08BDA9C8::func_08BDBA80, gt::ReturnKind::Word);
GT_DECOMP(0x08BDBFE0u, gt::game::st_08BDA9C8::func_08BDBFE0, gt::ReturnKind::Word);
GT_DECOMP(0x08BDC228u, gt::game::st_08BDA9C8::func_08BDC228, gt::ReturnKind::Word);
GT_DECOMP(0x08BDDFDCu, gt::game::st_08BDA9C8::func_08BDDFDC, gt::ReturnKind::Word);
GT_DECOMP(0x08BDEC3Cu, gt::game::st_08BDA9C8::func_08BDEC3C, gt::ReturnKind::Word);
GT_DECOMP(0x08BDEDECu, gt::game::st_08BDA9C8::func_08BDEDEC, gt::ReturnKind::Word);
GT_DECOMP(0x08BDEF64u, gt::game::st_08BDA9C8::func_08BDEF64, gt::ReturnKind::Word);
GT_DECOMP(0x08BDF054u, gt::game::st_08BDA9C8::func_08BDF054, gt::ReturnKind::Word);
GT_DECOMP(0x08BDFB18u, gt::game::st_08BDA9C8::func_08BDFB18, gt::ReturnKind::Word);
