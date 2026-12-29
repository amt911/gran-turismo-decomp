// Structured rewrites of functions from 08C01DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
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
    give(ctx, &g_08D74FD0);
    if (header == &g_08D74FD0) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08C01DFC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C01DFC;

// Erases the bytes [first, last) of the buffer whose end is at buffer+4: moves the tail down, runs 0x08C01DDC on what is left over and returns first.
GT_FUNCTION(0x08C01DFCu, func_08C01DFC, Void, (Game &game, Ptr<Object_088219F8> a0, Ptr<u8> a1, Ptr<u8> a2)) {
    const Ptr<Object_088219F8> buffer = a0;
    const Ptr<u8> first = a1;
    const Ptr<u8> last = a2;
    GT_FRAME(0x30u);
    const u32 removed = last - first;
    const u32 tail = buffer->f4 - last;
    gt_libc_memmove(game, first, last, tail);
    func_08C01DDC(game, address_of(first[tail]), buffer->f4);
    buffer->f4 = buffer->f4 - removed;
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, formats the
// float the second returns into a temporary string (0x08B8C5AC) and assigns it to destination. The fifth argument goes through 0x08AA2A30.
GT_FUNCTION(0x08C054C4u, func_08C054C4, Word, (Game &game, Ptr<Object_08C054C4> a0, u32 a1, Ptr<Object_08C054C4_2> a2, u32, u32 a4)) {
    const Ptr<Object_08C054C4> entry = a0;
    const u32 destination = a1;
    const Ptr<Object_08C054C4_2> source = a2;
    const u32 key = a4;
    GT_FRAME(0x30u);
    const u32 converted = func_08AA2A30(game, key);
    const u32 adjust = entry->f18;
    const u32 base = source->f0;
    const u32 member = entry->f14;
    const Ptr<Object_08C054C4_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) {
        const Ptr<Object_08C054C4_slot> slot = object->f0 + member;
        function = slot->f0;
    }
    const u32 owner = call_address(game, function, {object, adjust, member, function}).v0;

    const u32 next_adjust = entry->f20;
    const Ptr<Object_08C054C4_next_object> next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = entry->f1C;
        next_function = word(game, next_object->f0 + offset);
    } else {
        next_function = entry->f1C;
    }
    low_word_before(game, next_function);
    const float value = call_pointer(game, next_function, {next_object, converted}).f0;

    GT_LOCAL(u32, text, 0u);
    func_08B8C5AC(game, address_of(text), value);
    if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
    return gt_core_holder_destroy(game, &text);
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at object `base`, turns the second
// result into a value at `result` (0x08B88F44) and returns `result`.
GT_FUNCTION(0x08C0632Cu, func_08C0632C, Word, (Game &game, u32 a0, Ptr<Object_08C0632C_1> a1, u32 a2)) {
    const u32 result = a0;
    const Ptr<Object_08C0632C_1> entry = a1;
    const u32 base = a2;
    GT_FRAME(0x10u);
    const u32 adjust = entry->f18;
    const Ptr<Object_08C0632C_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 member = entry->f14;
    u32 function = member;
    if ((adjust & 1u) != 0u) function = word(game, object->f0 + member);
    const u32 owner = call_pointer(game, function, {object, member}).v0;

    const u32 next_adjust = entry->f20;
    const Ptr<Object_08C0632C_next_object> next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = entry->f1C;
        next_function = word(game, next_object->f0 + offset);
    } else {
        next_function = entry->f1C;
    }
    const Ptr<u32> value = call_pointer(game, next_function, {next_object, owner}).v0;
    func_08B88F44(game, result, value);
    return result;
}

// Calls 0x089641C4(element, extra) for each 16-byte element of [first, end).
GT_FUNCTION(0x08C06634u, func_08C06634, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0;
    const u32 end = a1;
    const u32 extra = a2;
    GT_FRAME(0x10u);
    for (u32 element = first; element != end; element += 0x10u) func_089641C4(game, element, extra);
}

