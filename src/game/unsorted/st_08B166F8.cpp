// Structured rewrites of functions from 08B166F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B166F8 {

using namespace gt::game::structured;

namespace {

static void copy_words_121(Runtime &rt, u32 from, u32 to, u32 count) {
    for (u32 i = 0u; i < count; ++i) put(rt, to + i * 4u, word(rt, from + i * 4u));
}

} // namespace

// Attaches a node (argument 2, created when null) to the object, builds a string of the object's text at +0xA0 joined with `text`,
// hands it to the object's virtual +0x9C and returns the node (0 when none could be created).
void func_08B166F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    u32 node = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (node == 0u) {
        node = call(rt, ctx, 0x08B17B84u, {node});
        if (node == 0u) {
            give(ctx, node);
            return;
        }
    } else {
        call(rt, ctx, 0x08B17A20u, {node});
    }
    put(rt, node + 0x38u, self);
    const u32 prefix_length = call(rt, ctx, guest::strlen, {word(rt, self + 0xA0u)});
    const u32 text_length = call(rt, ctx, guest::strlen, {text});
    const u32 length = prefix_length + 2u + text_length;
    const u32 block = call(rt, ctx, 0x08B17A88u, {length});
    call(rt, ctx, 0x08B17AE4u, {node, block});
    const u32 data = call(rt, ctx, 0x08B17A98u, {block});
    // The string builder on the stack: {buffer, capacity, length}.
    put(rt, frame.at(0u), data);
    put(rt, frame.at(4u), length);
    put(rt, frame.at(8u), 0u);
    put8(rt, data, 0u);
    call(rt, ctx, 0x08B23928u, {frame.at(0u), word(rt, self + 0xA0u)});
    const u32 found = call(rt, ctx, 0x08B237D8u, {word(rt, self + 0xA4u), text});
    call(rt, ctx, 0x08B23A70u, {frame.at(0u), found});
    call_virtual(rt, ctx, self, 0x9Cu, {self, data, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08B17AA8u, {block});
    call(rt, ctx, 0x08B10BB4u, {self, node});
    give(ctx, node);
}

// Asks the object (argument 0) for a 60-byte record through its virtual +0xA4, using the value of its virtual +0xA0, and stores
// the record at +0xA8 of the destination (argument 1).
void func_08B168B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA0u);
    const u32 handle = call_virtual(rt, ctx, self, 0xA0u, {self});
    const u32 data = call(rt, ctx, 0x08B17A98u, {handle});
    call_virtual(rt, ctx, self, 0xA4u, {frame.at(0x40u), self, data});
    copy_words_121(rt, frame.at(0x40u), frame.at(0u), 15u);
    copy_words_121(rt, frame.at(0u), destination + 0xA8u, 15u);
    give(ctx, word(rt, frame.at(0x38u)));
    call(rt, ctx, 0x08B17AA8u, {handle, word(rt, frame.at(0x34u)), destination + 0xD8u, frame.at(0x30u)});
}

// Takes a value of the object (argument 0) for itself and one for the field +0xA0 of argument 1, combines both through the
// virtual +0xB4, stores the answer at +0xA8 of argument 1 and releases both values.
void func_08B16BB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    u32 second = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 other_field = word(rt, other + 0xA0u);
        const u32 first = call_virtual(rt, ctx, self, 0xA0u, {self});
        second = call_virtual(rt, ctx, self, 0xA0u, {self, other_field});
        const u32 first_data = call(rt, ctx, 0x08B17A98u, {first});
        const u32 second_data = call(rt, ctx, 0x08B17A98u, {second});
        const u32 method = word(rt, word(rt, self) + 0xB4u);
        const u32 answer = call(rt, ctx, method, {self, first_data, second_data});
        put(rt, other + 0xA8u, answer);
        call(rt, ctx, 0x08B17AA8u, {first});
    }
    tail_call(ctx, 0x08B17AA8u, {second});
}

