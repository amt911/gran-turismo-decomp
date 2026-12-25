// Structured rewrites of functions from 08970C6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08970C6C {

using namespace gt::game::structured;

namespace {

// Drops a temporary string (`text` points at its characters, the header is 0xC before): unless it is the shared empty one,
// the count goes down and the last use frees it.
static void release_string_341(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 string = text - 0xCu;
    if (string == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {string, scratch});
}

// Has `reader` fill a temporary string through its virtual +8, hands the string to 0x08965DF8 with `kind`, and marks the
// object (bit 5 of +0xE4); the nibble at bits 4-7 of +0xE0 is set to 0xF while that mark is still clear.
static void load_text_341(Runtime &rt, AllegrexContext &ctx, u32 kind) {
    const u32 object = argument(ctx, 0);
    const u32 reader = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 empty_text = 0x08D74FD0u + 0xCu;
    if ((word(rt, object + 0xE4u) & 0x20u) == 0u) {
        put(rt, object + 0xE0u, with_bit_field(word(rt, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 vtable = word(rt, reader);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(0xCu), empty_text);
    put(rt, frame.at(8u), 0x08CCD978u);
    call_virtual(rt, ctx, reader, 8u, {reader, frame.at(8u), vtable, empty_text});
    const u32 text = word(rt, frame.at(0xCu));
    put(rt, frame.at(8u), 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    release_string_341(rt, ctx, text, frame.at(0u));
    call(rt, ctx, 0x08965DF8u, {object, kind, word(rt, frame.at(4u))});
    const u32 flags = word(rt, object + 0xE4u) | 0x20u;
    put(rt, object + 0xE4u, flags);
    give(ctx, flags);
}

// Has `reader` write a boolean through its virtual +8 and stores it in bit `position` of the word at object + 0xE0.
static void load_flag_341(Runtime &rt, AllegrexContext &ctx, unsigned position) {
    const u32 object = argument(ctx, 0);
    const u32 reader = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 flag = frame.at(1u);
    const u32 vtable = word(rt, reader);
    put(rt, frame.at(8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), flag);
    put(rt, frame.at(4u), 0x08CCD9C0u);
    call_virtual(rt, ctx, reader, 8u, {reader, frame.at(4u), vtable});
    const u32 text = word(rt, frame.at(8u));
    put(rt, frame.at(4u), 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    release_string_341(rt, ctx, text, frame.at(0u));
    const u32 flags = with_bit_field(word(rt, object + 0xE0u), u8_at(rt, flag), position, 1u);
    put(rt, object + 0xE0u, flags);
    give(ctx, flags);
}

// The float answered by virtual +0x54 of an object (after the empty null check).
static float read_float_341(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
    const u32 target = word(rt, word(rt, object) + 0x54u);
    give(ctx, target);
    return call_float(rt, ctx, target, {object});
}

} // namespace

// Reads a string from the reader (second argument) and passes it to 0x08965DF8 of the object (first) as kind 8.
void func_08970C6C(Runtime &rt, AllegrexContext &ctx) {
    load_text_341(rt, ctx, 8u);
}

// Reads a string from the reader (second argument) and passes it to 0x08965DF8 of the object (first) as kind 4.
void func_08970D58(Runtime &rt, AllegrexContext &ctx) {
    load_text_341(rt, ctx, 4u);
}

// Reads a boolean from the reader (second argument) into bit 18 of the object's word at +0xE0.
void func_089729F4(Runtime &rt, AllegrexContext &ctx) {
    load_flag_341(rt, ctx, 18u);
}

// Has the reader (second argument) fill a temporary string through its virtual +8 and drops it again.
void func_08972B68(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 vtable = word(rt, reader);
    put(rt, frame.at(0xCu), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(8u), 0x08CCD978u);
    call_virtual(rt, ctx, reader, 8u, {reader, frame.at(8u), vtable});
    const u32 text = word(rt, frame.at(0xCu));
    put(rt, frame.at(8u), 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    release_string_341(rt, ctx, text, frame.at(0u));
}

// Has the reader (second argument) fill a four-word value through its virtual +8 and gives it to 0x08969064 of the owner
// (first argument).
void func_089735A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 reader = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 value = frame.at(4u);
    put(rt, frame.at(0x18u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), 0x08CCDA20u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x20u), value);
    call_virtual(rt, ctx, reader, 8u, {reader, frame.at(0x14u)});
    const u32 text = word(rt, frame.at(0x18u));
    put(rt, frame.at(0x14u), 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    release_string_341(rt, ctx, text, frame.at(0u));
    call(rt, ctx, 0x08969064u, {owner, value});
}

// Reads a boolean from the reader (second argument) into bit 19 of the object's word at +0xE0.
void func_089739EC(Runtime &rt, AllegrexContext &ctx) {
    load_flag_341(rt, ctx, 19u);
}

// Set-up of the object (first argument): builds a name for its virtual +0x108, replaces the weakly held object at +0x38
// with the one from 0x08A76A94, and registers three entries on itself.
void func_08974180(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = frame.at(4u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA2BF0u, frame.at(1u)});
    call(rt, ctx, method, {self, name});
    const u32 text = word(rt, name);
    give(ctx, 0x08D74FD0u);
    release_string_341(rt, ctx, text, frame.at(0u));
    const u32 current = call(rt, ctx, 0x08A76A94u);
    if (current != 0u) call(rt, ctx, guest::object_retain_weak, {current});
    const u32 previous = word(rt, self + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, current);
    call(rt, ctx, 0x08B87108u, {self, 0x08CA2C40u, 0x08974058u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA2C48u, 0x08974004u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA2C50u, 0x089740A4u, 0x08973F38u});
}

// Advances halfword counter `index` (at +0x156) unless it is 0, going back to the start (+0x174) once it reaches start +
// span (+0x176). Returns whether the counter was at the start.
void func_0897756C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 counter = self + argument(ctx, 1) * 2u + 0x156u;
    const u32 count = u16_at(rt, counter);
    u32 at_start = 0u;
    if (count != 0u) {
        const u32 next = (count + 1u) & 0xFFFFu;
        const s32 span = s16_at(rt, self + 0x176u);
        const s32 start = s16_at(rt, self + 0x174u);
        put16(rt, counter, next);
        at_start = count == static_cast<u32>(start) ? 1u : 0u;
        if (signed_of(next) >= signed_of(static_cast<u32>(start) + static_cast<u32>(span))) {
            put16(rt, counter, static_cast<u32>(start));
        }
    }
    give(ctx, at_start);
}

// With 4 or more arguments (third argument; the four holders are at the fourth), reads a float from each and passes them
// to 0x089772E0 of the target that 0x08978000 looks up.
void func_08978248(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08978000u, {frame.at(0u), source, static_cast<u32>(count), values});
    const u32 target = word(rt, frame.at(0u));
    if (count >= 4) {
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
        const float x = read_float_341(rt, ctx, word(rt, values));
        const float y = read_float_341(rt, ctx, word(rt, values + 4u));
        const float z = read_float_341(rt, ctx, word(rt, values + 8u));
        const float w = read_float_341(rt, ctx, word(rt, values + 0xCu));
        call(rt, ctx, 0x089772E0u, {target}, {x, y, z, w});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Calls virtual +0x138 of the target that 0x08978000 looks up, with the integer from the first value (virtual +0x3C) and
// three floats from the next ones (1.0 where `count`, the third argument, has none).
void func_0897837C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    u32 number = 0u;
    if (count > 0) {
        const u32 object = word(rt, values);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
        number = call_virtual(rt, ctx, object, 0x3Cu, {object});
    }
    float x = 1.0f, y = 1.0f, z = 1.0f;
    if (count >= 2) x = read_float_341(rt, ctx, word(rt, values + 4u));
    give(ctx, count < 3 ? 1u : 0u);
    if (count >= 3) y = read_float_341(rt, ctx, word(rt, values + 8u));
    give(ctx, count < 4 ? 1u : 0u);
    if (count >= 4) z = read_float_341(rt, ctx, word(rt, values + 0xCu));
    call(rt, ctx, 0x08978000u, {frame.at(0u), source});
    const u32 target = word(rt, frame.at(0u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    call_virtual(rt, ctx, target, 0x138u, {target, number}, {x, y, z});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Makes sure the object's bit vector (+0x74) has room for 32 more bits by moving it to a new one-word block, then creates
// the handle at +0x180 (virtual +0x110), configures it and clears the byte at +0x1B4.
void func_08978950(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 bits = self + 0x74u;  // begin, +4 its bit, +8 finish, +0xC its bit, +0x10 end of storage
    GuestFrame frame(ctx, 0x30u);
    const u32 free_bits = (word(rt, bits + 0x10u) - word(rt, bits)) * 8u - word(rt, bits + 4u);
    if (free_bits < 0x20u) {
        const u32 fresh = call(rt, ctx, 0x08A5BC20u, {4u, 4u});
        u32 source = word(rt, bits);
        const u32 size = word(rt, bits + 0xCu) + (word(rt, bits + 8u) - source) * 8u;
        u32 source_bit = word(rt, bits + 4u);
        const s32 total = signed_of(size - source_bit);
        u32 destination = fresh;
        u32 destination_bit = 0u;
        if (total > 0) {
            s32 copied = 0;
            do {
                const u32 bit = word(rt, source) & (1u << (source_bit & 31u));
                const u32 mask = 1u << (destination_bit & 31u);
                if (bit != 0u) {
                    put(rt, destination, mask | word(rt, destination));
                } else {
                    put(rt, destination, word(rt, destination) & ~mask);
                }
                ++source_bit;
                ++copied;
                ++destination_bit;
                if (source_bit == 32u) {
                    source += 4u;
                    source_bit = 0u;
                }
                if (destination_bit == 32u) {
                    destination += 4u;
                    destination_bit = 0u;
                }
            } while (total != copied);
        }
        const u32 old = word(rt, bits);
        put(rt, bits + 0xCu, destination_bit);
        put(rt, bits + 8u, destination);
        if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, (word(rt, bits + 0x10u) - old) & ~3u, 4u});
        put(rt, bits + 0x10u, fresh + 4u);
        put(rt, bits + 4u, 0u);
        put(rt, bits, fresh);
    }
    const u32 method = word(rt, word(rt, self) + 0x110u);
    const u32 first_constant = word(rt, 0x08CDE764u);
    const u32 second_constant = word(rt, 0x08CDE760u);
    // The address high half of the second constant is still in the second argument register at this call.
    const u32 handle = call_pointer(rt, ctx, method, {self, 0x08CE0000u});
    put(rt, self + 0x180u, handle);
    call(rt, ctx, guest::object_retain, {handle});
    const u32 current = word(rt, self + 0x180u);
    put(rt, frame.at(8u), first_constant);
    put(rt, frame.at(0xCu), second_constant);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x089A94B8u, {current, frame.at(0u)});
    const u32 object = word(rt, self + 0x180u);
    call_virtual(rt, ctx, object, 0x18Cu, {object});
    put8(rt, self + 0x1B4u, 0u);
}

// Script accessor for the halfword at +0x174 of the target that 0x08978000 looks up from the second argument: mode (third)
// 0 puts it as a new integer object into the holder (first), mode 1 sets it from the value at the fourth.
void func_08978F6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(4u);
    if (mode == 0u) {
        call(rt, ctx, 0x08978000u, {holder, source, mode, values});
        const u32 target = word(rt, holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), static_cast<u32>(s16_at(rt, target + 0x174u))});
        const u32 integer = word(rt, frame.at(0u));
        if (result != frame.at(0u)) call(rt, ctx, guest::holder_reset, {result, integer});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08978000u, {holder, source, mode, values});
    const u32 target = word(rt, holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    const u32 value = word(rt, values);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
    put16(rt, target + 0x174u, call_virtual(rt, ctx, value, 0x3Cu, {value}));
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_08970C6C
} // namespace gt::game

GT_DECOMP(0x08970C6Cu, gt::game::st_08970C6C::func_08970C6C, gt::ReturnKind::Word);
GT_DECOMP(0x08970D58u, gt::game::st_08970C6C::func_08970D58, gt::ReturnKind::Word);
GT_DECOMP(0x089729F4u, gt::game::st_08970C6C::func_089729F4, gt::ReturnKind::Word);
GT_DECOMP(0x08972B68u, gt::game::st_08970C6C::func_08972B68, gt::ReturnKind::Word);
GT_DECOMP(0x089735A0u, gt::game::st_08970C6C::func_089735A0, gt::ReturnKind::Word);
GT_DECOMP(0x089739ECu, gt::game::st_08970C6C::func_089739EC, gt::ReturnKind::Word);
GT_DECOMP(0x08974180u, gt::game::st_08970C6C::func_08974180, gt::ReturnKind::Word);
GT_DECOMP(0x0897756Cu, gt::game::st_08970C6C::func_0897756C, gt::ReturnKind::Word);
GT_DECOMP(0x08978248u, gt::game::st_08970C6C::func_08978248, gt::ReturnKind::Word);
GT_DECOMP(0x0897837Cu, gt::game::st_08970C6C::func_0897837C, gt::ReturnKind::Word);
GT_DECOMP(0x08978950u, gt::game::st_08970C6C::func_08978950, gt::ReturnKind::Word);
GT_DECOMP(0x08978F6Cu, gt::game::st_08970C6C::func_08978F6C, gt::ReturnKind::Word);
