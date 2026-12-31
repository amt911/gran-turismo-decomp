// Structured rewrites of functions from 08C33F44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C33F44 {

using namespace gt::game::structured;

} // namespace st_08C33F44
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C33F44;

// Asks the object in *source (argument 2) for a temporary string (virtual +0xC), hands it to 0x08C33F1C with the
// target (argument 1) and drops the string's reference.
GT_FUNCTION(0x08C33F44u, Class_08CD5548_write_object_string, Void, (Game &game, Ptr<Object_08C33268>, Ptr<Object_08AA9BEC> target, Ptr<Object_08C33F44_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, text, 4u);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {address_of(text), object});
    write_key_stamp_2(game, target, &text);

    const u32 characters = text;
    const u32 header = characters - 0xCu;
    if (header == &g_empty_string_sentinel) {  // the shared empty string is not counted
        return;
    }
    const s32 uses = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
    if (uses <= 0) String_free_block(game, header);
}

// Gets a holder from the object in *source (argument 2, virtual +0xF0), passes a copy of it to 0x08C34248 with the
// target (argument 1) and destroys both holders.
GT_FUNCTION(0x08C34520u, Class_08CD55A8_write_held_value, Word, (Game &game, Ptr<Object_08C32FCC>, Ptr<Object_08AA8F38> target, Ptr<Object_08C34520_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, copy, 0u);
    GT_LOCAL(u32, holder, 4u);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xF0u, {address_of(holder), object});
    Holder_copy_3(game, address_of(copy), &holder);
    dispatch_to_type_handler_2(game, target, &copy);
    gt_core_holder_destroy(game, &copy);
    return gt_core_holder_destroy(game, &holder);
}

// Destroys the holder at +4 of every 12-byte element in [first, end).
GT_FUNCTION(0x08C35198u, destroy_element_holders_2, Void, (Game &game, Ptr<Object_08C35198> first, Ptr<Object_08C35198_1> end, u32)) {
    GT_FRAME(0x10u);
    for (u32 element = first; element != end; element += 0xCu) {
        gt_core_holder_destroy(game, element + 4u);
    }
}

// Builds a 0x24-byte object (vtable 0x08CD5A40) holding the two word pairs at arguments 2 and 3, and stores a
// shared pointer to it into self (argument 0). Argument 1 goes to the constructor of the temporary.
GT_FUNCTION(0x08C38B2Cu, set_two_pair_object, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, Ptr<Object_08C38B2C_2> first_pair, Ptr<Object_08C38B2C_3> second_pair)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, text, 8u);
    GT_LOCAL(Object_08A7C5C8_1, pointer, 4u);
    GT_LOCAL(u32, raw, 0u);
    const u32 first_low = first_pair->f0;
    const u32 first_high = first_pair->f4;
    const u32 second_low = second_pair->f0;
    const u32 second_high = second_pair->f4;
    Symbol_from_text(game, &text, name);
    const Ptr<Object_08C37DC4> object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, address_of(object->method_table), address_of(text));
    object->method_table = methods_08CD5A40;
    object->adjust = first_high;
    object->entry = first_low;
    object->next_adjust = second_high;
    object->second_low = second_low;
    Symbol_release(game, &text.symbol);
    raw = object;
    func_08A5D414(game, &pointer.value_holder, address_of(raw));
    call_method_with_resolved_value(game, self, &pointer);
    gt_core_holder_destroy(game, &pointer.value_holder);
}

// Constructor: runs 0x08B0DF38 on the object and 0x08B0C304 on its member at +0xF8, then fills in their fields.
GT_FUNCTION(0x08C3C6D4u, Class_08CD64B8_construct, Word, (Game &game, Ptr<Object_08AC0248_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C3C65C> member = address_of(self->child_list);
    reset_request(game, pointer_cast<Object_08B0DF38>(self));
    Class_08CD7B68_construct(game, pointer_cast<Object_08B0C23C>(member));
    member->f18 = 0x08AC0290u;
    member->f1C = 0u;
    put(game, self + 0x54u, member);
    put(game, self + 0x6Cu, 0x08B10588u);
    put(game, self + 0x74u, 0x08B10590u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x70u, 0u);
    return 0x08B10588u;
}

// Constructor of (object, argument 1, size): the base 0x08B24954 with 0x2000, then the vtable 0x08CD6790.
GT_FUNCTION(0x08C3CCE0u, Class_08CD6790_construct, Void, (Game &game, Ptr<u32> object, u32 source, u32 size)) {
    GT_FRAME(0x10u);
    Class_08CD9620_construct_3(game, pointer_cast<Object_08B24954>(object), source, 0x2000u, size);
    *object = methods_08CD6790;
}

// Fills `count` words from `destination` with the word at argument 2; returns the end of the filled range.
GT_FUNCTION(0x08C3CF6Cu, fill_words, Void, (Game &game, Ptr<u32> destination, u32 count, Ptr<Object_08C3CF6C_2> object)) {
    const u32 value = object->f0;
    for (u32 i = 0u; i != count; ++i) {
        *destination = value;
        ++destination;
    }
}

// Fills `count` words from `destination` with the word at argument 2; returns the end of the filled range.
GT_FUNCTION(0x08C3D074u, fill_words_2, Void, (Game &game, Ptr<u32> destination, u32 count, Ptr<Object_08C3D074_2> object)) {
    const u32 value = object->f0;
    for (u32 i = 0u; i != count; ++i) {
        *destination = value;
        ++destination;
    }
}

// Fills the words in [first, end) with the word at argument 2; returns end, and leaves v0 alone for an empty range.
GT_FUNCTION(0x08C3D0A4u, fill_word_range_3, Void, (Game &game, Ptr<u32> first, Ptr<Object_08C3D0A4_1> end, Ptr<Object_08C3D0A4_2> object)) {
    const u32 value = object->f0;
    if (first == end) return;
    for (Ptr<u32> cursor = first; cursor != end; ++cursor) *cursor = value;
}

// Passes a non-null pointer (argument 1) on to 0x08B64654 as its first argument.
GT_FUNCTION(0x08C3D4F8u, func_08C3D4F8, Void, (Game &game, Ptr<u32>, u32 block)) {
    if (block == 0u) return;
    operator_delete(game, block);
}

} // namespace gt::game

