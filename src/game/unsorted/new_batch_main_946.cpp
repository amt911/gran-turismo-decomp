// New batch main 946 (functions the gate rejected or drafters skipped twice). Structured C from tools.disasm.
// DRAFT: nothing here has run the differential gate yet; this is the code the verifier gates.
//
// Every call passes the argument registers the original sets before the `jal`; a register the original leaves
// holding the previous callee's $a1 keeps it here too (invoke takes it from GuestResult::a1), and the delay slot of
// a `jal` runs before the call. v0 is reproduced on every exit path: a path that ends in a call keeps that call's
// v0, a path that only moves v0 gets that move. `lw v0, slot; jalr v0` starts the callee with v0 = the target
// (call_at); `lw sN, slot; jalr sN` leaves v0 as the code before it set it (invoke). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_946 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

struct Answer {
    u32 v0;
    u32 v1;
    float f0;
};

// The call as the original makes it: a0-a3 (t0-t3) from `arguments`, $f12.. from `floats`, and afterwards what the
// callee left in v0 / v1 / f0 and in $a1 (caller-saved, but the original's next call can read it).
Answer invoke(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return {result.v0, result.v1, result.f0};
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return invoke(rt, ctx, target, arguments).v0;
}
// `lw v0, slot(vtable); jalr v0`: the callee starts with v0 = its own address, so one that never writes v0 answers
// the target.
Answer call_at(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return invoke(rt, ctx, target, arguments);
}

// --- 0x08C322AC ----------------------------------------------------------------------------------------------
// a1 = the argument `prepare` takes in a0 (with a1 = the pair at sp+8 it fills), a2 = the holder. With no node,
// `erase` runs on the pair at sp+4 with the two words `prepare` returned, the holder is released when it is not
// that pair, and the temporary is destroyed. With a node, `erase` runs on the frame (a0 = sp, the node's vtable
// slot read before) and the node's virtual at vtable + 0xF4 runs with a0 = the node, a1 = the frame; then the frame
// is destroyed. v0 = func_08A5B9EC's answer on every path.

// --- 0x0885765C ----------------------------------------------------------------------------------------------
// a0 = the output object: func_088547C4 builds a handle at sp+4 (checked against 0x08C9E188), func_08854678
// resolves it, func_088A7618 reads an int converted to float and scaled by 0x38D1B717 (0.0001f) in the stack object
// at sp by func_08A87EEC. The output is released when it is not sp, then the stack object is destroyed: v0 = that.

// --- 0x08878A18 / 0x08878AC0 ---------------------------------------------------------------------------------
// a0 = object, a1 = a value: func_08AB85F0 fills the handle at sp+4 from a1, func_08AB856C resolves it (twice, the
// second answer is what func_088757EC puts into a0), func_08876188(a0, a1, flag, 0) merges, and the holder at sp+4
// is released unless it is the empty marker 0x08D75298: func_08B60804(holder-4, -1) positive ends it; otherwise
// func_08B93554(holder-0xC, sp). v0 = 0x08D75298 on the marker path, else the answer that ended it.
void handle_assign(Runtime &rt, AllegrexContext &ctx, u32 flag) {
    using namespace gt::game::hot;
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 handle = frame.at(4u);
    invoke(rt, ctx, 0x08AB85F0u, {handle, value});
    invoke(rt, ctx, 0x08AB856Cu, {handle});
    const u32 resolved = call(rt, ctx, 0x08AB856Cu, {handle});
    invoke(rt, ctx, 0x088757ECu, {self, resolved});
    invoke(rt, ctx, 0x08876188u, {self, value, flag, 0u});
    const u32 holder = word(rt, handle);
    const u32 tail = holder - 0xCu;
    if (tail == 0x08D75298u) {
        ctx.gpr[2] = 0x08D75298u;
        return;
    }
    const u32 code = call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu});
    if (signed_of(code) > 0) {
        ctx.gpr[2] = code;
        return;
    }
    ctx.gpr[2] = call(rt, ctx, 0x08B93554u, {tail, frame.at(0u)});
}

