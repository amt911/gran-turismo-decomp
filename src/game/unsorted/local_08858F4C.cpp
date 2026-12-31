// Functions that share the helpers of this file.
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CDE.hpp"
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

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`; returns what the final release leaves.
inline u32 register_table_b(Game &game, u32 self, u32 text, u32 begin, u32 end, u32 assertion) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, holder, 0u);
    GT_LOCAL(u32, block_slot, 4u);
    GT_LOCAL(u32, temporary, 8u);
    GT_LOCAL(u32, registrar, 0xCu);
    Symbol_from_text(game, &holder, text);
    const u32 block = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, block, &holder.symbol);
    block_slot = block;
    (void)Holder_copy(game, &registrar, address_of(block_slot));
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
        (void)gt_core_holder_destroy(game, &temporary);
        object = registrar;
    } while (cursor != end);
    const u32 target = word(game, self);
    if (target == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, target, pointer_cast<Object_08A7CE50_1>(&registrar));
    return gt_core_holder_destroy(game, &registrar);
}

} // namespace

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08858F4Cu, func_08858F4C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9E684, data_registered_table_1, data_registered_table_2, text_08C9E690);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088591A4u, func_088591A4, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9E8C8, data_registered_table_3, data_registered_table_4, text_08C9E8D4);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088592D0u, func_088592D0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9E914, data_registered_table_4, data_registered_table_5, text_08C9E8D4);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088593FCu, func_088593FC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9E9A4, data_registered_table_5, data_registered_table_6, text_08C9E8D4);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859528u, func_08859528, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9E9D8, data_registered_table_6, data_registered_table_7, text_08C9E9EC);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859780u, func_08859780, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EAE0, data_registered_table_8, data_registered_table_9, text_08C9EAEC);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088598ACu, func_088598AC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EBD4, data_registered_table_9, data_registered_table_10, text_08C9EAEC);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088599D8u, func_088599D8, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EBF8, data_registered_table_10, data_registered_table_11, text_08C9EAEC);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859B04u, func_08859B04, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EC30, data_registered_table_11, data_registered_table_12, text_08C9EAEC);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859C30u, func_08859C30, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EC70, data_registered_table_12, data_registered_table_13, text_08C9EC84);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859D5Cu, func_08859D5C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9ED20, data_registered_table_13, data_registered_table_14, text_08C9EC84);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859E88u, func_08859E88, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EE54, data_registered_table_14, data_registered_table_15, text_08C9EC84);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859FB4u, func_08859FB4, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EE88, data_registered_table_15, data_registered_table_16, text_08C9EC84);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A0E0u, func_0885A0E0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EEAC, data_registered_table_16, data_registered_table_17, text_08C9EC84);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A20Cu, func_0885A20C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EED0, data_registered_table_17, data_registered_table_18, text_08C9EC84);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A338u, func_0885A338, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EF10, data_registered_table_18, data_registered_table_19, text_08C9EF18);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A464u, func_0885A464, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EF50, data_registered_table_19, data_registered_table_20, text_08C9EF5C);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A590u, func_0885A590, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9EF8C, data_registered_table_20, &g_integer_constants_cursor, text_08C9EFA0);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A7E8u, func_0885A7E8, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F028, data_integer_constants_end_1, data_registered_table_21, text_08C9EFE8);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A914u, func_0885A914, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F078, data_registered_table_21, data_registered_table_22, text_08C9EFE8);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885AA40u, func_0885AA40, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F130, data_registered_table_22, data_registered_table_23, text_08C9EFE8);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885AB6Cu, func_0885AB6C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F154, data_registered_table_23, data_registered_table_24, text_08C9EFE8);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885ADC4u, func_0885ADC4, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F2A8, data_registered_table_25, &g_integer_constants_cursor_2, text_08C9EFE8);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B01Cu, func_0885B01C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F32C, data_integer_constants_end_2, data_registered_table_26, text_08C9EFE8);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B148u, func_0885B148, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F3D0, data_registered_table_26, data_registered_table_27, text_08C9EFE8);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B3A0u, func_0885B3A0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F440, data_registered_table_28, data_registered_table_29, text_08C9F450);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B4CCu, func_0885B4CC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F470, data_registered_table_29, data_registered_table_30, text_08C9F450);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B5F8u, func_0885B5F8, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F4E4, data_registered_table_30, data_registered_table_31, text_08C9F450);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B724u, func_0885B724, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F538, data_registered_table_31, data_registered_table_32, text_08C9F450);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B850u, func_0885B850, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08C9F568, data_registered_table_32, table_entity_records, text_08C9F450);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A2A5F8u, register_method_table, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CABCD8, data_object_attribute_method_table, &g_object_attribute_key, text_08CABCEC);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A2A950u, register_method_table_2, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CABF4C, data_method_table_start, table_month_entries, text_08CABF60);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45404u, func_08A45404, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CADEF0, data_registered_table_b, data_08CDED60, text_08CADF00);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45530u, func_08A45530, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CADF30, data_08CDED60, data_08CDED78, text_08CADF44);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A4565Cu, func_08A4565C, Word, (Game &game, Ptr<Object_08858E20> self)) {
    return register_table_b(game, self, text_08CADF88, data_08CDED78, data_08CDED98, text_08CADF44);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A458B4u, func_08A458B4, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE02C, data_08CDEDA8, data_08CDEDD8, text_08CAE040);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A459E0u, func_08A459E0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE068, data_08CDEDD8, data_08CDEDF8, text_08CAE040);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45C38u, func_08A45C38, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE0D0, data_08CDEE08, data_08CDEE40, text_08CAE040);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45D64u, func_08A45D64, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE10C, data_08CDEE40, data_08CDEE58, text_08CAE040);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45FBCu, func_08A45FBC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, text_08CAE174, data_08CDEE68, data_first_name_value_table, text_08CAE040);
}

} // namespace gt::game
