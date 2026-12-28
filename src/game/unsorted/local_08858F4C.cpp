// Functions that share the helpers of this file.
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
    func_08A69B3C(game, &holder, text);
    const u32 block = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, block, &holder.f0);
    block_slot = block;
    (void)func_08A76AB4(game, &registrar, address_of(block_slot));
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
        (void)gt_core_holder_destroy(game, &temporary);
        object = registrar;
    } while (cursor != end);
    const u32 target = word(game, self);
    if (target == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, target, pointer_cast<Object_08A7CE50_1>(&registrar));
    return gt_core_holder_destroy(game, &registrar);
}

} // namespace

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08858F4Cu, func_08858F4C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9E684u, 0x08CDC628u, 0x08CDC650u, 0x08C9E690u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088591A4u, func_088591A4, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9E8C8u, 0x08CDC660u, 0x08CDC7C8u, 0x08C9E8D4u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088592D0u, func_088592D0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9E914u, 0x08CDC7C8u, 0x08CDC7F0u, 0x08C9E8D4u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088593FCu, func_088593FC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9E9A4u, 0x08CDC7F0u, 0x08CDC890u, 0x08C9E8D4u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859528u, func_08859528, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9E9D8u, 0x08CDC890u, 0x08CDC8A8u, 0x08C9E9ECu);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859780u, func_08859780, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EAE0u, 0x08CDC8B8u, 0x08CDC938u, 0x08C9EAECu);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088598ACu, func_088598AC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EBD4u, 0x08CDC938u, 0x08CDC9B0u, 0x08C9EAECu);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x088599D8u, func_088599D8, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EBF8u, 0x08CDC9B0u, 0x08CDC9D8u, 0x08C9EAECu);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859B04u, func_08859B04, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EC30u, 0x08CDC9D8u, 0x08CDCA28u, 0x08C9EAECu);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859C30u, func_08859C30, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EC70u, 0x08CDCA28u, 0x08CDCA48u, 0x08C9EC84u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859D5Cu, func_08859D5C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9ED20u, 0x08CDCA48u, 0x08CDCAB0u, 0x08C9EC84u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859E88u, func_08859E88, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EE54u, 0x08CDCAB0u, 0x08CDCBA8u, 0x08C9EC84u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08859FB4u, func_08859FB4, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EE88u, 0x08CDCBA8u, 0x08CDCBC8u, 0x08C9EC84u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A0E0u, func_0885A0E0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EEACu, 0x08CDCBC8u, 0x08CDCBF8u, 0x08C9EC84u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A20Cu, func_0885A20C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EED0u, 0x08CDCBF8u, 0x08CDCC18u, 0x08C9EC84u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A338u, func_0885A338, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EF10u, 0x08CDCC18u, 0x08CDCC48u, 0x08C9EF18u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A464u, func_0885A464, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EF50u, 0x08CDCC48u, 0x08CDCC68u, 0x08C9EF5Cu);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A590u, func_0885A590, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9EF8Cu, 0x08CDCC68u, 0x08CDCC80u, 0x08C9EFA0u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A7E8u, func_0885A7E8, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F028u, 0x08CDCC98u, 0x08CDCCC0u, 0x08C9EFE8u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885A914u, func_0885A914, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F078u, 0x08CDCCC0u, 0x08CDCCE8u, 0x08C9EFE8u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885AA40u, func_0885AA40, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F130u, 0x08CDCCE8u, 0x08CDCD60u, 0x08C9EFE8u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885AB6Cu, func_0885AB6C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F154u, 0x08CDCD60u, 0x08CDCD80u, 0x08C9EFE8u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885ADC4u, func_0885ADC4, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F2A8u, 0x08CDCD90u, 0x08CDCEC8u, 0x08C9EFE8u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B01Cu, func_0885B01C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F32Cu, 0x08CDCEE8u, 0x08CDCF10u, 0x08C9EFE8u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B148u, func_0885B148, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F3D0u, 0x08CDCF10u, 0x08CDCF68u, 0x08C9EFE8u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B3A0u, func_0885B3A0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F440u, 0x08CDCF78u, 0x08CDCF90u, 0x08C9F450u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B4CCu, func_0885B4CC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F470u, 0x08CDCF90u, 0x08CDCFB0u, 0x08C9F450u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B5F8u, func_0885B5F8, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F4E4u, 0x08CDCFB0u, 0x08CDD000u, 0x08C9F450u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B724u, func_0885B724, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F538u, 0x08CDD000u, 0x08CDD028u, 0x08C9F450u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x0885B850u, func_0885B850, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08C9F568u, 0x08CDD028u, 0x08CDD048u, 0x08C9F450u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A2A5F8u, func_08A2A5F8, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CABCD8u, 0x08CDEC04u, 0x08CDEC44u, 0x08CABCECu);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A2A950u, func_08A2A950, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CABF4Cu, 0x08CDEC5Cu, 0x08CDECFCu, 0x08CABF60u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45404u, func_08A45404, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CADEF0u, 0x08CDED48u, 0x08CDED60u, 0x08CADF00u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45530u, func_08A45530, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CADF30u, 0x08CDED60u, 0x08CDED78u, 0x08CADF44u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A4565Cu, func_08A4565C, Word, (Game &game, Ptr<Object_08858E20> self)) {
    return register_table_b(game, self, 0x08CADF88u, 0x08CDED78u, 0x08CDED98u, 0x08CADF44u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A458B4u, func_08A458B4, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE02Cu, 0x08CDEDA8u, 0x08CDEDD8u, 0x08CAE040u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A459E0u, func_08A459E0, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE068u, 0x08CDEDD8u, 0x08CDEDF8u, 0x08CAE040u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45C38u, func_08A45C38, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE0D0u, 0x08CDEE08u, 0x08CDEE40u, 0x08CAE040u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45D64u, func_08A45D64, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE10Cu, 0x08CDEE40u, 0x08CDEE58u, 0x08CAE040u);
}

// Registers the table of `begin`..`end` under `text` and `assertion` on `self`.
GT_FUNCTION(0x08A45FBCu, func_08A45FBC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_b(game, self, 0x08CAE174u, 0x08CDEE68u, 0x08CDEE98u, 0x08CAE040u);
}

} // namespace gt::game