// --- 0x088B276C / 0x088B4E94 / 0x088C3548 / 0x088C4868 --------------------------------------------------------
// The global list at 0x08D75F5C is emptied: every node from its second word down to its head goes through
// func_08BB1534(node-4, head), func_08BB1324(list, head, second word) takes the list apart, the block's words
// +0xC..+0x24 are reset (the vtable 0x08D75F68 goes to +0xC), func_08BB1304(list's word, second word, sp) runs, and
// func_08B35254 releases the head when there is one. v0 = the last call's answer.
void reset_list(Runtime &rt, AllegrexContext &ctx, u32 list) {
    using namespace gt::game::hot;
    GuestFrame frame(ctx, 0x20u);
    u32 node = word(rt, list + 4u);
    const u32 head = word(rt, list);
    while (node != head) {
        invoke(rt, ctx, 0x08BB1534u, {word(rt, node - 4u), head});
        node -= 4u;
    }
    invoke(rt, ctx, 0x08BB1324u, {list, head, word(rt, list + 4u)});
    put(rt, list + 0xCu, 0x08D75F68u);
    put(rt, list + 0x10u, 0u);
    put(rt, list + 0x1Cu, 0u);
    put(rt, list + 0x20u, 0u);
    put(rt, list + 0x24u, 0u);
    invoke(rt, ctx, 0x08BB1304u, {word(rt, list), word(rt, list + 4u), frame.at(0u)});
    put(rt, list + 0x14u, 0u);
    const u32 first = word(rt, list);
    if (first != 0u) invoke(rt, ctx, 0x08B35254u, {first});
}

// --- 0x088DE348 ----------------------------------------------------------------------------------------------
// a0 = object: func_088E4AA8 on the word at +0x640, and func_088E59A0 on it when that answered non-zero; then
// func_088DA168(a0): a positive answer is the return. Otherwise the object at +0x148 answers its virtual at vtable
// +0x70, func_088E49D0 puts that into the word at +0x640, func_088DE24C(a0, 1, 0) and func_088E57CC run, and the
// work continues in the tail call func_088D9BBC(a0, 1, 0).

// --- 0x08A3FAD8 / 0x08A3FCB0 ---------------------------------------------------------------------------------
// a0 = the output holder: `first` builds at sp, func_08A3F848 builds at sp+4, each answer checked against its marker
// (func_08A5BB7C), func_08B2171C(second+0x14, first+0x1C) applies them, the output is released when it is not the
// sp+4 holder, then that holder and the sp object are destroyed: v0 = the last destruction's answer.
void pair_apply(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 first_marker) {
    using namespace gt::game::hot;
    const u32 out = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 source = frame.at(0u);
    const u32 target = frame.at(4u);
    invoke(rt, ctx, first_call, {source, argument});
    invoke(rt, ctx, 0x08A3F848u, {target, ctx.gpr[5]});
    const u32 first = word(rt, source);
    if (first == 0u) invoke(rt, ctx, 0x08A5BB7Cu, {first_marker});
    const u32 second = word(rt, target);
    if (second == 0u) invoke(rt, ctx, 0x08A5BB7Cu, {0x08CADA5Cu});
    invoke(rt, ctx, 0x08B2171Cu, {second + 0x14u, first + 0x1Cu});
    if (out != target) invoke(rt, ctx, 0x08A5BAD8u, {out, word(rt, target)});
    invoke(rt, ctx, 0x08A5B9ECu, {target});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {source});
}

// --- 0x08ACBC78 ----------------------------------------------------------------------------------------------
// a0 = holder, a1 = a value: lock func_08B34888(holder's word + 0xA8) and run func_08ACBC10 on the holder's word;
// when neither of its bytes at +0xA5 / +0xA4 is set, func_08ACB788 runs with the value, the virtual at its vtable
// +0x1C is called and +0xA5 becomes 1 (answer 1; else 0). Unlock func_08B34B24 and v0 = the answer.

// --- 0x08B0E4B8 (returns in f0) -------------------------------------------------------------------------------
// a0 = object: lock func_08B34888(object + 4); the total starts at the int at +0x108 converted to float, and each
// node of the list at +0xFC (next at +8) adds the f0 of its object's virtual at vtable +0x14. When the count at
// +0x104 is non-zero the total is divided by it. Unlock and f0 = the answer (1.0f when both are empty).

