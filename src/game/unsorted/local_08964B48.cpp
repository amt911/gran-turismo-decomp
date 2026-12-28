// Functions that share the helpers of this file.
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_virtual(Game &game, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_virtual(game, object, offset, arguments).v0;
}

void release_cell(Game &game, u32 data, u32 flag) {
      // the delay slot of the beq
    if (data - 0x0Cu == 0x08D74FD0u) return;
    const u32 references = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the bgtz
    if (static_cast<s32>(references) <= 0) (void)func_08B8542C(game, data - 0x0Cu);
}

float unit_channel(s32 value) {
    if (value < 0) return 0.0f;
    if (value >= 0x100) return 255.0f / 255.0f;
    return static_cast<float>(value) / 255.0f;
}

} // namespace

// func_08964B48(a0 unused, mode = a1, holder = a2): `mode` other than 1 returns 1 at once. Otherwise the object at
// holder[0] (a null one is reported through func_08A5BB7C(0x08CA230C) and then read anyway, as the original) answers
// its virtual slot 0x7C, a count that func_089FB3A4 is handed; a count of zero or less ends the function with that
// call's answer. For each index 0..count-1: slot 0x84 (sp+0x38, object, index) makes a counted pointer to a child, its
// slot 0x84 (sp+0x34, child, 0) a grandchild whose slot 0x0C (sp+0x3C, grandchild) makes the per-index object that is
// kept, the sp+0x34 temporary is released and slot 0x84 (sp+0x30, child, 1) plus slot 0x78 of that answer pick the way
// the per-index payload is filled:
//   - slot 0x78 answers 0: four channel reads (slot 0x84 at sp+0x2C/0x28/0x24/0x20 with indices 1..4, each object
//     answering slot 0x3C, scaled by 1/255) go to the frame at sp+0x90 and, with a -1 word at sp+0xA0,
//     func_089FAFD4(index, sp+0x3C, sp+0x90) stores them;
//   - otherwise a 4 x 0x20-byte block is built (func_08B35840(0x10, 0x80) filled by func_08BE6028 with the value at
//     sp+0x50 = four 1.0 floats and -1) and for each of the four indices 1..4 a grandchild (slot 0x84 at sp+0x40,
//     sp+0x4, sp+0x8, sp+0xC) is asked: slot 0x78 zero copies the sp+0x70 structure built by func_08A0B0CC from the
//     sp+0x18 temporary (its +0x10 word comes from sp+0x80) into the element with func_089641C4, otherwise the four
//     slot-0x3C channel values are scaled into the element's floats; the temporary at sp+0x40 is released each time.
//     Then func_089FB48C(index, sp+0x3C, sp+0x90), func_08BE5888(begin, end, sp+1) and func_08B35254(begin) end it.
// Each index ends with the release of the sp+0x3C object and func_08A5B9EC(sp+0x38); v0 = a2 when the count is used up.
// Branches the compared routes may not take (checked against the asm by hand): the null reports, the count == 0 exit
// and the slot-0x78-zero payload branch.
GT_FUNCTION(0x08964B48u, func_08964B48, Word, (Game &game, u32, u32 mode, Ptr<Object_08964B48_2> holder)) {
    Frame frame(game, 0x100u);
    put(game, frame.at(0xB0u), holder);  // the delay slot of the mode test
    if (mode != 1u) {
        return 1u;
    }
    const auto report = [&]() { (void)gt_core_null_object_check(game); };
    u32 object = holder->f0;
    if (object == 0u) report();
    const u32 count = own_call_virtual(game, object, 0x7Cu, {object});
    const Ptr<Object_08B5F174> prepared = func_089FB3A4(game, count);
    if (static_cast<s32>(count) <= 0) {
        return prepared;
    }
    const u32 kept = frame.at(0x3Cu);   // sp + 0x3C: the per-index object
    const u32 shaped = frame.at(0x70u); // sp + 0x70: the structure func_08A0B0CC fills
    // One channel: a counted pointer at sp+`slot` to child `index`, whose slot 0x3C is scaled and stored at `dest`
    // (the store sits in the release's delay slot).
    const auto channel = [&](u32 slot, u32 index_of_child, Ptr<float> dest) {
        u32 child = word(game, frame.at(0x38u));
        if (child == 0u) report();
        (void)own_call_virtual(game, child, 0x84u, {frame.at(slot), child, index_of_child});
        child = word(game, frame.at(slot));
        if (child == 0u) report();
        const u32 value = own_call_virtual(game, child, 0x3Cu, {child});
        *dest = unit_channel(static_cast<s32>(value));
        gt_core_holder_destroy(game, frame.at(slot));
    };
    u32 index = 0u;
    for (;;) {
        object = holder->f0;
        if (object == 0u) report();
        (void)own_call_virtual(game, object, 0x84u, {frame.at(0x38u), object, index});
        u32 child = word(game, frame.at(0x38u));
        if (child == 0u) report();
        (void)own_call_virtual(game, child, 0x84u, {frame.at(0x34u), child, 0u});
        child = word(game, frame.at(0x34u));
        if (child == 0u) report();
        (void)own_call_virtual(game, child, 0x0Cu, {kept, child});
        gt_core_holder_destroy(game, frame.at(0x34u));
        child = word(game, frame.at(0x38u));
        if (child == 0u) report();
        (void)own_call_virtual(game, child, 0x84u, {frame.at(0x30u), child, 1u});
        child = word(game, frame.at(0x30u));
        if (child == 0u) report();
        const u32 present = own_call_virtual(game, child, 0x78u, {child});
        gt_core_holder_destroy(game, frame.at(0x30u));
        if (present == 0u) {
            put(game, frame.at(0xA0u), 0xFFFFFFFFu);
            put_float(game, frame.at(0x9Cu), 1.0f);
            put_float(game, frame.at(0x98u), 1.0f);
            put_float(game, frame.at(0x94u), 1.0f);
            put_float(game, frame.at(0x90u), 1.0f);
            channel(0x2Cu, 1u, frame.at(0x90u));
            channel(0x28u, 2u, frame.at(0x94u));
            channel(0x24u, 3u, frame.at(0x98u));
            channel(0x20u, 4u, frame.at(0x9Cu));
            func_089FAFD4(game, index, kept, frame.at(0x90u));
        } else {
            put(game, frame.at(0x90u), 0u);
            u32 step = 0u;    // s3
            u32 offset = 0u;  // s2, the element's byte offset in the block
            put(game, frame.at(0x94u), 0u);
            const Ptr<Object_08BE6028> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x80u));
            put(game, frame.at(0x98u), block + 0x80u);
            put(game, frame.at(0x90u), block);
            put(game, frame.at(0x94u), block);
            put(game, frame.at(0x60u), 0xFFFFFFFFu);
            put_float(game, frame.at(0x5Cu), 1.0f);
            put_float(game, frame.at(0x58u), 1.0f);
            put_float(game, frame.at(0x54u), 1.0f);
            put_float(game, frame.at(0x50u), 1.0f);  // the delay slot of func_08BE6028 reads this structure
            func_08BE6028(game, block, 4u, frame.at(0x50u));
            put(game, frame.at(0x94u), word(game, frame.at(0x90u)) + 0x80u);
            // The same channel read, one element of the block: child = sp+0x40's object.
            const auto element_channel = [&](u32 slot, u32 index_of_child, Ptr<float> dest) {
                u32 grand = word(game, frame.at(0x40u));
                if (grand == 0u) report();
                (void)own_call_virtual(game, grand, 0x84u, {frame.at(slot), grand, index_of_child});
                grand = word(game, frame.at(slot));
                if (grand == 0u) report();
                const u32 value = own_call_virtual(game, grand, 0x3Cu, {grand});
                *dest = unit_channel(static_cast<s32>(value));
                gt_core_holder_destroy(game, frame.at(slot));
            };
            for (;;) {
                u32 grand = word(game, frame.at(0x38u));
                if (grand == 0u) report();
                ++step;
                (void)own_call_virtual(game, grand, 0x84u, {frame.at(0x40u), grand, step});
                u32 element = word(game, frame.at(0x40u));
                if (element == 0u) report();
                (void)own_call_virtual(game, element, 0x84u, {frame.at(0x1Cu), element, 0u});
                u32 leaf = word(game, frame.at(0x1Cu));
                if (leaf == 0u) report();
                const u32 present_element = own_call_virtual(game, leaf, 0x78u, {leaf});
                gt_core_holder_destroy(game, frame.at(0x1Cu));
                const Ptr<Object_08A0B050> base = offset + word(game, frame.at(0x90u));
                element = word(game, frame.at(0x40u));
                if (present_element == 0u) {
                    if (element == 0u) report();
                    (void)own_call_virtual(game, element, 0x84u, {frame.at(0x14u), element, 0u});
                    leaf = word(game, frame.at(0x14u));
                    if (leaf == 0u) report();
                    (void)own_call_virtual(game, leaf, 0x0Cu, {frame.at(0x18u), leaf});
                    func_08A0B0CC(game, shaped, frame.at(0x18u));
                    if (base != shaped) {
                        func_089641C4(game, base, shaped);
                        base->f10 = word(game, frame.at(0x80u));
                    }
                    release_cell(game, word(game, frame.at(0x18u)), frame.at(2u));
                    gt_core_holder_destroy(game, frame.at(0x14u));
                } else {
                    element_channel(0x10u, 0u, address_of(base->f0));
                    element_channel(0x0Cu, 1u, address_of(base->f4));
                    element_channel(0x08u, 2u, address_of(base->f8));
                    element_channel(0x04u, 3u, address_of(base->fC));
                }
                gt_core_holder_destroy(game, frame.at(0x40u));
                if (step == 4u) break;
                offset += 0x20u;  // the delay slot of the loop's bne
            }
            func_089FB48C(game, index, kept, frame.at(0x90u));
            func_08BE5888(game, word(game, frame.at(0x90u)), word(game, frame.at(0x94u)));
            const u32 spare = word(game, frame.at(0x90u));
            if (spare != 0u) (void)gt_libc_free(game, spare);
        }
        release_cell(game, word(game, kept), frame.at(0u));
        gt_core_holder_destroy(game, frame.at(0x38u));
        ++index;
        if (index == count) break;
    }
    return holder;  // the delay slot of the loop's bne
}

} // namespace gt::game
