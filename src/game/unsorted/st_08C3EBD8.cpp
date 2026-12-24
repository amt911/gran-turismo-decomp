// Structured rewrites of functions from 08C3EBD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3EBD8 {

using namespace gt::game::structured;

namespace {

// True when the function-local static behind `guard` still has to be built: the byte is clear and 0x08B6441C acquired it.
static bool needs_construction_206(Runtime &rt, AllegrexContext &ctx, u32 guard) {
    return u8_at(rt, guard) == 0u && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u;
}

// Fills the 12-byte static {0, link, vtable} and releases its guard.
static void build_static_206(Runtime &rt, AllegrexContext &ctx, u32 object, u32 vtable, u32 link, u32 guard) {
    put(rt, object + 8u, vtable);
    put(rt, object + 4u, link);
    put(rt, object, 0u);
    call(rt, ctx, 0x08B64494u, {guard, link});
}

// The chain of three function-local statics shared by 0x08C44B58 and 0x08C44CD8, each depending on the one before.
static void init_statics_206(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (needs_construction_206(rt, ctx, 0x08D74F98u)) {
        if (needs_construction_206(rt, ctx, 0x08D74FA8u)) {
            if (needs_construction_206(rt, ctx, 0x08D74FC8u)) {
                build_static_206(rt, ctx, 0x08D7729Cu, 0x08CD7988u, 0x08D772A8u, 0x08D74FC8u);
            }
            put(rt, 0x08D772B8u, 0x08D7729Cu);
            call(rt, ctx, 0x08B64494u, {0x08D74FA8u});
        }
        if (needs_construction_206(rt, ctx, 0x08D74FA0u)) {
            build_static_206(rt, ctx, 0x08D772ACu, 0x08CD7988u, 0x08D772B8u, 0x08D74FA0u);
        }
        put(rt, 0x08D772E4u, 0x08D772ACu);
        call(rt, ctx, 0x08B64494u, {0x08D74F98u});
    }
    if (needs_construction_206(rt, ctx, 0x08D74F90u)) {
        build_static_206(rt, ctx, 0x08D772D8u, 0x08CD7994u, 0x08D772E4u, 0x08D74F90u);
    }
    give(ctx, 0x08D772D8u);
}

// Copies one 0x54-byte vector element, word by word.
static void copy_element_206(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x54u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// The float sort key of record `index` in a table of 240-byte records: the `column`-th float from +0x98.
static float record_key_206(Runtime &rt, u32 records, s32 index, u32 column) {
    return float_at(rt, records + static_cast<u32>(index) * 240u + column * 4u + 0x98u);
}

} // namespace

// Inserts the 8-byte element *value before `position` in the vector {begin, end, capacity end} of 8-byte elements,
// doubling the storage when it is full.
void func_08C3EBD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0), position = argument(ctx, 1), value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            const u32 high = word(rt, end - 4u), low = word(rt, end - 8u);
            put(rt, end + 4u, high);
            put(rt, end, low);
            end = word(rt, vector + 4u);
        }
        u32 to = end - 8u;
        u32 result = to - position;
        put(rt, vector + 4u, end + 8u);
        const s32 moves = signed_of(to - position) >> 3;
        const u32 first_word = word(rt, value);
        const u32 second_word = word(rt, value + 4u);
        u32 from = to;
        for (s32 i = 0; i < moves; ++i) {
            from -= 8u;
            const u32 low = word(rt, from), high = word(rt, from + 4u);
            put(rt, to, low);
            put(rt, to + 4u, high);
            to -= 8u;
            result = low;
        }
        put(rt, position, first_word);
        put(rt, position + 4u, second_word);
        give(ctx, result);
        return;
    }
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (size == 0x1FFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08CB4A90u});
    u32 bytes = 8u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFF8u : doubled * 8u;
    }
    u32 block = 0u;
    u32 old_begin = begin;
    if (bytes != 0u) {
        block = call(rt, ctx, guest::malloc, {bytes});
        old_begin = word(rt, vector);
    }
    const u32 slot = call(rt, ctx, 0x08C3EB40u, {old_begin, position, block, frame.at(2u)});
    if (slot != 0u) {
        const u32 high = word(rt, value + 4u), low = word(rt, value);
        put(rt, slot + 4u, high);
        put(rt, slot, low);
    }
    const u32 new_end = call(rt, ctx, 0x08C3EB40u, {position, word(rt, vector + 4u), slot + 8u, frame.at(1u)});
    call(rt, ctx, 0x08BD319Cu, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 stale = word(rt, vector);
    if (stale != 0u) call(rt, ctx, guest::free, {stale});
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, block + bytes);
}

// Lower bound of the string *key in the sorted range [first, end) of pointers to records that start with a name pointer.
// The fourth argument is only kept in the frame.
void func_08C40A80(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    const u32 key_address = argument(ctx, 2), flag = argument(ctx, 3);
    s32 count = signed_of(argument(ctx, 1) - first) >> 2;
    GuestFrame frame(ctx, 0x30u);
    put8(rt, frame.at(0u), flag);
    if (count > 0) {
        const u32 key = word(rt, key_address);
        do {
            const s32 half = count >> 1;
            const u32 middle = first + static_cast<u32>(half) * 4u;
            const u32 record = word(rt, middle);
            const s32 order = signed_of(call(rt, ctx, guest::strcmp, {word(rt, record), key}));
            const s32 rest = count - half;
            count = half;
            if (order < 0) {
                first = middle + 4u;
                count = rest - 1;
            }
        } while (count > 0);
    }
    give(ctx, first);
}