// Destructor: sets the vtable 0x08CCFC90, destroys the members at +0x30 and +0x20, runs 0x089D6684 and ends in 0x08B64654.
GT_FUNCTION(0x08C0C2C4u, func_08C0C2C4, Void, (Game &game, Ptr<Object_089F7908> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CCFC90;
        func_089F9B74(game, self + 0x30u);
        func_089F9B74(game, self + 0x20u);
        func_089D6684(game, address_of(self->f0));
    }
    func_08B64654(game, self);
}

// Builds a temporary from block+4 (0x089FA424), then calls two member-function pointers of the entry (+0x14/+0x18, then
// +0x1C/+0x20) starting at the object *source; the second gets the 0x08AA2A30 result of the block and the temporary.
GT_FUNCTION(0x08C0C518u, func_08C0C518, Void, (Game &game, Ptr<Object_08C0C3EC> a0, u32, Ptr<Object_08C0C518_2> a2, u32, Ptr<Object_08C0C518_4> a4)) {
    const Ptr<Object_08C0C3EC> entry = a0;
    const Ptr<Object_08C0C518_2> source = a2;
    const Ptr<Object_08C0C518_4> block = a4;
    GT_FRAME(0x30u);
    const u32 converted = func_08AA2A30(game, block);
    GT_LOCAL(Object_089F9D80, text, 0u);
    func_089FA424(game, &text, address_of(block->f4));
    const u32 adjust = entry->f18;
    const u32 base = source->f0;
    const u32 member = entry->f14;
    const Ptr<Object_08C0C518_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) {
        const Ptr<Object_08C0C518_slot> slot = object->f0 + member;
        function = slot->f0;
    }
    const u32 owner = call_address(game, function, {object, adjust, member, function}).v0;

    const u32 next_adjust = entry->f20;
    const Ptr<Object_08C0C518_next_object> next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = entry->f1C;
        next_function = word(game, next_object->f0 + offset);
    } else {
        next_function = entry->f1C;
    }
    call_pointer(game, next_function, {next_object, converted, address_of(text)});
    func_089F9B74(game, pointer_cast<Object_089F9B34>(&text));
}

// Calls 0x08C0E654(element, skipped) for every 12-byte element of [first, end) except `skipped`.
GT_FUNCTION(0x08C0E814u, func_08C0E814, Void, (Game &game, Ptr<Object_08C0DCF0> a0, Ptr<Object_08C0DCF0> a1, u32 a2)) {
    const Ptr<Object_08C0DCF0> first = a0;
    const Ptr<Object_08C0DCF0> end = a1;
    const u32 skipped = a2;
    GT_FRAME(0x10u);
    if (first == end) return;
    for (Ptr<Object_08C0DCF0> element = first; element != end; ++element) {
        if (element != skipped) {
            func_08C0E654(game, element, skipped);
        }
    }
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, converts the
// second result to a string and then to a second one (0x08B88F44, 0x08BE9EEC), assigns that to destination and frees both.
GT_FUNCTION(0x08C0FC84u, func_08C0FC84, Void, (Game &game, Ptr<Object_08C0FC84> a0, u32 a1, Ptr<Object_08C0FC84_2> a2)) {
    const Ptr<Object_08C0FC84> entry = a0;
    const u32 destination = a1;
    const Ptr<Object_08C0FC84_2> source = a2;
    GT_FRAME(0x20u);
    const u32 adjust = entry->f18;
    const u32 base = source->f0;
    const u32 member = entry->f14;
    const Ptr<Object_08C0FC84_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) function = word(game, object->f0 + member);
    const u32 owner = call_pointer(game, function, {object, member, base}).v0;

    const u32 next_adjust = entry->f20;
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const Ptr<Object_08C0FC84_adjusted> adjusted = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
        const u32 table = adjusted->f0;
        next_function = word(game, table + entry->f1C);
    } else {
        next_function = entry->f1C;
    }
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    const Ptr<u32> value = call_address(game, next_function, {next_object, next_adjust, owner}).v0;

    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, name, 8u);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(&text), value);
    func_08BE9EEC(game, address_of(name), &text);
    const u32 characters = name;
    if (destination != address_of(name)) gt_core_holder_reset(game, destination, characters);
    gt_core_holder_destroy(game, &name);
    release_string_441(game.rt, game.ctx, text, frame.at(0u));
}