// Like 0x08B168B8, but the record comes from the virtual +0xA8, which also gets the fields +0x98, +0x9C and whether +0x7C is 3
// of argument 1; the record is stored at +0xA8 of argument 1.
void func_08B16DA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA0u);
    const u32 handle = call_virtual(rt, ctx, self, 0xA0u, {self});
    const u32 data = call(rt, ctx, 0x08B17A98u, {handle});
    const u32 vtable = word(rt, self);
    const u32 is_three = word(rt, other + 0x7Cu) == 3u ? 1u : 0u;
    const u32 field_9C = word(rt, other + 0x9Cu);
    const u32 field_98 = word(rt, other + 0x98u);
    call(rt, ctx, word(rt, vtable + 0xA8u), {frame.at(0x40u), self, data, field_98, field_9C, is_three});
    copy_words_121(rt, frame.at(0x40u), frame.at(0u), 15u);
    copy_words_121(rt, frame.at(0u), other + 0xA8u, 15u);
    give(ctx, word(rt, frame.at(0x38u)));
    call(rt, ctx, 0x08B17AA8u, {handle, word(rt, frame.at(0x34u)), other + 0xD8u, frame.at(0x30u)});
}

// Static constructor / destructor entry: mode (argument 0) 1 constructs and 0 destroys, only for priority (argument 1) 0xFFFF.
void func_08B17698(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    if (mode == 1u) {
        give(ctx, 0xFFFFu);
        if (priority != 0xFFFFu) return;
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08B1A8E4u, {0x08D62B2Cu, 0x08B17044u, 0u});
            call(rt, ctx, 0x08B17604u, {0x08D6112Cu});
        }
        tail_call(ctx, 0x08B28D34u, {0x08D61100u});
    } else if (mode == 0u) {
        give(ctx, 0xFFFFu);
        if (priority != 0xFFFFu) return;
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08B28BE0u, {0x08D61100u});
        }
        tail_call(ctx, 0x08B17178u, {0x08D6112Cu});
    } else {
        give(ctx, 1u);
    }
}

// Static constructor / destructor entry: mode (argument 0) 1 constructs (and links the record at 0x08D62BD0 into the list head at
// 0x08D77350) and 0 destroys, only for priority (argument 1) 0xFFFF.
void func_08B17D00(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0xFFFFu);
    if (mode == 1u) {
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08B17C44u, {0x08D62BD8u});
        const u32 head = word(rt, 0x08D77350u);
        const u32 value = word(rt, 0x08CE0A2Cu);
        put(rt, 0x08D62BD0u, head);
        put(rt, 0x08D77350u, 0x08D62BD0u);
        put(rt, 0x08D62BD4u, 0x08D62BD8u);
        put(rt, frame.at(0u), 0x08D62C88u);
        put(rt, frame.at(4u), value);
        give(ctx, 0x08D62C88u);
        call(rt, ctx, 0x08B2B97Cu, {0x08D62B80u, frame.at(0u), 0x08D62BD8u, 0x08D70000u});
    } else if (mode == 0u) {
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08B2B910u, {0x08D62B80u});
        call(rt, ctx, 0x08B17CBCu, {0x08D62BD8u});
    }
}

