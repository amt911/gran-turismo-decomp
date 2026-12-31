// Functions that share the helpers of this file.
#include "gt/globals/08D63.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Calls the virtual slot 0x28 of the object at a0. When it answers nonzero, 0x08A56884 yields an item (0x08CAF778 is the name
// used when it is null), whose virtual 0x58 is called, and 0x08A5B9EC releases the frame; otherwise 0x08A76E00 is called on
// the object. Answers v0 and v1 of that last result.
GT_FUNCTION(0x08A575DCu, stRecord_to_double, DoubleWord, (Game &game, Ptr<Object_08A54104_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const GuestResult answered = call_virtual(game, self, 0x28u, {self});
    if (answered.v0 == 0u) return hObject_to_double(game);
    high_word_before(game, answered.v1);
    GuestResult last = call_address(game, 0x08A56884u, {address_of(local_0), self});
    const Ptr<Object_08A575DC_item> item = local_0;
    if (item == 0u) {
        high_word_before(game, last.v1);
        last = call_address(game, 0x08A5BB7Cu, {});
    }
    const Ptr<Object_08A575DC_item_vtable> item_vtable = item->method_table;
    const u32 method = item_vtable->method;
    low_word_before(game, item_vtable);
    high_word_before(game, last.v1);
    low_word_before(game, item_vtable);
    const GuestResult called = call_address(game, method, {item, method});
    gt_core_holder_destroy(game, &local_0);
    return pair(called.v0, called.v1);
}

// Static constructor / destructor entry of the array of 0x130-byte objects in [0x08D63C88, 0x08D68888): mode (argument 0) 1
// constructs them and 0 destroys them in reverse, only for priority (argument 1) 0xFFFF. Other modes leave 0xFFFF in v0.
GT_FUNCTION(0x08B187E4u, init_or_destroy_static_array, Word, (Game &game, u32 mode, u32 priority)) {
    GT_FRAME(0x10u);
    u32 result = 0xFFFFu;
    if (mode == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        for (Ptr<Object_08B0DC34> object = &g_record_array; object != &g_name_table_12; ++object) result = Class_08CD7C08_construct_2(game, object);
        return result;
    }
    if (mode != 0u) return 0xFFFFu;
    if (priority != 0xFFFFu) return 0xFFFFu;
    for (u32 object = &g_name_table_12; object != &g_record_array;) {
        object -= 0x130u;
        result = call_virtual(game, object, 0u, {object}).v0;
    }
    return result;
}

} // namespace gt::game