// Calls 0x089FB570(element, extra) for each 16-byte element of [first, end).
GT_FUNCTION(0x08C1222Cu, func_08C1222C, Void, (Game &game, Ptr<Object_089F9B34> a0, u32 a1, Ptr<Object_089F7BD4_1> a2)) {
    const Ptr<Object_089F9B34> first = a0;
    const u32 end = a1;
    const Ptr<Object_089F7BD4_1> extra = a2;
    GT_FRAME(0x10u);
    for (u32 element = first; element != end; element += 0x10u) func_089FB570(game, element, extra);
}

// std::vector<float> (begin, end, capacity end at +0/+4/+8): inserts *value at position, doubling the storage when it is full.
GT_FUNCTION(0x08C13880u, func_08C13880, Void, (Game &game, Ptr<Object_08C13880> a0, Ptr<Object_08BEF140> a1, Ptr<float> a2)) {
    const Ptr<Object_08C13880> vector = a0;
    const Ptr<Object_08BEF140> position = a1;
    const Ptr<float> value = a2;
    GT_FRAME(0x40u);
    Ptr<Object_08A09824_end> end = vector->f4;
    const u32 capacity_end = vector->f8;
    if (end != capacity_end) {
        if (end != 0u) {
            end->f0 = float_at(game, end - 4u);
            end = vector->f4;
        }
        vector->f4 = end + 4u;
        const u32 bytes = (end - 4u - position) & ~3u;
        const float item = *value;
        gt_libc_memmove(game, end - bytes, pointer_cast<u8>(position), bytes);
        position->f0 = item;
        return;
    }
    u32 size = static_cast<u32>(signed_of(end - vector->f0) >> 2);
    if (size == 0x3FFFFFFFu) size = static_cast<u32>(func_08B5ADDC(game, text_08CA91F0));
    u32 bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        const bool overflow = doubled < size;
        bytes = overflow ? 0xFFFFFFFCu : doubled * 4u;
    }
    const Ptr<Object_08BEF140> storage = func_08A5BC20(game, bytes, 4u);
    const Ptr<Object_08C13880_gap> gap = func_08BEF178(game, address_of(vector->f0->f0), position, storage);
    if (gap != 0u) gap->f0 = *value;
    const Ptr<Object_08A09824_end> new_end = func_08BEF178(game, address_of(position->f0), vector->f4, address_of(gap->f4));
    func_08BEF140(game, vector->f0, vector->f4);
    const Ptr<Object_08BEF140> old = vector->f0;
    if (old != 0u) func_08A5BC54(game, old);
    vector->f8 = storage + bytes;
    vector->f4 = new_end;
    vector->f0 = storage;
}

// Destroys and frees the 0x10-byte object given as the second argument (0x08B5C094, weak release of +0xC, string at +8);
// returns its first word as it was on entry.
GT_FUNCTION(0x08C18DDCu, func_08C18DDC, Void, (Game &game, u32, Ptr<Object_08C18DDC_1> object)) {
    GT_FRAME(0x20u);
    func_08B5C094(game, pointer_cast<Object_08B5C094>(object));
    const u32 owned = object->fC;
    if (owned != 0u) gt_core_object_release_weak(game, owned);
    release_string_441(game.rt, game.ctx, object->f8, frame.at(0u));
    func_08A5BC54(game, object);
}

// Allocates a 0x14-byte object, initialises it with 0x08C1A5EC from the word at +0xC of the argument and 0.0f, and returns it.
GT_FUNCTION(0x08C1A62Cu, func_08C1A62C, Word, (Game &game, Ptr<Object_08C1A1E4> self)) {
    GT_FRAME(0x10u);
    const u32 source = self->fC;
    const Ptr<Object_08C1A5EC> object = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08C1A5EC(game, object, source, 0.0f);
    return object;
}

} // namespace gt::game