// Reads the directory `name` (argument 1) into up to `capacity` (argument 3) 64-byte entries at argument 2 (null: only counts);
// argument 4 set also parses the value of each entry that is not type 3. Error at +0 and count at +0x10 of argument 0.
void func_08B18534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 entries = argument(ctx, 2);
    const u32 capacity = argument(ctx, 3);
    const bool parse_values = (argument(ctx, 4) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x330u);
    const u32 result = frame.at(0u);      // copy of the parse result
    const u32 builder = frame.at(0x40u);  // {buffer, capacity, length}, the 0x100-byte buffer follows
    const u32 record = frame.at(0x150u);  // type at +0, value at +8, name at +0x58
    const u32 entry_name = frame.at(0x1A8u);
    const u32 parsed = frame.at(0x2B0u);

    call(rt, ctx, 0x08B0CE58u, {self});
    const u32 handle = call(rt, ctx, 0x08C7A850u, {name});
    if (signed_of(handle) < 0) {
        put(rt, self, call(rt, ctx, 0x08B1830Cu, {handle}));
        give(ctx, self);
        return;
    }
    const u32 count = entries != 0u ? capacity : 0xFFFFFFFFu;
    put(rt, self + 0x10u, count);
    put(rt, self + 0x14u, 0u);
    if (count != 0u) {
        u32 index = 0u;
        do {
            put(rt, frame.at(0x2A8u), 0u);
            const u32 status = call(rt, ctx, 0x08C7A858u, {handle, record});
            if (signed_of(status) < 0) {
                put(rt, self, call(rt, ctx, 0x08B1830Cu, {status}));
                break;
            }
            if (status == 0u) {
                put(rt, self + 0x10u, index);
                put(rt, self + 0x14u, 0u);
                break;
            }
            // Two names are skipped without counting.
            if (call(rt, ctx, guest::strcmp, {entry_name, 0x08CB4C0Cu}) == 0u) continue;
            if (call(rt, ctx, guest::strcmp, {entry_name, 0x08CB4C10u}) == 0u) continue;
            if (entries != 0u) {
                const u32 entry = entries + index * 64u;
                const u32 type = word(rt, record) & 0xF000u;
                put(rt, entry, 0u);
                if (type == 0x1000u) {
                    put(rt, entry, 3u);
                } else if (type == 0x2000u) {
                    put(rt, entry, 1u);
                }
                const u32 size = word(rt, frame.at(0x158u));
                put(rt, entry + 8u, size);
                put(rt, entry + 4u, size);
                call(rt, ctx, 0x08B7C830u, {entry + 0xCu, entry_name, 0x33u});
                if (parse_values && word(rt, entry) != 3u) {
                    put(rt, builder + 4u, 0x100u);
                    put(rt, builder, frame.at(0x4Cu));
                    put(rt, builder + 8u, 0u);
                    put8(rt, frame.at(0x4Cu), 0u);
                    call(rt, ctx, 0x08B1CBFCu, {builder, name});
                    call(rt, ctx, 0x08B1CD8Cu, {builder, 0x08CB4C14u});
                    call(rt, ctx, 0x08B1CD8Cu, {builder, entry + 0xCu});
                    call(rt, ctx, 0x08B1837Cu, {parsed, word(rt, builder)});
                    copy_words_121(rt, parsed, result, 15u);
                    if (word(rt, result) != 0u) {
                        put(rt, entry + 8u, 0u);
                        put(rt, entry, 0u);
                        put(rt, entry + 4u, 0u);
                    } else {
                        const u32 attributes = word(rt, result + 8u);
                        const u32 parsed_size = word(rt, result + 0x10u);
                        put(rt, entry, 1u);
                        put(rt, entry + 8u, parsed_size);
                        if ((attributes & 1u) != 0u) {
                            const u32 parsed_value = word(rt, result + 0x18u);
                            put(rt, entry, 2u);
                            put(rt, entry + 4u, parsed_value);
                        }
                    }
                }
            }
            ++index;
        } while (index < count);
    }
    call(rt, ctx, 0x08C7A860u, {handle});
    give(ctx, self);
}

// Static constructor / destructor entry of the array of 0x130-byte objects in [0x08D63C88, 0x08D68888): mode (argument 0) 1
// constructs them and 0 destroys them in reverse, only for priority (argument 1) 0xFFFF.
void func_08B187E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    const u32 begin = 0x08D63C88u;
    const u32 end = 0x08D68888u;
    if (mode == 1u) {
        give(ctx, 0x08D60000u);
        for (u32 object = begin; object != end; object += 0x130u) call(rt, ctx, 0x08B0DC34u, {object});
    } else if (mode == 0u) {
        u32 object = end;
        do {
            object -= 0x130u;
            call_virtual(rt, ctx, object, 0u, {object});
        } while (object != begin);
    }
}

// Fills the destination (argument 0: two words and a flag byte) from the source (argument 1) with argument 2, or zeroes it when
// the source's pointer or argument 2 is null. Returns the destination.
void func_08B195EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 pointer = word(rt, source);
    if (pointer != 0u && extra != 0u) {
        const u32 temporary = frame.at(0u);
        give(ctx, source);
        call(rt, ctx, 0x08B194E0u, {temporary, pointer, word(rt, source + 4u), extra, option});
        call(rt, ctx, 0x08B18A58u, {destination, temporary});
        call(rt, ctx, 0x08B18A98u, {temporary});
    } else {
        put(rt, destination, 0u);
        put(rt, destination + 4u, 0u);
        put8(rt, destination + 8u, 0u);
    }
    give(ctx, destination);
}

