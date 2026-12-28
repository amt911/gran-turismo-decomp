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

// Registers the entries from begin to end in a table on self, building the holder, registrar and temporary objects.
inline void register_table_a(Game &game, u32 self, u32 text, u32 begin, u32 end, u32 assertion) {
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

// Class registration functions, variant a (10: the template func_08858E20 and 9 more).
GT_FUNCTION(0x08858E20u, func_08858E20, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08C9E618u, 0x08CDC618u, 0x08CDC628u, 0x08C9E62Cu);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08859078u, func_08859078, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08C9E6B8u, 0x08CDC650u, 0x08CDC660u, 0x08C9E6CCu);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08859654u, func_08859654, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08C9EA08u, 0x08CDC8A8u, 0x08CDC8B8u, 0x08C9E9ECu);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x0885AC98u, func_0885AC98, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08C9F174u, 0x08CDCD80u, 0x08CDCD90u, 0x08C9EFE8u);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x0885B274u, func_0885B274, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08C9F3F0u, 0x08CDCF68u, 0x08CDCF78u, 0x08C9EFE8u);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A2A824u, func_08A2A824, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08CABD3Cu, 0x08CDEC4Cu, 0x08CDEC5Cu, 0x08CABCECu);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A45788u, func_08A45788, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08CADFCCu, 0x08CDED98u, 0x08CDEDA8u, 0x08CADFE0u);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A45B0Cu, func_08A45B0C, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08CAE088u, 0x08CDEDF8u, 0x08CDEE08u, 0x08CAE040u);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A45E90u, func_08A45E90, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08CAE128u, 0x08CDEE58u, 0x08CDEE68u, 0x08CAE040u);
}

// Registers the class table on self for this range.
GT_FUNCTION(0x08A46B74u, func_08A46B74, Void, (Game &game, Ptr<Object_08858E20> self)) {
    register_table_a(game, self, 0x08CAE940u, 0x08CDF3E8u, 0x08CDF3F8u, 0x08CAE954u);
}

} // namespace gt::game
