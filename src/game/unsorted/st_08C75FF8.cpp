// Structured rewrites of functions from 08C75FF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C75FF8 {

using namespace gt::game::structured;

// Writes `count` characters from `characters` to the stream `self` through its facet at +0x90: converts them into a stack
// buffer (virtual +0x20 gives the size, +8 converts, +0x18 checks whether conversion is needed) and writes with 0x08B617A8.
// Returns 1 when the whole input was written, 0 otherwise. Throws 0x08B5AA30 on failure and 0x08B5A9FC when the facet is null.
void func_08C773A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 characters = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestVarFrame frame(ctx, 0x50u);
    const u32 to_next = frame.at(0u);
    const u32 from_next = frame.at(4u);
    // A throw helper with the original's s0-s6 and fp: the unwinder starts from them.
    const auto leave = [&](u32 helper, u32 return_address, u32 saved16, u32 saved17, u32 saved18, u32 saved19,
                           u32 saved20, u32 saved21, u32 saved22) {
        put(rt, frame.at(0x20u), saved16);
        put(rt, frame.at(0x24u), saved17);
        put(rt, frame.at(0x28u), saved18);
        put(rt, frame.at(0x2Cu), saved19);
        put(rt, frame.at(0x30u), saved20);
        put(rt, frame.at(0x34u), saved21);
        put(rt, frame.at(0x38u), saved22);
        put(rt, frame.at(0x3Cu), frame.base());
        frame.leave_by_throw();
        put(rt, frame.at(0x40u), return_address);
        tail_call(ctx, helper, {text_08CB5C58});
    };

    u32 facet = word(rt, self + 0x90u);
    if (facet == 0u) {
        leave(0x08B5A9FCu, 0x08C77590u, self, 0u, 0u, 0u, count, 0u, 0u);
        return;
    }
    if (call_virtual(rt, ctx, facet, 0x18u, {facet}) != 0u) {  // no conversion needed
        const u32 written = call(rt, ctx, 0x08B617A8u, {self + 0x24u, characters, count});
        give(ctx, written == count ? 1u : 0u);
        return;
    }
    facet = word(rt, self + 0x90u);
    const u32 state = self + 0x48u;
    const u32 longest = call_virtual(rt, ctx, facet, 0x20u, {facet});
    facet = word(rt, self + 0x90u);
    const u32 room = longest * count;
    const u32 converted = frame.alloca_bytes(room, 0x1Eu, 4u);
    const u32 result = call_virtual(rt, ctx, facet, 8u,
                                    {facet, state, characters, characters + count, from_next, converted,
                                     converted + room, to_next});

    u32 source = converted;
    u32 length = 0u;
    if (result < 2u) {
        length = word(rt, to_next) - converted;
    } else if (result == 3u) {
        source = characters;
        length = count;
    } else {
        leave(0x08B5AA30u, 0x08C7759Cu, self, characters, count, result, characters, state, from_next);
        return;
    }

    const u32 sink = self + 0x24u;
    u32 written = call(rt, ctx, 0x08B617A8u, {sink, source, length});
    u32 expected = length;
    if (result == 1u && length == written) {  // partial: convert the rest and write it
        facet = word(rt, self + 0x90u);
        const u32 again = call_virtual(rt, ctx, facet, 8u,
                                       {facet, state, word(rt, from_next), word(rt, self + 0x14u), from_next, source,
                                        source + written, to_next});
        const u32 next = word(rt, to_next);
        if (again == 2u) {
            leave(0x08B5AA30u, 0x08C7759Cu, sink, source, length, result, next, state, from_next);
            return;
        }
        expected = next - source;
        written = call(rt, ctx, 0x08B617A8u, {sink, source, expected});
    }
    give(ctx, written == expected ? 1u : 0u);
}

} // namespace st_08C75FF8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C75FF8;

// In-place replace of `count` bytes at `position` in the buffer `self` with the `source_length` bytes at `source`;
// overlapping or foreign sources are handled through a temporary, and 0x08C74D38 does the work. Returns self or that call's result.
GT_FUNCTION(0x08C75FF8u, replace_characters, Word, (Game &game, Ptr<Object_08C75FF8> self, u32 position, u32 count, Ptr<u8> source, u32 source_length)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<u8> data = self->f0;
    const u32 length = word(game, data - 0xCu);
    Ptr<Object_08C75FF8> result = self;
    if (length < position) {
        func_08B5AEDC(game, text_08CB58D8);
    } else {
        const u32 available = length - position;
        const u32 n = count < available ? count : available;
        if (0x3FFFFFFCu - (length - n) < source_length) {
            throw_length_error(game, text_08CB58D8);
        } else if (source < data || data + length < source || signed_of(word(game, data - 4u)) > 0) {
            result = replace_string_range_3(game, pointer_cast<Object_08C74D38>(self), position, n, source, source_length);
        } else {
            const u32 position_pointer = data + position;
            u32 difference = source - data;
            bool overlap = false;
            if (position_pointer < source + source_length) {
                if (source < position_pointer + n) {
                    overlap = true;
                } else {
                    difference += source_length - n;
                }
            }
            if (overlap) {
                construct_string_from_buffer_2(game, &local_4, source, source_length, frame.at(1u));
                result = replace_string_range_3(game, pointer_cast<Object_08C74D38>(self), position, n, local_4, source_length);
                const u32 text = local_4;
                if (text - 0xCu != &g_empty_string_rep) {
                    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
                        func_08C74884(game, text - 0xCu);
                    }
                }
            } else {
                replace_with_gap(game, pointer_cast<Object_08C74B68>(self), position, n, source_length);
                const Ptr<u8> text = self->f0;
                if (source_length == 1u) {
                    text[position] = u8_at(game, text + difference);
                } else {
                    gt_libc_memcpy(game, text + position, text + difference, source_length);
                }
            }
        }
    }
    return result;
}