// Writes the UTF-8 form (1 to 3 bytes) of the 16-bit character (argument 1) at argument 0; returns the position after it, or
// argument 0 itself when the flag byte (argument 2) is zero.
void func_08B1AC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 code = argument(ctx, 1);
    const u32 advance = argument(ctx, 2) & 0xFFu;
    const u32 length = 3u - (code < 0x800u ? 1u : 0u) - (code < 0x80u ? 1u : 0u);
    const u32 last = (code & 0x3Fu) | 0xFFFFFF80u;
    if (length == 2u) {
        put8(rt, out, bit_field(code, 6, 5) | 0xFFFFFFC0u);
        put8(rt, out + 1u, last);
    } else if (length == 3u) {
        put8(rt, out, bit_field(code, 12, 4) | 0xFFFFFFE0u);
        put8(rt, out + 1u, bit_field(code, 6, 6) | 0xFFFFFF80u);
        put8(rt, out + 2u, last);
    } else if (length == 1u) {
        put8(rt, out, code);
    }
    give(ctx, advance != 0u ? out + length : out);
}

// The 64-bit time elapsed since the start stored at +0x28 of the object (read under its lock); 0 when no start is set.
void func_08B1B000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {self});
    const u32 start_low = word(rt, self + 0x28u);
    const u32 start_high = word(rt, self + 0x2Cu);
    call(rt, ctx, guest::heap_unlock, {self});
    u64 elapsed = 0u;
    if ((start_low | start_high) != 0u) {
        const u64 start = static_cast<u64>(start_high) << 32 | start_low;
        elapsed = call_wide(rt, ctx, 0x08B2E05Cu, {0u, 0u}) - start;
    }
    give_pair(ctx, static_cast<u32>(elapsed), static_cast<u32>(elapsed >> 32));
}

// The fraction of the object's 64-bit total at +0x30 that has elapsed (0x08B1B000); 0 when the total is not positive.
void func_08B1B0F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u64 elapsed = call_wide(rt, ctx, 0x08B1B000u, {self});
    call(rt, ctx, guest::heap_lock, {self});
    const u32 total_high = word(rt, self + 0x34u);
    const u32 total_low = word(rt, self + 0x30u);
    call(rt, ctx, guest::heap_unlock, {self});
    if (signed_of(total_high) <= 0 && (total_high != 0u || total_low == 0u)) {
        give_float(ctx, 0.0f);
        return;
    }
    const float passed = call_float(rt, ctx, 0x08B6EF68u, {static_cast<u32>(elapsed), static_cast<u32>(elapsed >> 32)});
    const float total = call_float(rt, ctx, 0x08B6EF68u, {total_low, total_high});
    give_float(ctx, passed / total);
}

} // namespace st_08B166F8
} // namespace gt::game

GT_DECOMP(0x08B166F8u, gt::game::st_08B166F8::func_08B166F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B168B8u, gt::game::st_08B166F8::func_08B168B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B16BB0u, gt::game::st_08B166F8::func_08B16BB0, gt::ReturnKind::Word);
GT_DECOMP(0x08B16DA4u, gt::game::st_08B166F8::func_08B16DA4, gt::ReturnKind::Word);
GT_DECOMP(0x08B17698u, gt::game::st_08B166F8::func_08B17698, gt::ReturnKind::Word);
GT_DECOMP(0x08B17D00u, gt::game::st_08B166F8::func_08B17D00, gt::ReturnKind::Word);
GT_DECOMP(0x08B18534u, gt::game::st_08B166F8::func_08B18534, gt::ReturnKind::Word);
GT_DECOMP(0x08B187E4u, gt::game::st_08B166F8::func_08B187E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B195ECu, gt::game::st_08B166F8::func_08B195EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B1AC90u, gt::game::st_08B166F8::func_08B1AC90, gt::ReturnKind::Word);
GT_DECOMP(0x08B1B000u, gt::game::st_08B166F8::func_08B1B000, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B1B0F4u, gt::game::st_08B166F8::func_08B1B0F4, gt::ReturnKind::Float);
