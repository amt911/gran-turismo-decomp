// Functions that share the helpers of this file.
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CDF.hpp"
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

    Symbol_from_text(game, &holder, text);
    const u32 block = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, block, &holder.symbol);
    block_slot = block;
    Holder_copy(game, &registrar, address_of(block_slot));
    Symbol_release(game, &holder.symbol);

    u32 cursor = begin;
    u32 object = registrar;
    do {
        if (object == 0u) gt_core_null_object_check(game);
        const u32 name = word(game, cursor);
        const u32 value = word(game, cursor + 4u);
        cursor += 8u;
        adhoc_new_integer_object(game, address_of(temporary), value);
        call_named_method_with_argument(game, object, name, &temporary);
        gt_core_holder_destroy(game, &temporary);
        object = registrar;
    } while (cursor != end);

    const u32 target = word(game, self);
    if (target == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, target, pointer_cast<Object_08A7CE50_1>(&registrar));
    gt_core_holder_destroy(game, &registrar);
}

} // namespace

// Registers the first name/value table into the object at self.
GT_FUNCTION(0x08A460E8u, register_first_name_value_table, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE1A4, data_first_name_value_table, data_second_name_value_table, text_08CAE040);
}

// Registers the second name/value table into the object at self.
GT_FUNCTION(0x08A46214u, register_second_name_value_table, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE1D8, data_second_name_value_table, data_name_value_table_end, text_08CAE040);
}

// Registers a name/value table into the object at self.
GT_FUNCTION(0x08A46340u, func_08A46340, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE234, data_name_value_table_end, &g_constant_table_entries, text_08CAE240);
}

// Registers a name/value table into the object at self.
GT_FUNCTION(0x08A4691Cu, func_08A4691C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE680, data_four_constant_table_end, data_08CDF190, text_08CAE370);
}

// Registers a name/value table into the object at self.
GT_FUNCTION(0x08A46A48u, func_08A46A48, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE90C, data_08CDF190, data_08CDF3E8, text_08CAE370);
}

// Registers a name/value table into the object at self.
GT_FUNCTION(0x08A46CA0u, func_08A46CA0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAEA64, data_08CDF3F8, table_halfword_entries, text_08CAEA70);
}

} // namespace gt::game
