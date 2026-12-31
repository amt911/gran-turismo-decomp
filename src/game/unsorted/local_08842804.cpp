// Functions that share the helpers of this file.
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 byte_swap_word(u32 value) {
    return (value >> 24) | ((value >> 8) & 0x0000FF00u) | ((value << 8) & 0x00FF0000u) | (value << 24);
}

} // namespace

// 0x08842804: the same reader over a halfword table at +0x70, indexed by two bytes per entry. The loaded halfword (`lhu`,
// zero-extended) is byte-reversed as a word (`wsbw`), then shifted right 16 (arithmetic, in the call's delay slot), as the asm does.
GT_FUNCTION(0x08842804u, MReplayInfo_getResultOrder, Word, (Game &game, u32 text, u32 source, u32 count, Ptr<Object_08842804_3> holder)) {
    GT_FRAME(0x30u);
    const u32 handle = frame.at(0u) + 4u;
    mReplayInfo_holder_from(game, handle, source);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CCDC_2> object = func_0884177C(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_08842804_table> table = func_0888EB9C(game, pointer_cast<Object_0888EB9C>(object));
    u32 index = func_0888EB74(game, object);
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_08842804_subject> subject = holder->subject;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 loaded = subject->result_order;
        index = call_pointer(game, word(game, loaded + 0x3Cu), {subject}).v0;
    }
    if (static_cast<s32>(index) < 0) index = 0u;
    const u32 entry = byte_swap_word(table->result_orders[index]);
    const u32 value = static_cast<u32>(static_cast<s32>(entry) >> 16);
    adhoc_new_integer_object(game, frame.at(0u), value);
    const u32 line = word(game, frame.at(0u));
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, line);
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
