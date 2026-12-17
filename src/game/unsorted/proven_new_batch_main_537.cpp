// New batch main 537: 30 functions (168/176/180-byte shapes) the earlier batches drafted but could not gate with
// useful inputs, rewritten from `tools.disasm` and re-checked line by line against the asm.
// DRAFT: none has been through the differential gate yet (the main session writes, the verifier gates).
// No names: none has evidence. Synthetic input shapes: /tmp/claude-1000/shapes_main537.txt.
//
// Groups, each with its helper's comment above it:
//   * the multimap inserts keyed by a signed/unsigned byte (two instances of one shape);
//   * constructor-shaped functions (one base constructor plus two name tests, four instances);
//   * a long tail of one-off bodies with the original's delay-slot and v0 paths spelled out.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_537 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold its results, as after the original's `jal` / `jalr`.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, target, arguments).v0;
}
// The same, with the argument registers the original sets before the `jal` (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call(rt, ctx, target, arguments);
}
// `lw v0, slot(vtable); jalr v0`: the callee starts with v0 = its own address, as the original enters it.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}
GuestResult call_virtual_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_result(rt, ctx, target, arguments);
}

// --- the multimap inserts (2 addresses) ----------------------------------------------------------------------
// a1 = the map (moved to a0), a2 = the holder; `prepare` fills the frame for the map's key, read as the first
// byte of sp. With no node (the holder's first word zero), `insert` adds the key with sp+8 as its a0, the holder
// is released when it is not that slot, and the slot is destroyed. With a node, `insert` works on sp+4 and the
// node's virtual at vtable +0xF4 (a0 = node, a1 = sp+4) runs; the slot at sp+4 is destroyed last. v0 = that
// destruction's answer on both paths.
enum class KeyLoad { UnsignedByte, SignedByte };

u32 load_key(Runtime &rt, u32 address, KeyLoad kind) {
    const u32 value = rt.memory().load8(address);
    return kind == KeyLoad::SignedByte ? static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))) : value;
}

void multimap_insert(Runtime &rt, AllegrexContext &ctx, u32 prepare, u32 insert, KeyLoad kind) {
    const u32 map = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 pair = frame.at(0u);
    const u32 node_slot = frame.at(4u);
    const u32 key_slot = frame.at(8u);
    call_set(rt, ctx, prepare, {map, pair});
    const u32 node = word(rt, holder);
    const u32 key = load_key(rt, pair, kind);
    if (node == 0u) {
        call_set(rt, ctx, insert, {key_slot, key});
        if (holder != key_slot) call_set(rt, ctx, 0x08A5BAD8u, {holder, word(rt, key_slot)});
        ctx.gpr[2] = call_set(rt, ctx, 0x08A5B9ECu, {key_slot});
        return;
    }
    const u32 target = word(rt, word(rt, node) + 0xF4u);  // the jal's delay slot
    call_set(rt, ctx, insert, {node_slot, key});
    call(rt, ctx, target, {node, node_slot});  // v0 = insert's answer entering the virtual, as the asm
    ctx.gpr[2] = call_set(rt, ctx, 0x08A5B9ECu, {node_slot});
}


// 0x08C328B4 (a0 = holder, a1 = object, a2 = the output holder): func_08A950D0 builds a 0x10-byte record at sp
// from the holder's word at +8; the object at a1 + 4 (reported through func_08A5BB7C against 0x08CB30B0 when null)
// takes its virtual at vtable +0x110 with a0 = the object, a1 = the record's word at +0x14 and a2 = the holder's
// word at +8. The output is released when it is not sp, then the record: v0 = that destruction's answer.

// --- a constructor plus two name tests (4 addresses) ---------------------------------------------------------
// a0 = this, a1 = the boolean the base constructor stores, a2 = a name pointer the base keeps. The vtable is
// stored at *this, then func_08B35FD8(a1, name) tells the type: the first name miss returns its own answer, the
// second leaves 0, a match constructs the sub-object at this + 8 (func_08B61BC8 then func_08B61B90). v0 = the
// last call's answer on every path.
void construct_testing(Runtime &rt, AllegrexContext &ctx, u32 base_constructor, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 name = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, base_constructor, {self, name});
    put(rt, self, vtable);
    if (call_set(rt, ctx, 0x08B35FD8u, {flag, 0x08CB57E4u}) != 0u) {
        if (call_set(rt, ctx, 0x08B35FD8u, {flag, 0x08CB57E8u}) != 0u) {
            call_set(rt, ctx, 0x08B61BC8u, {self + 8u});
            ctx.gpr[2] = call_set(rt, ctx, 0x08B61B90u, {self + 8u, flag, 0u});
        }
    }
}


