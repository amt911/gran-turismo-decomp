// New batch 224 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; this is a draft batch, not yet
// verified by the differential gate.
//
// The shapes the batch repeats: a call whose v0/v1/f0 the next instruction reads (call_keep), the
// compiler's virtual call (v1 = vtable, v0 = the slot), the standard library's COW string (a header
// at data-0xC: length, capacity, reference count) with its release / push_back inline, and the
// compiler's vector {begin, end, capacity}.
//
// Left (read, not written), 2 of the 9 addresses:
//  - 0x08B758A4: a coroutine/continuation resume — 0x08B7470C builds a 0x4E8-byte context on its frame
//    (the s0-s7/sp/ra record) and the 6 path writes word(frame+0x9B8) over its own saved ra before the
//    epilogue returns through it. setjmp/longjmp-shaped, so not drafted.
//  - 0x08B30660: reads two stack-passed arguments (lbu/lw at fp+0x60 / fp+0x64) and builds an argument
//    block with unaligned swl/swr stores at sp+0..sp+0xB for the import 0x08C7AEC0; the header layout
//    was not certain enough to write.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_224_f21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them: the instructions after it read the
// callee's registers, and a callee that never writes v0 hands the previous one on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: `lw v1, 0(object); lw v0, offset(v1); jalr v0` — v1 is the vtable at
// the call, v0 the slot, and afterwards both are the callee's.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// ---------------------------------------------------------------------------------------------------
// 0x088EC7D8 (a0 = object, a1 = a {text, length, .., byte +9, word +0x1C} record, a2 / a3 = two output
// words): the object's +0x538 holder runs its virtual 0xD4; when the record has a text and a length a
// block is built on the stack (`length` bytes of the text through func_08B79A88 and, behind them, the
// word 3 and two zero bytes), and the holder's 0x68 virtual with (the signed half at 0x08CDD3AC, the
// table 0x08CA0B44, 0, that block, 0) gives the first id (s4, -1 when skipped), whose 0x74 virtual
// result goes to *a2. The holder's 0x68 with (the signed half at self+0x58C, 0x08CA0B34, 0, 0, 0) gives
// the second id, whose 0x74 result goes to *a3. Then a 0x40-byte record at the frame is cleared and
// filled: +0 = -1, +2 = the holder's 0x90 virtual byte, +8 = the second id, +0xC = the first id,
// +0x10 = the length, +0x38 = 9, +0x3C / +0x3D = -1, +0x3E = 0, +0x3F = 1, +0x34 = 0, +0x35 = 1 and,
// when the record's byte at +9 is set, +0x30 = its word at +0x1C. The holder's 0x68 with (the signed
// half at self+0x578, 0x08CA0B5C, 0, record, 0) gives a third id (s1); the 0x74 virtual result goes to
// the third id's +4 when not null, the holder's 0xD8 virtual runs and v0 = that 0x74 result (s0).
void func_088EC7D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 first_out = ctx.gpr[6];
    const u32 second_out = ctx.gpr[7];
    GuestFrame frame(ctx, 0x70u);
    const u32 fp = frame.at(0u);
    // The prologue's saves (s0-s5 at +0x50.., fp at +0x68, ra at +0x6C): callees see them, and the epilogue reloads
    // the registers from the frame.
    for (unsigned i = 0; i < 6u; ++i) put(rt, fp + 0x50u + i * 4u, ctx.gpr[16u + i]);
    put(rt, fp + 0x68u, ctx.gpr[30]);
    put(rt, fp + 0x6Cu, ctx.gpr[31]);
    struct ReloadFromFrame {
        Runtime &rt_;
        AllegrexContext &ctx_;
        u32 base_;
        ~ReloadFromFrame() {
            for (unsigned i = 0; i < 6u; ++i) ctx_.gpr[16u + i] = word(rt_, base_ + 0x50u + i * 4u);
            ctx_.gpr[30] = word(rt_, base_ + 0x68u);
            ctx_.gpr[31] = word(rt_, base_ + 0x6Cu);
        }
    } reload_from_frame{rt, ctx, fp};
    const u32 holder = word(rt, self + 0x538u);
    (void)call_virtual(rt, ctx, holder, 0xD4u, {holder, record, first_out, second_out});
    s32 first_id = -1;          // s4
    u32 second_id = first_out;  // s1: a2 until the first 0x68 virtual answers
    if (word(rt, record) != 0u && word(rt, record + 4u) != 0u) {
        const u32 length = word(rt, record + 4u);
        const u32 bytes = (word(rt, 0x08CE9C54u) + 0x1Eu) & ~0xFu;
        ctx.gpr[29] -= bytes;
        const u32 buffer = ctx.gpr[29];
        const u32 tail = buffer + length;
        put8(rt, buffer + 0u, 0u);
        put8(rt, buffer + 1u, 0u);
        put8(rt, buffer + 2u, 0u);
        put8(rt, buffer + 3u, 0u);
        put(rt, tail, 3u);
        put8(rt, tail + 5u, 0u);
        put8(rt, tail + 4u, 0u);
        (void)call(rt, ctx, 0x08B79A88u, {buffer, word(rt, record), length});
        const u32 writer = word(rt, self + 0x538u);
        first_id = static_cast<s32>(
            call_virtual(rt, ctx, writer, 0x68u,
                         {writer, static_cast<u32>(signed_half_at(rt, 0x08CDD3ACu)), 0x08CA0B44u, 0u, buffer, 0u})
                .v0);
        const u32 answerer = word(rt, self + 0x538u);
        put(rt, first_out, call_virtual(rt, ctx, answerer, 0x74u, {answerer, static_cast<u32>(first_id)}).v0);
    }
    const u32 id_writer = word(rt, self + 0x538u);
    second_id = call_virtual(rt, ctx, id_writer, 0x68u,
                             {id_writer, static_cast<u32>(signed_half_at(rt, self + 0x58Cu)), 0x08CA0B34u, 0u, 0u,
                              0u})
                    .v0;
    const u32 id_answerer = word(rt, self + 0x538u);
    put(rt, second_out, call_virtual(rt, ctx, id_answerer, 0x74u, {id_answerer, second_id}).v0);

    (void)call(rt, ctx, 0x08B36018u, {fp, 0u, 0x40u});  // the 0x40-byte record cleared
    put8(rt, fp + 0x00u, 0xFFFFFFFFu);
    const u32 source = word(rt, self + 0x538u);
    // a1 still holds the holder (the delay slot copies it to a0); a2 = 0x40 and a3 = 0 are left over.
    const u32 flag = call_virtual(rt, ctx, source, 0x90u, {source, source, 0x40u, 0u}).v0;
    put8(rt, fp + 0x02u, flag);
    put(rt, fp + 0x18u, 0u);
    put(rt, fp + 0x1Cu, 0u);
    put(rt, fp + 0x08u, second_id);
    put(rt, fp + 0x0Cu, static_cast<u32>(first_id));
    put(rt, fp + 0x10u, word(rt, record + 4u));
    put(rt, fp + 0x38u, 9u);
    put8(rt, fp + 0x3Du, 0xFFFFFFFFu);
    put8(rt, fp + 0x3Fu, 1u);
    put8(rt, fp + 0x03u, 0u);
    put(rt, fp + 0x14u, 0u);
    put8(rt, fp + 0x35u, 1u);
    put8(rt, fp + 0x34u, 0u);
    put(rt, fp + 0x30u, 0u);
    put8(rt, fp + 0x3Cu, 0xFFFFFFFFu);
    put8(rt, fp + 0x3Eu, 0u);
    if (rt.memory().load8(record + 9u) != 0u) put(rt, fp + 0x30u, word(rt, record + 0x1Cu));

    const u32 final_writer = word(rt, self + 0x538u);
    second_id = call_virtual(rt, ctx, final_writer, 0x68u,
                             {final_writer, static_cast<u32>(signed_half_at(rt, self + 0x578u)), 0x08CA0B5Cu, 0u, fp,
                              0u})
                    .v0;
    const u32 final_answerer = word(rt, self + 0x538u);
    const u32 answer = call_virtual(rt, ctx, final_answerer, 0x74u, {final_answerer, second_id}).v0;
    if (answer != 0u) put(rt, answer + 4u, second_id);
    const u32 last = word(rt, self + 0x538u);
    (void)call_virtual(rt, ctx, last, 0xD8u, {last, second_id, 0x08CA0B5Cu, 0u, fp, 0u});  // a1..t1 left from the 0x68 call
    ctx.gpr[2] = answer;
}

