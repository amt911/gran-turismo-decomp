// Structured rewrites of functions from 08A905B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A905B4 {

using namespace gt::game::structured;

namespace {

// Builds the entry for `key` from the node held in `seed`, through the holders `temporary` and `result`, and stores it in `out`.
static void build_entry_819(Runtime &rt, AllegrexContext &ctx, u32 out, u32 key, u32 seed, u32 temporary, u32 result) {
    call(rt, ctx, 0x08A924F0u, {temporary, seed});
    call(rt, ctx, 0x08A91A38u, {result, key, temporary});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

// Lookup-or-create of the entry for `key` in `map`, stored in the holder `out`. The key word at 0x08CF6F08 builds from the
// node at map+0x38 directly; the one at 0x08CF6F14 is never created.
void func_08A92588(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 first_sentinel = word(rt, 0x08CF6F08u);
    if (word(rt, key) == first_sentinel) {
        const u32 root = word(rt, map + 0x38u);
        u32 chosen = 0u;
        if (root != 0u && word(rt, root + 4u) != 0u) chosen = root;
        put(rt, frame.at(0xCu), chosen);
        build_entry_819(rt, ctx, out, key, frame.at(0xCu), frame.at(0x10u), frame.at(0x14u));
        return;
    }
    call(rt, ctx, 0x08A7D708u, {map, out, key, first_sentinel});
    const u32 existing = word(rt, out);
    if (existing != 0u) {
        give(ctx, existing);
        return;
    }
    give(ctx, 0x08CF0000u);
    const u32 second_sentinel = word(rt, 0x08CF6F14u);
    if (word(rt, key) == second_sentinel) return;
    const u32 node = word(rt, map + 0x38u);
    if (node == 0u) return;
    const u32 node_field_4 = word(rt, node + 4u);
    give(ctx, node_field_4);
    if (node_field_4 == 0u) return;
    const u32 found = call(rt, ctx, 0x08A7BCC0u, {node});
    const u32 found_key = word(rt, found);
    if (word(rt, key) != found_key) {
        call_virtual(rt, ctx, node, 0x10Cu, {node, out, key});
    } else {
        put(rt, frame.at(0u), node);
        build_entry_819(rt, ctx, out, key, frame.at(0u), frame.at(4u), frame.at(8u));
    }
    call(rt, ctx, 0x08A7BEBCu, {map, key, out});
}

} // namespace st_08A905B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A905B4;

// Walks the owner's table (owner at self+0x30, table at owner+0x1C) downward from entry `steps`: stops at the first node whose
// key (+4) >> 8 is not 0, or after `steps` steps, and returns that value.
GT_FUNCTION(0x08A905B4u, func_08A905B4, Word, (Game &game, u32 self, u32 steps)) {
    Frame frame(game, 0x20u);
    u32 offset = steps * 4u;
    u32 count = 0u;
    u32 value = 0u;
    do {
        const u32 owner = word(game, self + 0x30u);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 node = word(game, word(game, owner + 0x1Cu) + offset);
        offset -= 4u;
        value = word(game, node + 4u) >> 8;
        if (steps == count) break;
        ++count;
    } while (value == 0u);
    return value;
}

// Calls 0x08A906F8 on the global object at 0x08CFF600.
GT_FUNCTION(0x08A907C0u, func_08A907C0, Word, (Game &game)) {
    return func_08A906F8(game, word(game, 0x08CFF600u));
}

// Assigns the pointer held at self+0x14 to the holder `destination`, unless that is the same holder.
GT_FUNCTION(0x08A91914u, func_08A91914, Word, (Game &game, u32 self, u32 destination)) {
    const u32 source = self + 0x14u;
    if (source != destination) return gt_core_holder_reset(game, destination, word(game, source));
    return source;
}

// Calls 0x08A921E0 with (1, 0xFFFF).
GT_FUNCTION(0x08A92230u, func_08A92230, Word, (Game &game)) {
    return func_08A921E0(game, 1u, 0xFFFFu);
}

// Calls 0x08A92DF8 on the global object at 0x08CFF628.
GT_FUNCTION(0x08A92F54u, func_08A92F54, Word, (Game &game)) {
    return func_08A92DF8(game, word(game, 0x08CFF628u));
}

// Calls 0x08A936A8 with (1, 0xFFFF).
GT_FUNCTION(0x08A936F8u, func_08A936F8, Word, (Game &game)) {
    return func_08A936A8(game, 1u, 0xFFFFu);
}

// Calls 0x08A94338 on the global object at 0x08CFF648.
GT_FUNCTION(0x08A94448u, func_08A94448, Word, (Game &game)) {
    return func_08A94338(game, word(game, 0x08CFF648u));
}

// Copy assignment: self takes a fresh aligned copy of other's buffer (data +0x14, size +0x18/+0x1C, alignment +0x20).
// Returns self; nothing is done when both are the same object.
GT_FUNCTION(0x08A94758u, func_08A94758, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    if (self != other) {
        func_08A781D4(game, self, other);
        const u32 old_data = word(game, self + 0x14u);
        if (old_data != 0u) gt_libc_free(game, old_data);
        const u32 size = word(game, other + 0x1Cu);
        const u32 alignment = word(game, other + 0x20u);
        put(game, self + 0x14u, 0u);
        put(game, self + 0x18u, size);
        put(game, self + 0x1Cu, size);
        put(game, self + 0x20u, alignment);
        if (size != 0u) {
            const u32 data = static_cast<u32>(gt_libc_memalign(game, alignment, size));
            put(game, self + 0x14u, data);
            const u32 source = word(game, other + 0x14u);
            if (source != 0u) gt_libc_memcpy(game, data, source, word(game, other + 0x1Cu));
        }
    }
    return self;
}

// Calls 0x08A94AC8 with (1, 0xFFFF).
GT_FUNCTION(0x08A94B18u, func_08A94B18, Word, (Game &game)) {
    return func_08A94AC8(game, 1u, 0xFFFFu);
}

// Destructor: sets the vtable 0x08CBE0E0, frees the buffer at +0x14 and goes on to 0x08A780B0 with the object.
GT_FUNCTION(0x08A95680u, func_08A95680, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 data = word(game, self + 0x14u);
        put(game, self, 0x08CBE0E0u);
        if (data != 0u) gt_libc_free(game, data);
    }
    return func_08A780B0(game, self);
}

// Calls 0x08A957C4 on the global object at 0x08CFF664.
GT_FUNCTION(0x08A95A1Cu, func_08A95A1C, Word, (Game &game)) {
    return func_08A957C4(game, word(game, 0x08CFF664u));
}

} // namespace gt::game

GT_DECOMP(0x08A92588u, gt::game::st_08A905B4::func_08A92588, gt::ReturnKind::Word);
