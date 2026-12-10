// New batch main 117 (main session): functions emitted by the recompiler that no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the differential gate.
// Registers: callee-saved s0-s7 are restored on exit (SavedS); v0 is the register the asm ends with.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_117_p30 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;

// A guest call with float arguments (f12-f15); v0, v1, a1 and f0 stay as the callee left them (a following call can read them).
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call; afterwards v0 holds its result (v1, a1 and f0 as the callee left them).
GuestResult call_r(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_f(rt, ctx, target, arguments, {});
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_r(rt, ctx, target, arguments).v0;
}
// The callee-saved integer registers, restored when the function returns.
struct SavedS {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedS(AllegrexContext &c) : ctx(c) {
        for (int i = 0; i < 8; ++i) saved[i] = c.gpr[16 + i];
    }
    ~SavedS() {
        for (int i = 0; i < 8; ++i) ctx.gpr[16 + i] = saved[i];
    }
};
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<s8>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<s16>(rt.memory().load16(a)); }
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
u32 half_at(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<u8>(v)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<u16>(v)); }

// 0x08AD3E70: counts entries into 0x08D404D0; on the first one builds a 60-byte record through 0x08B10204 (text from 0x08B37640 over
// 0x08AD354C's result), copies it to sp+0 (the by-value argument area), stores its word +0x20 at 0x08D404CC and calls 0x08AD3D7C with it.
// Any later entry returns 0x60000 (the `lui` left in v0).

// 0x08AEC61C: under the lock 0x08C7AA20/0x08C7AA08 on the word at 0x08D41F6C, walks the 0x6C-byte entries (table word 0x08D41F80, count
// 0x08D41F84): a nonzero mask at entry+4 copies the slots k = 1..12 whose mask bit is set from entry+4+4k to entry+0x38+4k, ORs the mask into
// the word at +0x38 and clears the mask. v0 = the word at 0x08D41F8C read before the unlock.

// 0x08997A4C (a0 = object): stores the vtable words (0x08CCBE20 at +0, 0x08CCC078 at +0x38), releases the members at +0x184 and +0x180
// (0x08A5B9EC), then for the two vector-like members at +0x164 and +0x158 destroys their elements (0x08BF0F4C) and frees a nonempty block
// (0x08A5BC54(begin, size rounded down to 4, 4)); releases the word at +0x154 when set and finishes with 0x08994D78(object); v0 = its result.

// 0x0885F46C (a0 = pointer to a state pointer): a state whose byte +0x5AA is set only releases +0x600 (0x08893664) and returns 1.
// Otherwise it waits on the handle at +0x5AC: 0x088D7158(handle, 1), release +0x600, 0x08B1C47C, 0x08889CF0(state + 0x4584), then polls
// 0x088DA0BC(handle) up to 50 times sleeping 0x2710 (0x08B2E2B8) while it answers nonzero, calls 0x08917AB0(state + 0x5CC) and polls again
// sleeping 0x186A0 until it answers 0. v0 = 0x088D7158's result.

// 0x0880D478 (a0 = object, a1 = argument): builds a fresh object (0x0896B0E4, 0x089BD4DC(a0), 0x08B62344(0x210) -> 0x0880BF70), swaps it into
// the word at +0xE8 (the old holder at +0xEC is destroyed through its vtable slot 0 and cleared), points +0xEC at the lazily built
// singleton at 0x08D75100 (guard byte 0x08D750F8: set via 0x08B6441C/0x08B64494, vtable word 0x08CBCD90) and tail-calls 0x0880B5E8(word +0xE8, a1).

// 0x0880E0F8 (a0 = object, a1/a2 = ids, a3 = index, f12/f13/f14 = scale floats): the float table at word(object) holds 16-byte records;
// the record at index (a3 - (trunc(float +8) - 1)) is passed to 0x089DB078(a1, a2, rec[0..3]), then 0x089DAEA0(a1, a2, f12, f13,
// rec[2] * word(object)[0] * f14, f15 = f14 * (rec[3] * word(object)[1])). v0 = its result, f0 = the third float + f12.

