// Structured rewrites of functions from 08B7450C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Work loop of the item `a0` over the entry `a1`: scan it, run the step at item+0xC, then the callback the scan left at
// +0x9B0 of the buffer, for as long as that asks to go on (8). Returns 2, 5 or 7.
void func_08B753BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 item = argument(ctx, 0);
    const u32 entry = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA00u);
    const Saved callers(rt, ctx, frame, {{16u, 0x9D0u}, {17u, 0x9D4u}, {18u, 0x9D8u}, {19u, 0x9DCu}, {20u, 0x9E0u}, {21u, 0x9E4u}, {22u, 0x9E8u}, {23u, 0x9ECu}, {31u, 0x9F0u}});
    const u32 buffer = frame.at(0u);
    const u32 step = word(rt, item + 0xCu);
    const u32 step_data = word(rt, item + 0x10u);
    for (;;) {
        const u32 scan = call(rt, ctx, 0x08B7394Cu, {entry, buffer});
        u32 code = 0xAu;
        if (scan != 0u) {
            if (scan != 5u) break;
            code = 0x1Au;
        }
        if (call(rt, ctx, step, {1u, code, word(rt, item), word(rt, item + 4u), item, entry, step_data}) != 0u) break;
        if (scan == 5u) {
            give(ctx, 5u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 status =
                call_pointer(rt, ctx, callback, {1u, 0xAu, word(rt, item), word(rt, item + 4u), item, entry});
            if (status == 7u) {
                give(ctx, 7u);
                return;
            }
            if (status != 8u) break;
        }
        call(rt, ctx, 0x08B75204u, {entry, buffer});
    }
    give(ctx, 2u);
}

// Sifts element `a3` down the heap of `t0` words at `a2`; `a1` is the comparison (negative: first is below second) and
// `a0` its context.
void func_08B76150(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 compare = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    u32 parent = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 4));
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x20u}});
    u32 child = parent * 2u + 1u;
    give(ctx, parent * 2u);
    while (signed_of(child) < count) {
        u32 child_slot = base + child * 4u;
        const u32 right = child + 1u;
        if (signed_of(right) < count &&
            signed_of(call(rt, ctx, compare, {context, word(rt, child_slot), word(rt, child_slot + 4u)})) < 0) {
            child = right;
            child_slot = base + child * 4u;
        }
        const u32 parent_slot = base + parent * 4u;
        give(ctx, parent * 4u);
        const u32 order = call(rt, ctx, compare, {context, word(rt, parent_slot), word(rt, child_slot)});
        parent = child;
        child = child * 2u + 1u;
        if (signed_of(order) >= 0) return;
        const u32 upper = word(rt, parent_slot);
        const u32 lower = word(rt, child_slot);
        put(rt, parent_slot, lower);
        put(rt, child_slot, upper);
        give(ctx, lower);
    }
}

// If the object `a0` is set and its first word too, fills the record `a1` (with `a2`, `a3`) and links it at the head of the
// list at 0x08D72CF8, between 0x08C7A888 and 0x08C7A8A8.
void func_08B767D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 field_4 = argument(ctx, 2);
    const u32 field_8 = argument(ctx, 3);
    u32 handle = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) return;
        if (word(rt, object) == 0u) {
            give(ctx, 0u);
            return;
        }
        put(rt, record + 0xCu, object);
        put(rt, record + 0x10u, 0x7F8u);
        put(rt, record, 0xFFFFFFFFu);
        put(rt, record + 4u, field_4);
        put(rt, record + 8u, field_8);
        handle = call(rt, ctx, 0x08C7A888u, {object, 0xFFFFFFFFu, field_4, field_8});
        put(rt, record + 0x14u, word(rt, 0x08D72CF8u));
        put(rt, 0x08D72CF8u, record);
        put(rt, 0x08D72CECu, handle);
    }
    tail_call(ctx, 0x08C7A8A8u, {handle});
}

