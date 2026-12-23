// Structured rewrites of functions from 08A905B4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Walks the owner's table (owner at self+0x30, table at owner+0x1C) downward from entry `steps`: stops at the first node whose
// key (+4) >> 8 is not 0, or after `steps` steps, and returns that value.
void func_08A905B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 steps = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 offset = steps * 4u;
    u32 count = 0u;
    u32 value = 0u;
    do {
        const u32 owner = word(rt, self + 0x30u);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1E08u});
        const u32 node = word(rt, word(rt, owner + 0x1Cu) + offset);
        offset -= 4u;
        value = word(rt, node + 4u) >> 8;
        if (steps == count) break;
        ++count;
    } while (value == 0u);
    give(ctx, value);
}

// Calls 0x08A906F8 on the global object at 0x08CFF600.
void func_08A907C0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A906F8u, {word(rt, 0x08CFF600u)});
}

// Assigns the pointer held at self+0x14 to the holder `destination`, unless that is the same holder.
void func_08A91914(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = self + 0x14u;
    give(ctx, source);
    if (source != destination) tail_call(ctx, guest::holder_reset, {destination, word(rt, source)});
}

// Calls 0x08A921E0 with (1, 0xFFFF).
void func_08A92230(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A921E0u, {1u, 0xFFFFu});
}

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

// Calls 0x08A92DF8 on the global object at 0x08CFF628.
void func_08A92F54(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A92DF8u, {word(rt, 0x08CFF628u)});
}

// Calls 0x08A936A8 with (1, 0xFFFF).
void func_08A936F8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A936A8u, {1u, 0xFFFFu});
}

// Calls 0x08A94338 on the global object at 0x08CFF648.
void func_08A94448(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A94338u, {word(rt, 0x08CFF648u)});
}

// Copy assignment: self takes a fresh aligned copy of other's buffer (data +0x14, size +0x18/+0x1C, alignment +0x20).
// Returns self; nothing is done when both are the same object.
void func_08A94758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (self != other) {
        call(rt, ctx, 0x08A781D4u, {self, other});
        const u32 old_data = word(rt, self + 0x14u);
        if (old_data != 0u) call(rt, ctx, guest::free, {old_data});
        const u32 size = word(rt, other + 0x1Cu);
        const u32 alignment = word(rt, other + 0x20u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, size);
        put(rt, self + 0x1Cu, size);
        put(rt, self + 0x20u, alignment);
        if (size != 0u) {
            const u32 data = call(rt, ctx, guest::memalign, {alignment, size});
            put(rt, self + 0x14u, data);
            const u32 source = word(rt, other + 0x14u);
            if (source != 0u) call(rt, ctx, guest::memcpy, {data, source, word(rt, other + 0x1Cu)});
        }
    }
    give(ctx, self);
}

// Calls 0x08A94AC8 with (1, 0xFFFF).
void func_08A94B18(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A94AC8u, {1u, 0xFFFFu});
}

// Destructor: sets the vtable 0x08CBE0E0, frees the buffer at +0x14 and goes on to 0x08A780B0 with the object.
void func_08A95680(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 data = word(rt, self + 0x14u);
        put(rt, self, 0x08CBE0E0u);
        give(ctx, 0x08CBE0E0u);
        if (data != 0u) call(rt, ctx, guest::free, {data});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Calls 0x08A957C4 on the global object at 0x08CFF664.
void func_08A95A1C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A957C4u, {word(rt, 0x08CFF664u)});
}

} // namespace st_08A905B4
} // namespace gt::game

GT_DECOMP(0x08A905B4u, gt::game::st_08A905B4::func_08A905B4, gt::ReturnKind::Word);
GT_DECOMP(0x08A907C0u, gt::game::st_08A905B4::func_08A907C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A91914u, gt::game::st_08A905B4::func_08A91914, gt::ReturnKind::Word);
GT_DECOMP(0x08A92230u, gt::game::st_08A905B4::func_08A92230, gt::ReturnKind::Word);
GT_DECOMP(0x08A92588u, gt::game::st_08A905B4::func_08A92588, gt::ReturnKind::Word);
GT_DECOMP(0x08A92F54u, gt::game::st_08A905B4::func_08A92F54, gt::ReturnKind::Word);
GT_DECOMP(0x08A936F8u, gt::game::st_08A905B4::func_08A936F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A94448u, gt::game::st_08A905B4::func_08A94448, gt::ReturnKind::Word);
GT_DECOMP(0x08A94758u, gt::game::st_08A905B4::func_08A94758, gt::ReturnKind::Word);
GT_DECOMP(0x08A94B18u, gt::game::st_08A905B4::func_08A94B18, gt::ReturnKind::Word);
GT_DECOMP(0x08A95680u, gt::game::st_08A905B4::func_08A95680, gt::ReturnKind::Word);
GT_DECOMP(0x08A95A1Cu, gt::game::st_08A905B4::func_08A95A1C, gt::ReturnKind::Word);