// Replaces the bytes [a1, a2) of the buffer a0 with the bytes [a3, t0) of the buffer a3: relative to each buffer's data.
GT_FUNCTION(0x08C76228u, func_08C76228, Word, (Game &game, Ptr<Object_08C76228> self, u32 from, u32 to, u32 source, u32 source_end)) {
    const u32 data = self->f0;
    return replace_characters(game, pointer_cast<Object_08C75FF8>(self), from - data, to - from, source, source_end - source);
}

// Same as 08C76228: replaces the bytes [a1, a2) of the buffer a0 with the bytes [a3, t0) of the buffer a3.
GT_FUNCTION(0x08C76250u, func_08C76250, Word, (Game &game, Ptr<Object_08C76250> self, u32 from, u32 to, u32 source, u32 source_end)) {
    const u32 data = self->f0;
    return replace_characters(game, pointer_cast<Object_08C75FF8>(self), from - data, to - from, source, source_end - source);
}

// Replaces all of the buffer `self` with the contents of the buffer `other` (`position` and `count` are passed through untouched).
GT_FUNCTION(0x08C7631Cu, func_08C7631C, Word, (Game &game, u32 self, u32 position, u32 count, Ptr<Object_08C7631C_3> other)) {
    const u32 source = other->f0;
    const u32 source_length = word(game, source - 0xCu);
    return replace_characters(game, self, position, count, source, source_length);
}

// Replaces the bytes [a1, a2) of the buffer a0 with all of the buffer object (replacement points to it).
GT_FUNCTION(0x08C76328u, func_08C76328, Word, (Game &game, Ptr<Object_08C76328> self, u32 from, u32 to, Ptr<Object_08C76328_3> replacement)) {
    const u32 object = replacement->f0;
    const u32 data = self->f0;
    return replace_characters(game, pointer_cast<Object_08C75FF8>(self), from - data, to - from, object, word(game, object - 0xCu));
}

// Calls 0x08C765E8(begin, end, a3) and stores its result in the word at a0. Returns the result.
GT_FUNCTION(0x08C766B4u, func_08C766B4, Word, (Game &game, Ptr<Object_08C766B4> out, Ptr<u8> begin, u32 end, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> result = construct_string_storage_from_range(game, begin, end);
    out->f0 = result;
    return result;
}

// Clears the buffers of the object a0: if the flag at +0x80 is set, frees the word at +0x78 (through 0x08B61FC0) and clears
// +0x78 and +0x80; then frees the word at +0x94 and clears +0xA0, +0x94, +0x98 and +0x9C. v0 ends as the freed +0x94 word or that call's result.
GT_FUNCTION(0x08C76AFCu, free_buffers_2, Void, (Game &game, Ptr<Object_08C76AFC> object)) {
    GT_FRAME(0x10u);
    if (object->has_buffers != 0u) {
        const u32 first = object->f78;
        if (first != 0u) operator_delete_array(game, first);
        object->f78 = 0u;
        object->has_buffers = 0u;
    }
    const Ptr<u8> second = object->buffer_base;
    if (second != 0u) operator_delete_array(game, second);
    object->buffer_end = 0u;
    object->buffer_base = 0u;
    object->f98 = 0u;
    object->f9C = 0u;
}

// Calls 0x08C7835C(a0 + 0xC), then tail-calls 0x08C54CFC(self + word(vtable - 0xC), flags) where vtable = word(self) and
// flags is 0 if the call returned non-zero, else word(target + 0x14) | 4. v0 = vtable.
GT_FUNCTION(0x08C78514u, open_file, Word, (Game &game, Ptr<Object_08C78514> self, u32 name, u32 mode)) {
    Ptr<Object_08C78514_target> target = 0u;
    u32 flags = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C53F94> ok = open_file_buffer(game, address_of(self->fC), name, mode);
        const u32 vtable = self->f0;
        target = self + word(game, vtable - 0xCu);
        if (ok == 0u) flags = target->f14 | 4u;
    }
    return Ios_clear(game, pointer_cast<Object_08C54CFC>(target), flags);
}

} // namespace gt::game

GT_DECOMP(0x08C773A4u, gt::game::st_08C75FF8::func_08C773A4, gt::ReturnKind::Word);