// Compares the values decoded from the two strings `a1` and `a2` (`a0` is passed to the decoder): 1 when the second is
// smaller, -1 when the first is smaller, 0 when equal.
void func_08B773C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const auto decode = [&](u32 string, u32 out) {
        const u32 header = string + 4u - word(rt, string + 4u);
        const u32 type = call(rt, ctx, 0x08B75F68u, {header}) & 0xFFu;
        const u32 base = call(rt, ctx, 0x08B75EDCu, {type, context});
        call(rt, ctx, 0x08B75DA0u, {type, base, string + 8u, out});
    };
    decode(left, frame.at(0u));
    decode(right, frame.at(4u));
    const u32 first = word(rt, frame.at(0u));
    const u32 second = word(rt, frame.at(4u));
    if (second < first) give(ctx, 1u);
    else if (first < second) give(ctx, 0xFFFFFFFFu);
    else give(ctx, 0u);
}

// Translates the open flags `a1` into the system's ones and opens the path `a0` with permissions 0644.
void func_08B7748C(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = argument(ctx, 0);
    const u32 flags = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 mode = 0u;
    switch (flags & 3u) {
    case 0u: mode = 1u; break;
    case 1u: mode = 2u; break;
    case 2u: mode = 3u; break;
    default: break;
    }
    if ((flags & 8u) != 0u) mode |= 0x100u;
    mode |= flags & 0xE00u;
    const u32 with_bit_2 = mode | 4u;
    if ((flags & 0x4000u) != 0u) mode = with_bit_2;
    call(rt, ctx, 0x08C7A870u, {path, mode, 0x1A4u, with_bit_2});
}

// Allocates (with the reentrancy block `a0`) a header of 0xC bytes followed by `a1` zeroed records of 92 bytes; the header
// holds 0, the count and the data pointer. Returns the block, or 0.
void func_08B783B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 reent = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = count * 92u;
    const u32 block = call(rt, ctx, guest::malloc_r, {reent, size + 0xCu});
    if (block != 0u) {
        const u32 data = block + 0xCu;
        put(rt, block + 4u, count);
        put(rt, block, 0u);
        put(rt, block + 8u, data);
        call(rt, ctx, guest::memset, {data, 0u, size});
    }
    give(ctx, block);
}

// Calls `a1` on the live entries of the record lists of the block `a0` (unless it is the global one) and then of the global
// block at 0x08CE0E60. Returns the callbacks' results or-ed together.
void func_08B794F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0);
    const u32 callback = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0u;
    if (word(rt, 0x08CE0E60u) != block) walk_records_134(rt, ctx, block + 0x25Cu, callback, result);
    walk_records_134(rt, ctx, word(rt, 0x08CE0E60u) + 0x25Cu, callback, result);
    give(ctx, result);
}

// Asks 0x08B79074 (stream `a3`) to consume `a2` items of `a1` bytes from the buffer `a0`. Returns the items done, worked
// out from the bytes left over, or `a2` when it reports no error.
void func_08B79618(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = argument(ctx, 0);
    const u32 item_size = argument(ctx, 1);
    const u32 item_count = argument(ctx, 2);
    const u32 stream = argument(ctx, 3);
    const u32 total = item_count * item_size;
    GuestFrame frame(ctx, 0x30u);
    const u32 vector = frame.at(0u);
    const u32 request = frame.at(8u);
    const u32 remaining = frame.at(0x10u);
    put(rt, vector, data);
    put(rt, vector + 4u, total);
    put(rt, request, vector);
    put(rt, request + 4u, 1u);
    put(rt, remaining, total);
    if (call(rt, ctx, 0x08B79074u, {stream, request}) == 0u) {
        give(ctx, item_count);
        return;
    }
    const u32 done = total - word(rt, remaining);
    // The original traps on a zero item size; 0 is what it would go on to return.
    give(ctx, item_size != 0u ? done / item_size : 0u);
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

// Writes or reads through 0x08B82344 on the file object `a0` (buffer `a1`, size `a2`). A result >= 0 moves the position at
// +0x50; a negative one clears bit 12 of the flags at +0xC. Returns the result.
void func_08B7B6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 file = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 reent = call(rt, ctx, 0x08B796C4u, {file});
    const u32 descriptor = static_cast<u32>(s16_at(rt, file + 0xEu));
    const u32 result = call(rt, ctx, 0x08B82344u, {reent, descriptor, buffer, size});
    if (signed_of(result) >= 0) put(rt, file + 0x50u, result + word(rt, file + 0x50u));
    else put16(rt, file + 0xCu, with_bit_field(u16_at(rt, file + 0xCu), 0u, 12u, 1u));
    give(ctx, result);
}

