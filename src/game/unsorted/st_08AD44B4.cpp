// Structured rewrites of functions from 08AD44B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD44B4 {

using namespace gt::game::structured;

namespace {

// Takes `node` out of the ring it is in (words +0 and +4 are its links) and leaves it linked to itself.
static void unlink_node_r25(Runtime &rt, u32 node) {
    const u32 first = word(rt, node);
    if (first == node) return;
    put(rt, first + 4u, word(rt, node + 4u));
    const u32 second = word(rt, node + 4u);
    put(rt, node + 4u, node);
    put(rt, second, first);
    put(rt, node, node);
}

// Links `node` into the ring of the sentinel `head`.
static void link_node_r25(Runtime &rt, u32 node, u32 head) {
    const u32 first = word(rt, head);
    put(rt, node + 4u, head);
    put(rt, first + 4u, node);
    const u32 second = word(rt, node + 4u);
    put(rt, node, first);
    put(rt, second, node);
}

} // namespace

} // namespace st_08AD44B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD44B4;

// Refreshes the cached state of the object (a0) from the table record selected by the byte at +0x85 (object + 0x9C + 16 * byte);
// nothing is written when the cached floats at +0xDC / +0xE0 and the bytes at +0xE4 / +0xE5 already match it.
GT_FUNCTION(0x08AD44B4u, refresh_cached_record_state, Word, (Game &game, Ptr<Object_08AD44B4> self)) {
    const Ptr<Object_08AD45C4_pair_value> record = self + self->f85 * 16u + 0x9Cu;
    const float wanted = static_cast<float>(signed_of(record->level));
    const bool floats_match = self->fDC == wanted && self->fE0 == record->scale;
    const u32 flag = self->f84;
    if (floats_match && u32(self->fE4) == record->f0 && u32(self->fE5) == flag) {
        return flag;
    }
    self->fDC = wanted;
    self->fE0 = record->scale;
    const u32 state = record->f0;
    self->f80 = 0x08AD479Cu;
    self->fE4 = state;
    self->fE5 = flag;
    return 0x08AD479Cu;
}

// Appends the entry (first, second, third, fourth) to the ring of entry `index` in the table at 0x08D405D0; with the table
// off only 0x08AD98F0 runs, and a full ring reports through 0x08AD83B8 when the flag at 0x08CDFB3C is set.
GT_FUNCTION(0x08AD9A04u, push_queue_entry, Void, (Game &game, u32 index, u32 first, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x10u);
    constexpr u32 kTable = &g_sound_system_state;
    const Ptr<Object_08AD9A04_ring> ring = word(game, kTable + 0x18u) + index * 16u;
    const u32 enabled = word(game, kTable + 0xCu);
    if (enabled == 0u) {
        call_if_entry_enabled(game, first, second, third, fourth);
        return;
    }
    if (!(signed_of(ring->f4) < s32_at(game, kTable + 0x1Cu))) {
        if ((g_log_flags->f0 & 1u) != 0u)
            log_formatted_message(game, g_logger->f0, text_08C9085C, 0x58Cu, text_08C90A34);
        return;
    }
    const Ptr<Object_08AD9A04_slot> slot = ring->f0 + ring->f8 * 16u;
    slot->fC = fourth;
    slot->f4 = second;
    slot->f0 = first;
    slot->f8 = third;
    call_enter_hook(game);
    const s32 next = signed_of(ring->f8 + 1u);
    const s32 limit = s32_at(game, kTable + 0x1Cu);
    const u32 wrapped = static_cast<u32>(remainder(next, limit));
    const u32 used = ring->f4 + 1u;
    ring->f4 = used;
    ring->f8 = wrapped;
    call_leave_hook(game);
}

// When the global object 0x08D40930 is live, 0x08AD85C8 is called on its fields +0x24 and +0x3C and the 0x48 bytes of the
// object are cleared with guest::memset.
GT_FUNCTION(0x08AE2EB4u, release_and_clear_object, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE2EB4_object> object = pointer_cast<Object_08AE2EB4_object>(&g_voice_system);
    if (object->f0 != 0u) {
        call_hook_if_non_null(game, object->f24);
        call_hook_if_non_null(game, object->f3C);
        gt_libc_memset(game, pointer_cast<u8>(object), 0u, 0x48u);
    }
}

} // namespace gt::game

