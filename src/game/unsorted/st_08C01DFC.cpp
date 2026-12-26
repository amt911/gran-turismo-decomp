// Structured rewrites of functions from 08C01DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C01DFC {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters are at `text` (header 0xC bytes before them; the static
// empty one at 0x08D74FD0 is never freed). `scratch` is a stack slot for the deallocation.
static void release_string_441(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08C01DFC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C01DFC;

// Erases the bytes [first, last) of the buffer whose end is at buffer+4: moves the tail down, runs 0x08C01DDC on what is left over and returns first.
GT_FUNCTION(0x08C01DFCu, func_08C01DFC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 buffer = a0, first = a1, last = a2;
    Frame frame(game, 0x30u);
    const u32 removed = last - first;
    const u32 tail = word(game, buffer + 4u) - last;
    gt_libc_memmove(game, first, last, tail);
    func_08C01DDC(game, tail + first, word(game, buffer + 4u));
    put(game, buffer + 4u, word(game, buffer + 4u) - removed);
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, formats the
// float the second returns into a temporary string (0x08B8C5AC) and assigns it to destination. The fifth argument goes through 0x08AA2A30.
GT_FUNCTION(0x08C054C4u, func_08C054C4, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32, u32 a4)) {
    const u32 entry = a0, destination = a1, source = a2, key = a4;
    Frame frame(game, 0x30u);
    const u32 converted = func_08AA2A30(game, key);
    const u32 adjust = word(game, entry + 0x18u);
    const u32 base = word(game, source);
    const u32 member = word(game, entry + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) {
        const u32 slot = word(game, object) + member;
        function = word(game, slot);
    }
    const u32 owner = call_address(game, function, {object, adjust, member, function}).v0;

    const u32 next_adjust = word(game, entry + 0x20u);
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(game, entry + 0x1Cu);
        next_function = word(game, word(game, next_object) + offset);
    } else {
        next_function = word(game, entry + 0x1Cu);
    }
    low_word_before(game, next_function);
    const float value = call_pointer(game, next_function, {next_object, converted}).f0;

    const u32 text = frame.at(0u);
    func_08B8C5AC(game, text, value);
    if (destination != text) gt_core_holder_reset(game, destination, word(game, text));
    return gt_core_holder_destroy(game, text);
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at object `base`, turns the second
// result into a value at `result` (0x08B88F44) and returns `result`.
GT_FUNCTION(0x08C0632Cu, func_08C0632C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 result = a0, entry = a1, base = a2;
    Frame frame(game, 0x10u);
    const u32 adjust = word(game, entry + 0x18u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 member = word(game, entry + 0x14u);
    u32 function = member;
    if ((adjust & 1u) != 0u) function = word(game, word(game, object) + member);
    const u32 owner = call_pointer(game, function, {object, member}).v0;

    const u32 next_adjust = word(game, entry + 0x20u);
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(game, entry + 0x1Cu);
        next_function = word(game, word(game, next_object) + offset);
    } else {
        next_function = word(game, entry + 0x1Cu);
    }
    const u32 value = call_pointer(game, next_function, {next_object, owner}).v0;
    func_08B88F44(game, result, value);
    return result;
}

// Calls 0x089641C4(element, extra) for each 16-byte element of [first, end).
GT_FUNCTION(0x08C06634u, func_08C06634, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, end = a1, extra = a2;
    Frame frame(game, 0x10u);
    for (u32 element = first; element != end; element += 0x10u) func_089641C4(game, element, extra);
}

// Destructor: sets the vtable 0x08CCFC90, destroys the members at +0x30 and +0x20, runs 0x089D6684 and ends in 0x08B64654.
GT_FUNCTION(0x08C0C2C4u, func_08C0C2C4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCFC90u);
        func_089F9B74(game, self + 0x30u);
        func_089F9B74(game, self + 0x20u);
        func_089D6684(game, self);
    }
    func_08B64654(game, self);
}

// Builds a temporary from block+4 (0x089FA424), then calls two member-function pointers of the entry (+0x14/+0x18, then
// +0x1C/+0x20) starting at the object *source; the second gets the 0x08AA2A30 result of the block and the temporary.
GT_FUNCTION(0x08C0C518u, func_08C0C518, Void, (Game &game, u32 a0, u32, u32 a2, u32, u32 a4)) {
    const u32 entry = a0, source = a2, block = a4;
    Frame frame(game, 0x30u);
    const u32 converted = func_08AA2A30(game, block);
    const u32 text = frame.at(0u);
    func_089FA424(game, text, block + 4u);
    const u32 adjust = word(game, entry + 0x18u);
    const u32 base = word(game, source);
    const u32 member = word(game, entry + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) {
        const u32 slot = word(game, object) + member;
        function = word(game, slot);
    }
    const u32 owner = call_address(game, function, {object, adjust, member, function}).v0;

    const u32 next_adjust = word(game, entry + 0x20u);
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(game, entry + 0x1Cu);
        next_function = word(game, word(game, next_object) + offset);
    } else {
        next_function = word(game, entry + 0x1Cu);
    }
    call_pointer(game, next_function, {next_object, converted, text});
    func_089F9B74(game, text);
}