// --- 0x08C2B458 ----------------------------------------------------------------------------------------------
// a0 = a list head: walk the list from the word at +0 until it points back at the head. For each node
// func_08C2AA40(a0 = its word at +0xC, a1 = its word at +0x10, a2 = sp) trims the array, the array at +0xC is
// released (count from +0x14, element 4) when it exists, func_08A69D68 releases +8, and the node's 0x18 bytes are
// released (element 4). A list already pointing at its head leaves v0 alone.

// --- the keyed inserts: 0x08C323EC, 0x08C32494, 0x08C3267C, 0x08C32724, 0x08C327CC ---------------------------
// a1 = the map (moved to a0), a2 = the holder; `prepare` fills the frame from the map and the key is its first
// halfword/byte. With no node, `insert` adds the key with the temporary at sp+8 as its a0, the holder is released
// when it is not that temporary, and the temporary is destroyed. With a node, the node's vtable slot +0xF4 (read
// first) takes `insert`'s answer in a0 = the node, a1 = sp+4, and the temporary at sp+4 is destroyed.
enum class Key { UnsignedHalf, UnsignedByte, SignedHalf, SignedByte };

u32 load_key(Runtime &rt, u32 address, Key kind) {
    switch (kind) {
    case Key::UnsignedHalf: return rt.memory().load16(address);
    case Key::UnsignedByte: return rt.memory().load8(address);
    case Key::SignedHalf:
        return static_cast<u32>(signed_of(static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(address)))));
    case Key::SignedByte:
        return static_cast<u32>(signed_of(static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(address)))));
    }
    return 0u;
}
void insert_keyed(Runtime &rt, AllegrexContext &ctx, u32 prepare, u32 insert, Key kind) {
    using namespace gt::game::hot;
    const u32 map = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 pair = frame.at(0u);
    const u32 node_slot = frame.at(4u);
    const u32 key_slot = frame.at(8u);
    invoke(rt, ctx, prepare, {map, pair});
    const u32 node = word(rt, holder);
    const u32 key = load_key(rt, pair, kind);
    if (node == 0u) {
        invoke(rt, ctx, insert, {key_slot, key});
        if (holder != key_slot) invoke(rt, ctx, 0x08A5BAD8u, {holder, word(rt, key_slot)});
        ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {key_slot});
        return;
    }
    const u32 slot = word(rt, word(rt, node) + 0xF4u);
    invoke(rt, ctx, insert, {node_slot, key});
    invoke(rt, ctx, slot, {node, node_slot});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {node_slot});
}

// --- 0x08C328B4 ----------------------------------------------------------------------------------------------
// a0 = holder, a1 = object, a2 = the output holder: func_08A950D0 builds a 0x10-byte record at sp from the holder's
// word at +8; the object at a1 + 4 (func_08A5BB7C against 0x08CB30B0 when null) takes its virtual at vtable +0x110
// with a0 = the object, a1 = the record's word at +0x14 and a2 = the holder's word at +8. The output is released
// when it is not sp, then the record: v0 = that destruction's answer.

