// Structured rewrites of functions from 08933A64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08933A64 {

using namespace gt::game::structured;

namespace {

// These functions hand a record lookup a buffer at the bottom of their frame, and the record can run over the slots at
// +0x10..+0x18 where the caller's saved registers live: the original then gives the caller whatever those slots hold.
static void reload_saved_slots_r506(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (u32 i = 0u; i < 3u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x10u + 4u * i));
}

} // namespace

} // namespace st_08933A64
} // namespace gt::game