// ---------------------------------------------------------------------------------------------------
// 0x089AFA10 (a0 = object, a1 = an object whose member +0x14 owns the tree, a2 = a vector to fill): the
// key comes from the getter 0x089FEDFC (the word at 0x08CF5C44); the tree at frame +0x20 is made empty
// (its header at +0x24: no root, links to itself, count 0) and, under the lock 0x08CF4AA4, the caller's
// vector is assigned from the tree's owner and erased (func_08BFBB38, func_08BF9B6C). lower_bound(tree,
// &key) (func_08BF9104) either finds a node whose key at +0x10 is not above the key, or a hint_insert
// (func_08BF99BC) with the key and a zero second word makes one. The node's +0x14 receives a 12-byte
// object (func_08B62344) whose words are 0x08CCEAC8, 0x08BF8A30 and 0; then the object's +0x14 member is
// told about the tree through 0x0897876C and the guard at frame +0x1C takes the vtable 0x08CCEAB8.
// Every pointer of the temporary vector whose object does not carry 0x200 in its +0x138 flags is pushed
// back into a2 (the inline push_back, func_08BFB9D8 when the vector is full) and, under the lock again,
// a2 is assigned the temporary; the byte self+0x3C is set, 0x08B1C47C runs, the vector is emptied
// (func_08BF8B48 then func_08A5BC54) and the guard is released (0x089FD82C). v0 is the last call's.