// strtoll with reentrancy block `a0`: text `a1`, optional end pointer `a2`, base `a3` (0 = from the prefix). On overflow
// returns the 64-bit limit and sets errno to ERANGE.
void func_08B7E014(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 end_out = argument(ctx, 2);
    u32 base = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    constexpr u32 character_classes = 0x08C96BD9u;  // 1 upper, 2 lower, 4 digit, 8 space

    u32 next = text;  // the position after `letter`
    u32 letter = 0u;
    do {
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
    } while ((u8_at(rt, character_classes + letter) & 8u) != 0u);
    const bool negative = letter == '-';
    if (letter == '-' || letter == '+') {
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
    }

    bool hex_prefix = false;
    if ((base == 0u || base == 16u) && letter == '0') {
        const u32 mark = static_cast<u32>(s8_at(rt, next));
        hex_prefix = mark == 'x' || mark == 'X';
    }
    if (hex_prefix) {
        letter = static_cast<u32>(s8_at(rt, next + 1u));
        next += 2u;
        base = 16u;
    } else if (base == 0u) {
        base = letter == '0' ? 8u : 10u;
    }

    const u32 base_high = static_cast<u32>(signed_of(base) >> 31);
    const u32 limit_low = negative ? 0u : 0xFFFFFFFFu;
    const u32 limit_high = negative ? 0x80000000u : 0x7FFFFFFFu;
    const s32 last_digit = signed_of(call(rt, ctx, 0x08B708C4u, {limit_low, limit_high, base, base_high}));
    const u64 cutoff = call_wide(rt, ctx, 0x08B702B4u, {limit_low, limit_high, base, base_high});
    const u64 wide_base = static_cast<u64>(base_high) << 32 | base;

    u64 total = 0u;
    s32 status = 0;  // 0 no digit yet, 1 digits, -1 overflow
    for (;;) {
        const u32 kind = u8_at(rt, character_classes + letter);
        u32 digit = letter - '0';
        if ((kind & 4u) == 0u) {
            if ((kind & 3u) == 0u) break;
            digit = letter - ((kind & 1u) != 0u ? 0x37u : 0x57u);
        }
        if (signed_of(digit) >= signed_of(base)) break;
        const bool overflow = status < 0 || cutoff < total || (total == cutoff && last_digit < signed_of(digit));
        letter = static_cast<u32>(s8_at(rt, next));
        ++next;
        if (overflow) {
            status = -1;
        } else {
            status = 1;
            total = total * wide_base + static_cast<u64>(static_cast<s64>(signed_of(digit)));
        }
    }

    u64 result = total;
    if (status < 0) {
        result = static_cast<u64>(limit_high) << 32 | limit_low;
        put(rt, errno_out, 0x22u);
    } else if (negative) {
        result = 0u - total;
    }
    if (end_out != 0u) put(rt, end_out, status != 0 ? next - 1u : text);
    give_pair(ctx, static_cast<u32>(result), static_cast<u32>(result >> 32));
}

} // namespace st_08B7450C
} // namespace gt::game

GT_DECOMP(0x08B7450Cu, gt::game::st_08B7450C::func_08B7450C, gt::ReturnKind::Word);
GT_DECOMP(0x08B753BCu, gt::game::st_08B7450C::func_08B753BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B76150u, gt::game::st_08B7450C::func_08B76150, gt::ReturnKind::Word);
GT_DECOMP(0x08B767D0u, gt::game::st_08B7450C::func_08B767D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B773C0u, gt::game::st_08B7450C::func_08B773C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B7748Cu, gt::game::st_08B7450C::func_08B7748C, gt::ReturnKind::Word);
GT_DECOMP(0x08B783B8u, gt::game::st_08B7450C::func_08B783B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B794F4u, gt::game::st_08B7450C::func_08B794F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B79618u, gt::game::st_08B7450C::func_08B79618, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B5D8u, gt::game::st_08B7450C::func_08B7B5D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B6F0u, gt::game::st_08B7450C::func_08B7B6F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B7E014u, gt::game::st_08B7450C::func_08B7E014, gt::ReturnKind::Word);
