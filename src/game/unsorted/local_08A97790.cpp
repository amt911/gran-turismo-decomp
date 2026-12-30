// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

namespace {

namespace vfpu {} // namespace vfpu

enum class Store { Word, Half, Byte, Float };

u32 store_virtual_at_14(Game &game, u32 self, u32 holder, u32 name, u32 offset, u32 slot, Store kind) {
    GT_FRAME(0x10u);
    const u32 object = word(game, holder + offset);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult result = call_virtual(game, object, slot, {object});
    switch (kind) {
    case Store::Word: put(game, self + 0x14u, result.v0); break;
    case Store::Half: put16(game, self + 0x14u, result.v0); break;
    case Store::Byte: put8(game, self + 0x14u, result.v0); break;
    case Store::Float: put_float(game, self + 0x14u, result.f0); break;
    }
    return result.v0;
}

} // namespace

// hUByte_assign_value with other constants:
GT_FUNCTION(0x08A97790u, hBool_assign_value, Word, (Game &game, Ptr<hBool> self, u32 holder)) {
    return store_virtual_at_14(game, self, holder, text_08CB2298, 0u, 0x30u, Store::Byte);
}

// hUByte_assign_value with other constants:
GT_FUNCTION(0x08AB18FCu, hUByte_assign_value, Word, (Game &game, Ptr<hUByte> self, u32 holder)) {
    return store_virtual_at_14(game, self, holder, text_08CB3AF0, 0u, 0x44u, Store::Byte);
}

} // namespace gt::game
