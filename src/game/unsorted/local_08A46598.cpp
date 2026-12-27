// Functions that share the helpers of this file.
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
// func_08A46598 passes the tag "HModule" at 0x08CAE370 there, not the list message 0x08CAE3C4, which only opens the
// string. (The sibling builds at 0x08A4646C and 0x08A467F0 pass the same 0x08CAE370 and keep build_list for now.)
u32 build_list_08A46598(Game &game, u32 holder, u32 message, u32 table, u32 table_end) {
    Frame frame(game, 0x40u);
    func_08A69B3C(game, frame.at(0u), message);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, frame.at(0u));
    put(game, frame.at(4u), object);
    func_08A76AB4(game, frame.at(0xCu), frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    for (u32 entry = table; entry != table_end; entry += 8u) {
        const u32 list = word(game, frame.at(0xCu));
        if (list == 0u) (void)gt_core_null_object_check(game);
        const u32 name = word(game, entry);
        const u32 argument_value = word(game, entry + 4u);
        adhoc_new_integer_object(game, frame.at(8u), argument_value);
        func_08B86E98(game, list, name, frame.at(8u));
        gt_core_holder_destroy(game, frame.at(8u));
    }
    const u32 member = word(game, holder);
    if (member == 0u) (void)gt_core_null_object_check(game);
    func_08A7CE50(game, member, frame.at(0xCu));
    return gt_core_holder_destroy(game, frame.at(0xCu));
}

} // namespace

// func_08A46598(holder = a0): the list build with 0x08CAE3C4 and the 7 entries at 0x08CDEFA0.
GT_FUNCTION(0x08A46598u, func_08A46598, Word, (Game &game, Ptr<Object_08A46598> holder)) {
    return build_list_08A46598(game, holder, 0x08CAE3C4u, 0x08CDEFA0u, 0x08CDEFD8u);
}

} // namespace gt::game