// 0x0885D110 (a0 = pointer to a list holder): walks the 0x188-byte records of the list (base word +0, count +4); records with a nonzero
// byte +0x16 and an id (+0x1C) other than -1 call 0x0885EC80(holder+4, id, 0x0885D54C(rec)) and then, for k = 0 and 1, when
// 0x0885D56C(rec, k) answers nonzero, 0x0885ED58(holder+4, id, k, answer). v0 = the count when it is <= 0, else 0.

// 0x08875138 (a0 = pointer to an object): a null object does nothing (v0 untouched). Otherwise the five 8-byte slots at +0x830..+0x858 are
// visited from the last to the first; for a nonzero holder pointer at slot+4 the count at holder+4 is decremented and, on reaching zero,
// vtable slot 8 runs on the holder, then the count at holder+8 the same way with vtable slot 0xC. Then 0x0887BEB0(object + 0x814),
// 0x08AD0574(object + 0x3E0), 0x08AD0700(object + 0x10) and a tail call of 0x08B64654(object).

// 0x08B33E50 (a0, a1, a2 = arguments passed on): reads the 64-bit time 0x08B33B30(a0, a1, 0, 0, 1); a negative high word returns the low one.
// Otherwise loops: s3 = 0x08B2DDE8(), s2 = 0x08B33D3C(a0, a1, a2) (negative: returned), a second 0x08B2DDE8(); when the two reads agree
// and 0x08B2DE00(a0) is zero, s2 is returned; else the time is read again with 0x08B33B30(a0, a1 as the last call left it, low, high, 0):
// negative high returns its low word, a different pair returns 0x80020130, the same pair repeats the loop.

// 0x08ACB910 (a1 = record): clears 0x44 bytes (0x08B36018), stores in +4 the kind picked from the word at 0x08D69524 (table over 0..12 =
// 0,1,1,2,3,4,5,6,7,8,9,10,11; anything larger 0), and when 0x08B2ED74(9, record + 8) answers 0 fills the record: +0 = 0x44,
// +0xC/+0x10/+0x14/+0x18 = 0x08B2E314(1, 1/3/2/0), the words +0x20/+0x24/+0x28/+0x2C/+0x38/+0x40 = 0; v0 = 1 then, else 0.

// 0x08B062BC (a0 = state, a1 = source, a2 = base): scales the pair of vector halves held at a0+0x30 and a0+0x3C. 0x08C45E40(float +0x60 of the
// object at a1+0xD8) returns a pair that is stored at sp+0xC and passed to 0x08C46718(a0+0x30, sp+0xC, high); 0x08C4AC84(a0+0xC, a1+0x5C) gives a pair
// passed to 0x08C4B5C8(a0+0x3C, ...). With f21 = 0x08BBBEC4(a0+0x30, a0) + 0x08BBBEC4(a0+0x3C, a0+0xC) the ratio 1/f21 goes to both
// halves through 0x08C4ACD0, the float at +0x64 is multiplied by it and 0x08B057F0(base + 24 * bits 12..21 of the word +0x6C, a0, float +0x60) ends it.

// 0x088E9258 (a0 = left, a1 = key 0..5, a2 = right): a three-way ordering predicate on two records, selected by key (0 for a key of 6 or more):
// 0: flag(right) < flag(left), flag = word +0xC set and word +4 == 1 and 0x088E85E8(record) nonzero; 1: word +0x48 of right < left (signed);
// 2: float +0x30 of right < left; 3: word +0xAC of left < right (unsigned); 4: 0x088D09CC(left + 0x30) < 0x088D09CC(right + 0x30) (unsigned);
// 5: 0x088A595C(+0xC record + 8) of left < right's (signed; a null left gives 0, a null right 0). v0 = the answer.
u32 record_flag(Runtime &rt, AllegrexContext &ctx, u32 record) {
    if (word(rt, record + 0xCu) == 0u) return 0u;
    if (word(rt, record + 4u) != 1u) return 0u;
    return call(rt, ctx, 0x088E85E8u, {record}) != 0u ? 1u : 0u;
}

