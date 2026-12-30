// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct FloatRowTable {
    u32 lookup;
    u32 null_item;
    u32 null_deref;
    u32 read_at;
    u32 store_lo;
    u32 store_hi;
    u32 base = 0xF0u; // the looked-up object's member that takes the flag and the two floats
};

void call_float_row_lookup(Game &game, u32 lookup, u32 out, u32 source) {
    if (lookup == 0x0897E844u) {
        mToolTipFace_holder_from(game, out, source);
    } else if (lookup == 0x089896CCu) {
        mTextFace_holder_from(game, out, source);
    } else {
        mTextBoxFace_holder_from(game, out, source);
    }
}

u32 float_row_update(Game &game, u32 object, u32 lookup_arg, u32 mode, u32 source, const FloatRowTable &t) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    if (mode == 0u) {
        GT_LOCAL(u32, out, 4u);
        call_float_row_lookup(game, t.lookup, address_of(out), lookup_arg);
        const u32 item = out;
        if (item == 0u) {
            gt_core_null_object_check(game);
        }
        const float value = float_at(game, item + t.read_at);
        adhoc_new_float_object(game, address_of(local_8), value);
        const u32 allocated = local_8;
        if (object != address_of(local_8)) {
            gt_core_holder_reset(game, object, allocated);
        }
        gt_core_holder_destroy(game, &local_8);
        return gt_core_holder_destroy(game, &out);
    }
    if (mode == 1u) {
        call_float_row_lookup(game, t.lookup, address_of(local_0), lookup_arg);
        const u32 target = local_0;
        if (target == 0u) {
            gt_core_null_object_check(game);
        }
        const u32 self = word(game, source);
        if (self == 0u) {
            gt_core_null_object_check(game);
        }
        const float value = call_virtual(game, self, 0x54u, {self}).f0;
        put8(game, target + t.base + 0xC4u, mode);
        put_float(game, target + t.base + t.store_hi, value);
        put_float(game, target + t.base + t.store_lo, value);
        return gt_core_holder_destroy(game, &local_0);
    }
    return 1u;
}

} // namespace

// Float row (0x20 frame; see float_row_update): lookup 0x0897E844u, null objects 0x08CA3400u and 0x08CA3390u, float at +0x130.
GT_FUNCTION(0x08981230u, mToolTipFace_original_scale_x, Word, (Game &game, u32 object, u32 lookup_arg, u32 mode, u32 source)) {
    return float_row_update(game, object, lookup_arg, mode, source, FloatRowTable{0x0897E844u, text_08CA3400, text_08CA3390, 0x130u, 0x40u, 0xBCu});
}

// Float row (0x20 frame; see float_row_update): lookup 0x0897E844u, null objects 0x08CA3400u and 0x08CA3390u, float at +0x134.
GT_FUNCTION(0x08981334u, mToolTipFace_original_scale_y, Word, (Game &game, u32 object, u32 lookup_arg, u32 mode, u32 source)) {
    return float_row_update(game, object, lookup_arg, mode, source, FloatRowTable{0x0897E844u, text_08CA3400, text_08CA3390, 0x134u, 0x44u, 0xC0u});
}

// Float row (0x20 frame; see float_row_update): lookup 0x089896CCu, null objects 0x08CA39F0u and 0x08CA39E8u, float at +0x130.
GT_FUNCTION(0x0898C050u, mTextFace_original_scale_x, Word, (Game &game, u32 object, u32 lookup_arg, u32 mode, u32 source)) {
    return float_row_update(game, object, lookup_arg, mode, source, FloatRowTable{0x089896CCu, text_08CA39F0, text_08CA39E8, 0x130u, 0x40u, 0xBCu});
}

// Float row (0x20 frame; see float_row_update): lookup 0x089896CCu, null objects 0x08CA39F0u and 0x08CA39E8u, float at +0x134.
GT_FUNCTION(0x0898C154u, mTextFace_original_scale_y, Word, (Game &game, u32 object, u32 lookup_arg, u32 mode, u32 source)) {
    return float_row_update(game, object, lookup_arg, mode, source, FloatRowTable{0x089896CCu, text_08CA39F0, text_08CA39E8, 0x134u, 0x44u, 0xC0u});
}

// Float row (0x20 frame; see float_row_update): lookup 0x0898E170u, null objects 0x08CA3CB8u and 0x08CA3C7Cu, float read at +0x170, stored at +0x130.
GT_FUNCTION(0x0898F064u, mTextBoxFace_original_scale_x, Word, (Game &game, u32 object, u32 lookup_arg, u32 mode, u32 source)) {
    return float_row_update(game, object, lookup_arg, mode, source, FloatRowTable{0x0898E170u, text_08CA3CB8, text_08CA3C7C, 0x170u, 0x40u, 0xBCu, 0x130u});
}

// Float row (0x20 frame; see float_row_update): lookup 0x0898E170u, null objects 0x08CA3CB8u and 0x08CA3C7Cu, float read at +0x174, stored at +0x134.
GT_FUNCTION(0x0898F168u, mTextBoxFace_original_scale_y, Word, (Game &game, u32 object, u32 lookup_arg, u32 mode, u32 source)) {
    return float_row_update(game, object, lookup_arg, mode, source, FloatRowTable{0x0898E170u, text_08CA3CB8, text_08CA3C7C, 0x174u, 0x44u, 0xC0u, 0x130u});
}

} // namespace gt::game
