// Main-session batch 974 (draft, unverified): functions whose earlier drafts mismatched the gate or that were skipped
// twice. Written as structured C from `tools.disasm`; the subscript of the old drafts (batches 21/22) and of the
// unregistered register-level bodies (hot_batch_90/99/307/308) were used only as reading aids.
//
// The five 0x08B948FC-family tree lookups are the same body with a different insertion helper. The old draft + the asm
// show the fix: when the last comparison went left (negative order) the predecessor candidate is the *current node*,
// not the header's left sentinel (`addu s4, s2, zero` is the delay slot of the `beqz` at 0x08BF6FF4 and runs on both
// paths), and the second pass reads the node, not the sentinel.
//
// 0x08AB7260: the two 0x08AB6F7C calls take the self object in a1 as well (`addu a1, s2, zero` before both), and the
// zero-count arm passes the node header word (not its -0xC length) to 0x08A767EC (a3 is only reloaded on the other arm).
//
// Delay slots run before their branch/call; v0 (and v1 where the original leaves it) is set as the asm leaves it on
// every path; every argument register a callee reads is passed.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_974 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline void put8(Runtime &rt, u32 address, u32 value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
inline u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }

// A guest call; afterwards v0 / v1 / f0 hold the callee's, as after the original's `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// A virtual call as the compiler issues it: v1 = the vtable (object[0]), v0 = the slot's function, then `jalr v0`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call(rt, ctx, function, arguments);
}

// --- 0x08B948FC family: unique-key insert of a counted string into a red-black tree. The tree header is at tree + 4
// (leftmost node at tree + 0xC, root at tree + 8); a node's key pointer is at +0x10, children at +8 (left) / +0xC
// (right); a counted string's length is the word at data - 0xC. The descent compares key against node (0x08B36170 on
// the shorter length, else the length difference); a negative order goes left. On a miss the predecessor (the last node
// when it did not go left, otherwise func_08B5F174(leftmost/candidate)) is compared once more; order >= 0 means the key
// exists (v1 = 0, v0 = that node), a negative one inserts (v1 = 1, v0 = the new node). v1 is the word at sp + 0xC whose
// low byte is the flag, exactly as the original stores a byte and reloads the word.
void rb_find_insert(Runtime &rt, AllegrexContext &ctx, u32 insert) {
    const u32 tree = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    u32 node = word(rt, tree + 8u);
    u32 predecessor = tree + 4u;
    bool went_right = false;
    if (node != 0u) {
        for (;;) {
            const u32 text = word(rt, key);
            const u32 key_length = word(rt, text - 0xCu);
            const u32 node_text = word(rt, node + 0x10u);
            const u32 node_length = word(rt, node_text - 0xCu);
            std::uint32_t order = key_length - node_length;
            const u32 shorter = node_length < key_length ? node_length : key_length;
            const u32 compared = call(rt, ctx, 0x08B36170u, {text, node_text, shorter});
            if (compared != 0u) order = compared;
            const bool left = (order >> 31u) != 0u;
            const u32 next = left ? word(rt, node + 8u) : word(rt, node + 0xCu);
            if (next == 0u) {
                predecessor = node;
                went_right = !left;
                break;
            }
            node = next;
        }
    }
    bool insert_now = false;
    if (!went_right) {
        if (predecessor == word(rt, tree + 0xCu)) {
            insert_now = true;
        } else {
            node = call(rt, ctx, 0x08B5F174u, {predecessor});
        }
    }
    if (!insert_now) {
        const u32 node_text = word(rt, node + 0x10u);
        const u32 text = word(rt, key);
        const u32 node_length = word(rt, node_text - 0xCu);
        const u32 key_length = word(rt, text - 0xCu);
        const u32 shorter = key_length < node_length ? key_length : node_length;
        std::uint32_t order = node_length - key_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {node_text, text, shorter});
        if (compared != 0u) order = compared;
        insert_now = signed_of(order) < 0;
    }
    if (insert_now) node = call(rt, ctx, insert, {tree, 0u, predecessor, key});
    put8(rt, frame.at(0xCu), insert_now ? 1u : 0u);
    ctx.gpr[2] = node;
    ctx.gpr[3] = word(rt, frame.at(0xCu));
}

void func_08BF6F58(Runtime &rt, AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08BF6E48u); }
void func_08C334A0(Runtime &rt, AllegrexContext &ctx) { rb_find_insert(rt, ctx, 0x08C333A0u); }