// Equal range of the string *key in the sorted 8-byte entries [first, end) (name pointer first): returns the lower bound
// (v0) and the upper bound (v1). The fourth argument is only kept in the frame.
void func_08C42424(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    const u32 key_address = argument(ctx, 2), flag = argument(ctx, 3);
    s32 count = signed_of(argument(ctx, 1) - first) >> 3;
    GuestFrame frame(ctx, 0x50u);
    put8(rt, frame.at(0x10u), flag);
    if (count > 0) {
        const u32 key = word(rt, key_address);
        do {
            const s32 half = count >> 1;
            const u32 middle = first + static_cast<u32>(half) * 8u;
            const u32 name = word(rt, middle);
            if (signed_of(call(rt, ctx, guest::strcmp, {name, key})) < 0) {
                first = middle + 8u;
                count = count - half - 1;
            } else if (signed_of(call(rt, ctx, guest::strcmp, {key, name})) < 0) {
                count = half;
            } else {
                const u32 lower = call(rt, ctx, 0x08C42398u, {first, middle, key_address, name});
                const u32 upper = call(rt, ctx, 0x08C4230Cu,
                                       {middle + 8u, first + static_cast<u32>(count) * 8u, key_address, lower});
                give_pair(ctx, lower, upper);
                return;
            }
        } while (count > 0);
    }
    give_pair(ctx, first, first);
}

// Builds on first use the function-local statics that end at 0x08D772D8 and returns that address.
void func_08C44B58(Runtime &rt, AllegrexContext &ctx) {
    init_statics_206(rt, ctx);
}

// Builds on first use the function-local statics that end at 0x08D772D8 and returns that address.
void func_08C44CD8(Runtime &rt, AllegrexContext &ctx) {
    init_statics_206(rt, ctx);
}

// Insertion sort of the s16 record indices in [first, end) by ascending float key; `order` is {key column, pointer to the
// record table pointer}.
void func_08C49038(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), end = argument(ctx, 1), order = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 column = word(rt, order);
    const u32 table = word(rt, order + 4u);
    if (end == first || first + 2u == end) return;
    u32 cursor = first + 2u;
    do {
        const s32 index = s16_at(rt, cursor);
        const s32 front = s16_at(rt, first);
        const u32 records = word(rt, table);
        const float key = record_key_206(rt, records, index, column);
        const float front_key = record_key_206(rt, records, front, column);
        const u32 bytes = (cursor - first) & ~1u;
        const u32 next = cursor + 2u;
        // v0 as the callee finds it: the front record, offset by the key column
        give(ctx, records + static_cast<u32>(front) * 240u + column * 4u);
        if (key < front_key) {
            cursor = next;
            call(rt, ctx, guest::memmove, {next - bytes, first, bytes});
            put16(rt, first, static_cast<u32>(index));
        } else {
            const u32 hole = cursor;
            cursor += 2u;
            put(rt, frame.at(0u), column);
            put(rt, frame.at(4u), table);
            call(rt, ctx, 0x08C48FC4u, {hole, static_cast<u32>(index), frame.at(0u)});
        }
    } while (end != cursor);
}

// Sifts the s16 record index `value` up the max-heap at `first`, from `hole` towards `top`; `order` (fifth argument) is
// {key column, pointer to the record table pointer}.
void func_08C4929C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), order = argument(ctx, 4);
    s32 hole = signed_of(argument(ctx, 1));
    const s32 top = signed_of(argument(ctx, 2));
    const s32 value = static_cast<s16>(argument(ctx, 3));
    s32 parent = signed_of(static_cast<u32>(hole) - 1u) / 2;
    const u32 column = word(rt, order);
    const u32 table = word(rt, order + 4u);
    if (!(top < hole)) {
        give(ctx, static_cast<u32>(hole) * 2u);
        put16(rt, first + static_cast<u32>(hole) * 2u, static_cast<u32>(value));
        return;
    }
    do {
        const s32 element = s16_at(rt, first + static_cast<u32>(parent) * 2u);
        const u32 records = word(rt, table);
        const float parent_key = record_key_206(rt, records, element, column);
        const float value_key = record_key_206(rt, records, value, column);
        const s32 above = signed_of(static_cast<u32>(parent) - 1u) / 2;
        if (value_key <= parent_key) {
            give(ctx, static_cast<u32>(above));
            put16(rt, first + static_cast<u32>(hole) * 2u, static_cast<u32>(value));
            return;
        }
        put16(rt, first + static_cast<u32>(hole) * 2u, static_cast<u32>(element));
        hole = parent;
        parent = above;
    } while (top < hole);
    give(ctx, 0u);
    put16(rt, first + static_cast<u32>(hole) * 2u, static_cast<u32>(value));
}

} // namespace st_08C3EBD8
} // namespace gt::game

GT_DECOMP(0x08C3EBD8u, gt::game::st_08C3EBD8::func_08C3EBD8, gt::ReturnKind::Word);
GT_DECOMP(0x08C40A80u, gt::game::st_08C3EBD8::func_08C40A80, gt::ReturnKind::Word);
GT_DECOMP(0x08C42424u, gt::game::st_08C3EBD8::func_08C42424, gt::ReturnKind::Word);
GT_DECOMP(0x08C44B58u, gt::game::st_08C3EBD8::func_08C44B58, gt::ReturnKind::Word);
GT_DECOMP(0x08C44CD8u, gt::game::st_08C3EBD8::func_08C44CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08C49038u, gt::game::st_08C3EBD8::func_08C49038, gt::ReturnKind::Word);
GT_DECOMP(0x08C4929Cu, gt::game::st_08C3EBD8::func_08C4929C, gt::ReturnKind::Word);
