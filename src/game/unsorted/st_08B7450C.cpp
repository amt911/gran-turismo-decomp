// Structured rewrites of functions from 08B7450C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7450C {

using namespace gt::game::structured;

namespace {

// Walks one chain of record lists for 0x08B794F4: every 0x5C-byte entry with a non-zero half-word at +0xC goes to the callback.
static void walk_records_134(Runtime &rt, AllegrexContext &ctx, u32 node, u32 callback, u32 &result) {
    while (node != 0u) {
        const u32 count = word(rt, node + 4u);
        if (signed_of(count - 1u) >= 0) {
            u32 entry = word(rt, node + 8u);
            u32 index = 0u;
            do {
                const s32 flag = s16_at(rt, entry + 0xCu);
                ++index;
                if (flag != 0) {
                    give(ctx, static_cast<u32>(flag));
                    result |= call(rt, ctx, callback, {entry});
                }
                entry += 0x5Cu;
            } while (index != count);
        }
        node = word(rt, node);
    }
}

} // namespace

// Fills the 0x133 output words of the 0x4E8-byte object `a0` from the table `a1` of (operand, tag) pairs.
// Tags: 1 adds the operand to the built value, 2 copies a word of the object's old contents, 3 decodes the operand's string.
void func_08B7450C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    GuestFrame frame(ctx, 0x520u);
    const u32 length_out = frame.at(4u);
    const u32 copy = frame.at(8u);
    for (u32 offset = 0u; offset < 0x4E8u; offset += 4u) put(rt, copy + offset, word(rt, object + offset));

    // `source` and the three words after it are what the argument registers hold for 0x08B77B04.
    u32 source = word(rt, object + 0x4D8u);
    const u32 copied_word = word(rt, object + 0x4DCu);
    bool use_table = true;
    if (word(rt, copy + 0x74u) == 0u) {
        source = word(rt, object + 0x4CCu);
        if (u8_at(rt, 0x08D72BD1u) == 4u) {
            put(rt, frame.at(0u), source);
            put(rt, copy + 0x74u, frame.at(0u));
        } else {
            use_table = false;
        }
    }

    u32 built = 0u;
    bool have_value = false;
    bool announce = true;
    if (use_table) {
        const u32 kind = word(rt, table + 0x9A8u);
        put(rt, object + 0x74u, 0u);
        if (kind == 1u) {
            const u32 index = word(rt, table + 0x9A0u);
            if (signed_of(index) < 0x133) {
                source = u8_at(rt, 0x08D72BB4u + index);
                if (source == 4u) {
                    built = word(rt, word(rt, copy + index * 4u)) + word(rt, table + 0x99Cu);
                    have_value = true;
                }
            }
        } else if (kind == 2u) {
            source = word(rt, table + 0x9A4u);
            announce = false;
        }
    }
    if (!have_value) {
        if (announce) {
            call(rt, ctx, 0x08B77B04u, {source, copied_word, object + 0x4E0u, copy + 0x4E0u});
            source = argument(ctx, 0);  // whatever the callee left there
        }
        const u32 start = call(rt, ctx, 0x08B727A4u, {source, length_out});
        built = call(rt, ctx, 0x08B73ED0u, {start, start + word(rt, length_out), copy, 0u});
    }
    put(rt, object + 0x4CCu, built);

    u32 last = 0u;
    for (u32 index = 0u; index < 0x133u; ++index) {
        const u32 entry = table + index * 8u;
        const u32 output = object + index * 4u;
        const u32 tag = word(rt, entry + 4u);
        last = tag;
        if (tag == 2u) {
            const u32 slot = word(rt, entry);
            put(rt, output, word(rt, copy + slot * 4u));
            last = frame.at(slot * 4u);
        } else if (tag == 3u) {
            const u32 start = call(rt, ctx, 0x08B727A4u, {word(rt, entry), length_out});
            last = call(rt, ctx, 0x08B73ED0u, {start, start + word(rt, length_out), copy, built});
            put(rt, output, last);
        } else if (tag == 1u) {
            last = built + word(rt, entry);
            put(rt, output, last);
        }
    }
    give(ctx, last);
}

