// Functions that share the helpers of this file.
#include "gt/types/0897.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct FlagBit {
    u32 word_address;
    u32 bit;
};

FlagBit last_flag(Runtime &rt, u32 manager) {
    const u32 base = word(rt, manager + 0x7Cu);
    const s32 position = static_cast<s32>(word(rt, manager + 0x80u)) - 1;
    s32 quotient = (position >= 0 ? position : position + 31) >> 5;
    s32 remainder = position - quotient * 32;
    u32 address = base + (static_cast<u32>(quotient) << 2);
    if (remainder < 0) {
        address -= 4u;
        remainder += 32;
    }
    return {address, static_cast<u32>(remainder)};
}

} // namespace

GT_FUNCTION(0x08978D3Cu, dispatch_to_class_instances, Void, (Game &game, Ptr<Object_08978D3C> manager, u32 cls)) {
    constexpr u32 kRunSlot = 0x108u;
    GT_FRAME(0x30u);
    const u32 mutex = manager + 0x20u;
    const u32 list = frame.at(0u);
    put(game, list, list);
    put(game, list + 4u, list);

    gt_libc_page_heap_heap_lock(game, mutex);
    move_instances_of_class(game, address_of(manager->class_instances), cls, list);
    gt_libc_page_heap_heap_unlock(game, mutex);

    for (Ptr<Object_08978D3C_node> node = word(game, list); node != list; node = node->f0) {
        const bool same_start = manager->begin_word == manager->end_word;
        const bool same_offset = manager->begin_offset == manager->f80;
        if (same_start && same_offset) continue;
        const FlagBit flag = last_flag(game, manager);
        if (((1u << (flag.bit & 31u)) & word(game, flag.word_address)) == 0u) continue;
        const Ptr<Object_08978D3C_object> object = node->f8;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08978D3C_table> table = object->method_table;
        call_pointer(game, table->f108, {object});
    }
    clear_release_handle_holder_list(game, list);
}

} // namespace gt::game