// 0x08937918 (a0 = owner, a1 passed on, a2/a3 = arguments, t0 = out word): after 0x0893656C(a0) and a lookup 0x08936578(a0, a1', a2, a3)
// that answers zero, finds an entry through 0x08939920(a0 + 0x1F4, 0) (-1: nothing), 0x08938EF0 -> record; builds a path in sp+8
// (0x08B7BB6C(buffer, a0 + 0xC), 0x08B7B9AC(buffer, 0x08CA2220)), opens it with 0x08B0C99C(object at sp+0x108, buffer, 0, 0) and,
// when that is not negative, reads record word +8 through 0x08937AF4, queues the pair (result, +8) with 0x08B0C650, finishes the stream
// 0x08B0C778 and stores record +8 at *t0. v0 = the 0x08937AF4 result (0 on a failure), closing with 0x08B0C808(object).

// 0x08C50F00 (a0 = tree, a1 = key): the lower bound in an ordered tree (root word +8 of the tree, nodes with the left child at +8, the right at
// +0xC, a flag byte at +0x10, a string pointer at +0x14 and its length at +0x18; the key holds its flag byte at +0, string pointer +4, length +8).
// Order: the flag (as a boolean) first, then the length, then the bytes (unsigned). v0 = the lowest node not below the key, else tree + 4.

// 0x08B196B8 (a0 = result slot, a1 = owner, a2 = text, a3 = default): walks the text (0x08B18B58 finds the next token start; a '[' token is
// closed at the next ']' through 0x08B7BA50 and its inside converted by 0x08B18B98), looking each name up through 0x08B1916C(owner, name, token);
// a miss clears the result slot (words +0 and +4, byte +8) and returns; a hit builds a 12-byte record at sp (0x08B19538(sp, owner, hit, value)),
// hands it to 0x08B18B18(owner, sp), frees it (0x08B18A98) and continues after the token (past a ']' and a following '.'). The loop ends at
// the end of the text; 0x08B18A58(result, owner) then finishes. v0 = a0.

// 0x088DC32C (a0 = object, a1 = flag, a2 = flag): a zero a1, or no object at +0x640, answers 1. Otherwise waits for the object to become
// usable: while 0x088E4AA8(obj) is zero, 0x088E4A20(obj) zero asks the owner at +0x148 (vtable slot 0x70) for a code, hands it to 0x088E49D0, clears the
// byte +0x5BC and answers 0; else sleeps 1000 (0x08B2E2B8) unless 0x08B1A844 answers nonzero (answer 0). Then stores 0x088D9C70(object) at
// +0x48/+0x4C of the record at +0x130, and (a2 zero: while that record's first byte is 0xFF) polls the same way, finally passes
// 0x088D5E80(object + 4) to 0x088E6A9C(obj, ...), sets the byte +0x5B5 and answers 1.

// 0x089BEA78 (a0 = view, a1/a2 = offsets out, a3/t0 = size out): asks the display object at +0x264 (vtable slot 0x74) for its size pair at
// sp+0/sp+4, 0x0896A35C(a0, 0, 0, sp+8, sp+0xC) for a float pair and 0x08A197F0(a0 + 0x22C) for an int. Float f20 = (float)int word +0x234, f2 =
// (float)result. A 1920 x >= 1080 display gives offsets 0, size f20 and f2 * 1088 / 1080; any other fits the pair (sp+8, sp+0xC) by the smaller of
// pair.y / f2 and pair.x / f20 as scale and centres it (offsets (pair - size) * 0.5).

// Copies `chunks` blocks of 16 bytes (four words loaded, then four stored) and then, when `tail` is set, the last 12 bytes (+8, +0, +4).
void copy_blocks(Runtime &rt, u32 source, u32 destination, u32 chunks, bool tail) {
    for (u32 i = 0; i < chunks; ++i) {
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        put(rt, destination, w0);
        put(rt, destination + 4u, w1);
        put(rt, destination + 8u, w2);
        put(rt, destination + 0xCu, w3);
        source += 16u;
        destination += 16u;
    }
    if (tail) {
        const u32 w2 = word(rt, source + 8u);
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        put(rt, destination + 8u, w2);
        put(rt, destination, w0);
        put(rt, destination + 4u, w1);
    }
}

// 0x088934C4 (a0 = object): under the lock 0x08B344EC(a0 + 4) swaps the signed bytes +0 and +2 of the object (the pair of slot indices), then
// for each of the +3 (signed byte) 1000-byte records copies the 332-byte block of the slot that was at +2 over the block of the slot that
// was at +0 (base +0x38 + 332 * slot), and copies the 9936-byte block (base +0xFD8 + 9936 * slot) of the first over the second. It ends by
// tail-calling the unlock 0x08B34584(a0 + 4).