// Formats into the buffer `a0` with the format `a1` and the variable arguments from `a2` on: builds a string stream over the
// buffer's current length and hands it to 0x08B7F220.
void func_08B7B5D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 format = argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);
    const u32 va_list_slot = frame.at(0u);
    const u32 stream = frame.at(4u);
    const u32 variadic = frame.at(0x78u);
    for (u32 n = 0u; n < 6u; ++n) put(rt, variadic + n * 4u, argument(ctx, 2u + n));
    put(rt, stream + 0x10u, buffer);
    put(rt, stream, buffer);
    put16(rt, stream + 0xCu, 4u);
    const u32 length = call(rt, ctx, guest::strlen, {buffer});
    put(rt, stream + 0x20u, 0x08B7B5D0u);
    put(rt, va_list_slot, variadic);
    put(rt, stream + 0x14u, length);
    put(rt, stream + 4u, length);
    put(rt, stream + 0x30u, 0u);
    put(rt, stream + 0x44u, 0u);
    const u32 reent = call(rt, ctx, 0x08B796C4u, {variadic});
    call(rt, ctx, 0x08B7F220u, {reent, stream, format, word(rt, va_list_slot)});
}

} // namespace st_08B7450C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B7450C;

// Work loop of the item `a0` over the entry `a1`: scan it, run the step at item+0xC, then the callback the scan left at
// +0x9B0 of the buffer, for as long as that asks to go on (8). Returns 2, 5 or 7.
GT_FUNCTION(0x08B753BCu, func_08B753BC, Word, (Game &game, u32 item, u32 entry)) {
    Frame frame(game, 0xA00u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x9D0u}, {17u, 0x9D4u}, {18u, 0x9D8u}, {19u, 0x9DCu}, {20u, 0x9E0u}, {21u, 0x9E4u}, {22u, 0x9E8u}, {23u, 0x9ECu}, {31u, 0x9F0u}});
    const u32 buffer = frame.at(0u);
    const u32 step = word(game, item + 0xCu);
    const u32 step_data = word(game, item + 0x10u);
    for (;;) {
        const u32 scan = func_08B7394C(game, entry, buffer);
        u32 code = 0xAu;
        if (scan != 0u) {
            if (scan != 5u) break;
            code = 0x1Au;
        }
        if (call_address(game, step, {1u, code, word(game, item), word(game, item + 4u), item, entry, step_data}).v0 != 0u) break;
        if (scan == 5u) {
            return 5u;
        }
        const u32 callback = word(game, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 status =
                call_pointer(game, callback, {1u, 0xAu, word(game, item), word(game, item + 4u), item, entry}).v0;
            if (status == 7u) {
                return 7u;
            }
            if (status != 8u) break;
        }
        func_08B75204(game, entry, buffer);
    }
    return 2u;
}

// Sifts element `a3` down the heap of `t0` words at `a2`; `a1` is the comparison (negative: first is below second) and
// `a0` its context.
GT_FUNCTION(0x08B76150u, func_08B76150, Word, (Game &game, u32 context, u32 compare, u32 base, u32 parent, s32 count)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x20u}});
    u32 child = parent * 2u + 1u;
    result = parent * 2u;
    while (signed_of(child) < count) {
        u32 child_slot = base + child * 4u;
        const u32 right = child + 1u;
        if (signed_of(right) < count &&
            signed_of(call_address(game, compare, {context, word(game, child_slot), word(game, child_slot + 4u)}).v0) < 0) {
            child = right;
            child_slot = base + child * 4u;
        }
        const u32 parent_slot = base + parent * 4u;
        low_word_before(game, parent * 4u);
        const u32 order = call_address(game, compare, {context, word(game, parent_slot), word(game, child_slot)}).v0;
        parent = child;
        child = child * 2u + 1u;
        if (signed_of(order) >= 0) return order;
        const u32 upper = word(game, parent_slot);
        const u32 lower = word(game, child_slot);
        put(game, parent_slot, lower);
        put(game, child_slot, upper);
        result = lower;
    }
    return result;
}

// If the object `a0` is set and its first word too, fills the record `a1` (with `a2`, `a3`) and links it at the head of the
// list at 0x08D72CF8, between 0x08C7A888 and 0x08C7A8A8.
GT_FUNCTION(0x08B767D0u, func_08B767D0, Void, (Game &game, u32 object, u32 record, u32 field_4, u32 field_8)) {
    u32 handle = 0u;
    {
        Frame frame(game, 0x10u);
        if (object == 0u) return;
        if (word(game, object) == 0u) {
            return;
        }
        put(game, record + 0xCu, object);
        put(game, record + 0x10u, 0x7F8u);
        put(game, record, 0xFFFFFFFFu);
        put(game, record + 4u, field_4);
        put(game, record + 8u, field_8);
        handle = call_address(game, 0x08C7A888u, {object, 0xFFFFFFFFu, field_4, field_8}).v0;
        put(game, record + 0x14u, word(game, 0x08D72CF8u));
        put(game, 0x08D72CF8u, record);
        put(game, 0x08D72CECu, handle);
    }
    call_address(game, 0x08C7A8A8u, {handle});
}

