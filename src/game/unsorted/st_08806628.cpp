// Structured rewrites of functions from 08806628 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For a positive count, adds it to the record (+8, capped at 10000) that the object held at *holder leads to for `key`,
// and stores a new integer object with the total in *out. Arguments: out holder, key, count, holder pointer.
GT_FUNCTION(0x08806628u, adhoc_init_0021D8_addExperiencePoint, Void, (Game &game, u32 out, u32 key, u32 count, Ptr<Object_08806628_3> holder)) {
    Frame frame(game, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 found = frame.at(4u);
    func_08A57854(game, found, key);
    const Ptr<Object_08806628_block> block = word(game, found);
    if (block == 0u) gt_core_null_object_check(game);
    Ptr<Object_08806628_record> record = block->f1C;
    if (record == 0u) {
        const Ptr<Object_08806628_inner> inner = block->f18;
        if (inner == 0u) gt_core_null_object_check(game);
        record = inner->fC;
    }
    gt_core_holder_destroy(game, found);
    s32 total = signed_of(answer + record->f8);
    const bool within_cap = total < 10001;
    record->f8 = static_cast<u32>(total);
    if (!within_cap) {
        total = 10000;
        record->f8 = static_cast<u32>(total);
    }
    const u32 number = frame.at(0u);
    adhoc_new_integer_object(game, number, static_cast<u32>(total));
    const u32 value = word(game, number);
    if (out != number) gt_core_holder_reset(game, out, value);
    gt_core_holder_destroy(game, number);
}

// Forwards to 0x0880855C with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x088085ACu, func_088085AC, Word, (Game &game)) {
    return func_0880855C(game, 1u, 0xFFFFu);
}

// Forwards to 0x08808D54 with the object held in the global at 0x08CE28FC.
GT_FUNCTION(0x08808E54u, func_08808E54, Word, (Game &game)) {
    return func_08808D54(game, word(game, 0x08CE28FCu));
}

// Forwards to 0x08809B30 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x08809B80u, func_08809B80, Word, (Game &game)) {
    return func_08809B30(game, 1u, 0xFFFFu);
}

// Forwards to 0x0880A130 with the object held in the global at 0x08CE2940.
GT_FUNCTION(0x0880A240u, func_0880A240, Word, (Game &game)) {
    return func_0880A130(game, word(game, 0x08CE2940u));
}

// Forwards to 0x0880A5B0 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x0880A600u, func_0880A600, Word, (Game &game)) {
    return func_0880A5B0(game, 1u, 0xFFFFu);
}

// Forwards to 0x0880A924 with the object held in the global at 0x08CE295C.
GT_FUNCTION(0x0880AA04u, func_0880AA04, Word, (Game &game)) {
    return func_0880A924(game, word(game, 0x08CE295Cu));
}

// Forwards to 0x0880AAB8 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x0880AB08u, func_0880AB08, Word, (Game &game)) {
    return func_0880AAB8(game, 1u, 0xFFFFu);
}

// Forwards to 0x0880AFAC with the object held in the global at 0x08CE2978.
GT_FUNCTION(0x0880B0ECu, func_0880B0EC, Word, (Game &game)) {
    return func_0880AFAC(game, word(game, 0x08CE2978u));
}

// Forwards to 0x0880B678 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x0880B714u, func_0880B714, Word, (Game &game)) {
    return func_0880B678(game, 1u, 0xFFFFu);
}

// Forwards to 0x0880B678 with the constant arguments 0 and 0xFFFF.
GT_FUNCTION(0x0880B720u, func_0880B720, Word, (Game &game)) {
    return func_0880B678(game, 0u, 0xFFFFu);
}

// Calls 0x088693C4 on the member at object+0x30 with the low byte of `flag`, holding the object's lock (at its start).
GT_FUNCTION(0x0880BBF4u, func_0880BBF4, Void, (Game &game, Ptr<Object_0880BBF4> object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, object);
        func_088693C4(game, address_of(object->f30), flag);
    }
    gt_libc_page_heap_heap_unlock(game, object);
}

} // namespace gt::game