// 0x08AF1C40 (a0 = queue owner, a1 = value, a2 = mask): for each of the +0x298 entries (0x14 bytes from +0x10) whose word +0x10 shares a bit with
// a2, appends `value` to the 16-slot block chain at +0xC..+0x14 (a new 0x88-byte block from 0x08B35DA0 when the chain is empty or its
// write cursor sits at the end of the block), advancing the cursor by 8 and the element count at +0x14, then links a node (cursor or
// the previous block's) into the entry's list (head +4, tail +8, count +0xC) of the record the entry points to at +8.

// 0x0898BDB4 (a0 = out string, a2 = mode, a3 = pointer to a source): works on the state object that 0x089896CC fills at sp+8
// (a null state raises through 0x08A5BB7C(0x08CA39F0)). Mode 0 builds a text at sp (byte +0x128 clear: 0x08A85B1C(sp, -1); set:
// 0x08A85B1C(sp+4, word +0x12C)) and copies it into a0 (0x08A5BAD8) unless a0 is that very buffer, then releases it (0x08A5B9EC). Mode 1
// calls vtable slot 0x3C of *a3 (a null source raises through 0x08A5BB7C(0x08CA39E8)); a negative answer clears the byte +0x128, otherwise
// the byte is set to 1 and the answer stored at +0x12C. Modes 0 and 1 release the state (0x08A5B9EC(sp+8)) and answer its result; other modes answer 1.
void func_0898BDB4(Runtime &rt, AllegrexContext &ctx) {
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 destination = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 source_cell = ctx.gpr[7];
    const u32 state_slot = frame.at(8u);
    const u32 null_state_message = 0x08CA39F0u;
    // The callees see the registers the original holds: s0 = mode, s1 = source cell, s2 = destination.
    ctx.gpr[16] = mode;
    ctx.gpr[17] = source_cell;
    ctx.gpr[18] = destination;
    if (mode != 0u) ctx.gpr[2] = 1u;
    if (mode > 1u) {
        return;
    }
    ctx.gpr[19] = state_slot;
    call(rt, ctx, 0x089896CCu, {state_slot});
    if (mode == 0u) {
        u32 state = word(rt, state_slot);
        ctx.gpr[16] = state;
        if (state == 0u) call(rt, ctx, 0x08A5BB7Cu, {null_state_message});
        const u32 flag = byte_at(rt, state + 0x128u);
        state = word(rt, state_slot);
        ctx.gpr[16] = state;
        ctx.gpr[2] = flag;
        u32 text;
        if (flag == 0u) {
            text = frame.at(0u);
            call(rt, ctx, 0x08A85B1Cu, {text, 0xFFFFFFFFu});
        } else {
            if (state == 0u) call(rt, ctx, 0x08A5BB7Cu, {null_state_message});
            const u32 value = word(rt, state + 0x12Cu);
            text = frame.at(4u);
            ctx.gpr[16] = text;
            call(rt, ctx, 0x08A85B1Cu, {text, value});
        }
        const u32 built = word(rt, text);
        ctx.gpr[5] = built; // delay slot: a1 holds the text even when the copy is skipped
        if (destination != text) call(rt, ctx, 0x08A5BAD8u, {destination, built});
        call(rt, ctx, 0x08A5B9ECu, {text});
    } else {
        const u32 source = word(rt, source_cell);
        ctx.gpr[17] = source;
        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA39E8u});
        const u32 table = word(rt, source);
        const u32 method = word(rt, table + 0x3Cu);
        ctx.gpr[2] = method;
        ctx.gpr[3] = table;
        const u32 answer = call(rt, ctx, method, {source});
        ctx.gpr[18] = answer;
        if (static_cast<s32>(answer) < 0) {
            const u32 state = word(rt, state_slot);
            ctx.gpr[16] = state;
            if (state == 0u) call(rt, ctx, 0x08A5BB7Cu, {null_state_message});
            put8(rt, state + 0x128u, 0u);
        } else {
            u32 state = word(rt, state_slot);
            ctx.gpr[17] = state;
            if (state == 0u) call(rt, ctx, 0x08A5BB7Cu, {null_state_message});
            put8(rt, state + 0x128u, mode);
            state = word(rt, state_slot);
            ctx.gpr[16] = state;
            if (state == 0u) call(rt, ctx, 0x08A5BB7Cu, {null_state_message});
            put(rt, state + 0x12Cu, answer);
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {state_slot});
}