// --- Shared release of a counted block (base = pointer - 0xC): skipped when it is the shared empty block 0x08D74FD0,
// otherwise freed when func_08B60804(pointer - 4, -1) answers <= 0. v0 stays the last executed call's.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, 0x08B8542Cu, {pointer - 0xCu, marker});
}
void release_counted_block(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 marker) {
    release_counted(rt, ctx, word(rt, slot), marker);
}

// --- 0x08AB7260 (self = a0, output = a1): func_08AB7004 fills a counted block at sp + 0xC from self; that block is
// compared with the object at self + 0x14 through 0x08B36170 (its non-zero answer becomes the count) and released.
// The count picks the message 0x08CB428C (non-zero) or 0x08CB42A0 (zero); 0x08AB6F7C builds a second block (self in a1)
// that 0x08A767EC hands to `output`, then it is released too.

// --- 0x08830BFC (destination = a0, a1 passed on, kind = a2, holder = a3): 0x088297A8 fills a holder at sp + 8, whose
// object 0x088294D0 turns into the kept value; the holder is released. kind >= 2 takes the holder's word +4 and its
// virtual slot 0x3C as the count (a missing object is reported with 0x08C9A2B4); kind == 1 keeps the count 0 but still
// tests the holder's word +0; kind <= 0 skips that test. With a holder word, 0x08847008 / 0x08846E50 give the value
// passed to 0x08860500; without it 0 and 1 are passed. The result drives 0x08A85B1C (&local, flag), the destination is
// assigned the local when it is not it, and both temporaries are released.

// --- 0x089D0BE0 (destination = a0, a1 passed on, kind = a2, holder = a3): 0x089CD62C fills sp + 0x10. kind 0:
// 0x089CD884(sp + 8, object) then 0x08A6D2D4(sp + 0xC, sp + 8); the result is assigned to the destination when it is
// not it and released, and the block at sp + 8 is released. kind 1: holder's word's virtual slot 0xC writes sp + 4,
// 0x089CD344(object, sp + 4), and the sp + 4 block is released. Other kinds only release sp + 0x10 at the end.

// --- 0x08A3FE08 (destination record = a0): 0x08A3F76C builds the source record at sp, 0x08A3F988 the receiver at
// sp + 4 (both checked with 0x08A5BB7C: 0x08CADA50 / 0x08CADA84). The source's member +0x14 has virtual slot 0x10
// called and the answer becomes the destination's +0x14; 0xED bytes are copied from source + 0x18 to destination + 0x18
// (the original's alignment split word/byte and halfword/byte loops copy the same 0xED bytes). Then 0x08A5BAD8 assigns
// sp + 4 into the destination when it is not it, and both temporaries are released (v0 = the last release's).

// --- 0x0883976C (destination = a0): 0x08838FBC builds a holder at sp + 4 whose core 0x08838DC4 returns; the holder is
// released. 0x08A98A70 builds a second holder at sp + 8, and 0x08930F8C(core, sp + 0x10) fills a range of 64-bit keys at
// sp + 0x10 .. sp + 0x1F0. Each key that is not the all-ones end marker (-1:-1) becomes a 0x08A5DEE8 value that is pushed
// into the map at sp + 8 + 0x14 (0x08B8A03C when the slot is empty, 0x08A76ABC / a pointer bump when it is full); each
// temporary is released. Then 0x08A5BAD8 assigns sp + 8 into the destination when it is not it, and both holders are
// released (v0 = the last release's).

// --- 0x088DC32C (self = a0, flag = a1 & 0xFF, second = a2 & 0xFF): when both flag and self + 0x640 are set it polls
// 0x088E4AA8 / 0x088E4A20 over that object. A successful 0x088E4A20 that 0x088D9C70 answers stores its v0 / v1 at
// self + 0x130 (+0x48 / +0x4C), then with `second` (or a non-0xFF state byte) it runs 0x088D5E80(self + 4) and passes
// its v0 / v1 to 0x088E6A9C(self + 0x640, flag, ..., ...) and sets the byte self + 0x5B5 = 1 (returns 1). A zero
// 0x088E4A20 after 0x088E4AA8 first calls the owner virtual slot 0x70 at self + 0x148, reports through 0x088E49D0 and
// clears self + 0x5BC; every dead end returns 0. v0 and v1 are both the 0/1 flag.

}  // namespace
}  // namespace new_batch_main_974
}  // namespace gt::game

#define NEW974(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_974::name, gt::ReturnKind::kind)
NEW974(0x08BF6F58u, func_08BF6F58, DoubleWord);
NEW974(0x08C334A0u, func_08C334A0, DoubleWord);
