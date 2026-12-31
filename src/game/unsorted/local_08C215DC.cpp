// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The same with the member at +8 built by 0x08B5C230(this, text, flag) and released / refilled around the parse.
u32 keyed_constructor_b(Game &game, u32 self, u32 text, u32 flag_value) {
    u32 result = 0u;
    const u32 flag = flag_value != 0u ? 1u : 0u;
    GT_FRAME(0x20u);
    put(game, self + 4u, flag);
    put(game, self, methods_08CDB7C0);
    const u32 member = get_or_init_global_word(game);
    put(game, self + 8u, member);
    put(game, self, methods_08CDBA98);
    if ((result = gt_libc_strcmp(game, text, table_byname_text)) == 0u) return result;
    if ((result = gt_libc_strcmp(game, text, text_08CB57E8)) == 0u) return result;
    func_08B61BC8(game, self + 8u);
    return func_08B61B90(game, self + 8u, text);
}

// 0x08C215DC / 0x08C216A4 (a0 = a descriptor with a value at +8, a1 = a target): the object 0x08A6158C(a1) points at (null
// asserts with 0x08CB0284) is asked through its vtable slot 0x30; depending on the flag either 0x08A61DD4(a1, +8) runs first
// and a converted frame string (0x08A85B1C(frame + 4, full_argument)) or 0x08A85B1C(frame, plain_argument) is applied to a1 with
// 0x08A61584, and the string is released.
u32 flag_convert(Game &game, u32 descriptor, u32 target, bool full_when_set, u32 full_argument, u32 plain_argument) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    GT_LOCAL(Object_08A61584_1, local_4, 4u);
    const u32 holder = func_08A6158C(game, target);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const bool set = call_virtual(game, object, 0x30u, {object}).v0 != 0u;
    if (set == full_when_set) {
        set_cursor_to_index(game, target, word(game, descriptor + 8u));
        adhoc_new_integer_object(game, address_of(local_4), full_argument);
        func_08A61584(game, target, &local_4);
        return gt_core_holder_destroy(game, &local_4.holder);
    } else {
        adhoc_new_integer_object(game, address_of(local_0), plain_argument);
        func_08A61584(game, target, &local_0);
        return gt_core_holder_destroy(game, &local_0.holder);
    }
}

} // namespace

GT_FUNCTION(0x08C215DCu, Class_08CD2B88_convert_flag_true, Word, (Game &game, Ptr<Object_08A616CC> descriptor, Ptr<Object_08A61584> target)) {
    return flag_convert(game, descriptor, target, true, 1u, 0u);
}

GT_FUNCTION(0x08C5F9A8u, func_08C5F9A8, Word, (Game &game, Ptr<Object_08C5F8A8> self, Ptr<u8> text, u32 flag)) {
    return keyed_constructor_b(game, self, text, flag);
}

} // namespace gt::game