// --- 0x08C5A7B0 / 0x08C5A86C / 0x08C5E120 / 0x08C5E1DC --------------------------------------------------------
// a0 = object, a1 = flag, a2 = a name: the base constructor runs (a0, a2), the vtable goes to +0, and the flag is
// held against 0x08CB57E4 then 0x08CB57E8: only when both match does func_08B61BC8 run on +8 and func_08B61B90(+8,
// flag, 0) answer; every other path answers 0.
void construct_testing(Runtime &rt, AllegrexContext &ctx, u32 base, u32 vtable) {
    using namespace gt::game::hot;
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    invoke(rt, ctx, base, {self, ctx.gpr[6]});
    put(rt, self, vtable);
    if (call(rt, ctx, 0x08B35FD8u, {flag, 0x08CB57E4u}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (call(rt, ctx, 0x08B35FD8u, {flag, 0x08CB57E8u}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 sub = self + 8u;
    invoke(rt, ctx, 0x08B61BC8u, {sub});
    ctx.gpr[2] = call(rt, ctx, 0x08B61B90u, {sub, flag, 0u});
}

// --- 0x0881EF0C ----------------------------------------------------------------------------------------------
// a0 = the output holder: func_0881BD98 builds a handle at sp (checked against 0x08C98F48), func_0881B068 resolves
// it, func_0881AA7C reads a value, func_08A950D0 builds a 0x10-byte record at sp+4 from it, and func_0881B324 takes
// the resolved object with the record's word at +0x14. The output is released when it is not sp+4, then the record:
// v0 = that destruction's answer.

// --- 0x088D0CCC ----------------------------------------------------------------------------------------------
// a0 = the output object, a1, a2 = a value: func_088DCD28(a2) names an object; its virtual at vtable +0x8C gives a
// count, and for every index below it the virtual at vtable +0x90 runs: a non-zero answer increments the word at
// +0x5C of the output, a zero answer lowers the answer to 0. The byte at +0x5B of the output becomes that answer
// (1 when every call answered non-zero, and 0 when the count was not positive). v0 = the word last written there
// (the count, or the increment).

// --- 0x088E649C ----------------------------------------------------------------------------------------------
// a0 = a holder, a1 = a byte: with the lock func_08B344E0 taken on the object's block at +0xEC, the virtual at its
// vtable +0x50 (a1 = -1) answers an object whose byte at +0xA goes to the value; unlock func_08B3457C. When the
// second object at +4 exists the same runs on its block, and the work continues in the tail call func_08B3457C on
// that block. v0 = 0 when there is no second object.

// --- 0x089C9528 ----------------------------------------------------------------------------------------------
// a0 = object: the destructor. Store the vtable 0x08CBB888, trim the array at +0x14 through func_08C012FC, point
// its words at +0x10 / +0xC at +0x18 and clear +8 / +0x14, run func_089C946C, release the arrays at +0x48
// (func_08C01C34), +0x40, +0x3C and +0x38, release +0x30 (func_08C00980), trim +0x14 again, func_08A780B0, and
// continue in the tail call func_08A5BC54(a0, 0x80, 4).

// --- 0x089F240C ----------------------------------------------------------------------------------------------
// a0 = the map, a1 = a holder whose first word is the tree. With no tree the holder's zero is released and the
// answer is 1. With a tree the key is func_089F1724(a0, 0), looked up in the tree (func_08A76F20): found -> the tree
// is released and the answer is 1; not found -> func_08A76AA0 puts the new node in the frame's first word, which is
// released when it came back non-zero, and the temporary is destroyed; the answer is 1 when a node came back, else 0.
void func_089F240C(Runtime &rt, AllegrexContext &ctx) {
    using namespace gt::game::hot;
    const u32 map = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    u32 inserted = 1u;
    const u32 tree = word(rt, holder);
    if (tree == 0u) {
        invoke(rt, ctx, 0x08A5BAD8u, {map, 0u});
        ctx.gpr[2] = inserted;
        return;
    }
    const u32 key = call(rt, ctx, 0x089F1724u, {map, 0u});
    if (call(rt, ctx, 0x08A76F20u, {tree, key}) != 0u) {
        invoke(rt, ctx, 0x08A5BAD8u, {map, tree});
        ctx.gpr[2] = inserted;
        return;
    }
    inserted = 0u;
    invoke(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    const u32 node = word(rt, frame.at(0u));
    if (node != 0u) {
        inserted = 1u;
        invoke(rt, ctx, 0x08A5BAD8u, {map, node});
    }
    invoke(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = inserted;
}

// --- 0x08A13F1C ----------------------------------------------------------------------------------------------
// a0 = object: the constructor. Store the vtable 0x08CD0418, func_08ACF184(word at 0x08CFFAAC, 0), the byte at
// +0x41 becomes 1, then func_08A1371C, func_08B28C74(+0x10), func_08B1B99C(+0x3C), func_08A12AE0,
// func_08ACEF04(+0x240), func_08B28BE0(+0x200), func_08A19DD4(+0x178), func_08A19DD4(+0x140), func_08B241A0(+0xA0),
// func_08C15D30(+0x5C), func_08B28BE0(+0x10), and continue in the tail call func_089C16C8(a0).

} // namespace
} // namespace new_batch_main_946
} // namespace gt::game

#define NEW946(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_946::name, gt::ReturnKind::kind)
NEW946(0x089F240Cu, func_089F240C, Word);