// 0x08BD44C4 (a0 = record, a1 = context): after the lock 0x08909B30(record + 0xC), the kind word +0x20 picks the path: 3 ->
// 0x08AF2978(context, record, float +0x28); other than 2 -> 0x08AF213C(record, context, 0); 2 -> 0x08BD2E04 and 0x08BD2DDC(context, signed byte +0x24)
// then 0x089099A0(record + 0xC) says how to continue: zero ends; 1 -> 0x08906304(first, table +0x30 of **(record + 4) + 48 * 0x089099FC() + 4)
// gives the float for 0x08AF2978(context, record); other -> 0x08909A28/0x08909A38 and 0x08BD32F8 build a 20-byte result at sp+0x40
// (arguments context, record, ..., at sp+0x10) that is copied to sp+0x24.

u32 load_unaligned(Runtime &rt, u32 address) {
    return byte_at(rt, address) | (byte_at(rt, address + 1u) << 8) | (byte_at(rt, address + 2u) << 16) | (byte_at(rt, address + 3u) << 24);
}

// 0x08817C2C (a0 = destination table, a1 = packed source): runs 0x08817988(a0) and 0x08817960(a0), stores the (unaligned) word at a1 in
// +0, reads the entry count from the word at a1+4 and, for each of up to 100 entries of 0x94 bytes at a1+8 whose index is below the count,
// appends the entry to the table at a0+4 (record i at +0x10 + 0x94 * word(+8)) and calls 0x08B89DD4(a0 + 4, 1). v0 = the source cursor
// after the 100 steps (a1 + 8 + 100 * 0x94).

// Drops one reference of a counted block (strong count at +4, weak at +8): the strong count reaching zero runs vtable slot 8, the weak count
// reaching zero then vtable slot 0xC. v0 is 1 (the store-conditional's flag) unless a slot ran last.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 strong = word(rt, block + 4u);
    put(rt, block + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    if (strong != 1u) return;
    call(rt, ctx, word(rt, word(rt, block) + 8u), {block});
    const u32 weak = word(rt, block + 8u);
    put(rt, block + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    call(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
}

// 0x088890AC (a0 = collection): for each of the 0x088884D4(a0) items asks the collection (vtable slot 0x28 then slot 0x30, each (sp, a0, index))
// for a result pair at sp: its object (word 0) gets its vtable slot 0x30 run and its counted block (word 1) is released.
// v0 = the count when it is not positive, else the last call's result.

// 0x08B5CC1C (a0 = owner): frees the two element tables (word +4 and word +0xC, `count` = word +8 entries each): every nonzero element whose
// 0x08B60804(element + 4, -1) answers 1 gets its vtable slot 4 called, then the table is freed with 0x08B61FC0; the six pointers of the block
// at +0x10 are freed one by one and the block itself last (a tail call). v0 follows the asm (the last compare / call / sum).
void free_table(Runtime &rt, AllegrexContext &ctx, u32 owner, u32 table_offset, u32 &v0) {
    u32 table = word(rt, owner + table_offset);
    u32 count = word(rt, owner + 8u);
    if (count != 0u) {
        u32 index = 0u;
        for (;;) {
            const u32 element = word(rt, table + index * 4u);
            if (element != 0u) {
                v0 = call(rt, ctx, 0x08B60804u, {element + 4u, 0xFFFFFFFFu});
                if (v0 == 1u) call(rt, ctx, word(rt, word(rt, element) + 4u), {element});
                table = word(rt, owner + table_offset);
                count = word(rt, owner + 8u);
            }
            ++index;
            v0 = index < count ? 1u : 0u;
            if (v0 == 0u) break;
        }
    }
    if (table != 0u) v0 = call(rt, ctx, 0x08B61FC0u, {table});
}

} // namespace
} // namespace new_batch_main_117_p30
} // namespace gt::game

#define NEW117(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_117_p30::name, gt::ReturnKind::kind)
NEW117(0x0898BDB4u, func_0898BDB4, Word);
