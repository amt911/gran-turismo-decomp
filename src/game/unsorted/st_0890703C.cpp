// Structured rewrites of functions from 0890703C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890703C {

using namespace gt::game::structured;

namespace {

// Adds one to the count at owner+0x2C, between the calls to 0x08B34888 and 0x08B34B24.
static void add_owner_reference_045(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});
}

// Drops one from the count at owner+0x2C; a count already at zero tears the owner down instead.
static void release_owner_reference_045(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {owner});
        const u32 held = owner + 0x34u;
        const u32 holder = word(rt, held + 4u);
        if (holder != 0u) {
            call_virtual(rt, ctx, holder, 0u, {holder, word(rt, owner + 0x34u)});
            put(rt, held + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    u32 item = 0u;
    u32 disposer = 0u;
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 pending = word(rt, owner + 0x34u);
        if (pending != 0u) {
            disposer = word(rt, owner + 0x38u);
            item = pending;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    if (item != 0u) call_virtual(rt, ctx, item, 8u, {item});
    if (disposer != 0u) call_virtual(rt, ctx, disposer, 0u, {disposer, item});
}

} // namespace

} // namespace st_0890703C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0890703C;

// Finds the first 0x40-byte entry of the table (count +0x10, entries +0x14) for which 0x08909348(entry, key) is not
// negative. Returns the entry (or 0) in v0 and that float (or -1) in v1 and f0.
GT_FUNCTION(0x08909468u, find_first_entry_in_front, DoubleWord, (Game &game, Ptr<Object_08909468> table, Ptr<Vector3> key)) {
    GT_FRAME(0x40u);
    Ptr<Object_08908F70> found = 0u;
    float score = -1.0f;
    for (s32 index = 0; index < signed_of(table->count); ++index) {
        const Ptr<Object_08908F70> entry = table->entries + static_cast<u32>(index) * 0x40u;
        const float result = get_first_item_plane_distance(game, entry, key);
        if (0.0f <= result) {
            found = entry;
            score = result;
            break;
        }
    }
    return pair(found, bits_of(score));
}

} // namespace gt::game
