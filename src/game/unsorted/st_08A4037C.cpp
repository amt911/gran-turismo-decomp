// Structured rewrites of functions from 08A4037C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4037C {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `text` (header 0xC bytes before, count at text - 4); the shared
// empty string is not counted. `scratch` is a stack byte the deallocation takes.
static void release_string_366(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Common start of several class set-up functions: the object's virtual +0x108 receives a string made from `name`, then the
// result of 0x08A76A94 replaces the weakly held object at +0x38. `stack` is the caller's sp (bytes 0, 1 and word 4).
static void replace_held_object_366(Runtime &rt, AllegrexContext &ctx, u32 self, u32 name, u32 stack) {
    const u32 text_slot = stack + 4u;
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text_slot, name, stack + 1u});
    call(rt, ctx, method, {self, text_slot});
    release_string_366(rt, ctx, word(rt, text_slot), stack);
    const u32 replacement = call(rt, ctx, 0x08A76A94u);
    if (replacement != 0u) call(rt, ctx, guest::object_retain_weak, {replacement});
    const u32 held = word(rt, self + 0x38u);
    give(ctx, held);
    if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
    put(rt, self + 0x38u, replacement);
}

} // namespace

} // namespace st_08A4037C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4037C;

// Set-up of the object in a0: replaces its held object (+0x38) and registers eight named handlers on it.
GT_FUNCTION(0x08A4037Cu, func_08A4037C, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    replace_held_object_366(game.rt, game.ctx, self, 0x08CADA50u, frame.at(0u));
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A40294u);
    func_08B87108(game, self, 0x08CADA94u, 0x08A3F7ACu);
    func_08B878E8(game, self, 0x08CADA9Cu, 0x08A3FC30u, 0x08A40A54u);
    func_08B8D51C(game, self, 0x08CADAA8u, 0x08A3FCB0u, 0u);
    func_08B8D51C(game, self, 0x08CADAB0u, 0x08A3FD58u, 0u);
    func_08B8D51C(game, self, 0x08CADAB8u, 0x08A3FE08u, 0u);
    func_08B86FB0(game, self, 0x08CADAC0u, 0x08A3F6C4u);
    return func_08B86FB0(game, self, 0x08CADAD8u, 0x08A3F258u);
}

// Set-up of the object in a0: replaces its held object (+0x38) and registers one named handler on it.
GT_FUNCTION(0x08A4076Cu, func_08A4076C, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    replace_held_object_366(game.rt, game.ctx, self, 0x08CADA70u, frame.at(0u));
    return func_08B8D51C(game, self, 0x08CADAF8u, 0x08A3FA58u, 0u);
}

// Set-up of the object in a0: replaces its held object (+0x38) and registers one named handler on it.
GT_FUNCTION(0x08A4085Cu, func_08A4085C, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    replace_held_object_366(game.rt, game.ctx, self, 0x08CADA5Cu, frame.at(0u));
    return func_08B8D51C(game, self, 0x08CADB00u, 0x08A3F9D8u, 0u);
}

// Handler: when the count in a2 is positive, builds two holders (the second from a3) and passes them to 0x08A4094C.
GT_FUNCTION(0x08A40A54u, func_08A40A54, Void, (Game &game, u32, u32 a1, s32 count, Ptr<Object_08808608> source)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const u32 target_holder = frame.at(0u);
    const u32 value_holder = frame.at(4u);
    func_08A3F76C(game, target_holder, a1);
    func_08A6C410(game, value_holder, source);
    const Ptr<Object_08A3EC10> object = word(game, target_holder);
    if (object == 0u) gt_core_null_object_check(game);
    func_08A4094C(game, object, value_holder);
    gt_core_holder_destroy(game, value_holder);
    gt_core_holder_destroy(game, target_holder);
}

// Static initialiser dispatch: when a0 is 1 and a1 is 0xFFFF, hands two descriptor sets to 0x08A92114.
GT_FUNCTION(0x08A40B58u, func_08A40B58, Word, (Game &game, u32 mode, u32 priority)) {
    {
        Frame frame(game, 0x10u);
        if (mode != 1u) {
            return 1u;
        }
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08A92114(game, 0x08CF6864u, 0x08CADB58u, 0x48u, 0x08A40AF0u, 0x08A42210u, 0x08A40B14u);
    }
    return func_08A92114(game, 0x08CF684Cu, 0x08CADB64u, 0x20u, 0x08A40B28u, 0x08A42364u, 0x08A40B4Cu);
}

// Whether the lookup 0x08C1B84C on the container at a0 + 0x2C returns something other than a0 + 0x30 (its end).
GT_FUNCTION(0x08A40F7Cu, func_08A40F7C, Word, (Game &game, Ptr<Object_08A40F7C> self, Ptr<Object_08A40F7C_1> a1)) {
    Frame frame(game, 0x10u);
    const u32 end = self + 0x30u;
    const Ptr<Object_08C1B84C_result> found = func_08C1B84C(game, address_of(self->f2C), a1);
    return found != end ? 1u : 0u;
}

