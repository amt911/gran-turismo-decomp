// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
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
    if (data - 0x0Cu == &g_empty_string_sentinel) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the bgtz
    if (static_cast<s32>(references) <= 0) (void)String_free_block(game, data - 0x0Cu);
}

float unit_channel(s32 value) {
    if (value < 0) return 0.0f;
    if (value >= 0x100) return 255.0f / 255.0f;
    return static_cast<float>(value) / 255.0f;
}

} // namespace

// load_named_color_entries(a0 unused, mode = a1, holder = a2): `mode` other than 1 returns 1 at once. Otherwise the object at
// holder[0] (a null one is reported through gt_core_null_object_check(0x08CA230C) and then read anyway, as the original) answers
// its virtual slot 0x7C, a count that resize_vector_and_clear_tree is handed; a count of zero or less ends the function with that
// call's answer. For each index 0..count-1: slot 0x84 (sp+0x38, object, index) makes a counted pointer to a child, its
// slot 0x84 (sp+0x34, child, 0) a grandchild whose slot 0x0C (sp+0x3C, grandchild) makes the per-index object that is
// kept, the sp+0x34 temporary is released and slot 0x84 (sp+0x30, child, 1) plus slot 0x78 of that answer pick the way
// the per-index payload is filled:
//   - slot 0x78 answers 0: four channel reads (slot 0x84 at sp+0x2C/0x28/0x24/0x20 with indices 1..4, each object
//     answering slot 0x3C, scaled by 1/255) go to the frame at sp+0x90 and, with a -1 word at sp+0xA0,
//     register_named_entry(index, sp+0x3C, sp+0x90) stores them;
//   - otherwise a 4 x 0x20-byte block is built (gt_libc_memalign(0x10, 0x80) filled by fill_32byte_vec4_records with the value at
//     sp+0x50 = four 1.0 floats and -1) and for each of the four indices 1..4 a grandchild (slot 0x84 at sp+0x40,
//     sp+0x4, sp+0x8, sp+0xC) is asked: slot 0x78 zero copies the sp+0x70 structure built by construct_from_key from the
//     sp+0x18 temporary (its +0x10 word comes from sp+0x80) into the element with Vector4_assign, otherwise the four
//     slot-0x3C channel values are scaled into the element's floats; the temporary at sp+0x40 is released each time.
//     Then register_named_entries_2(index, sp+0x3C, sp+0x90), func_08BE5888(begin, end, sp+1) and gt_libc_free(begin) end it.
// Each index ends with the release of the sp+0x3C object and gt_core_holder_destroy(sp+0x38); v0 = a2 when the count is used up.
// Branches the compared routes may not take (checked against the asm by hand): the null reports, the count == 0 exit
// and the slot-0x78-zero payload branch.
GT_FUNCTION(0x08964B48u, load_named_color_entries, Word, (Game &game, u32, u32 mode, Ptr<Object_08964B48_2> holder)) {
    GT_FRAME(0x100u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_40, 0x40u);
    GT_LOCAL(float, local_90, 0x90u);
    GT_LOCAL(float, local_94, 0x94u);
    GT_LOCAL(float, local_98, 0x98u);
    put(game, frame.at(0xB0u), holder);  // the delay slot of the mode test
    if (mode != 1u) {
        return 1u;
    }
    const auto report = [&]() { (void)gt_core_null_object_check(game); };
    u32 object = holder->f0;
    if (object == 0u) report();
    const u32 count = own_call_virtual(game, object, 0x7Cu, {object});
    const Ptr<Object_08B5F174> prepared = resize_vector_and_clear_tree(game, count);
    if (static_cast<s32>(count) <= 0) {
        return prepared;
    }
    GT_LOCAL(u32, kept, 0x3Cu);   // sp + 0x3C: the per-index object
    const u32 shaped = frame.at(0x70u); // sp + 0x70: the structure construct_from_key fills
    // One channel: a counted pointer at sp+`slot` to child `index`, whose slot 0x3C is scaled and stored at `dest`
    // (the store sits in the release's delay slot).
    const auto channel = [&](u32 slot, u32 index_of_child, Ptr<float> dest) {
        u32 child = local_38;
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
        (void)own_call_virtual(game, object, 0x84u, {address_of(local_38), object, index});
        u32 child = local_38;
        if (child == 0u) report();
        (void)own_call_virtual(game, child, 0x84u, {address_of(local_34), child, 0u});
        child = local_34;
        if (child == 0u) report();
        (void)own_call_virtual(game, child, 0x0Cu, {address_of(kept), child});
        gt_core_holder_destroy(game, &local_34);
        child = local_38;
        if (child == 0u) report();
        (void)own_call_virtual(game, child, 0x84u, {address_of(local_30), child, 1u});
        child = local_30;
        if (child == 0u) report();
        const u32 present = own_call_virtual(game, child, 0x78u, {child});
        gt_core_holder_destroy(game, &local_30);
        if (present == 0u) {
            put(game, frame.at(0xA0u), 0xFFFFFFFFu);
            put_float(game, frame.at(0x9Cu), 1.0f);
            local_98 = 1.0f;
            local_94 = 1.0f;
            local_90 = 1.0f;
            channel(0x2Cu, 1u, &local_90);
            channel(0x28u, 2u, &local_94);
            channel(0x24u, 3u, &local_98);
            channel(0x20u, 4u, frame.at(0x9Cu));
            register_named_entry(game, index, &kept, pointer_cast<Object_089FAFD4_2>(&local_90));
        } else {
            bits(local_90) = 0u;
            u32 step = 0u;    // s3
            u32 offset = 0u;  // s2, the element's byte offset in the block
            bits(local_94) = 0u;
            const Ptr<Object_08BE6028> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x80u));
            bits(local_98) = block + 0x80u;
            bits(local_90) = block;
            bits(local_94) = block;
            put(game, frame.at(0x60u), 0xFFFFFFFFu);
            put_float(game, frame.at(0x5Cu), 1.0f);
            put_float(game, frame.at(0x58u), 1.0f);
            put_float(game, frame.at(0x54u), 1.0f);
            put_float(game, frame.at(0x50u), 1.0f);  // the delay slot of fill_32byte_vec4_records reads this structure
            fill_32byte_vec4_records(game, block, 4u, frame.at(0x50u));
            bits(local_94) = bits(local_90) + 0x80u;
            // The same channel read, one element of the block: child = sp+0x40's object.
            const auto element_channel = [&](u32 slot, u32 index_of_child, Ptr<float> dest) {
                u32 grand = local_40;
                if (grand == 0u) report();
                (void)own_call_virtual(game, grand, 0x84u, {frame.at(slot), grand, index_of_child});
                grand = word(game, frame.at(slot));
                if (grand == 0u) report();
                const u32 value = own_call_virtual(game, grand, 0x3Cu, {grand});
                *dest = unit_channel(static_cast<s32>(value));
                gt_core_holder_destroy(game, frame.at(slot));
            };
            for (;;) {
                u32 grand = local_38;
                if (grand == 0u) report();
                ++step;
                (void)own_call_virtual(game, grand, 0x84u, {address_of(local_40), grand, step});
                u32 element = local_40;
                if (element == 0u) report();
                (void)own_call_virtual(game, element, 0x84u, {address_of(local_1C), element, 0u});
                u32 leaf = local_1C;
                if (leaf == 0u) report();
                const u32 present_element = own_call_virtual(game, leaf, 0x78u, {leaf});
                gt_core_holder_destroy(game, &local_1C);
                const Ptr<Object_08A0B050> base = offset + bits(local_90);
                element = local_40;
                if (present_element == 0u) {
                    if (element == 0u) report();
                    (void)own_call_virtual(game, element, 0x84u, {address_of(local_14), element, 0u});
                    leaf = local_14;
                    if (leaf == 0u) report();
                    (void)own_call_virtual(game, leaf, 0x0Cu, {address_of(local_18), leaf});
                    construct_from_key(game, shaped, address_of(local_18));
                    if (base != shaped) {
                        Vector4_assign(game, base, shaped);
                        base->color_index = word(game, frame.at(0x80u));
                    }
                    release_cell(game, local_18, frame.at(2u));
                    gt_core_holder_destroy(game, &local_14);
                } else {
                    element_channel(0x10u, 0u, address_of(base->red));
                    element_channel(0x0Cu, 1u, address_of(base->green));
                    element_channel(0x08u, 2u, address_of(base->blue));
                    element_channel(0x04u, 3u, address_of(base->alpha));
                }
                gt_core_holder_destroy(game, &local_40);
                if (step == 4u) break;
                offset += 0x20u;  // the delay slot of the loop's bne
            }
            register_named_entries_2(game, index, &kept, address_of(local_90));
            func_08BE5888(game, bits(local_90), bits(local_94));
            const u32 spare = bits(local_90);
            if (spare != 0u) (void)gt_libc_free(game, spare);
        }
        release_cell(game, kept, frame.at(0u));
        gt_core_holder_destroy(game, &local_38);
        ++index;
        if (index == count) break;
    }
    return holder;  // the delay slot of the loop's bne
}

} // namespace gt::game
