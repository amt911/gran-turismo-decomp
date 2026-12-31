// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Stores `vtable` at `object` and calls virtual +4 of the child at object + 8 when present; then tail-calls func_08B5C280 on object.
u32 set_vtable_then_child(Game &game, u32 object, u32 vtable) {
    GT_FRAME(0x10u);
    put(game, object, vtable);
    const u32 child = word(game, object + 8u);
    if (child != 0u) call_virtual(game, child, 4u, {child});
    frame.close();
    return func_08B5C280(game, object);
}

} // namespace

// Builds the text in the frame, scales by the result of double_to_float, notifies the child at +0xC found for self when the frame
// count is positive, and drops the string reference; `parent` is passed on to Tokenizer_start.
GT_FUNCTION(0x08877290u, apply_float_from_parent_text, Void, (Game &game, Ptr<Object_088756F0> self, u32 parent)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AB85F0, text, 4u);
    Tokenizer_start(game, &text, parent);
    const Ptr<u8> value = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    const u64 wide = func_08B77BF4(game, value);
    const float scale = double_to_float(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32));
    const s32 count = static_cast<s32>(text.count);
    if (count > 0) {
        const Ptr<Object_08877290_found> found = find_named_child_two(game, self, text_08CA0074);
        if (found != 0u) func_08AF4468(game, address_of(found->fC), scale);
    }
    const u32 data = text.f0;
    const u32 representation = data - 0xCu;
    if (representation == data_shared_empty_cell) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) free_memory_3(game, representation);
}

// Stores vtable 0x08CDB800u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
GT_FUNCTION(0x08B60A30u, destroy_moneypunct_international_base, Word, (Game &game, Ptr<u32> object)) {
    return set_vtable_then_child(game, object, methods_08CDB800);
}

// Stores vtable 0x08CDB800u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
GT_FUNCTION(0x08B60A94u, MoneypunctInternational_destroy, Word, (Game &game, Ptr<Object_08B60A94> object)) {
    return set_vtable_then_child(game, object, methods_08CDB800);
}

// Stores vtable 0x08CDB838u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
GT_FUNCTION(0x08B60B64u, destroy_moneypunct_byname_base, Word, (Game &game, Ptr<u32> object)) {
    return set_vtable_then_child(game, object, methods_08CDB838);
}

// Stores vtable 0x08CDB838u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
GT_FUNCTION(0x08B60BC8u, Moneypunct_destroy, Word, (Game &game, Ptr<Object_08B60910> object)) {
    return set_vtable_then_child(game, object, methods_08CDB838);
}

// Stores vtable 0x08CDB798u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
GT_FUNCTION(0x08B60EDCu, destroy_numpunct_byname_base, Word, (Game &game, Ptr<Object_08B60EDC> object)) {
    return set_vtable_then_child(game, object, methods_08CDB798);
}

// Stores vtable 0x08CDB798u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
GT_FUNCTION(0x08B60F40u, Numpunct_destroy, Word, (Game &game, Ptr<Object_08B60F40> object)) {
    return set_vtable_then_child(game, object, methods_08CDB798);
}

} // namespace gt::game
