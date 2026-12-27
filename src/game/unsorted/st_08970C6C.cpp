// Structured rewrites of functions from 08970C6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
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

// The float answered by virtual +0x54 of an object (after the empty null check).
static float read_float_341(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
    const u32 target = word(rt, word(rt, object) + 0x54u);
    give(ctx, target);
    return call_float(rt, ctx, target, {object});
}

} // namespace

} // namespace st_08970C6C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08970C6C;

// Has `reader` fill a temporary string through its virtual +8, hands the string to 0x08965DF8 with `kind`, and marks the
// object (bit 5 of +0xE4); the nibble at bits 4-7 of +0xE0 is set to 0xF while that mark is still clear.
static u32 load_text_341(Game &game, u32 object, u32 reader, u32 kind) {
    Frame frame(game, 0x30u);
    const u32 empty_text = 0x08D74FD0u + 0xCu;
    if ((word(game, object + 0xE4u) & 0x20u) == 0u) {
        put(game, object + 0xE0u, with_bit_field(word(game, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 vtable = word(game, reader);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), frame.at(4u));
    put(game, frame.at(0xCu), empty_text);
    put(game, frame.at(8u), 0x08CCD978u);
    call_virtual(game, reader, 8u, {reader, frame.at(8u), vtable, empty_text});
    const u32 text = word(game, frame.at(0xCu));
    put(game, frame.at(8u), 0x08CCD990u);
    release_string_341(game.rt, game.ctx, text, frame.at(0u));
    func_08965DF8(game, object, kind, word(game, frame.at(4u)));
    const u32 flags = word(game, object + 0xE4u) | 0x20u;
    put(game, object + 0xE4u, flags);
    return flags;
}

// Has `reader` write a boolean through its virtual +8 and stores it in bit `position` of the word at object + 0xE0.
static u32 load_flag_341(Game &game, u32 object, u32 reader, unsigned position) {
    Frame frame(game, 0x30u);
    const u32 flag = frame.at(1u);
    const u32 vtable = word(game, reader);
    put(game, frame.at(8u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), flag);
    put(game, frame.at(4u), 0x08CCD9C0u);
    call_virtual(game, reader, 8u, {reader, frame.at(4u), vtable});
    const u32 text = word(game, frame.at(8u));
    put(game, frame.at(4u), 0x08CCD990u);
    release_string_341(game.rt, game.ctx, text, frame.at(0u));
    const u32 flags = with_bit_field(word(game, object + 0xE0u), u8_at(game, flag), position, 1u);
    put(game, object + 0xE0u, flags);
    return flags;
}

// Reads a string from the reader (second argument) and passes it to 0x08965DF8 of the object (first) as kind 8.
GT_FUNCTION(0x08970C6Cu, func_08970C6C, Word, (Game &game, Ptr<Object_08965DF8> object, u32 reader)) {
    return load_text_341(game, object, reader, 8u);
}

// Reads a string from the reader (second argument) and passes it to 0x08965DF8 of the object (first) as kind 4.
GT_FUNCTION(0x08970D58u, func_08970D58, Word, (Game &game, Ptr<Object_08965DF8> object, u32 reader)) {
    return load_text_341(game, object, reader, 4u);
}

// Reads a boolean from the reader (second argument) into bit 18 of the object's word at +0xE0.
GT_FUNCTION(0x089729F4u, func_089729F4, Word, (Game &game, Ptr<Object_089729F4> object, u32 reader)) {
    return load_flag_341(game, object, reader, 18u);
}

// Has the reader (second argument) fill a temporary string through its virtual +8 and drops it again.
GT_FUNCTION(0x08972B68u, func_08972B68, Void, (Game &game, u32, Ptr<Object_08972B68_1> reader)) {
    Frame frame(game, 0x30u);
    const u32 vtable = reader->f0;
    put(game, frame.at(0xCu), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), frame.at(4u));
    put(game, frame.at(8u), 0x08CCD978u);
    call_virtual(game, reader, 8u, {reader, frame.at(8u), vtable});
    const u32 text = word(game, frame.at(0xCu));
    put(game, frame.at(8u), 0x08CCD990u);
    release_string_341(game.rt, game.ctx, text, frame.at(0u));
}

// Has the reader (second argument) fill a four-word value through its virtual +8 and gives it to 0x08969064 of the owner
// (first argument).
GT_FUNCTION(0x089735A0u, func_089735A0, Word, (Game &game, Ptr<Object_08969064> owner, u32 reader)) {
    Frame frame(game, 0x50u);
    const u32 value = frame.at(4u);
    put(game, frame.at(0x18u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), 0x08CCDA20u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x20u), value);
    call_virtual(game, reader, 8u, {reader, frame.at(0x14u)});
    const u32 text = word(game, frame.at(0x18u));
    put(game, frame.at(0x14u), 0x08CCD990u);
    release_string_341(game.rt, game.ctx, text, frame.at(0u));
    return func_08969064(game, owner, value);
}

