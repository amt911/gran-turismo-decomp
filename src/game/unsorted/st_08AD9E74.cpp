// Structured rewrites of functions from 08AD9E74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD9E74 {

using namespace gt::game::structured;

} // namespace st_08AD9E74
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD9E74;

// Looks up the object 0x08AD9E74 finds for (index, 0x08C90CA0) and answers its base field +0x28 plus
// (field +0x3C + a1) modulo its size (+0x2C); 0 when there is no object.
GT_FUNCTION(0x08ADAA34u, get_read_pointer_at_offset, Word, (Game &game, u32 index, u32 offset)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADAA34_object> object = get_active_entry(game, index, text_08C90CA0);
    if (object == 0u) {
        return 0u;
    }
    const s32 position = signed_of(object->position + offset);
    const s32 size = signed_of(object->size);
    return object->f28 + static_cast<u32>(remainder(position, size));
}

// Same lookup (0x08C90CCC) answering the smaller of (size - position modulo size) and (field +0x40 - a1); 0 when absent.
GT_FUNCTION(0x08ADAB7Cu, get_contiguous_size_at_offset, Word, (Game &game, u32 index, u32 offset)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADB03C> object = get_active_entry(game, index, text_08C90CCC);
    if (object == 0u) {
        return 0u;
    }
    const s32 position = signed_of(object->position + offset);
    const s32 size = signed_of(object->size);
    const u32 until = object->limit - offset;
    const u32 room = static_cast<u32>(size) - static_cast<u32>(remainder(position, size));
    return room < until ? room : until;
}

// No arguments: runs 0x08AEB808, gets 0x08AD8C5C(0x08D40610, 0), runs 0x08AEB82C and answers the 0x08AD8C5C result.
GT_FUNCTION(0x08ADB0D8u, func_08ADB0D8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    const u32 result = collect_node_values(game, &g_block_entry_list, 0u);
    call_leave_hook(game);
    return result;
}

} // namespace gt::game