// ---------------------------------------------------------------------------------------------------
// The standard library's COW string: a cell header sits 0xC bytes before the data pointer (length at
// -0xC, capacity at -8, reference count at -4); the shared empty string is the cell 0x08D74FD0.
constexpr u32 kStringEmptyCell = 0x08D74FD0u;
constexpr u32 kStringExchangeAndAdd = 0x08B60804u;  // __exchange_and_add(int *, int), the old value
constexpr u32 kStringRepDestroy = 0x08B8542Cu;      // _Rep::_M_destroy(rep *, const allocator &)
constexpr u32 kStringFromCString = 0x08B85EB8u;     // string(out, const char *, const allocator &)
constexpr u32 kStringAssign = 0x08B855E0u;          // operator=(const string &)
constexpr u32 kStringGrow = 0x08B864ECu;            // the growth of an append

// The release of the cell the string at `slot` holds: the shared empty cell does nothing, otherwise
// the reference count at data-4 goes down and at zero the cell is destroyed with `flag_slot` (the
// allocator argument the original passes from its frame).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 flag_slot) {
    const u32 data = word(rt, slot);
    if (data - 0xCu == kStringEmptyCell) {
        ctx.gpr[4] = slot;  // the branch's delay slot
        return;
    }
    const u32 references = call(rt, ctx, kStringExchangeAndAdd, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) {
        ctx.gpr[4] = slot;
        return;
    }
    ctx.gpr[4] = slot;
    (void)call(rt, ctx, kStringRepDestroy, {data - 0xCu, flag_slot});
}

// `basic_string::push_back` inline: the cell grows (func_08B864EC(slot, length + 1)) when its capacity
// is short or it is shared, then the byte goes at the current length, the reference count is cleared,
// the new length stored and the terminator written behind the byte.
void append_byte(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    const u32 data = word(rt, slot);
    const u32 length = word(rt, data - 0xCu);
    const u32 capacity = word(rt, data - 0x8u);
    const u32 shared = word(rt, data - 0x4u);
    const u32 want = length + 1u;
    if (capacity < want || static_cast<s32>(shared) > 0) (void)call(rt, ctx, kStringGrow, {slot, want});
    const u32 current = word(rt, slot);
    const u32 current_length = word(rt, current - 0xCu);
    put8(rt, current + current_length, value);
    put(rt, current - 0x4u, 0u);
    put(rt, current - 0xCu, want);
    put8(rt, current + want, 0u);
}

// 0x08A473D0 (a0 = the string to build, a1 = the source string): when the word at 0x08D69524 is below
// 10 and its bit in 0x3D8 is set, the source is copied through a COW string that turned every '.' (0x2E)
// into a ',' (0x2C) (push_back inline, the growth through func_08B864EC), that copy is rebuilt from its
// bytes (func_08B85EB8) and assigned (func_08B855E0); otherwise the source is assigned directly. The
// result is constructed at a0 from the string's bytes (func_08B85EB8) and a0 is answered. Each temporary
// cell is released (0x08B60804 / 0x08B8542C, the shared empty cell skipped).

// ---------------------------------------------------------------------------------------------------
// 0x088A7F1C (a0 = object, a1 = a transform, a2 = another, a3 = a third, t0 = the extra argument the
// first call gets, t1 = a fourth transform, f12 / f13 / f14 = three floats): the local matrix at
// a0+0x104 is rebuilt from a2 and a1 under their +0x50 and +0x38 halves (0x08BAE264, 0x08BAE250,
// 0x08BAE2B0, 0x08BAE2FC and 0x08BAE330 are the float library's pair, matrix and product helpers).
// When the matrix's +4 and +8 words differ, or the float at the word the matrix points to, +0xC, is
// below f12, the matrices are combined with the negated xyz of 0x08BAC230(a1, a3) and t1
// (0x08BAC284, 0x08BAE278) into three 4-vectors whose w is f12 / f13 / f14, which 0x0896108C adds to
// a0+0x104. v0 is that call's result (the matrix's word on the early exit).

