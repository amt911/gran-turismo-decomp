// Functions that share the helpers of this file.
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Float multiply kept in the operand order of the original so NaN payloads travel the same way.
[[gnu::noinline]] float ordered_mul(float left, float right) { return psp_mul(left, right); }

} // namespace

// Scans the four entries get_indexed_state_member(owner, index) returns (index 0..3) for the first whose float at +0x90 is not 0
// (f20 is held at 0 during the scan and restored at the end); answers 1 when one is found, 0 otherwise. a0 = owner.
GT_FUNCTION(0x0895C0C8u, has_any_wheel_value, Word, (Game &game, Ptr<Car> owner)) {
    GT_FRAME(0x20u);
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0895C0C8_entry> entry = get_indexed_state_member(game, owner, index);
        const float value = entry->wheel_value;
        if (!(value == 0.0f)) return 1u;
    }
    return 0u;
}

// Destructor of self: sets vtable 0x08CCB980, destroys the elements of the vector at +0x24 from the end down (virtual
// +0xC then +4 on each), releases the objects at +0x3C, +0x54 and +0x4C, frees the vector storage, releases +0x1C and
// calls 0x08A780B0(self).
GT_FUNCTION(0x08A63A6Cu, hThread_destroy, Word, (Game &game, Ptr<hThread> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C22DDC> vector = address_of(self->f24);
    self->method_table = methods_of_hThread;
    for (;;) {
        const u32 end = vector->end;
        const u32 remaining = static_cast<u32>(signed_of(end - self->f24.begin) >> 2);
        if (remaining == 0u) break;
        const u32 element = word(game, end - 4u);
        const GuestResult first = call_slot(game, element, 0xCu, {element, self});
        const u32 left = first.a1;
        call_virtual(game, element, 4u, {element, left});
        vector->end -= 4u;
    }
    reset_and_free_entries(game, self->group);
    gt_core_holder_destroy(game, self + 0x54u);
    gt_core_holder_destroy(game, address_of(self->f4C));
    func_08C1FBC4(game, self->f24.begin, vector->end);
    const u32 base = self->f24.begin;
    if (base != 0u) free_memory(game, base);
    const u32 buffer = self->f1C;
    if (buffer != 0u) gt_core_object_release_weak(game, buffer);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Feeds the motion of the object (a0): its target at +0x10 receives +0x1C * +0x20 and +0x1C * +0x24 (0x08AE0520,
// 0x08AE0620), the hook at 0x08CDFA84 gets 0.25 * +0x14, then tail-jumps to 0x08AE06B8(target, f12 = +0x18).
GT_FUNCTION(0x08AD56ACu, apply_sound_settings, Void, (Game &game, Ptr<Object_08AD56AC> self)) {
    GT_FRAME(0x20u);
    const float scale = self->scale;
    const float first = self->f20;
    const u32 target = self->target;
    set_sound_parameter_from_float(game, target, ordered_mul(scale, first));
    set_sound_gain_from_float(game, target, ordered_mul(scale, self->gain));
    const u32 hook = methods_08CDFA84[0u];
    const float amount = self->amount;
    low_word_before(game, 0x08CE0000u);
    call_address(game, hook, {target}, {ordered_mul(amount, 0.25f)});
    const float last_value = self->last_value;
    frame.close();
    return set_sound_setting_from_float(game, target, last_value);
}

// Under the lock at 0x08D47468, finds the first object of the list at 0x08D47460 whose virtual +0x1C accepts `value`
// (a0) and answers what its virtual +0x28 gives, or 0 when none does.
GT_FUNCTION(0x08B11258u, get_value_from_accepting_entry, DoubleWord, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, &g_list_lock);
    u32 found = 0u;
    for (Ptr<Object_08B11258_node> node = g_second_global_list; node != 0u; node = node->next) {
        const u32 object = node->f0;
        if (call_virtual(game, object, 0x1Cu, {object, value}).v0 != 0u) {
            found = call_virtual(game, object, 0x28u, {object}).v0;
            break;
        }
    }
    const u64 unlocked = RecursiveLock_release(game, &g_list_lock);
    return pair(found, static_cast<u32>(unlocked >> 32));
}

} // namespace gt::game