// 0x0885FCA4 (a0 = a holder): the object at the holder's word + 0x5AC is created by func_088D6AD0; a loop of at
// most 0x1C2 rounds waits for it: func_088D6B38 answers 1 (return 1), func_08B1A844 answers non-zero (return 0),
// the poll func_088D4C9C on its block at +4 non-zero with its byte at +0x5BC non-zero returns 0, and
// func_08B2E2B8(0x186A0) ends each round. A loop that runs out answers 0.

// 0x0886E648 (a0 = object): the destructor. Store the vtable 0x08CBF770, run func_0886A8B8(+0, index 0..2, 0),
// func_0886AA0C for 2, 5 and 6, then release the member at +0x70 through the virtual at its vtable +0 (a1 = the
// word at +0x70) when +0x74 holds one; continue in the tail call func_0886A858(a0).

// 0x0888CAFC (a0 = object, a1 = the relation's index, a2 = a selector, a3 = a direction): func_088DA788(a0's word
// at +4) answers a record whose word at +0x618 is the table. Selector 1 reads the pair at +0x210 / +0x214 and the
// object's word at +0x70; any other selector's index at +0x30 picks a 0xC-byte entry into that table (words at
// +0x10 / +0x14) and the object's word at index*4 + 0x100. v0 = direction ? that word - the entry's : the entry's
// - that word; v1 (and a3) = a1's word at +0x14 minus the pair's second word (the other order when direction is set).
void func_0888CAFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 selector = ctx.gpr[6] & 0xFFu;
    const u32 direction = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 base = word(rt, self + 4u);
    const u32 table = word(rt, base + 0x618u);  // the call's delay slot
    const u32 record = call_set(rt, ctx, 0x088DA788u, {base, ctx.gpr[5]});  // a1 is that callee's index
    u32 pair_second = 0u;
    u32 object_word = 0u;
    u32 entry_first = 0u;
    if (selector == 1u) {
        pair_second = word(rt, table + 0x214u);
        entry_first = word(rt, table + 0x210u);
        object_word = word(rt, record + 0x70u);
    } else {
        const u32 index = word(rt, record + 0x30u);
        const u32 entry = table + ((index << 4) - (index << 2));
        pair_second = word(rt, entry + 0x14u);
        object_word = word(rt, record + (index << 2) + 0x100u);
        entry_first = word(rt, entry + 0x10u);
    }
    const u32 record_word = word(rt, record + 0x14u);
    const u32 first_answer = direction == 0u ? object_word - entry_first : entry_first - object_word;
    const u32 second_answer = direction == 0u ? pair_second - record_word : record_word - pair_second;
    ctx.gpr[3] = second_answer;
    ctx.gpr[7] = second_answer;
    ctx.gpr[2] = first_answer;
}

// 0x088B3D38 (a0 = a source, a1 = a destination sink): func_08BB15E4(sink, sp) with the source's count at +4 stored
// at sp first; every one of that many entries (word at +0 plus the index) goes through func_08BB1610(sink, entry);
// then func_088BA424(sink, word at +8, (word at +0xC + 0x1F) >> 5 << 2), func_08BB1610(sink, +0x12) and
// func_08BB163C(that answer, +0x13). v0 = the last answer.

// 0x088EC56C (a0 = the caller's first argument, a2 = the object): func_088EDD5C gets a 0x1C-byte stack descriptor
// built from the object's words at +0xC0 and the first answer's at +0x10 when the object's word at +0xB4 exists;
// the object's own virtual at vtable +0xA0 answers, and a non-zero answer runs func_088EE154(a0 = object, a1 =
// the caller's a0). v0 = 0 on the paths that do not call.

// 0x0893A4AC (a0 = object, a1, a2, a3): func_08939F4C(a0), func_0893A210(a0) gives a handle, func_0893A0D0(a0, it)
// stores a1 in it, func_0893A3A4(a0, it) stores a2, func_0893A104(a0, it) answers the slot where 1 is stored through
// func_0893A3DC(a0, it), and func_08B79A88 copies a3 into that slot's object with a2 = the object's word at +4; the
// work continues in the tail call func_08939F54(a0).

// 0x0896BABC (a0 = object): the destructor. Store the vtable 0x08CB92F8 and 0x08CB9530 at +0x38, func_08965B78 on
// the word at +0x80, func_08968F98 on the word at +0xD0, then the object at +0xCC - 0xC is released when it is not the
// table 0x08D74FD0 (func_08B60804 answers > 0, else func_08B8542C); release +0xA0, func_089B8884(+0x84),
// func_089BBAC8(a0), and func_08A5BC54(a0, 0xF0, 4). v0 = the last answer.

