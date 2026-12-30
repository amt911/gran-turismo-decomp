// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Resets a camera rig: the base at +0x10 (func_08B4E648), three vectors cleared, fov 38, near 0.1, far 8000, the timings
// 50 / 1100 / 250, 5500 and 10, the vectors handed to reset_state_and_entries.
GT_FUNCTION(0x08926C2Cu, reset_camera_rig, Word, (Game &game, Ptr<Object_08926C2C> self)) {
    GT_FRAME(0x10u);
    func_08B4E648(game, self + 16u);
    for (u32 at = 80u; at <= 124u; at += 4u) put(game, self + at, 0u);
    put_float(game, self + 128u, 38.0f);
    put(game, self + 132u, 0x3DCCCCCDu);
    put_float(game, self + 136u, 8000.0f);
    put(game, self + 140u, 50u);
    put(game, self + 148u, 250u);
    put(game, self + 144u, 1100u);
    put_float(game, self + 156u, 5500.0f);
    put_float(game, self + 168u, 10.0f);
    for (const u32 at : {152u, 160u, 164u, 172u, 176u, 188u, 180u, 184u}) put(game, self + at, 0u);
    reset_state_and_entries(game, address_of(self->f10));
    for (const u32 at : {484u, 496u, 488u, 492u, 500u}) put(game, self + at, 0u);
    return self + 484u;
}

// Builds a record from a lookup and two conversions, formats a string from it into the output string `out`, and releases the
// record (unless it is the shared empty block). Gives what the last release leaves.
GT_FUNCTION(0x08A2D840u, mPDINetworkUserId_name, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local, 4u);
    GT_LOCAL(u32, record, 8u);
    GT_LOCAL(u32, text_local, 0xCu);
    mPDINetworkUserId_holder_from_2(game, &local, source);
    const Ptr<Object_08A2D1B8> holder = local;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 value = func_08B09658(game, func_08A2D1B8(game, holder));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&record), value, frame.at(1u));
    StringObject_make(game, &text_local, &record);
    if (out != address_of(text_local)) gt_core_holder_reset(game, out, text_local);
    gt_core_holder_destroy(game, &text_local);
    const u32 block = record;
    const u32 inner = block - 0xCu;
    if (inner != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, inner);
    }
    return gt_core_holder_destroy(game, &local);
}

} // namespace gt::game