// ---------------------------------------------------------------------------------------------------
// 0x08B472AC (a0 = object with a list at +0x2C): the list's count (func_08B1FDB0) sizes two arrays on
// the stack: one 0x0C-byte record per entry, and one vtable word per entry. Walking the list from
// +0x30, an entry whose vtable's byte at +0x30 is set gives a record {vtable[0], 0xB0E, 0} and its
// vtable in the word array, until the count is reached or the list ends. That call descriptor list goes
// to func_08C7AE18(records, count, 0, 1); a null answer, or a negative one other than 0x80410717, ends
// the function. Otherwise each record again walks its entry: a state word at +8 with 0x100 / 0x200 /
// 0x800, or 2 / 4 / 8, selects the object (the word array entry) for the object's 0x94 and then 0xA4
// virtual with the object's vtable word as the second argument; in the 2 / 4 / 8 arm a byte at +0x31
// sends it to func_08B46AA0 instead, and a byte at +0x32 picks func_08B471FC over func_08B4665C after
// func_08B3F910 / func_08B463D4 marked it (the marked arm's 0x94 virtual carries 1 in a2). v0 is the
// queue's answer, 0 when the list is empty, or the last virtual call's.

// ---------------------------------------------------------------------------------------------------
// Shared pointers of the standard library: an object's reference count sits at control+8 (the ll/sc
// loops of the original), and a released count of one runs the object's virtual 0xC with the control
// block as a0. Wide strings use their own empty cell (0x08D75298) and _M_destroy (0x08B93554).
void count_up(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }
u32 count_down(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    if (count_down(rt, control + 8u) == 1u) (void)call_virtual(rt, ctx, control, 0x0Cu, {control});
}
void release_wide_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag_slot) {
    if (data - 0xCu == 0x08D75298u) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return;
    (void)call(rt, ctx, 0x08B93554u, {data - 0xCu, flag_slot});
}

// 0x088B0818 (a0 = object with a tree at +8 under the lock +0x20, a1 = a key string, a2 = a pair
// {object, control block}): under the lock, a null pair does nothing. The key is copy-constructed at
// frame +4 (func_08B93CD8) and looked up (func_08BAEE1C); the end marker is self+0xC. At a node the
// key's cell is compared with the node's key cell (+0x10) through func_08B36170 over the shorter
// length, a non-zero answer used as is and otherwise the length difference: below zero inserts.
// func_08B9432C copy-constructs the pair at frame +0x10, func_08BAFA9C inserts it with the found node
// as the hint and the temporary's control block (frame +0x18) and key cell (frame +0x10) are
// released. Then the node's +0x14 takes the object (it and the passed control block get a reference
// each), the control block it held at +0x18 is released and replaced, and the passed control block's
// extra reference is released. The key temporary (frame +4) goes and the lock is released; v0 is the
// unlock's.

// ---------------------------------------------------------------------------------------------------
// 0x089DEBD4 (a0 = object, a1 = a holder whose word is an object with a count): the object's +0x140
// word, xor 0x80 and shifted right 7, picks one of its 12-byte vectors at +0xE0 + 0xC * bit + 0xC
// (begin, end, capacity). The holder's object answers its count through the 0x7C virtual (a null one is
// reported by func_08A5BB7C first): with a count the vector is resized to it (func_08BF1080 when it
// already holds more, otherwise func_08BF1768), and for every index two floats are fetched: the object's
// 0x84 virtual fills a temporary (index), that temporary's 0x84 (0) fills another, whose 0x54 virtual
// answers the float stored at the entry's +0 (func_08A5B9EC releases it); then the first temporary's
// 0x84 (1) and 0x54 give the float at the entry's +4. Both temporaries are released each round. v0 is
// the holder when the loop ends. A zero count instead empties the vector (its three words swapped with
// a zero vector on the frame, func_08BF0BF0) and frees its storage (func_08B35254).

} // namespace
} // namespace new_batch_main_224_f21
} // namespace gt::game

#define MAIN224(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_224_f21::name, gt::ReturnKind::kind)
MAIN224(0x088EC7D8u, func_088EC7D8, Word);
