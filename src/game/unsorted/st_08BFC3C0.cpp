// Structured rewrites of functions from 08BFC3C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFC3C0 {

using namespace gt::game::structured;

namespace {

// The code of a pointer to member function {function, adjustment} on `object`: an odd adjustment means `function` is an
// offset into the object's virtual table.
static u32 member_code_152(Runtime &rt, u32 object, u32 function, s32 adjustment) {
    return (adjustment & 1) != 0 ? word(rt, word(rt, object) + function) : function;
}

// Runs the two bound members of `binding` (+0x14 / +0x18, then +0x1C / +0x20): the first on `target`, the second on what
// the first returned, which it also receives.
static void call_chain_152(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const s32 adjustment = s32_at(rt, binding + 0x18u);
    const u32 function = word(rt, binding + 0x14u);
    const u32 object = target + static_cast<u32>(adjustment >> 1);
    u32 code = function;
    u32 slot = 0u;  // what v0 holds when the first member starts
    if ((adjustment & 1) != 0) {
        slot = word(rt, object) + function;
        code = word(rt, slot);
    }
    give(ctx, slot);
    const u32 result = call(rt, ctx, code, {object, target, function, code});
    const s32 next_adjustment = s32_at(rt, binding + 0x20u);
    const u32 next_object = result + static_cast<u32>(next_adjustment >> 1);
    const u32 next_code = member_code_152(rt, next_object, word(rt, binding + 0x1Cu), next_adjustment);
    call_pointer(rt, ctx, next_code, {next_object, result});
}

// Copies the bytes of [first, last) to `destination` (nothing is written while the cursor is null); v0 is the end of the copy.
static void copy_bytes_152(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    const u32 end = destination + (last - source);
    for (; destination != end; ++destination, ++source) {
        if (destination != 0u) put8(rt, destination, u8_at(rt, source));
    }
    give(ctx, destination);
}

} // namespace

// Two chained bound members: a1 = the binding, a2 = the object of the first; the second gets a0 as its object argument
// (likely a result slot) and the adjusted result of the first. Returns a0.
void func_08BFC3C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 binding = argument(ctx, 1);
    const u32 target = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const s32 adjustment = s32_at(rt, binding + 0x18u);
    const u32 object = target + static_cast<u32>(adjustment >> 1);
    const u32 function = word(rt, binding + 0x14u);
    const u32 code = member_code_152(rt, object, function, adjustment);
    const u32 result = call_pointer(rt, ctx, code, {object, function, target});
    const s32 next_adjustment = s32_at(rt, binding + 0x20u);
    const u32 next_object = result + static_cast<u32>(next_adjustment >> 1);
    const u32 next_code = member_code_152(rt, next_object, word(rt, binding + 0x1Cu), next_adjustment);
    call_pointer(rt, ctx, next_code, {output, next_object});
    give(ctx, output);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
void func_08BFDB48(Runtime &rt, AllegrexContext &ctx) {
    call_chain_152(rt, ctx);
}