// --- two stack-built pieces handed to a setter (2 addresses) -------------------------------------------------
// a0 = the output holder. `first(a0 = sp)` and func_08A3F8E8(a0 = sp+4) build two handles (each checked against an
// "empty" string), then func_08B21858 copies what the second holds (+0x14) from the first's name (+0x18), the
// output is released when it is not sp+4, and both temporaries are destroyed. v0 = the last destruction's answer.
void frame_pair_assign(Runtime &rt, AllegrexContext &ctx, u32 first_maker, u32 first_text) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 first_cell = frame.at(0u);
    const u32 second_cell = frame.at(4u);
    call_set(rt, ctx, first_maker, {first_cell, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    call_set(rt, ctx, 0x08A3F8E8u, {second_cell, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    const u32 first = word(rt, first_cell);
    if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {first_text});
    const u32 second = word(rt, second_cell);
    if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADA70u});
    const u32 name = call_set(rt, ctx, 0x08B21C64u, {first + 0x18u});
    call_set(rt, ctx, 0x08B21858u, {second + 0x14u, name});
    if (out != second_cell) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, second_cell)});
    call_set(rt, ctx, 0x08A5B9ECu, {second_cell});
    ctx.gpr[2] = call_set(rt, ctx, 0x08A5B9ECu, {first_cell});
}

void func_08A3FD58(Runtime &rt, AllegrexContext &ctx) {
    frame_pair_assign(rt, ctx, 0x08A3F76Cu, 0x08CADA50u);
}

// 0x08A411A8 (a0 = object with a word vector at +0x14/+0x18, a1 = holder pointer, a2 = a value): the holder's
// index (virtual +0x3C) picks an element of the vector (each 4 bytes); a negative index leaves v0 = the index
// and an index past the end leaves v0 = the vector's begin (the asm's v0 at that point); otherwise
// func_08A40E90(sp, a2) fills a value object that func_08A5BAD8 assigns to the element unless it is the frame
// address, and func_08A5B9EC releases it.

// --- the counted-value emitters (6 instances) -------------------------------------------------------------
// (a0 = the counted value: low word +0x18, high word +0x1C; a1 = the destination; a3 = a pointer to the holder
// pointer). The holder's object is reported through func_08A5BB7C when null and then read through anyway; its
// virtual slot loads the low word into v0 and the high word into v1, which are compared with (a0's pair) as a
// 64-bit number in `order`; func_08A97A6C(sp, bool) builds a bool value object that func_08A5BAD8 copies into
// a1 unless it already is the frame address, and func_08A5B9EC releases it.
enum class PairOrder { UnsignedLess, UnsignedGreater, SignedLess, SignedGreater };

void pair_compare_emit(Runtime &rt, AllegrexContext &ctx, u32 assert_text, u32 slot, PairOrder order) {
    const u32 pair = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder_ref = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 low = word(rt, pair + 0x18u);
    const u32 high = word(rt, pair + 0x1Cu);
    const u32 object = word(rt, holder_ref);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {assert_text});
    const GuestResult loaded = call_virtual_result(rt, ctx, word(rt, word(rt, object) + slot), {object});
    bool less = false;
    switch (order) {
    case PairOrder::UnsignedLess:
        less = loaded.v1 < high || (loaded.v1 == high && loaded.v0 < low);
        break;
    case PairOrder::UnsignedGreater:
        less = high < loaded.v1 || (loaded.v1 == high && low < loaded.v0);
        break;
    case PairOrder::SignedLess:
        less = static_cast<s32>(loaded.v1) < static_cast<s32>(high) || (loaded.v1 == high && loaded.v0 < low);
        break;
    case PairOrder::SignedGreater:
        less = static_cast<s32>(high) < static_cast<s32>(loaded.v1) || (loaded.v1 == high && low < loaded.v0);
        break;
    }
    call_set(rt, ctx, 0x08A97A6Cu, {frame.at(0u), less ? 1u : 0u, loaded.v0});
    if (out != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// 0x08A840F4 (a0 = the counted value's low word at +0x18 / high word at +0x1C, a1 = destination, a3 = holder
// pointer): the holder's virtual +0x4C is the shift count; the 64-bit value is shifted right by it (the asm's
// sllv/srlv/srav with the movn pair for counts >= 32) and func_08A83160(sp, count & 0x20, low, high) builds a
// value object that func_08A5BAD8 assigns to a1 unless it is the frame address; func_08A5B9EC releases it.

// 0x08AC7548 (a0 = object with a handle at +0x2C, a1 = a buffer, a2 = a destination word): under the global
// lock (func_08B344E0 / func_08B3457C) func_08C7AB40(handle, a1, a2, sp, sp + 4) runs with two frame words
// cleared. A non-negative answer stores the byte (+0x29) = (sp[0] != 0) and answers 0; a negative one answers 1
// and clears *a2 when it is one of the two Sony error codes (answer + 0x7F9CFFDD < 2), else answers 2 and sets
// the byte at +0x28.

// 0x08B471FC (a0 = object, a1 = holder pointer, a2 = a flag byte): func_08B3FA98(sp + 8, a1) then
// func_08B3F8A0(sp + 8) names the record func_08C7AE50(holder's object, name, sp, a0 + 0x8D, sp + 4, 0, 1)
// reads (sp + 4 = 0x2400). A non-negative answer with a clear flag calls the object's virtual +0xB0 with
// (object, sp + 8, a0 + 0x8D, sp + 4); otherwise v0 stays the call's answer.

// 0x08821558 (a0 = a pointer to the object pointer, a1 = a value, a2 = a byte selector): a frame pair is filled
// with a tag (0x08CBE7B0 when a2, else 0x08CBE7E0) and a1, handed to the object's func_08A997D0, and retagged
// 0x08CBE7C8; a null object is reported through func_08A5BB7C(0x08C99660) and used. v0 = 0x08CBE7C8.
void func_08821558(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 which = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, self);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99660u});
    if (which != 0u) {
        put(rt, frame.at(8u), 0x08CBE7B0u);
        put(rt, frame.at(0xCu), value);
        call_set(rt, ctx, 0x08A997D0u, {object, frame.at(8u)});
        put(rt, frame.at(8u), 0x08CBE7C8u);
    } else {
        put(rt, frame.at(0u), 0x08CBE7E0u);
        put(rt, frame.at(4u), value);
        call_set(rt, ctx, 0x08A997D0u, {object, frame.at(0u)});
        put(rt, frame.at(0u), 0x08CBE7C8u);
    }
    ctx.gpr[2] = 0x08CBE7C8u;
}

