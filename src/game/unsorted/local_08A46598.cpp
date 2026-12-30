// Functions that share the helpers of this file.
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/types/08A6.hpp"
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

// The same build as build_list, except for what 0x08A5BB7C is handed on its two assert paths: the asm of
// build_entry_list passes the tag "HModule" at 0x08CAE370 there, not the list message 0x08CAE3C4, which only opens the
// string. (The sibling builds at 0x08A4646C and 0x08A467F0 pass the same 0x08CAE370 and keep build_list for now.)
u32 build_list_08A46598(Game &game, u32 holder, u32 message, u32 table, u32 table_end) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    Symbol_from_text(game, &local_0, message);
    const u32 object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, &local_0.symbol);
    local_4 = object;
    Holder_copy(game, &local_C, address_of(local_4));
    Symbol_release(game, &local_0.symbol);
    for (u32 entry = table; entry != table_end; entry += 8u) {
        const u32 list = local_C;
        if (list == 0u) (void)gt_core_null_object_check(game);
        const u32 name = word(game, entry);
        const u32 argument_value = word(game, entry + 4u);
        adhoc_new_integer_object(game, address_of(local_8), argument_value);
        call_named_method_with_argument(game, list, name, &local_8);
        gt_core_holder_destroy(game, &local_8);
    }
    const u32 member = word(game, holder);
    if (member == 0u) (void)gt_core_null_object_check(game);
    define_holder_by_name(game, member, pointer_cast<Object_08A7CE50_1>(&local_C));
    return gt_core_holder_destroy(game, &local_C);
}

} // namespace

// build_entry_list(holder = a0): the list build with 0x08CAE3C4 and the 7 entries at 0x08CDEFA0.
GT_FUNCTION(0x08A46598u, build_entry_list, Word, (Game &game, Ptr<Object_08A46598> holder)) {
    return build_list_08A46598(game, holder, text_08CAE3C4, data_constant_table_end, data_entry_list_end);
}

} // namespace gt::game
