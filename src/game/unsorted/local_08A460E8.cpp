// Functions that share the helpers of this file.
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

// Registers a table of name/value entries into a newly created registrar and attaches it to self.
inline void register_table_b(Game &game, u32 self, u32 text, u32 begin, u32 end, u32 assertion) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, holder, 0u);
    GT_LOCAL(u32, block_slot, 4u);
    GT_LOCAL(u32, temporary, 8u);
    GT_LOCAL(u32, registrar, 0xCu);

    func_08A69B3C(game, &holder, text);
    const u32 block = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, block, &holder.f0);
    block_slot = block;
    func_08A76AB4(game, &registrar, address_of(block_slot));
    func_08A69D68(game, &holder.f0);

    u32 cursor = begin;
    u32 object = registrar;
    do {
        if (object == 0u) gt_core_null_object_check(game);
        const u32 name = word(game, cursor);
        const u32 value = word(game, cursor + 4u);
        cursor += 8u;
        adhoc_new_integer_object(game, address_of(temporary), value);
        func_08B86E98(game, object, name, &temporary);
        gt_core_holder_destroy(game, &temporary);
        object = registrar;
    } while (cursor != end);

    const u32 target = word(game, self);
    if (target == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, target, pointer_cast<Object_08A7CE50_1>(&registrar));
    gt_core_holder_destroy(game, &registrar);
}

} // namespace

// Registers the first name/value table into the object at self.
GT_FUNCTION(0x08A460E8u, func_08A460E8, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE1A4u, 0x08CDEE98u, 0x08CDEEB8u, 0x08CAE040u);
}

// Registers the second name/value table into the object at self.
GT_FUNCTION(0x08A46214u, func_08A46214, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE1D8u, 0x08CDEEB8u, 0x08CDEED0u, 0x08CAE040u);
}

// Registers a name/value table into the object at self.
GT_FUNCTION(0x08A46340u, func_08A46340, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE234u, 0x08CDEED0u, 0x08CDEF40u, 0x08CAE240u);
}

// Registers a name/value table into the object at self.
GT_FUNCTION(0x08A4691Cu, func_08A4691C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE680u, 0x08CDF038u, 0x08CDF190u, 0x08CAE370u);
}

// Registers a name/value table into the object at self.
GT_FUNCTION(0x08A46A48u, func_08A46A48, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE90Cu, 0x08CDF190u, 0x08CDF3E8u, 0x08CAE370u);
}

// Registers a name/value table into the object at self.
GT_FUNCTION(0x08A46CA0u, func_08A46CA0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAEA64u, 0x08CDF3F8u, 0x08CDF4A8u, 0x08CAEA70u);
}

} // namespace gt::game
