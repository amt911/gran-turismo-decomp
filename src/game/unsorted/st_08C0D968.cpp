// Structured rewrites of functions from 08C0D968 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCF.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds at `output` a copy of each 12-byte {begin, end, capacity} buffer in [first, last): a 16-byte aligned block of the
// size rounded down to 32, filled by 0x08C0D7F8. Gives back the output end.
static u32 copy_buffers_154(Game &game, u32 source, u32 last, u32 output) {
    GT_FRAME(0x30u);
    while (source != last) {
        const u32 bytes = (word(game, source + 4u) - word(game, source)) & ~0x1Fu;
        put(game, output + 4u, 0u);
        put(game, output, 0u);
        put(game, output + 8u, 0u);
        const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
        const u32 limit = block + bytes;
        put(game, output, block);
        put(game, output + 4u, block);
        const u32 begin = word(game, source);
        const u32 end = word(game, source + 4u);
        put(game, output + 8u, limit);
        const u32 constructed = copy_20_byte_record_range(game, begin, end, block);
        put(game, output + 4u, constructed);
        source += 0xCu;
        output += 0xCu;
    }
    return output;
}

// Makes a 0x2C-byte object with the given vtable from a text and three pairs of words, and hands it to `self` through a
// temporary shared pointer.
static void make_bound_holder_154(Game &game, u32 self, u32 text, u32 first_pair, u32 second_pair, u32 third_pair, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);
    const u32 name = frame.at(8u);
    put(game, frame.at(0x10u), self);
    const u32 first_low = word(game, first_pair);
    const u32 first_high = word(game, first_pair + 4u);
    const u32 second_low = word(game, second_pair);
    const u32 third_low = word(game, third_pair);
    const u32 second_high = word(game, second_pair + 4u);
    const u32 third_high = word(game, third_pair + 4u);
    Symbol_from_text(game, name, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, name);
    put(game, object, vtable);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    put(game, object + 0x28u, third_high);
    put(game, object + 0x24u, third_low);
    Symbol_release(game, name);
    local_0 = object;
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &slot);
    gt_core_holder_destroy(game, &slot.value_holder);
}

// Copy-constructs the 0x20-byte records of [first, last) (a0, a1) into the storage at a2; gives back the destination end.
GT_FUNCTION(0x08C0D968u, copy_uninitialized_20_byte_records, Void, (Game &game, Ptr<Object_08BE6028> source, Ptr<Object_08BF0C9C_1> last, Ptr<Object_08C0D968_2> destination)) {
    GT_FRAME(0x20u);
    while (source != last) {
        if (destination != 0u) {
            copy_vec4_over_default_2(game, destination, source);
            destination->f10 = source->entries[0u].f10;
        }
        ++source;
        ++destination;
    }
}

// Assigns the record at a2 to every 0x20-byte record of [first, last) (a0, a1).
GT_FUNCTION(0x08C0DB4Cu, fill_vector4_records, Void, (Game &game, Ptr<Object_08BE6028> first, Ptr<Object_08BF0C9C_1> last, Ptr<Object_08C0DB4C_2> value)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08BE6028> record = first; record != last; ++record) {
        if (value != record) {
            Vector4_assign(game, record, value);
            record->entries[0u].f10 = value->f10;
        }
    }
}

// Copy-constructs the 12-byte buffers of [a0, a1) at a2; gives back the output end.
GT_FUNCTION(0x08C0E054u, copy_construct_buffers, Void, (Game &game, Ptr<Object_08C0DCF0> source, Ptr<Object_08C0DCF0> last, Ptr<Object_08C0DCF0> output)) {
    copy_buffers_154(game, source, last, output);
}

// Copy-constructs the 12-byte buffers of [a0, a1) at a2; gives back the output end.
GT_FUNCTION(0x08C0E0F8u, copy_construct_buffers_2, Word, (Game &game, Ptr<Object_08C0DCF0> source, u32 last, Ptr<Object_08C0DCF0> output)) {
    return copy_buffers_154(game, source, last, output);
}

// Copy-constructs the 12-byte buffers of [a0, a1) at a2; gives back the output end.
GT_FUNCTION(0x08C0E258u, copy_construct_buffers_3, Void, (Game &game, Ptr<Object_08C0DCF0> source, Ptr<Object_08C0DCF0> last, Ptr<Object_08C0DCF0> output)) {
    copy_buffers_154(game, source, last, output);
}

// Holder constructor (vtable 0x08CCFDD8): a0 = self, a1 = text, a2 / a3 / t0 = pointers to pairs of words.
GT_FUNCTION(0x08C0F31Cu, Class_08CCFDD8_construct, Void, (Game &game, u32 self, u32 text, u32 first_pair, u32 second_pair, u32 third_pair)) {
    make_bound_holder_154(game, self, text, first_pair, second_pair, third_pair, methods_08CCFDD8);
}

// Calls the member pointer of self at +0x14 on *a2, then the one at +0x1C on its result, and stores the holder made from
// that answer into a1.
GT_FUNCTION(0x08C0F718u, Class_08CCFEB0_get_bound_vector4, Word, (Game &game, Ptr<Object_08C0F718> self, u32 target, Ptr<Object_08C0F718_2> base_pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjustment = self->f18;
    const u32 base = base_pointer->base;
    const u32 member = self->member;
    const Ptr<Object_08C0F718_object> object = base + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 function = member;
    if ((adjustment & 1u) != 0u) function = word(game, object->f0 + member);
    const u32 found = call_pointer(game, function, {object, member, base, adjustment}).v0;
    const u32 next_adjustment = self->next_adjustment;
    const Ptr<Object_08C0F718_next_object> next_object = found + static_cast<u32>(signed_of(next_adjustment) >> 1);
    u32 next_function = self->f1C;
    if ((next_adjustment & 1u) != 0u) next_function = word(game, next_object->f0 + next_function);
    GT_LOCAL(Object_08BE9708_1, answer, 0x10u);
    call_pointer(game, next_function, {address_of(answer), next_object});
    make_vector4_object(game, address_of(local_0), &answer);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Holder constructor (vtable 0x08CCFE20): a0 = self, a1 = text, a2 / a3 / t0 = pointers to pairs of words.
GT_FUNCTION(0x08C0F928u, Class_08CCFE20_construct, Void, (Game &game, u32 self, u32 text, u32 first_pair, u32 second_pair, u32 third_pair)) {
    make_bound_holder_154(game, self, text, first_pair, second_pair, third_pair, methods_08CCFE20);
}

} // namespace gt::game
