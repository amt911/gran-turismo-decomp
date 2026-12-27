// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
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

// Scans the four entries func_08955300(owner, index) returns (index 0..3) for the first whose float at +0x90 is not 0
// (f20 is held at 0 during the scan and restored at the end); answers 1 when one is found, 0 otherwise. a0 = owner.
GT_FUNCTION(0x0895C0C8u, func_0895C0C8, Word, (Game &game, Ptr<Car> owner)) {
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Wheel> entry = func_08955300(game, owner, index);
        const float value = entry->f90;
        if (!(value == 0.0f)) return 1u;
    }
    return 0u;
}

// Destructor of self: sets vtable 0x08CCB980, destroys the elements of the vector at +0x24 from the end down (virtual
// +0xC then +4 on each), releases the objects at +0x3C, +0x54 and +0x4C, frees the vector storage, releases +0x1C and
// calls 0x08A780B0(self).
GT_FUNCTION(0x08A63A6Cu, func_08A63A6C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 vector = self + 0x24u;
    put(game, self, 0x08CCB980u);
    for (;;) {
        const u32 end = word(game, vector + 4u);
        const u32 remaining = static_cast<u32>(signed_of(end - word(game, self + 0x24u)) >> 2);
        if (remaining == 0u) break;
        const u32 element = word(game, end - 4u);
        const GuestResult first = call_slot(game, element, 0xCu, {element, self});
        const u32 left = first.a1;
        call_virtual(game, element, 4u, {element, left});
        put(game, vector + 4u, word(game, vector + 4u) - 4u);
    }
    func_08A72B94(game, word(game, self + 0x3Cu));
    gt_core_holder_destroy(game, self + 0x54u);
    gt_core_holder_destroy(game, self + 0x4Cu);
    func_08C1FBC4(game, word(game, self + 0x24u), word(game, vector + 4u));
    const u32 base = word(game, self + 0x24u);
    if (base != 0u) func_08A5BC54(game, base);
    const u32 buffer = word(game, self + 0x1Cu);
    if (buffer != 0u) gt_core_object_release_weak(game, buffer);
    return func_08A780B0(game, self);
}

// Feeds the motion of the object (a0): its target at +0x10 receives +0x1C * +0x20 and +0x1C * +0x24 (0x08AE0520,
// 0x08AE0620), the hook at 0x08CDFA84 gets 0.25 * +0x14, then tail-jumps to 0x08AE06B8(target, f12 = +0x18).
GT_FUNCTION(0x08AD56ACu, func_08AD56AC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const float scale = float_at(game, self + 0x1Cu);
    const float first = float_at(game, self + 0x20u);
    const u32 target = word(game, self + 0x10u);
    func_08AE0520(game, target, ordered_mul(scale, first));
    func_08AE0620(game, target, ordered_mul(scale, float_at(game, self + 0x24u)));
    const u32 hook = word(game, 0x08CDFA84u);
    const float amount = float_at(game, self + 0x14u);
    low_word_before(game, 0x08CE0000u);
    call_address(game, hook, {target}, {ordered_mul(amount, 0.25f)});
    const float last_value = float_at(game, self + 0x18u);
    frame.close();
    return func_08AE06B8(game, target, last_value);
}

// Under the lock at 0x08D47468, finds the first object of the list at 0x08D47460 whose virtual +0x1C accepts `value`
// (a0) and answers what its virtual +0x28 gives, or 0 when none does.
GT_FUNCTION(0x08B11258u, func_08B11258, DoubleWord, (Game &game, u32 value)) {
    Frame frame(game, 0x20u);
    func_08B34888(game, 0x08D47468u);
    u32 found = 0u;
    for (u32 node = word(game, 0x08D47460u); node != 0u; node = word(game, node + 8u)) {
        const u32 object = word(game, node);
        if (call_virtual(game, object, 0x1Cu, {object, value}).v0 != 0u) {
            found = call_virtual(game, object, 0x28u, {object}).v0;
            break;
        }
    }
    const u64 unlocked = func_08B34B24(game, 0x08D47468u);
    return pair(found, static_cast<u32>(unlocked >> 32));
}

} // namespace gt::game
