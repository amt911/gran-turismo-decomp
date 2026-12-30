// Functions that share the helpers of this file.
#include "gt/functions/0898.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Applies a flag-setter command to an object: mode 0 looks up a record, reads its flag byte and installs
// a new integer holder; mode 1 reads the flag from a virtual method on the record at holder. Returns the
// result of the final holder destroy call, or 1 for any other mode.
u32 flag_setter(Game &game, u32 object, u32 source, u32 mode, u32 holder, u32 lookup, u32 flag) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, out, 4u);
        call_address(game, lookup, {address_of(out), source});
        const u32 record = out;
        if (record == 0u) gt_core_null_object_check(game);
        const u32 flag_set = u8_at(game, record + flag) != 0u ? 1u : 0u;
        GT_LOCAL(u32, slot, 8u);
        adhoc_new_integer_object(game, address_of(slot), flag_set);
        const u32 created = slot;
        if (object != address_of(slot)) gt_core_holder_reset(game, object, created);
        gt_core_holder_destroy(game, &slot);
        return gt_core_holder_destroy(game, &out);
    }
    if (mode == 1u) {
        GT_LOCAL(u32, out, 0u);
        call_address(game, lookup, {address_of(out), source});
        const u32 owner = out;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 record = word(game, holder);
        if (record == 0u) gt_core_null_object_check(game);
        const GuestResult result = call_virtual(game, record, 0x3Cu, {record});
        put8(game, owner + flag, result.v0 != 0u ? 1u : 0u);
        return gt_core_holder_destroy(game, &out);
    }
    return 1u;
}

} // namespace

// Flag setter (object +0x1FC flag, lookup 0897E844); see flag_setter.
GT_FUNCTION(0x08980280u, mToolTipFace_show_once, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x0897E844u, 0x1FCu);
}

// Flag setter (object +0x129 flag, lookup 0897E844); see flag_setter.
GT_FUNCTION(0x08980D9Cu, mToolTipFace_abbreviate, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x0897E844u, 0x129u);
}

// Flag setter (object +0x128 flag, lookup 0897E844); see flag_setter.
GT_FUNCTION(0x08980E98u, mToolTipFace_aligned, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x0897E844u, 0x128u);
}

// Flag setter (object +0x129 flag, lookup 089896CC); see flag_setter.
GT_FUNCTION(0x0898BBBCu, mTextFace_abbreviate, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x089896CCu, 0x129u);
}

// Flag setter (object +0x128 flag, lookup 089896CC); see flag_setter.
GT_FUNCTION(0x0898BCB8u, mTextFace_aligned, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x089896CCu, 0x128u);
}

// Flag setter (object +0x169 flag, lookup 0898E170); see flag_setter.
GT_FUNCTION(0x0898EBD0u, mTextBoxFace_abbreviate, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x0898E170u, 0x169u);
}

// Flag setter (object +0x168 flag, lookup 0898E170); see flag_setter.
GT_FUNCTION(0x0898ECCCu, mTextBoxFace_aligned, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x0898E170u, 0x168u);
}

// Flag setter (object +0x46 flag, lookup 089C5850); see flag_setter.
GT_FUNCTION(0x089C6E98u, mManager_save_script, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x089C5850u, 0x46u);
}

// Flag setter (object +0x47 flag, lookup 089C5850); see flag_setter.
GT_FUNCTION(0x089C6F94u, mManager_raw_geometry, Word, (Game &game, u32 object, u32 source, u32 mode, u32 holder)) {
    return flag_setter(game, object, source, mode, holder, 0x089C5850u, 0x47u);
}

} // namespace gt::game
