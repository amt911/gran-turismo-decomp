// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
#include "gt/types/088B.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

float own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    const float answer = call_address(game, target, arguments, floats).f0;
    return answer;
}

} // namespace

// --- the phase of a key timeline (a0 = self, a1, a2, a3 = holder, f12 = phase) ----------------------------------------
// 0x088BDA50: the period is self's virtual +0x14; a period <= 0 answers 0 in f0. The phase then wraps into [0, period]
// by repeated subtraction (or addition for a negative phase), the 2-word container 0x088C50B8(&keys, self, 6) is
// searched for the first key whose +0x14 float exceeds it (found = count when none does), and the key before that index
// (0x088C52A0, which walks back to a valid key) together with the one after it (0x088C5324, from that answer + 1 when
// that is >= count, minus count) are measured by 0x088BD8F8(key, a1, holder, a2, holder->[0x1360]): f0 is the smaller.
// Gate detail: "vfpu[0]: original 0xBDDDDCC1, decompiled 0xBDD38504". The earlier draft wrapped the second index the
// wrong way (the asm's movz subtracts when !(next < count)) and kept the larger answer (bc1fl branches on the false
// case, so the second answer only wins when it is not larger), which sent a different key pair to 0x088BD8F8.
GT_FUNCTION(0x088BDA50u, get_min_neighbor_key_value, Float, (Game &game, Ptr<Object_088B1C94> self, u32 first, Ptr<Object_088BA628> second, Ptr<Object_088BDA50_3> holder, float initial_phase)) {
    float phase = initial_phase;  // the delay slot of the first jalr
    GT_FRAME(0x40u);
    const float period = call_slot(game, self, 0x14u, {self}).f0;
    if (period <= 0.0f) {  // c.le.s $f0, 0 with bc1t
        return 0.0f;  // mov.s $f21, $f1 (the delay slot)
    }
    if (period < phase) {
        do {
            phase -= period;
        } while (period < phase);
    } else if (phase < 0.0f) {
        do {
            phase += period;
        } while (phase < 0.0f);
    }
    GT_LOCAL(Object_088C50B8, keys, 0u);
    func_088C50B8(game, &keys, self, 6u);
    const s32 count = static_cast<s32>(keys.count);
    s32 found = count;  // the blez on the count leaves a1 = count
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_088BDA50_key> key = func_088C50C4(game, pointer_cast<Object_088C50C4>(&keys), static_cast<u32>(index));
        if (phase < key->phase_threshold) {
            found = index;
            break;
        }
    }
    s32 before = found + count - 1;  // the key one before `found`, wrapped
    while (before >= count) before -= count;
    const s32 low = static_cast<s32>(skip_marked_records_backward(game, &keys.count, static_cast<u32>(before)));
    s32 next = low + 1;
    if (!(next < count)) next -= count;
    const u32 high = skip_marked_records_forward(game, &keys.count, static_cast<u32>(next));
    const Ptr<Object_088BDA50_holder_block> holder_block = holder->holder_block;
    const float step = holder_block->step;
    const u32 low_key = func_088C50C4(game, pointer_cast<Object_088C50C4>(&keys), static_cast<u32>(low));
    const float near_answer = own_call_float(game, 0x088BD8F8u, {low_key, first, holder, second}, {step});
    const u32 high_key = func_088C50C4(game, pointer_cast<Object_088C50C4>(&keys), high);
    const float far_answer = own_call_float(game, 0x088BD8F8u, {high_key, first, holder, second}, {step});
    return near_answer < far_answer ? near_answer : far_answer;
}

} // namespace gt::game