// a0 = binding (members at +0x14 and +0x24), a1 = where the target object is stored, a2 = source of a temporary. The
// first member gives the object of the second, which is called with the temporary that 0x08BF7BE0 builds from a2.
void func_08BFDD50(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 target_reference = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 adjustment = s32_at(rt, binding + 0x18u);
    const u32 target = word(rt, target_reference);
    const u32 function = word(rt, binding + 0x14u);
    const u32 object = target + static_cast<u32>(adjustment >> 1);
    const u32 code = member_code_152(rt, object, function, adjustment);
    const u32 result = call_pointer(rt, ctx, code, {object, target, function, static_cast<u32>(adjustment)});
    const s32 next_adjustment = s32_at(rt, binding + 0x28u);
    const u32 next_object = result + static_cast<u32>(next_adjustment >> 1);
    u32 next_code = 0u;
    u32 slot = 0u;  // what v0 holds when the temporary is built
    if ((next_adjustment & 1) != 0) {
        const u32 offset = word(rt, binding + 0x24u);
        slot = word(rt, next_object) + offset;
        next_code = word(rt, slot);
    } else {
        next_code = word(rt, binding + 0x24u);
    }
    give(ctx, slot);
    call(rt, ctx, 0x08BF7BE0u, {frame.at(0u), source});
    call(rt, ctx, next_code, {next_object, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
void func_08BFF240(Runtime &rt, AllegrexContext &ctx) {
    call_chain_152(rt, ctx);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
void func_08BFF454(Runtime &rt, AllegrexContext &ctx) {
    call_chain_152(rt, ctx);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
void func_08C00420(Runtime &rt, AllegrexContext &ctx) {
    call_chain_152(rt, ctx);
}

// Unique insert in a search tree of length-prefixed strings: a0 = tree (+4 header, +8 root, +0xC leftmost), a1 = key.
// v0 = the new or already present node, v1 = the word holding the `inserted` byte.
void func_08C01800(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key_holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 node = word(rt, tree + 8u);
    u32 parent = tree + 4u;
    bool below = true;  // the key sorts before `parent`; an empty tree counts as such
    if (node != 0u) {
        const u32 key = word(rt, key_holder);
        for (;;) {
            const u32 key_size = word(rt, key - 0xCu);
            put(rt, frame.at(4u), key_size);
            const u32 node_size = word(rt, word(rt, node + 0x10u) - 0xCu);
            put(rt, frame.at(0u), node_size);
            const u32 shorter = word(rt, frame.at(node_size < key_size ? 0u : 4u));
            const u32 compare = call(rt, ctx, guest::memcmp, {key, word(rt, node + 0x10u), shorter});
            const u32 difference = compare != 0u ? compare : key_size - node_size;
            below = signed_of(difference) < 0;
            const u32 next = word(rt, node + (below ? 8u : 0xCu));
            if (next == 0u) break;
            node = next;
        }
        parent = node;
    }
    bool insert = below && parent == word(rt, tree + 0xCu);
    if (!insert) {
        if (below) node = call(rt, ctx, 0x08B5F174u, {parent});
        const u32 node_key = word(rt, node + 0x10u);
        const u32 key = word(rt, key_holder);
        const u32 node_size = word(rt, node_key - 0xCu);
        put(rt, frame.at(0u), node_size);
        const u32 key_size = word(rt, key - 0xCu);
        put(rt, frame.at(4u), key_size);
        const u32 shorter = word(rt, frame.at(key_size < node_size ? 4u : 0u));
        const u32 compare = call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), key, shorter});
        const u32 difference = compare != 0u ? compare : node_size - key_size;
        insert = signed_of(difference) < 0;
    }
    if (insert) node = call(rt, ctx, 0x08C016FCu, {tree, 0u, parent, key_holder});
    put8(rt, frame.at(0xCu), insert ? 1u : 0u);
    give_pair(ctx, node, word(rt, frame.at(0xCu)));
}

// Byte copy of [a0, a1) to a2; returns the end of the destination.
void func_08C01EA4(Runtime &rt, AllegrexContext &ctx) {
    copy_bytes_152(rt, ctx);
}

// Byte copy of [a0, a1) to a2; returns the end of the destination.
void func_08C01F20(Runtime &rt, AllegrexContext &ctx) {
    copy_bytes_152(rt, ctx);
}

// Assigns the holder at a2 to every 4-byte holder in [a0, a1), skipping a2 itself.
void func_08C02894(Runtime &rt, AllegrexContext &ctx) {
    u32 cursor = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (cursor == last) return;
    do {
        if (value != cursor) call(rt, ctx, guest::holder_reset, {cursor, word(rt, value)});
        cursor += 4u;
    } while (cursor != last);
    give(ctx, last);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
void func_08C03F58(Runtime &rt, AllegrexContext &ctx) {
    call_chain_152(rt, ctx);
}

// Two chained bound member calls: a0 = the binding with both member pointers, a1 = the object of the first one.
void func_08C05C88(Runtime &rt, AllegrexContext &ctx) {
    call_chain_152(rt, ctx);
}

} // namespace st_08BFC3C0
} // namespace gt::game

GT_DECOMP(0x08BFC3C0u, gt::game::st_08BFC3C0::func_08BFC3C0, gt::ReturnKind::Word);
GT_DECOMP(0x08BFDB48u, gt::game::st_08BFC3C0::func_08BFDB48, gt::ReturnKind::Word);
GT_DECOMP(0x08BFDD50u, gt::game::st_08BFC3C0::func_08BFDD50, gt::ReturnKind::Word);
GT_DECOMP(0x08BFF240u, gt::game::st_08BFC3C0::func_08BFF240, gt::ReturnKind::Word);
GT_DECOMP(0x08BFF454u, gt::game::st_08BFC3C0::func_08BFF454, gt::ReturnKind::Word);
GT_DECOMP(0x08C00420u, gt::game::st_08BFC3C0::func_08C00420, gt::ReturnKind::Word);
GT_DECOMP(0x08C01800u, gt::game::st_08BFC3C0::func_08C01800, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C01EA4u, gt::game::st_08BFC3C0::func_08C01EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C01F20u, gt::game::st_08BFC3C0::func_08C01F20, gt::ReturnKind::Word);
GT_DECOMP(0x08C02894u, gt::game::st_08BFC3C0::func_08C02894, gt::ReturnKind::Word);
GT_DECOMP(0x08C03F58u, gt::game::st_08BFC3C0::func_08C03F58, gt::ReturnKind::Word);
GT_DECOMP(0x08C05C88u, gt::game::st_08BFC3C0::func_08C05C88, gt::ReturnKind::Word);
