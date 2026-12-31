// Structured rewrites of functions from 08917B60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Prepares the object through 0x08917888 / 0x08917898 / 0x089178A0, asks its virtual +0x24 for a second argument, and looks the
// given argument up with 0x088DA5F4; when the result has byte +0xB set it tail-calls 0x08917AB0(object).
GT_FUNCTION(0x08917B60u, update_scene_for_online_race, Void, (Game &game, Ptr<Object_0888E77C_2> object, Ptr<Object_08865F04_2> given_argument)) {
    bool tail = false;
    {
        GT_FRAME(0x10u);
        if (func_08917888(game, object) != 1u) {
            if (func_08917898(game, object) != 1u) {
                if (static_cast<s32>(call_virtual(game, object, 0x24u, {object, 0u}).v0) < 0) return;
                func_089178A0(game, object);
                const u32 second = call_virtual(game, object, 0x24u, {object, 0u}).v0;
                const Ptr<Object_08917B60_found> found = find_selected_object_in_range(game, given_argument, second);
                if (found != 0u) {
                    const u32 found_flag = found->found_flag;
                    tail = found_flag != 0u;
                }
            }
        }
    }
    if (tail) func_08917AB0(game, object);
}

// Chooses a mode (a1) and a value (online) for the object from its kind (0x08917888/90/98), the index and the low byte of the flag,
// then tail-calls 0x08917ECC(object, mode, value).
GT_FUNCTION(0x08918170u, apply_mode_for_index, Void, (Game &game, Ptr<Object_0888E77C_2> self, u32 index, u32 online)) {
    const u32 flag = online & 0xFFu;
    u32 mode = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        if (func_08917888(game, self) != 0u) {
            if (index >= 0xFu) {
                mode = 3u;
                value = 0xFFFFFFFFu;
            } else {
                const u32 bit = 1u << index;
                if ((bit & 0x6485u) != 0u) {
                    mode = 0xBu;
                    value = 0u;
                } else if ((bit & 0xB72u) != 0u) {
                    mode = 0xBu;
                    value = 1u;
                } else {
                    mode = 3u;
                    value = 0xFFFFFFFFu;
                }
            }
        } else if (func_08917890(game, self) != 0u) {
            mode = 0xCu;
            value = 0xFFFFFFFFu;
        } else if (func_08917898(game, self) != 0u) {
            if (flag != 0u) return;
            mode = 3u;
            value = 0xFFFFFFFFu;
        } else {
            mode = flag == 0u ? 0xBu : 0u;
            value = flag == 0u ? 0u : 0xFFFFFFFFu;
            if (index < 0xDu) {
                const u32 bit = 1u << index;
                if ((bit & 0x25Au) != 0u) {
                    mode = 5u;
                    value = 0xFFFFFFFFu;
                } else if ((bit & 0x1924u) != 0u) {
                    mode = 0u;
                    value = 0xFFFFFFFFu;
                }
            }
        }
    }
    func_08917ECC(game, self, mode, value);
}

// Updates the result from X (level +0x218, index +0x224, record table 0x08CF225C + index*72) and Y (+0x5C8): scales the level by
// 1/660, reports a negative index, bumps +0x21C / calls 0x089281E4 when the level is high, caps the scale at 1, copies the
// 72-byte record into the frame and calls 0x0891E2A8(result, X, frame); returns the result.
GT_FUNCTION(0x0891E93Cu, advance_timed_row_pose, Void, (Game &game, Ptr<float> result, Ptr<Object_0891C6A0> x, Ptr<Object_08865F04_2> y)) {
    Frame frame(game, 0x70u);
    float scale = x->elapsed_time / 660.0f;
    if (signed_of(x->mode_index) < 0) {
        const u32 answer = step_random_state(game, &g_08CF28A8);
        convert_bits_to_unit_float(game, answer);
        x->mode_index = 0u;
    }
    float level = x->elapsed_time;
    if (!(level < 30.0f)) {
        if (is_entry_flag_set_2(game, y->observer) != 0u) x->f22C = 1u;
        level = x->elapsed_time;
    }
    const bool flagged = !(level < 180.0f) && x->f22C != 0u;
    if (flagged || 660.0f <= level) {
        const u32 next = x->phase_index + 1u;
        const Ptr<Object_0891FC34_3> target = x->target;
        x->f220 = 0u;
        x->phase_index = next;
        set_mode_and_apply(game, target, 3u);
    }
    if (1.0f < scale) scale = 1.0f;
    const Ptr<u32> record = &g_timed_row_pose_table + x->mode_index * 72u;
    for (u32 i = 0u; i < 18u; ++i) put(game, frame.at(i * 4u), record[i]);
    interpolate_row_by_kind(game, result, x, frame.at(0u), scale);
}

// Applies the bit copy described by the header byte at a1 (top two bits = kind, low six = mask) to the object a0
// (count at word(word(a0 + 4) + 0xC)) and the destination a2: kind 1 copies a1+1, kinds 0 and 2 copy from
// word(a0 + 0x20) + mask * count through 0x08B79A88, and kind 2 then patches the bytes flagged in the bitmap at a1+1.
GT_FUNCTION(0x08938808u, decode_row_by_header, Void, (Game &game, Ptr<Object_089382B0> object, Ptr<Object_08938808_1> header, Ptr<Object_0880D054_2> dst)) {
    const Ptr<u8> bitmap = address_of(header->bitmap);
    const u32 kind = u32(header->kind) >> 6;
    const u32 mask = header->kind & 0x3Fu;
    const u32 count = object->f4->data_size;
    if (kind == 1u) {
        gt_libc_memcpy(game, dst, bitmap, count);
        return;
    }
    if (kind != 0u && kind != 2u) return;
    const u32 source_word = object->source_word;
    if (kind == 0u) {
        gt_libc_memcpy(game, dst, source_word + mask * count, count);
        return;
    }
    GT_FRAME(0x10u);
    gt_libc_memcpy(game, dst, source_word + mask * count, count);
    const s32 total = signed_of(count);
    Ptr<u8> src = bitmap + static_cast<u32>(total / 8);
    if ((count & 7u) != 0u) ++src;
    for (s32 i = 0; i < total; ++i) {
        const u32 bits = u8_at(game, bitmap + static_cast<u32>(i / 8));
        if (((bits >> (i % 8)) & 1u) != 0u) {
            dst->buffer[i] = *src;
            ++src;
        }
    }
}

} // namespace gt::game
