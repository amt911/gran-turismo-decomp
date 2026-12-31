// Functions that share the helpers of this file.
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 vcall(Game &game, u32 object, u32 slot) {
    return call_pointer(game, word(game, word(game, object) + slot), {object}).v0;
}

} // namespace

// 0x08911180: a = vcall(this, +0x40); b = vcall(a, +0x3C); index = vcall(b, +0xC); v0 = index < 0x10 (signed) ? word(0x08CDD8A4 +
// 4 * index) : 0x08CA18E4.
GT_FUNCTION(0x08911180u, get_text_for_index, Word, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    const u32 a = vcall(game, object, 0x40u);
    const u32 b = vcall(game, a, 0x3Cu);
    const u32 index = vcall(game, b, 0x0Cu);
    u32 result = text_08CA18E4;
    if (static_cast<s32>(index) < 0x10) result = table_text_by_index[index];
    return result;
}

} // namespace gt::game
