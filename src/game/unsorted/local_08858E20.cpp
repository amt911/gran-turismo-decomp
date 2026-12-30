// Functions that share the helpers of this file.
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A2.hpp"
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

// Registers the entries from begin to end in a table on self, building the holder, registrar and temporary objects.
inline void register_table_a(Game &game, u32 self, u32 text, u32 begin, u32 end, u32 assertion) {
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

// Class registration functions, variant a (10: the template func_08858E20 and 9 more).
GT_FUNCTION(0x08858E20u, func_08858E20, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08C9E618, data_registered_table_a, data_registered_table_1, text_08C9E62C);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08859078u, func_08859078, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08C9E6B8, data_registered_table_2, data_registered_table_3, text_08C9E6CC);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08859654u, func_08859654, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08C9EA08, data_registered_table_7, data_registered_table_8, text_08C9E9EC);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x0885AC98u, func_0885AC98, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08C9F174, data_registered_table_24, data_registered_table_25, text_08C9EFE8);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x0885B274u, func_0885B274, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08C9F3F0, data_registered_table_27, data_registered_table_28, text_08C9EFE8);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A2A824u, register_class_table_for_range, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08CABD3C, data_class_table_for_range, data_method_table_start, text_08CABCEC);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A45788u, func_08A45788, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08CADFCC, data_08CDED98, data_08CDEDA8, text_08CADFE0);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A45B0Cu, func_08A45B0C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08CAE088, data_08CDEDF8, data_08CDEE08, text_08CAE040);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A45E90u, func_08A45E90, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08CAE128, data_08CDEE58, data_08CDEE68, text_08CAE040);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A46B74u, func_08A46B74, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, text_08CAE940, data_08CDF3E8, data_08CDF3F8, text_08CAE954);
}

} // namespace gt::game