// Compares the values decoded from the two strings `a1` and `a2` (`a0` is passed to the decoder): 1 when the second is
// smaller, -1 when the first is smaller, 0 when equal.
GT_FUNCTION(0x08B773C0u, func_08B773C0, Word, (Game &game, u32 context, u32 left, u32 right)) {
    Frame frame(game, 0x30u);
    const auto decode = [&](u32 string, u32 out) {
        const u32 header = string + 4u - word(game, string + 4u);
        const u32 type = func_08B75F68(game, header) & 0xFFu;
        const u32 base = func_08B75EDC(game, type, context);
        func_08B75DA0(game, type, base, string + 8u, out);
    };
    decode(left, frame.at(0u));
    decode(right, frame.at(4u));
    const u32 first = word(game, frame.at(0u));
    const u32 second = word(game, frame.at(4u));
    if (second < first) return 1u;
    else if (first < second) return 0xFFFFFFFFu;
    else return 0u;
}

// Allocates (with the reentrancy block `a0`) a header of 0xC bytes followed by `a1` zeroed records of 92 bytes; the header
// holds 0, the count and the data pointer. Returns the block, or 0.
GT_FUNCTION(0x08B783B8u, func_08B783B8, Word, (Game &game, u32 reent, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 size = count * 92u;
    const u32 block = gt_libc_malloc_r(game, reent, size + 0xCu);
    if (block != 0u) {
        const u32 data = block + 0xCu;
        put(game, block + 4u, count);
        put(game, block, 0u);
        put(game, block + 8u, data);
        gt_libc_memset(game, data, 0u, size);
    }
    return block;
}

// Calls `a1` on the live entries of the record lists of the block `a0` (unless it is the global one) and then of the global
// block at 0x08CE0E60. Returns the callbacks' results or-ed together.
GT_FUNCTION(0x08B794F4u, func_08B794F4, Word, (Game &game, u32 block, u32 callback)) {
    Frame frame(game, 0x20u);
    u32 result = 0u;
    if (word(game, 0x08CE0E60u) != block) walk_records_134(game.rt, game.ctx, block + 0x25Cu, callback, result);
    walk_records_134(game.rt, game.ctx, word(game, 0x08CE0E60u) + 0x25Cu, callback, result);
    return result;
}

// Asks 0x08B79074 (stream `a3`) to consume `a2` items of `a1` bytes from the buffer `a0`. Returns the items done, worked
// out from the bytes left over, or `a2` when it reports no error.
GT_FUNCTION(0x08B79618u, func_08B79618, Word, (Game &game, u32 data, u32 item_size, u32 item_count, u32 stream)) {
    const u32 total = item_count * item_size;
    Frame frame(game, 0x30u);
    const u32 vector = frame.at(0u);
    const u32 request = frame.at(8u);
    const u32 remaining = frame.at(0x10u);
    put(game, vector, data);
    put(game, vector + 4u, total);
    put(game, request, vector);
    put(game, request + 4u, 1u);
    put(game, remaining, total);
    if (func_08B79074(game, stream, request) == 0u) {
        return item_count;
    }
    const u32 done = total - word(game, remaining);
    // The original traps on a zero item size; 0 is what it would go on to return.
    return item_size != 0u ? done / item_size : 0u;
}

// Writes or reads through 0x08B82344 on the file object `a0` (buffer `a1`, size `a2`). A result >= 0 moves the position at
// +0x50; a negative one clears bit 12 of the flags at +0xC. Returns the result.
GT_FUNCTION(0x08B7B6F0u, func_08B7B6F0, Word, (Game &game, u32 file, u32 buffer, u32 size)) {
    Frame frame(game, 0x10u);
    const u32 reent = func_08B796C4(game);
    const u32 descriptor = static_cast<u32>(s16_at(game, file + 0xEu));
    const u32 result = func_08B82344(game, reent, descriptor, buffer, size);
    if (signed_of(result) >= 0) put(game, file + 0x50u, result + word(game, file + 0x50u));
    else put16(game, file + 0xCu, with_bit_field(u16_at(game, file + 0xCu), 0u, 12u, 1u));
    return result;
}

} // namespace gt::game

GT_DECOMP(0x08B7450Cu, gt::game::st_08B7450C::func_08B7450C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B5D8u, gt::game::st_08B7450C::func_08B7B5D8, gt::ReturnKind::Word);