// Calls 0x08C0E654(element, skipped) for every 12-byte element of [first, end) except `skipped`.
GT_FUNCTION(0x08C0E814u, func_08C0E814, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, end = a1, skipped = a2;
    Frame frame(game, 0x10u);
    if (first == end) return;
    for (u32 element = first; element != end; element += 0xCu) {
        if (element != skipped) {
            func_08C0E654(game, element, skipped);
        }
    }
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, converts the
// second result to a string and then to a second one (0x08B88F44, 0x08BE9EEC), assigns that to destination and frees both.
GT_FUNCTION(0x08C0FC84u, func_08C0FC84, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 entry = a0, destination = a1, source = a2;
    Frame frame(game, 0x20u);
    const u32 adjust = word(game, entry + 0x18u);
    const u32 base = word(game, source);
    const u32 member = word(game, entry + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) function = word(game, word(game, object) + member);
    const u32 owner = call_pointer(game, function, {object, member, base}).v0;

    const u32 next_adjust = word(game, entry + 0x20u);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 adjusted = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
        const u32 table = word(game, adjusted);
        next_function = word(game, table + word(game, entry + 0x1Cu));
    } else {
        next_function = word(game, entry + 0x1Cu);
    }
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    const u32 value = call_address(game, next_function, {next_object, next_adjust, owner}).v0;

    const u32 text = frame.at(4u), name = frame.at(8u);
    func_08B88F44(game, text, value);
    func_08BE9EEC(game, name, text);
    const u32 characters = word(game, name);
    if (destination != name) gt_core_holder_reset(game, destination, characters);
    gt_core_holder_destroy(game, name);
    release_string_441(game.rt, game.ctx, word(game, text), frame.at(0u));
}

// Calls 0x089FB570(element, extra) for each 16-byte element of [first, end).
GT_FUNCTION(0x08C1222Cu, func_08C1222C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, end = a1, extra = a2;
    Frame frame(game, 0x10u);
    for (u32 element = first; element != end; element += 0x10u) func_089FB570(game, element, extra);
}

// std::vector<float> (begin, end, capacity end at +0/+4/+8): inserts *value at position, doubling the storage when it is full.
GT_FUNCTION(0x08C13880u, func_08C13880, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 vector = a0, position = a1, value = a2;
    Frame frame(game, 0x40u);
    u32 end = word(game, vector + 4u);
    const u32 capacity_end = word(game, vector + 8u);
    if (end != capacity_end) {
        if (end != 0u) {
            put_float(game, end, float_at(game, end - 4u));
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 4u);
        const u32 bytes = (end - 4u - position) & ~3u;
        const float item = float_at(game, value);
        gt_libc_memmove(game, end - bytes, position, bytes);
        put_float(game, position, item);
        return;
    }
    u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> 2);
    if (size == 0x3FFFFFFFu) size = static_cast<u32>(func_08B5ADDC(game, 0x08CA91F0u));
    u32 bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        const bool overflow = doubled < size;
        bytes = overflow ? 0xFFFFFFFCu : doubled * 4u;
    }
    const u32 storage = func_08A5BC20(game, bytes, 4u);
    const u32 gap = func_08BEF178(game, word(game, vector), position, storage);
    if (gap != 0u) put_float(game, gap, float_at(game, value));
    const u32 new_end = func_08BEF178(game, position, word(game, vector + 4u), gap + 4u);
    func_08BEF140(game, word(game, vector), word(game, vector + 4u));
    const u32 old = word(game, vector);
    if (old != 0u) func_08A5BC54(game, old);
    put(game, vector + 8u, storage + bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, storage);
}

// Destroys and frees the 0x10-byte object given as the second argument (0x08B5C094, weak release of +0xC, string at +8);
// returns its first word as it was on entry.
GT_FUNCTION(0x08C18DDCu, func_08C18DDC, Void, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x20u);
    func_08B5C094(game, object);
    const u32 owned = word(game, object + 0xCu);
    if (owned != 0u) gt_core_object_release_weak(game, owned);
    release_string_441(game.rt, game.ctx, word(game, object + 8u), frame.at(0u));
    func_08A5BC54(game, object);
}

// Allocates a 0x14-byte object, initialises it with 0x08C1A5EC from the word at +0xC of the argument and 0.0f, and returns it.
GT_FUNCTION(0x08C1A62Cu, func_08C1A62C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 source = word(game, self + 0xCu);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08C1A5EC(game, object, source, 0.0f);
    return object;
}

} // namespace gt::game
