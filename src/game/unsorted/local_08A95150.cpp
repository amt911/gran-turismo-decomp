// Functions that share the helpers of this file.
#include "gt/globals/08CD6.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Allocates 0x24 bytes, constructs with (0, arg, 0x10), stores the block on the stack and calls Holder_copy(out, slot).
GT_FUNCTION(0x08A95150u, make_holder_of_size, Word, (Game &game, Ptr<u32> out, u32 arg)) {
    GT_FRAME(0x20u);
    const Ptr<hByteData> block = allocate_memory(game, 0x24u, 4u);
    hByteData_construct(game, block, 0u, arg, 0x10u);
    put(game, frame.at(0u), block);
    return Holder_copy(game, out, frame.at(0u));
}

// Constructor: base Class_08CD6FC8_construct, vtable 0x08CD6EA0, member at +0x48 (func_08C3E0BC), two empty id pairs (+0x54..+0x60)
// linked from +0x4 / +0x14, 32 cleared slots (bytes +0x64.., words +0x84.. = -1), scale +0x104 = 1; returns self+0x80.
GT_FUNCTION(0x08AD5B80u, Class_08CD6EA0_construct, Word, (Game &game, Ptr<Object_08AD5834> self)) {
    GT_FRAME(0x10u);
    Class_08CD6FC8_construct(game, pointer_cast<Object_08AD7CC0>(self));
    self->entries[0u].f0 = methods_08CD6EA0;
    func_08C3E0BC(game, address_of(self->registry_node), self);
    self->is_registered = 0u;
    for (u32 k = 0u; k < 2u; ++k) {
        self->registry_node.key[k * 2u] = 0xFFFFFFFFu;
        self->registry_node.key[k * 2u + 1u] = 0xFFFFFFFFu;
        self->entries[k].f4 = self + 84u + 8u * k;
    }
    for (u32 j = 0u; j < 32u; ++j) {
        self->table_indices[j] = 0u;
        self->table_values[j] = 0xFFFFFFFFu;
    }
    self->parameter_scale = 1.0f;
    self->gain_scale = 0.0f;
    return self + 0x80u;
}

// Merges the sorted ranges of 8-byte {object, order} elements [first, first_end) and [second, second_end) into out, by the
// signed key at object+0x134 and then the order word, the first range winning ties. Returns the end of the output.
GT_FUNCTION(0x08BF9F3Cu, merge_sorted_runs_2, Word, (Game &game, Ptr<Object_08BF93C8_4> first, Ptr<Object_08BF9C34_1> first_end, Ptr<Object_08BF9ECC_2> second, u32 second_end, Ptr<Object_08BF9ECC_4> out)) {
    while (second != second_end && first != first_end) {
        const Ptr<Object_08BF93C8_first_element> first_object = first->elements[0u].f0, second_object = second->low;
        const s32 first_key = first_object->key, second_key = second_object->key;
        const u32 first_order = first->elements[0u].f4, second_order = second->f4;
        if (second_key < first_key || (second_key == first_key && signed_of(second_order) < signed_of(first_order))) {
            out->low = second_object;
            out->high = second_order;
            ++second;
        } else {
            out->low = first_object;
            out->high = first_order;
            ++first;
        }
        ++out;
    }
    for (s32 count = static_cast<s32>(first_end - first) >> 3; count > 0; --count) {
        const u32 low = first->elements[0u].f0;
        const u32 high = first->elements[0u].f4;
        out->low = low;
        out->high = high;
        ++first;
        ++out;
    }
    for (s32 count = static_cast<s32>(second_end - second) >> 3; count > 0; --count) {
        const u32 low = second->low;
        const u32 high = second->f4;
        out->low = low;
        out->high = high;
        ++second;
        ++out;
    }
    return out;
}

// When value is -1, calls 0x08B7807C(word at object+0x20) and returns 0 if its result is 0, else value; otherwise
// tail-calls 0x08B7A340(value, word at object+0x20) with v0 = -1.
GT_FUNCTION(0x08C6F660u, StdioSyncFilebuf_overflow, Word, (Game &game, Ptr<Object_08C6F458> object, u32 value)) {
    GT_FRAME(0x10u);
    if (value != 0xFFFFFFFFu) {
        frame.close();
        low_word_before(game, 0xFFFFFFFFu);
        return put_byte_to_stream_2(game, value, object->stream);
    }
    const u32 result = flush_stream_2(game, object->stream);
    return result == 0u ? 0u : value;
}

} // namespace gt::game
