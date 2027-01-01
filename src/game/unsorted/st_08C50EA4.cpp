// Structured rewrites of functions from 08C50EA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets the vtable 0x08CD93D8 on the object at a0, calls 0x08C4F124(word(a0 + 8), word(a0 + 0xC), sp), frees the pointer
// at +8 when set, then the vtable becomes 0x08CD9428 and v0 is that value.
GT_FUNCTION(0x08C50EA4u, Class_08CDA938_destroy, Word, (Game &game, Ptr<Object_08C50E40> self)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    self->method_table = pointer_cast<Object_08C50E40_0>(methods_08CD93D8);
    func_08C4F124(game, self->block.f0, self->block.f4);
    const u32 owner = self->block.f0;
    if (owner != 0u) gt_libc_free(game, owner);
    self->method_table = pointer_cast<Object_08C50E40_0>(methods_08CD9428);
    return methods_08CD9428;
}

// Frees a circular list (head in a0): every node's member at +0x14 is released (0x08B61FC0) when present and the node is
// freed (guest::free), walking the ring until the next node is the head again. v0 ends as the last call's result.
GT_FUNCTION(0x08C52288u, free_circular_list, Void, (Game &game, Ptr<Object_08C52288> head)) {
    GT_FRAME(0x10u);
    Ptr<Object_08C52288_next> node = head->next;
    while (node != head) {
        const u32 inner = node->f14;
        const Ptr<Object_08C52288_next> next = node->next;
        if (inner != 0u) operator_delete_array(game, inner);
        gt_libc_free(game, node);
        node = next;
    }
}

// Object constructor: base constructor 0x08B65660(object), vtable 0x08CDB088 at +0 and zeroed fields (words at +0x70,
// +0x78, +0x7C, +0x80, +0x84; bytes at +0x74 and +0x75). v0 = the vtable.
GT_FUNCTION(0x08C546DCu, Ios_construct, Word, (Game &game, Ptr<Object_08C54674> object)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    IosBase_construct(game, pointer_cast<Object_08B6534C>(object));
    object->method_table = methods_08CDB088;
    object->f84 = 0u;
    object->f70 = 0u;
    object->f74 = 0u;
    object->f75 = 0u;
    object->f78 = 0u;
    object->f7C = 0u;
    object->f80 = 0u;
    return methods_08CDB088;
}

// Same object constructor as Ios_construct: base constructor 0x08B65660(object), vtable 0x08CDB088, zeroed fields. v0 = the vtable.
GT_FUNCTION(0x08C54728u, Ios_construct_2, Word, (Game &game, Ptr<Object_08C54674> object)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    IosBase_construct(game, pointer_cast<Object_08B6534C>(object));
    object->method_table = methods_08CDB088;
    object->f84 = 0u;
    object->f70 = 0u;
    object->f74 = 0u;
    object->f75 = 0u;
    object->f78 = 0u;
    object->f7C = 0u;
    object->f80 = 0u;
    return methods_08CDB088;
}

// Tail-calls the function pointer in a1 with callback_argument as its argument (t9 = a1, callback_argument passed through).
GT_FUNCTION(0x08C55554u, func_08C55554, Word, (Game &game, u32 callback_argument, u32 target)) {
    return call_address(game, target, {callback_argument, target}).v0;
}

// (a0 = object, putback_byte = a signed byte): the object's +4 word is cleared and 0x08C55FDC(frame, object, 1) is run; when the frame's
// first byte is zero the object is returned. Otherwise the object's stream at +0x78 (through the vtable's -0xC adjust) is
// inspected: with room left (word +4 < word +8) the byte before the end is dropped when it matches the argument; when not, the
// stream's virtual +0x2C is called with the argument's low byte. A -1 answer from it runs 0x08C54CFC(object + adjust, word +0x14 | 1)
// first. The object is the return value.
GT_FUNCTION(0x08C56804u, putback_character, Word, (Game &game, Ptr<Object_08C56804> object, u32 putback_byte)) {
    const s32 value = static_cast<s32>(static_cast<s8>(putback_byte));
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    object->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(object), 1u);
    if (local_0 == 0u) {
        return object;
    }
    return catching(game, [&]() -> u32 {
        const u32 vtable = object->method_table;
        const u32 adjust = word(game, vtable - 0xCu);
        const Ptr<Object_08C56804_stream> stream = word(game, object + adjust + 0x78u);
        const Ptr<Object_08C56804_mark> mark = object + adjust;
        if (stream != 0u) {
            const u32 position = stream->position;
            const u32 end = stream->end;
            if (position < end) {
                if (s8_at(game, end - 1u) == value) {
                    stream->end = end - 1u;
                    return object;
                }
            }
            const u32 result = call_pointer(game, stream->method_table->f2C, {stream, static_cast<u32>(value) & 0xFFu}).v0;
            if (result == 0xFFFFFFFFu) {
                const Ptr<Object_08C56804_mark> failed = object + word(game, object->method_table - 0xCu);  // the call may have changed it
                Ios_clear(game, pointer_cast<Object_08C54CFC>(failed), failed->flags | 1u);
                return object;
            }
        } else {
            Ios_clear(game, pointer_cast<Object_08C54CFC>(mark), mark->flags | 1u);
        }
        return object;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, object, exception);
        return object;
    });
}

// (a0 = object; v0 = the object): the object's word +4 is cleared and 0x08C55FDC(sp, object, 1) is asked; when its byte at sp is
// set, the stream at the sub-object's +0x78 (object + word(word(object) - 0xC) + 0x78) gives the next byte — from its buffer
// at +8 while that is below the end at +0xC, else from its virtual +0x28 — and a -1 marks the sub-object (its +0x14 or-ed with
// 2 through 0x08C54CFC), any other byte setting the object's word +4.
GT_FUNCTION(0x08C56CB4u, ignore_character, Word, (Game &game, Ptr<Object_08B5FE68> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    object->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(object), 1u);
    if (local_0 == 0u) {
        return object;
    }
    return catching(game, [&]() -> u32 {
        const Ptr<Object_08C56CB4_stream> stream = word(game, object + word(game, object->base_pointer - 0xCu) + 0x78u);
        const Ptr<Object_08C56CB4_current> current = stream->current;
        const u32 end = stream->end;
        u32 byte;
        if (current < end) {
            byte = current->f0;
            stream->current = current + 1u;
        } else {
            byte = call_pointer(game, stream->method_table->f28, {stream}).v0;
        }
        if (byte == 0xFFFFFFFFu) {
            const Ptr<Object_08C56CB4_base> base = object + word(game, object->base_pointer - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->flags | 2u);
        } else {
            object->f4 = 1u;
        }
        return object;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, object, exception);
        return object;
    });
}

// Calls 0x08C5477C(object + the offset-to-top word at the vtable's -0xC, 0xA), then tail-calls 0x08C56DDC(object, a1, the result).
GT_FUNCTION(0x08C57034u, read_line_into_sink, Word, (Game &game, Ptr<Object_08C56DDC> object, Ptr<Object_08C56DDC_1> argument_1)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        const u32 vtable = object->method_table;
        result = func_08C5477C(game, object + word(game, vtable - 0xCu), 0xAu);
    }
    return read_into_sink_until_delimiter(game, object, argument_1, result);
}

} // namespace gt::game
