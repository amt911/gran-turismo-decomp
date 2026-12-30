// Functions that share the helpers of this file.
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// define_module_integer_constants, define_module_integer_constants_2, walk_table_entries_2: build a 0x38-byte entry for a type name, link it, then walk a 3-entry
// table of (object, callback) pairs and release the list head.
u32 walk_table_entries(Game &game, u32 owner, u32 type_name, u32 table_begin, u32 table_end, u32 error_text) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0);
    Symbol_from_text(game, sp, type_name);
    const u32 entry = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, entry, sp);
    put(game, sp + 4u, entry);  // sw s0, 4(sp) in the next jal's delay slot: s0 = the new entry, not the call's answer
    Holder_copy(game, sp + 0xCu, sp + 4u);
    Symbol_release(game, sp);
    u32 cursor = table_begin;
    do {
        const u32 head = word(game, sp + 0xCu);
        if (head == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, cursor);
        const u32 argument_value = word(game, cursor + 4u);
        cursor += 8u;
        adhoc_new_integer_object(game, sp + 8u, argument_value);
        call_named_method_with_argument(game, head, object, sp + 8u);
        gt_core_holder_destroy(game, sp + 8u);
    } while (cursor != table_end);
    const u32 owned = word(game, owner);
    if (owned == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, owned, sp + 0xCu);
    return gt_core_holder_destroy(game, sp + 0xCu);
}

} // namespace

GT_FUNCTION(0x08A466C4u, walk_table_entries_2, Word, (Game &game, Ptr<Object_08A466C4> owner)) {
    return walk_table_entries(game, owner, text_08CAE414, data_entry_list_end, data_four_constant_table, text_08CAE370);
}

} // namespace gt::game
