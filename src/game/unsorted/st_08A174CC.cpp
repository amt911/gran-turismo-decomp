// Structured rewrites of functions from 08A174CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A174CC {

using namespace gt::game::structured;

namespace {

// The callee-saved registers $s0-$s2 as the original holds them across its calls (callees spill them); restored on exit.
struct KeptRegisters_r19 {
    AllegrexContext &ctx;
    const u32 before[3];
    explicit KeptRegisters_r19(AllegrexContext &context) : ctx(context), before{context.gpr[16], context.gpr[17], context.gpr[18]} {}
    ~KeptRegisters_r19() {
        for (unsigned i = 0u; i < 3u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r19(const KeptRegisters_r19 &) = delete;
    KeptRegisters_r19 &operator=(const KeptRegisters_r19 &) = delete;
    void hold(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
    u32 link() const { return ctx.gpr[31]; }
};

} // namespace

} // namespace st_08A174CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A174CC;

// (command, value): on 1 with 0xFFFF resets the global slot 0x08CF6244 to the empty body 0x08D74FD0 + 0xC and registers
// 0x08CF6250 through 0x08B28DCC; on 0 with 0xFFFF unregisters 0x08CF6250, releases the slot and its body; returns 0xFFFF
// for any other argument, else what the last step leaves in v0.
GT_FUNCTION(0x08A174CCu, init_or_destroy_globals, Void, (Game &game, u32 command, u32 value)) {
    constexpr u32 kSlot = &g_pending_singleton_string;
    constexpr u32 kTable = &g_empty_string_sentinel;
    GT_FRAME(0x20u);
    if (command == 1u) {
        if (value != 0xFFFFu) {
            return;
        }
        put(game, kSlot + 4u, 0u);
        put(game, kSlot, kTable + 0xCu);
        LightMutex_create(game, &g_pending_request_mutex);
        return;
    }
    if (command != 0u || value != 0xFFFFu) {
        return;
    }
    LightMutex_delete_mutex(game, &g_pending_request_mutex);
    const u32 pending = word(game, kSlot + 4u);
    if (pending != 0u) {
        gt_core_object_release_weak(game, pending);
    }
    const u32 inner = word(game, kSlot);
    const u32 owner = inner - 0xCu;
    if (owner != kTable) {
        const s32 uses_left = signed_of(exchange_and_add(game, inner - 4u, 0xFFFFFFFFu));
        if (uses_left <= 0) String_free_block(game, owner);
    }
}

// (object, a1, a2, a3): tail-calls 0x0896A35C with a1, 0, 0 and then a2, a3, a3 when the flag behind the object's word is
// clear, else a3, a2, a3; t2 also carries a1. v0 holds a2 on the way in.
GT_FUNCTION(0x08A18088u, get_size_maybe_transposed, Void, (Game &game, Ptr<Object_08A17C80> object, Ptr<Object_08966DA4> first, Ptr<float> second, Ptr<float> third)) {
    const u32 flag = object->answer->second_float_pair;
    if (flag == 0u) {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(first), 0u, 0u, second, third);
    } else {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(first), 0u, 0u, third, second);
    }
}

// Walks the 6-byte records at 0x08CDF574 (count at 0x08CDF56C): stores the running sum at each record's +0 and adds
// (halfword at +2 - halfword at +0) to it.
GT_FUNCTION(0x08A4F4D8u, compute_range_start_offsets, Void, (Game &game)) {
    const u32 count = g_character_range_count;
    if (signed_of(count) <= 0) {
          // the upper half of the table's address, loaded in the branch's delay slot
        return;
    }
    Ptr<Object_08A4F4D8_entry> entry = &g_range_start_offset_entry;
    u32 sum = 0u;
    for (u32 done = 0u; done != count; ++done) {
        const u32 next = u16_at(game, entry - 2u);
        const u32 previous = u16_at(game, entry - 4u);
        entry->start_offset = sum;
        sum += next - previous;
        ++entry;
    }
}

} // namespace gt::game