// 0x0882F5C0 (a0 = destination): func_088297A8(sp + 4) fills a holder (reported through
// func_08A5BB7C(0x08C9A2F8) when null), func_088294D0 turns it into an object that is released (func_08A5B9EC)
// right away; func_0885E9D8(object) answers a 64-bit value whose (-1, -1) leaves v0 = -1, else it is asked
// again and func_08A5DEE8(sp, -1, low, high) builds a value object that func_08A5BAD8 assigns to a0 unless it is
// the frame address; func_08A5B9EC releases it.
void func_0882F5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x088297A8u, {frame.at(4u), ctx.gpr[5]});
    const u32 holder = word(rt, frame.at(4u));
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 object = call_set(rt, ctx, 0x088294D0u, {holder});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const GuestResult first = call_result(rt, ctx, 0x0885E9D8u, {object});
    if (first.v0 == 0xFFFFFFFFu && first.v1 == 0xFFFFFFFFu) return;
    const GuestResult second = call_result(rt, ctx, 0x0885E9D8u, {object});
    call_set(rt, ctx, 0x08A5DEE8u, {frame.at(0u), 0xFFFFFFFFu, second.v0, second.v1});
    if (out != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// The Allegrex `wsbw`: byte order reversed within the word (a big-endian 64-bit load is two of these).
u32 swap_bytes(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}

// A 64-bit value printed through a value object: 0x088418B4(sp + 4) fills a holder (reported through
// func_08A5BB7C(0x08C9C584) when null), func_0884177C(object) is released at once, and func_0888EB9C(object)'s
// object holds a big-endian 64-bit value at `offset` (two wsbw byte swaps); func_08A83160(sp, a1, low, high)
// builds the value object that func_08A5BAD8 assigns to a0 unless it is the frame address; func_08A5B9EC ends it.
void print_int64(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 out = ctx.gpr[4];
    const u32 width = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x088418B4u, {frame.at(4u), width});
    const u32 holder = word(rt, frame.at(4u));
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9C584u});
    const u32 object = call_set(rt, ctx, 0x0884177Cu, {holder});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const u32 value = call_set(rt, ctx, 0x0888EB9Cu, {object});
    const u32 high = swap_bytes(word(rt, value + offset));
    const u32 low = swap_bytes(word(rt, value + offset + 4u));
    call_set(rt, ctx, 0x08A83160u, {frame.at(0u), width, low, high});
    if (out != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

void func_08841ECC(Runtime &rt, AllegrexContext &ctx) { print_int64(rt, ctx, 0x18u); }
void func_08842148(Runtime &rt, AllegrexContext &ctx) { print_int64(rt, ctx, 0xF8u); }

} // namespace
} // namespace new_batch_main_537
} // namespace gt::game

#define NEW537(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_537::name, gt::ReturnKind::kind)
NEW537(0x0888CAFCu, func_0888CAFC, DoubleWord);
NEW537(0x08A3FD58u, func_08A3FD58, Word);
NEW537(0x08821558u, func_08821558, Word);
NEW537(0x0882F5C0u, func_0882F5C0, Word);
NEW537(0x08841ECCu, func_08841ECC, Word);
NEW537(0x08842148u, func_08842148, Word);
