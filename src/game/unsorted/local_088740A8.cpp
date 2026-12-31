// Functions that share the helpers of this file.
#include "gt/globals/08CE3.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Clears the two holder slots of the object's records at +0xC and +0x14, releasing each holder; the last destroy is a tail jump.
GT_FUNCTION(0x088740A8u, clear_record_holders, Void, (Game &game, Ptr<Object_088737EC> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08873ADC_node> first_record = pointer_cast<Object_08873ADC_node>(object->first_record.holder);
    const u32 first_slot = first_record + (u8_at(game, first_record + 0x25u) << 3) + 0x10u;
    const u32 first_holder = word(game, first_slot + 8u);
    put(game, first_slot + 4u, 0u);
    put(game, first_slot + 8u, 0u);
    if (first_holder != 0u) release_block(game, first_holder);
    const Ptr<Object_08873ADC_node> second_record = pointer_cast<Object_08873ADC_node>(object->second_record.holder);
    const u32 second_slot = second_record + (u8_at(game, second_record + 0x25u) << 3) + 0x10u;
    const u32 second_holder = word(game, second_slot + 8u);
    put(game, second_slot + 4u, 0u);
    put(game, second_slot + 8u, 0u);
    if (second_holder == 0u) return;
    if (!count_down(game, second_holder + 4u)) return;
    call_virtual(game, second_holder, 8u, {second_holder});
    if (!count_down(game, second_holder + 8u)) return;
    frame.close();
    call_virtual(game, second_holder, 0xCu, {second_holder});
}

// 0x088BE83C (a0 = the object, f12 = a, f13 = b): s0 = word(object + 0x24) is the state record and the rig is
// word(object + 8). The radius is float(rig + 0x6C4), or when 0x088B1A0C(word(object)) is 2 or 3 the 0x08B49D7C of
// x^2 + z^2 with the floats at rig + 0x6CC / +0x6D0. 0x088BB914(radius, a - float(0x08CE304C), 0.75, b) is stored at
// record + 0x28; byte(record + 0x12) in 3/4, or else byte(record + 0xA5) in 2/3 or 9 or 4, keeps f1 = a while any
// other value makes it a + 0x40B1C71D. When that value is 0 and f1 < radius, record + 0x2C becomes 1.0, or
// 0x088BCE94(object, a) when byte(word(object + 0x14) + 1) is not 0. A record + 0x28 that is neither 1.0 nor 0.0
// sets the halfword at record + 0x38 to 12. v0 / v1 / f0-f2 stay as the asm leaves them.
GT_FUNCTION(0x088BE83Cu, update_speed_control_inputs, Void, (Game &game, Ptr<Object_088BBA00_1> object, float a, float b)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088BB57C> record = object->state;
    const u32 kind = func_088B1A0C(game, object->f0);
    float radius;
    if (kind - 2u < 2u) {
        const Ptr<Object_088BC000_result> rig = pointer_cast<Object_088BC000_result>(object->f4.scale_object);
        const float z = rig->rig_z;
        const float x = rig->rig_x;
        const float z_squared = psp_mul(z, z);
        const float x_squared = psp_mul(x, x);
        radius = sqrt_or_zero(game, x_squared + z_squared);
    } else {
        radius = object->f4.scale_object->limit;
    }
    const float value = compute_clamped_rate(game, radius, a - g_speed_control_global_term, 0.75f, b);
    const u32 tag = record->action;
    const bool short_tag = tag - 3u < 2u;
    record->level = value;
    float threshold = a;
    if (!short_tag) {
        const u32 mode = record->fA5;
        if (mode - 2u >= 2u && mode != 9u && mode != 4u) {
            threshold = a + float_of(0x40B1C71Du);
        }
    }
    if (value != 0.0f || !(threshold < radius)) {
        threshold = record->level;
    } else {
        const Ptr<Object_088BB4B8_1> flags = object->settings;
        if (flags->f1 == 0u) {
            record->f2C = 1.0f;
        } else {
            record->f2C = compute_speed_control_input(game, object, a);
        }
        threshold = record->level;
    }
    if (!(threshold == 1.0f) && !(threshold == 0.0f)) record->timer = 12u;
}

} // namespace gt::game