// When the count in a2 is positive: builds a holder from a3 and one from a1, then links the second's value into the
// first object's member at +0x44.
GT_FUNCTION(0x08A41824u, func_08A41824, Void, (Game &game, u32, u32 target_source, s32 count, Ptr<Object_08808608> value_source)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const u32 target_holder = frame.at(0u);
    const u32 value_holder = frame.at(4u);
    func_08A6C410(game, value_holder, value_source);
    func_08A40E90(game, target_holder, target_source);
    const Ptr<Object_08A41824_target> target = word(game, target_holder);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 value_object = word(game, value_holder);
    if (value_object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08808608> value = func_08A6BF80(game, value_object);
    func_08B855E0(game, address_of(target->f44), value);
    gt_core_holder_destroy(game, target_holder);
    gt_core_holder_destroy(game, value_holder);
}

// Links a2 into the member at +0x44 of a new object, then builds a key from a1 and a holder of the object and passes the
// key to the container at a0 + 0x2C (0x08C1C1A8); the temporaries are released.
GT_FUNCTION(0x08A43288u, func_08A43288, Void, (Game &game, Ptr<Object_08A43288> self, Ptr<Object_08808608> name, Ptr<Object_08808608> value)) {
    Frame frame(game, 0x50u);
    const u32 object_holder = frame.at(4u);
    const u32 key = frame.at(0x10u);
    const u32 entry_holder = frame.at(0x14u);
    func_08A431F8(game, object_holder);
    const Ptr<Object_08A43288_object> object = word(game, object_holder);
    if (object == 0u) gt_core_null_object_check(game);
    func_08B855E0(game, address_of(object->f44), value);
    func_08B88F44(game, key, name);
    func_08A40C24(game, entry_holder, object_holder);
    const u64 answer = func_08C1C1A8(game, address_of(self->f2C), key);
    const u32 position = static_cast<u32>(answer);
    put(game, frame.at(0x24u), static_cast<u32>(answer >> 32));
    const u32 inserted = u8_at(game, frame.at(0x24u));
    put(game, frame.at(8u), position);
    put8(game, frame.at(0xCu), inserted);
    put(game, frame.at(0x20u), position);
    gt_core_holder_destroy(game, entry_holder);
    release_string_366(game.rt, game.ctx, word(game, key), frame.at(0u));
    gt_core_holder_destroy(game, object_holder);
}

// Set-up of the object in a0: replaces its held object (+0x38) and registers two named handlers on it.
GT_FUNCTION(0x08A442DCu, func_08A442DC, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    replace_held_object_366(game.rt, game.ctx, self, 0x08CADD98u, frame.at(0u));
    func_08B86FB0(game, self, 0x08CADDA0u, 0x08A4412Cu);
    return func_08B86FB0(game, self, 0x08CADDA8u, 0x08A43F60u);
}

// When the count in a2 is positive: makes a holder from a1 and calls its virtual +0xE0 with two values taken from the
// object that a3 points to (its virtuals +0xDC and +0xD8).
GT_FUNCTION(0x08A449F8u, func_08A449F8, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_08A449F8_3> node_slot)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    func_08A449B8(game, holder, source);
    const Ptr<Object_08A449F8_object> object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A449F8_table> table = object->f0;
    u32 node = node_slot->f0;
    const u32 method = table->fE0;
    if (node == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, node, 0xDCu, {node, 0u}).v0;
    node = node_slot->f0;
    if (node == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, node, 0xD8u, {node}).v0;
    call_address(game, method, {object, 0u, first, second});
    gt_core_holder_destroy(game, holder);
}

// When the count in a2 is not positive: makes a holder from a1, wraps its object's +0x18 word in a new integer object and
// stores that in the holder at a0.
GT_FUNCTION(0x08A44ADCu, func_08A44ADC, Void, (Game &game, u32 destination, u32 source, s32 count)) {
    Frame frame(game, 0x20u);
    if (count > 0) return;
    const u32 holder = frame.at(0u);
    const u32 result_holder = frame.at(4u);
    func_08A449B8(game, holder, source);
    const Ptr<Object_08A44ADC_object> object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, result_holder, object->f18);
    if (destination != result_holder) gt_core_holder_reset(game, destination, word(game, result_holder));
    gt_core_holder_destroy(game, result_holder);
    gt_core_holder_destroy(game, holder);
}

// When the count in a2 is positive: allocates and clears a buffer of the size the object at *a3 reports (virtual +0x3C),
// then passes it with the object made from a1 to 0x08A44598.
GT_FUNCTION(0x08A44B64u, MBlob_reserve, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_08A44B64_3> data_slot)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 data = data_slot->f0;
    if (data == 0u) gt_core_null_object_check(game);
    const u32 size = call_virtual(game, data, 0x3Cu, {data}).v0;
    const Ptr<Object_0880D054_2> buffer = func_08B2B5E0(game, size);
    gt_libc_memset(game, address_of(buffer->f0[0u]), 0u, size);
    const u32 holder = frame.at(0u);
    func_08A449B8(game, holder, source);
    const Ptr<Object_08A44424> object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    func_08A44598(game, object, buffer, size, 1u);
    gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
