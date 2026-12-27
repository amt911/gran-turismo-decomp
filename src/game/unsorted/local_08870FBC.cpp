// Functions that share the helpers of this file.
#include "gt/types/0887.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Queries a vtable slot on the object at self + 0x264 while holding the owner lock at self + 0x2B0;
// returns the pair from the virtual call (zero when there is no object).
u64 owner_slot_query(Game &game, u32 self, u32 slot) {
    const u32 owner = self + 0x2B0u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, owner);
    const u32 object = word(game, self + 0x264u);
    u32 answer = 0u;
    u32 answer_high = 0u;
    if (object != 0u) {
        const GuestResult result = call_virtual(game, object, slot, {object});
        answer = result.v0;
        answer_high = result.v1;
    }
    gt_libc_page_heap_heap_unlock(game, owner);
    return pair(answer, answer_high);
}

} // namespace

// Stores a vtable, calls the method at +0x2C on the object's sub-object (when set), then the second object's
// method at slot 0 with the first object as the record; both pointers are cleared. Returns the second vtable.
GT_FUNCTION(0x08870FBCu, func_08870FBC, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    put(game, self, 0x08CBF948u);
    Frame frame(game, 0x10u);
    const Ptr<Object_088737EC> first_obj = word(game, self + 0xCu);
    const u32 x = word(game, first_obj + 0x80u);
    if (x != 0u) {
        call_slot(game, x, 0x2Cu, {x});
        put(game, word(game, self + 0xCu) + 0x80u, 0u);
    }
    const Ptr<Object_08870FBC_second_obj> second_obj = word(game, self + 0x10u);
    if (second_obj != 0u) {
        const Ptr<Object_088737EC> first = word(game, self + 0xCu);
        call_virtual(game, second_obj, 0u, {second_obj, first});
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
    }
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// Calls func_0890EFC0, then drops a reference on the object at +4; when the counts reach zero it calls the
// dispose method (+8) and tail-calls destroy (+0xC) through the vtable.
GT_FUNCTION(0x0890F078u, func_0890F078, Void, (Game &game, Ptr<Object_0890F078> self)) {
    Frame frame(game, 0x10u);
    func_0890EFC0(game, pointer_cast<Object_0890EFC0>(self));
    const Ptr<Object_0890F078_object> object = self->f4;
    if (object == 0u) return;
    if (!count_down(game, object + 4u)) return;
    const GuestResult result = call_virtual(game, object, 8u, {object});
    if (!count_down(game, object + 8u)) return;
    const u32 target = object->f0->fC;
    frame.close();
    call_address(game, target, {object, result.a1});
}

// Owner query: vtable slot 0x50 of this + 0x264.
GT_FUNCTION(0x089BF1B0u, func_089BF1B0, DoubleWord, (Game &game, Ptr<Object_089BF1B0> self)) {
    return owner_slot_query(game, self, 0x50u);
}

// Owner query: vtable slot 0x54 of this + 0x264.
GT_FUNCTION(0x089BF228u, func_089BF228, DoubleWord, (Game &game, Ptr<Object_089BF1B0> self)) {
    return owner_slot_query(game, self, 0x54u);
}

// Owner query: vtable slot 0x58 of this + 0x264.
GT_FUNCTION(0x089BF2A0u, func_089BF2A0, DoubleWord, (Game &game, Ptr<Object_089BF1B0> self)) {
    return owner_slot_query(game, self, 0x58u);
}

} // namespace gt::game