// Reads a boolean from the reader (second argument) into bit 19 of the object's word at +0xE0.
GT_FUNCTION(0x089739ECu, func_089739EC, Word, (Game &game, Ptr<Object_089729F4> object, u32 reader)) {
    return load_flag_341(game, object, reader, 19u);
}

// Set-up of the object (first argument): builds a name for its virtual +0x108, replaces the weakly held object at +0x38
// with the one from 0x08A76A94, and registers three entries on itself.
GT_FUNCTION(0x08974180u, func_08974180, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    const u32 name = frame.at(4u);
    const u32 method = self->f0->f108;
    func_08B85EB8(game, name, 0x08CA2BF0u, frame.at(1u));
    call_address(game, method, {self, name});
    const u32 text = word(game, name);
    release_string_341(game.rt, game.ctx, text, frame.at(0u));
    const Ptr<Object_08808D54> current = func_08A76A94(game);
    if (current != 0u) gt_core_object_retain_weak(game, current);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, current);
    func_08B87108(game, self, 0x08CA2C40u, 0x08974058u);
    func_08B87108(game, self, 0x08CA2C48u, 0x08974004u);
    return func_08B878E8(game, self, 0x08CA2C50u, 0x089740A4u, 0x08973F38u);
}

// Advances halfword counter `index` (at +0x156) unless it is 0, going back to the start (+0x174) once it reaches start +
// span (+0x176). Returns whether the counter was at the start.
GT_FUNCTION(0x0897756Cu, func_0897756C, Word, (Game &game, Ptr<Object_089771F4> self, u32 a1)) {
    const Ptr<u16> counter = address_of(self->f156[a1]);
    const u32 count = *counter;
    u32 at_start = 0u;
    if (count != 0u) {
        const u32 next = (count + 1u) & 0xFFFFu;
        const s32 span = s16(self->f176);
        const s32 start = s16(self->f174);
        *counter = next;
        at_start = count == static_cast<u32>(start) ? 1u : 0u;
        if (signed_of(next) >= signed_of(static_cast<u32>(start) + static_cast<u32>(span))) {
            *counter = static_cast<u32>(start);
        }
    }
    return at_start;
}

