// Functions from 08850000 on, in address order.
#include "gt/types/0885.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x0885017C (a0 = output): resolves an object, copies its +0x248..+0x254 block into a 0x10-byte allocation, hands
// it to 0x08A52AB8, then bumps the global counter at 0x08CE2CEC and returns its new value.
GT_FUNCTION(0x0885017Cu, adhoc_init_04B808_getSettingInfoSteer, Word, (Game &game, u32 out, Ptr<Object_0881BF5C_2> a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    // The asm reaches this jal with $a1 still the incoming value (nothing writes it first), so pass it on explicitly.
    func_088547C4(game, sp + 4u, a1);
    const Ptr<Object_0881B068> object = word(game, sp + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5D0C> first = func_08854678(game, object);
    gt_core_holder_destroy(game, sp + 4u);
    const Ptr<Object_0885017C_second> second = func_088A5D0C(game, first);
    const Ptr<Object_0885017C_block> block = func_08B2B5E0(game, 0x10u);
    // All four words are read before any is written (the allocation may overlap the source).
    const u32 word3 = second->f254;
    const u32 word1 = second->f24C;
    const u32 word2 = second->f250;
    const u32 word0 = second->f248;
    block->f4 = word1;
    block->fC = word3;
    block->f0 = word0;
    block->f8 = word2;
    func_08A52AB8(game, sp, word(game, 0x08CE2CFCu), pointer_cast<u8>(block), 0xFFFFFFFFu, 0x0884F734u, 0u);
    if (out != sp) gt_core_holder_reset(game, out, word(game, sp));
    gt_core_holder_destroy(game, sp);
    const u32 counter = word(game, 0x08CE2CECu) + 1u;
    put(game, 0x08CE2CECu, counter);
    return counter;
}

// 0x08850684 (a0 = a result slot): 0x088547C4(frame) fills a handle (null asserts with 0x08C9D3BC); 0x08854678(handle) and
// 0x088A6C68 give a value that 0x08B2B5E0 maps; 0x088A748C(object, mapped, value) and 0x08A44D9C(frame + 4, mapped, value, 1)
// build a frame string that is copied into the slot (unless it is the slot) and released.
GT_FUNCTION(0x08850684u, adhoc_init_04B808_getSettingData, Word, (Game &game, u32 slot, Ptr<Object_0881BF5C_2> a1)) {
    Frame frame(game, 0x30u);
    func_088547C4(game, frame.at(0), a1);
    const Ptr<Object_0881B068> handle = word(game, frame.at(0));
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A748C> object = func_08854678(game, handle);
    gt_core_holder_destroy(game, frame.at(0));
    const u32 value = func_088A6C68(game);
    const Ptr<Object_088A748C_1> mapped = func_08B2B5E0(game, value);
    func_088A748C(game, object, mapped);
    func_08A44D9C(game, frame.at(4), pointer_cast<Object_0880D054_2>(mapped), value, 1u);
    if (slot != frame.at(4)) gt_core_holder_reset(game, slot, word(game, frame.at(4)));
    return gt_core_holder_destroy(game, frame.at(4));
}

// Script builtin: builds the engine data table of the car in `self_ref` into `result`. argv: use raw maxima (bool), two limits used
// when it is false, two divisors (stored as reciprocals). Entries 0 and 1 are curves, entries 2..7 are float objects.
GT_FUNCTION(0x08850C74u, adhoc_init_04B808_buildEngineData, Word, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self_ref, u32 argc, u32 argv)) {
    Frame frame(game, 0x160u);
    const s32 given = static_cast<s32>(argc);
    const auto method = [&game, argv](u32 offset, u32 slot) {
        const Ptr<Object_08850C74_object> object = word(game, argv + offset);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = object->f0;
        const u32 target = word(game, table + slot);
        high_word_before(game, table);
        return call_pointer(game, target, {object});
    };

    bool raw = true;
    if (given > 0) raw = method(0u, 0x3Cu).v0 != 0u;
    float limit_a = 1000.0f;
    if (given > 1) limit_a = method(4u, 0x54u).f0;
    float limit_b = 200.0f;
    if (given > 2) limit_b = method(8u, 0x54u).f0;
    float divisor_a = 1.0f;
    if (given > 3) {
        divisor_a = method(0xCu, 0x54u).f0;
        if (divisor_a != 0.0f) divisor_a = 1.0f / divisor_a;
    }
    float divisor_b = 1.0f;
    if (given > 4) {
        divisor_b = method(0x10u, 0x54u).f0;
        if (divisor_b != 0.0f) divisor_b = 1.0f / divisor_b;
    }

    const u32 cast_ref = frame.at(0x20u);
    func_088547C4(game, cast_ref, self_ref);
    const Ptr<Object_0881B068> self = word(game, cast_ref);
    if (self == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5AF4> record = func_08854678(game, self);
    gt_core_holder_destroy(game, cast_ref);
    const u32 curve = frame.at(0x28u);
    func_088A5AF4(game, record, curve);
    const u32 table_ref = frame.at(0x24u);
    func_08A98C1C(game, table_ref, 8u);
    const u32 samples = frame.at(0x38u);
    const u32 last_sample = frame.at(0x34u);
    const u32 count = u16_at(game, frame.at(0x36u));
    const s32 points = static_cast<s32>(count);

    // Curve 0 (torque values at +0x68, first maximum) and curve 1 (values at +0xC8, second maximum).
    float peak_a = 0.0f;
    float peak_b = 0.0f;
    for (u32 pass = 0u; pass < 2u; ++pass) {
        const Ptr<Object_08850C74_buffer> buffer = func_08B2B5E0(game, 0x804u);
        buffer->f0 = count;
        float top = float_at(game, curve + 4u * pass);
        const float limit = pass == 0u ? limit_a : limit_b;
        if (!raw && !(limit < top)) top = limit;
        const float scale = psp_mul(pass == 0u ? divisor_a : divisor_b, top);
        const u32 values = frame.at(pass == 0u ? 0x68u : 0xC8u);
        float best_x = 0.0f;
        float best_y = 0.0f;
        for (s32 index = 0; index < points; ++index) {
            const u32 at = static_cast<u32>(index);
            const s32 first = s16_at(game, samples);
            const s32 sample = s16_at(game, samples + 2u * at);
            const s32 last = static_cast<s32>(u16_at(game, last_sample));
            const float x = static_cast<float>(sample - first) / static_cast<float>(last - first);
            buffer->f4[at].f0 = x;
            const float y = float_at(game, values + 4u * at) / scale;
            buffer->f4[at].f4 = y;
            if (best_y < y) {
                best_x = x;
                best_y = y;
            }
        }
        (pass == 0u ? peak_a : peak_b) = best_x;
        const u32 buffer_ref = frame.at(pass == 0u ? 0x1Cu : 0x18u);
        const u32 slot = word(game, word(game, table_ref) + 0x14u) + 4u * pass;
        func_08A44D9C(game, buffer_ref, pointer_cast<Object_0880D054_2>(buffer), 0x804u, 1u);
        if (slot != buffer_ref) gt_core_holder_reset(game, slot, word(game, buffer_ref));
        gt_core_holder_destroy(game, buffer_ref);
    }

    for (u32 index = 0u; index < 6u; ++index) {
        float value = 0.0f;
        switch (index) {
        case 0u: value = float_at(game, curve); break;
        case 1u: value = float_at(game, curve + 4u); break;
        case 2u: break;
        case 3u: value = static_cast<float>(u16_at(game, last_sample)); break;
        case 4u: value = peak_a; break;
        default: value = peak_b; break;
        }
        const u32 slot = word(game, word(game, table_ref) + 0x14u) + 8u + 4u * index;
        if (index == 2u && points > 0) value = static_cast<float>(s16_at(game, samples));
        const u32 value_ref = frame.at(0x14u - 4u * index);
        adhoc_new_float_object(game, value_ref, value);
        if (slot != value_ref) gt_core_holder_reset(game, slot, word(game, value_ref));
        gt_core_holder_destroy(game, value_ref);
    }
    if (result != table_ref) gt_core_holder_reset(game, result, word(game, table_ref));
    return gt_core_holder_destroy(game, table_ref);
}

// 0x088512FC: the conversion 0x088A5AE4 answers a float in $f0, put in $f12 for func_08A87EEC(frame+0).
GT_FUNCTION(0x088512FCu, adhoc_init_04B808_getGTPerformanceIndex, Word, (Game &game, u32 destination, Ptr<Object_0881BF5C_2> a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_088547C4(game, temporary, a1);
    const Ptr<Object_0881B068> object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 found = func_08854678(game, object);
    gt_core_holder_destroy(game, temporary);
    const float value = CarParameter_pp(game, found);
    adhoc_new_float_object(game, frame.at(0u), value);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08851420u, adhoc_init_04B808_getGearRatioInfo, Word, (Game &game, u32 result, Ptr<Object_0881BF5C_2> self_ref)) {
    Frame frame(game, 0xB0u);
    const u32 record_ref = frame.at(0x10u);
    func_088547C4(game, record_ref, self_ref);
    u32 record = word(game, record_ref);
    if (record == 0u) (void)gt_core_null_object_check(game);
    record = func_08854678(game, record);
    gt_core_holder_destroy(game, record_ref);
    func_088A5C18(game, record, frame.at(0x24u));
    const u32 first = frame.at(0x14u);
    const u32 second = frame.at(0x18u);
    const u32 third = frame.at(0x1Cu);
    func_08A98C1C(game, first, 0xCu);
    func_08A98C1C(game, second, 0xCu);
    func_08A98C1C(game, third, 0xCu);
    for (u32 index = 0u; index != 12u; ++index) {
        const u32 offset = index * 4u;
        {
            u32 temp = frame.at(0xCu);
            s32 value = s16_at(game, frame.at(0x28u + index * 2u));
            const Ptr<Object_08851420_array> array = word(game, first);
            const u32 storage = array->f14;
            adhoc_new_integer_object(game, temp, static_cast<u32>(value));
            const u32 element = storage + offset;
            if (element != temp) (void)gt_core_holder_reset(game, element, word(game, temp));
            gt_core_holder_destroy(game, temp);
        }
        {
            u32 temp = frame.at(8u);
            s32 value = s16_at(game, frame.at(0x40u + index * 2u));
            const Ptr<Object_08851420_array_v2> array = word(game, second);
            const u32 storage = array->f14;
            adhoc_new_integer_object(game, temp, static_cast<u32>(value));
            const u32 element = storage + offset;
            if (element != temp) (void)gt_core_holder_reset(game, element, word(game, temp));
            gt_core_holder_destroy(game, temp);
        }
        {
            u32 temp = frame.at(4u);
            s32 value = s16_at(game, frame.at(0x58u + index * 2u));
            const Ptr<Object_08851420_array_v3> array = word(game, third);
            const u32 storage = array->f14;
            adhoc_new_integer_object(game, temp, static_cast<u32>(value));
            const u32 element = storage + offset;
            if (element != temp) (void)gt_core_holder_reset(game, element, word(game, temp));
            gt_core_holder_destroy(game, temp);
        }
    }
    const u32 outer = frame.at(0x20u);
    func_08A98C1C(game, outer, 4u);
    {
        const Ptr<Object_08851420_array_v4> array = word(game, outer);
        const u32 slot = array->f14;
        adhoc_new_integer_object(game, frame.at(0u), word(game, frame.at(0x24u)));
        if (slot != frame.at(0u)) (void)gt_core_holder_reset(game, slot, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    }
    const u32 members[3] = {first, second, third};
    for (u32 k = 0u; k != 3u; ++k) {
        const u32 slot = word(game, word(game, outer) + 0x14u) + 4u * (k + 1u);
        if (slot != members[k]) (void)gt_core_holder_reset(game, slot, word(game, members[k]));
    }
    if (result != outer) (void)gt_core_holder_reset(game, result, word(game, outer));
    gt_core_holder_destroy(game, outer);
    gt_core_holder_destroy(game, third);
    gt_core_holder_destroy(game, second);
    return gt_core_holder_destroy(game, first);
}

// 0x08852AAC: the byte accessor of field 0x127, written out rather than through attribute_accessor(). The asm's
// `lw $a1, 0($sp)` at 0x08852B84 sits in the delay slot of the `beq` at 0x08852B80, so a1 = the temporary text holds on
// both paths: the final release at 0x08852B94 is called with it when the assignment is skipped. The shared helper does
// not model that a1, so this function keeps it explicitly.
GT_FUNCTION(0x08852AACu, func_08852AAC, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_08852AAC_3> holder)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_08852AAC_object> object = CarParameter_selected_block_address(game, container);
        const Ptr<Object_08852AAC_subject> subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, subject->f0->f3C, {subject}).v0;
        object->f127 = static_cast<u8>(value);
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_08852AAC_object_v2> object = func_088A65E8(game, container);
    const u32 value = object->f127;
    adhoc_new_integer_object(game, frame.at(0u), value);
    const u32 temporary = word(game, frame.at(0u));
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08852BB0: the byte accessor of field 0x128, written out rather than through attribute_accessor(). The asm's
// `lw $a1, 0($sp)` at 0x08852C88 sits in the delay slot of the `beq` at 0x08852C84, so a1 = the temporary text holds on
// both paths: the final release at 0x08852C94 is called with it when the assignment is skipped. The shared helper does
// not model that a1, so this function keeps it explicitly.
GT_FUNCTION(0x08852BB0u, func_08852BB0, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_08852BB0_3> holder)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_08852BB0_object> object = CarParameter_selected_block_address(game, container);
        const Ptr<Object_08852BB0_subject> subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, subject->f0->f3C, {subject}).v0;
        object->f128 = static_cast<u8>(value);
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_08852BB0_object_v2> object = func_088A65E8(game, container);
    const u32 value = object->f128;
    adhoc_new_integer_object(game, frame.at(0u), value);
    const u32 temporary = word(game, frame.at(0u));
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// The byte accessor of field +0x129, with the registers carried from call to call.
GT_FUNCTION(0x08852CB4u, func_08852CB4, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_08852CB4_3> holder)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_08852CB4_object> object = CarParameter_selected_block_address(game, container);
        const Ptr<Object_08852CB4_subject> subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08852CB4_table> table = subject->f0;
        const u32 target = table->f3C;
        const u32 value = call_pointer(game, target, {subject}).v0; result = value;
        object->f129 = static_cast<u8>(value);
        return result;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_08852CB4_object_v2> object = func_088A65E8(game, container);
    const u32 value = object->f129;
    adhoc_new_integer_object(game, frame.at(0u), value);
    const u32 temporary = word(game, frame.at(0u));
     // loaded in the branch's delay slot: set on both paths
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08852EBC: the same accessor as attribute_accessor, with the read path's delay slot kept. The asm loads
// $a1 = [frame + 0] (the temporary) before `beq $s1, $sp`, so $a1 is that word at the final release (0x08A5B9EC)
// whichever way the branch goes; it is set on the context here before the branch for the same reason.
GT_FUNCTION(0x08852EBCu, func_08852EBC, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_08852EBC_3> holder)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_08852EBC_object> object = CarParameter_selected_block_address(game, container);
        const Ptr<Object_08852EBC_subject> subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, subject->f0->f3C, {subject}).v0;
        object->f108 = static_cast<u16>(value);
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_08852EBC_object_v2> object = func_088A65E8(game, container);
    const u32 value = object->f108;
    adhoc_new_integer_object(game, frame.at(0u), value);
    const u32 temporary = word(game, frame.at(0u));
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
