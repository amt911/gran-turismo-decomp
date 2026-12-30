// Structured rewrites of functions from 08BA5240 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA5240 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 8-byte shared pointers {object, control block} of [source, end) into out (a null out slot is skipped); returns the output end.
static u32 copy_shared_pointers_877(Runtime &rt, AllegrexContext &ctx, u32 source, u32 end, u32 out) {
    for (; source != end; source += 8u, out += 8u) {
        if (out == 0u) continue;
        put(rt, out, word(rt, source));
        const u32 block = word(rt, source + 4u);
        put(rt, out + 4u, block);
        retain_block(rt, ctx, block);
    }
    return out;
}

// Writes the vtable 0x08CC1AA8 at +0xA4 of every 0xAC-byte record in [first, end).
static void set_record_vtables_877(Runtime &rt, AllegrexContext &ctx, u32 first, u32 end) {
    if (first == end) {
        give(ctx, 0x08CC0000u);  // the high half of the address, loaded before the test
        return;
    }
    for (u32 record = first; record != end; record += 0xACu) put(rt, record + 0xA4u, methods_08CC1AA8);
    give(ctx, methods_08CC1AA8);
}

} // namespace

} // namespace st_08BA5240
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BA5240;

// Fills the words (floats) of [first, end) with the one at `value`.
GT_FUNCTION(0x08BA5240u, fill_word_range, Void, (Game &game, Ptr<u32> first, Ptr<Object_08BA5240_1> end, Ptr<Object_08BA5240_2> object)) {
    const u32 value = object->f0;
    if (first == end) return;
    for (Ptr<u32> cursor = first; cursor != end; ++cursor) *cursor = value;
}

// Copies the words of [source, end) to out (a null out slot is skipped); returns the output end.
GT_FUNCTION(0x08BA5264u, copy_tail_words_to_new_end, Void, (Game &game, Ptr<u32> value, Ptr<Object_08BA5240_1> end, Ptr<u32> out)) {
    for (Ptr<u32> source = value; source != end; ++source, ++out) {
        if (out != 0u) *out = *source;
    }
}

// Copies the words of [source, end) to out (a null out slot is skipped); returns the output end.
GT_FUNCTION(0x08BA52B8u, copy_tail_words_to_gap, Void, (Game &game, Ptr<u32> value, Ptr<Object_08BA5240_1> end, Ptr<u32> out)) {
    for (Ptr<u32> source = value; source != end; ++source, ++out) {
        if (out != 0u) *out = *source;
    }
}

// Destroys and frees the object in the second argument, if any: 0x088829A0 and then 0x08B64654.
GT_FUNCTION(0x08BA542Cu, Class_08CC14C0_destroy_and_free_object, Void, (Game &game, Ptr<u32>, Ptr<Object_088829A0> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        destroy_subobjects_and_shared_block(game, object);
    }
    operator_delete(game, object);
}

// Sets the object's two vtable pointers (thunk for the base at -4).
GT_FUNCTION(0x08BA57B4u, Class_08CC14D8_set_vtable_pointers, Word, (Game &game, Ptr<Object_0886FA90> object)) {
    object->method_table = methods_08CBF428;
    object->secondary_method_table = methods_08CC16A0;
    return methods_08CBF428;
}

// Sets the object's two vtable pointers.
GT_FUNCTION(0x08BA58F4u, Class_08CC14D8_set_vtable_pointers_2, Word, (Game &game, Ptr<Object_0886FA90> object)) {
    object->method_table = methods_08CBF428;
    object->secondary_method_table = methods_08CC16A0;
    return methods_08CBF428;
}

// Uninitialized copy of the shared pointers [source, end) to out; returns the output end.
GT_FUNCTION(0x08BA7FD4u, copy_shared_pointers_for_reserve, Void, (Game &game, u32 source, Ptr<Object_08BA76B8_1> old_end, Ptr<Object_08BA76B8_1> destination)) {
    (void)(copy_shared_pointers_877(game.rt, game.ctx, source, old_end, destination));
}

// Uninitialized copy of the shared pointers [source, end) to out; returns the output end.
GT_FUNCTION(0x08BA90B8u, copy_shared_pointers_uninitialized, Void, (Game &game, Ptr<Object_08BA8D90_1> position, Ptr<Object_08BA8D90_1> old_end, Ptr<Object_08BA8D90_1> grown)) {
    (void)(copy_shared_pointers_877(game.rt, game.ctx, position, old_end, grown));
}

// Sets the vtable of the member at +0xA4 in each 0xAC-byte record of [first, end).
GT_FUNCTION(0x08BAA4E0u, set_record_vtables, Void, (Game &game, Ptr<Object_08BAA4E0> a0, Ptr<Object_08BAA4E0_1> end)) {
    set_record_vtables_877(game.rt, game.ctx, a0, end);
}

// Sets the vtable of the member at +0xA4 in each 0xAC-byte record of [first, end).
GT_FUNCTION(0x08BAAD78u, set_record_vtables_2, Void, (Game &game, Ptr<Object_08BAA4E0> to, Ptr<Object_08BAAD78_1> end)) {
    set_record_vtables_877(game.rt, game.ctx, to, end);
}

// Calls 0x08894CC8 with the difference of two byte values (third minus second argument).
GT_FUNCTION(0x08BABC90u, func_08BABC90, Void, (Game &game, Ptr<Object_08894B70> object, u32 current, u32 wanted)) {
    const u32 from = current & 0xFFu;
    const u32 to = wanted & 0xFFu;
    write_packed_halfword(game, object, to - from);
}

} // namespace gt::game