// With 4 or more arguments (third argument; the four holders are at the fourth), reads a float from each and passes them
// to 0x089772E0 of the target that 0x08978000 looks up.
GT_FUNCTION(0x08978248u, MUpdateContext_setProjectionArea, Word, (Game &game, u32, u32 source, s32 count, Ptr<Object_08978248_3> values)) {
    Frame frame(game, 0x30u);
    func_08978000(game, frame.at(0u), source);
    const Ptr<Object_089772E0> target = word(game, frame.at(0u));
    if (count >= 4) {
        if (target == 0u) gt_core_null_object_check(game);
        const float x = read_float_341(game.rt, game.ctx, values->f0);
        const float y = read_float_341(game.rt, game.ctx, values->f4);
        const float z = read_float_341(game.rt, game.ctx, values->f8);
        const float w = read_float_341(game.rt, game.ctx, values->fC);
        func_089772E0(game, target, x, y, z, w);
    }
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Calls virtual +0x138 of the target that 0x08978000 looks up, with the integer from the first value (virtual +0x3C) and
// three floats from the next ones (1.0 where `count`, the third argument, has none).
GT_FUNCTION(0x0897837Cu, MUpdateContext_vibratePad, Word, (Game &game, u32, u32 source, s32 count, Ptr<Object_0897837C_3> values)) {
    Frame frame(game, 0x40u);
    u32 number = 0u;
    if (count > 0) {
        const u32 object = values->f0;
        if (object == 0u) gt_core_null_object_check(game);
        number = call_virtual(game, object, 0x3Cu, {object}).v0;
    }
    float x = 1.0f, y = 1.0f, z = 1.0f;
    if (count >= 2) x = read_float_341(game.rt, game.ctx, values->f4);
    if (count >= 3) y = read_float_341(game.rt, game.ctx, values->f8);
    if (count >= 4) z = read_float_341(game.rt, game.ctx, values->fC);
    func_08978000(game, frame.at(0u), source);
    const u32 target = word(game, frame.at(0u));
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0x138u, {target, number}, {x, y, z});
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Makes sure the object's bit vector (+0x74) has room for 32 more bits by moving it to a new one-word block, then creates
// the handle at +0x180 (virtual +0x110), configures it and clears the byte at +0x1B4.
GT_FUNCTION(0x08978950u, func_08978950, Word, (Game &game, Ptr<Object_08977674> self)) {
    u32 result = 0u;
    const Ptr<Object_08978950_bits> bits = self + 0x74u;  // begin, +4 its bit, +8 finish, +0xC its bit, +0x10 end of storage
    Frame frame(game, 0x30u);
    const u32 free_bits = (bits->f10 - bits->f0) * 8u - bits->f4;
    if (free_bits < 0x20u) {
        const Ptr<Object_08978950_destination> fresh = func_08A5BC20(game, 4u, 4u);
        Ptr<Object_08978950_destination> source = bits->f0;
        const u32 size = bits->fC + (bits->f8 - source) * 8u;
        u32 source_bit = bits->f4;
        const s32 total = signed_of(size - source_bit);
        Ptr<Object_08978950_destination> destination = fresh;
        u32 destination_bit = 0u;
        if (total > 0) {
            s32 copied = 0;
            do {
                const u32 bit = source->f0[0u] & (1u << (source_bit & 31u));
                const u32 mask = 1u << (destination_bit & 31u);
                if (bit != 0u) {
                    destination->f0[0u] = mask | destination->f0[0u];
                } else {
                    destination->f0[0u] &= ~mask;
                }
                ++source_bit;
                ++copied;
                ++destination_bit;
                if (source_bit == 32u) {
                    ++source;
                    source_bit = 0u;
                }
                if (destination_bit == 32u) {
                    ++destination;
                    destination_bit = 0u;
                }
            } while (total != copied);
        }
        const Ptr<Object_08978950_destination> old = bits->f0;
        bits->fC = destination_bit;
        bits->f8 = destination;
        if (old != 0u) func_08A5BC54(game, old);
        bits->f10 = fresh + 4u;
        bits->f4 = 0u;
        bits->f0 = fresh;
    }
    const u32 method = word(game, word(game, self) + 0x110u);
    const u32 first_constant = word(game, 0x08CDE764u);
    const u32 second_constant = word(game, 0x08CDE760u);
    // The address high half of the second constant is still in the second argument register at this call.
    const Ptr<Object_089A94B8> handle = call_pointer(game, method, {self, 0x08CE0000u}).v0;
    put(game, self + 0x180u, handle);
    gt_core_object_retain(game, handle);
    const Ptr<Object_089A94B8> current = word(game, self + 0x180u);
    put(game, frame.at(8u), first_constant);
    put(game, frame.at(0xCu), second_constant);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    func_089A94B8(game, current, frame.at(0u));
    const Ptr<Object_089A94B8> object = word(game, self + 0x180u);
    result = call_virtual(game, object, 0x18Cu, {object}).v0;
    self->f1B4 = 0u;
    return result;
}

// Script accessor for the halfword at +0x174 of the target that 0x08978000 looks up from the second argument: mode (third)
// 0 puts it as a new integer object into the holder (first), mode 1 sets it from the value at the fourth.
GT_FUNCTION(0x08978F6Cu, func_08978F6C, Word, (Game &game, u32 result, u32 source, u32 mode, Ptr<Object_08978F6C_3> values)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(4u);
    if (mode == 0u) {
        func_08978000(game, holder, source);
        const Ptr<Object_08978F6C_target> target = word(game, holder);
        if (target == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, frame.at(0u), static_cast<u32>(target->f174));
        const u32 integer = word(game, frame.at(0u));
        if (result != frame.at(0u)) gt_core_holder_reset(game, result, integer);
        gt_core_holder_destroy(game, frame.at(0u));
        return gt_core_holder_destroy(game, holder);
    }
    if (mode != 1u) return 1u;
    func_08978000(game, holder, source);
    const Ptr<Object_08978F6C_target_v2> target = word(game, holder);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 value = values->f0;
    if (value == 0u) gt_core_null_object_check(game);
    target->f174 = call_virtual(game, value, 0x3Cu, {value}).v0;
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
