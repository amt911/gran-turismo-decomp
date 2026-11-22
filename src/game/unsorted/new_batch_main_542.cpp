// New batch, main session 542: draft functions nothing had taken, hand-written structured C from `tools/disasm` (no gate was
// run here). Grouped where the asm repeats: the eight streambuf inserters (0x08C576B4 .. 0x08C585C4, one body, the vtable slot
// is the only difference) and the two range copies (0x08BBF46C / 0x08BDEE7C, element stride and magic constant differ).
// The three 236-byte ones (0x08AF3084, 0x08B4485C, 0x08BF4728) continue drafts from batch 19 (f0fff95), checked against the
// disassembly again. Registration only; nothing verified.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_542 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Keeps v1 and f0 too: a caller that reads the callee's v1 or f0 after the jal needs them.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call, keeping v1 and f0.
GuestResult call_indirect_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                 std::initializer_list<u32> arguments = {}) {
    return call_indirect(rt, ctx, target, arguments, {});
}

u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The callee-saved registers s0-s7 the original saves and restores.
struct SavedCalleeSaved {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedCalleeSaved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedCalleeSaved() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};
// Single callee-saved float register (0x08AF3084 saves $f20).
struct SavedFloat {
    AllegrexContext &ctx;
    unsigned reg;
    float value;
    SavedFloat(AllegrexContext &c, unsigned r) : ctx(c), reg(r), value(c.fpr[r]) {}
    ~SavedFloat() { ctx.fpr[reg] = value; }
};

// --- one container walk, 0x08A416BC ---

// 0x08A416BC (a0 = owner, a1 = list): walks the nodes from list+0x20 to the sentinel list+0x18. For each node it builds the
// temporary at sp from node+0x10, then looks at owner->word and its block at +0x14: while first != limit it re-inserts the
// entry at first (a null first just bumps the limit), otherwise it hands the whole range to 0x08B8A03C. The temporary is
// released per node, the next node is 0x08B5F16C(node); v0 is always owner.

// --- string temporaries, 0x08A7FBE8 / 0x08C19A58 / 0x0882F97C ---

// 0x08A7FBE8 (a0 = output string): a lookup into a stack temporary (asserted non-null), a filter (0x08A7F8E8 on the temporary
// with a predicate object), the temporary's conversion then assignment to the output, and a last object released at
// temporary+8-0xC with a delete-like call when it is not the static empty one; v0 is the last release.

// 0x08C19A58 (a0 = output string, a3 = two-word callable/object pair): builds the temporary at sp+4, then invokes the pair's
// function on the temporary at sp+8 and the object at temporary+halved first word; the result is converted into sp+0xC, assigned
// to the output and both temporaries are released, with the same +8-0xC object release as 0x08A7FBE8.

// 0x0882F97C (a0 = output string, a1 = source string, a2 = mode, a3 = pointer to the source object): when the mode is 1, the
// source object's virtual +0x3C supplies the modifier, otherwise -1; the source is looked up into a stack temporary, converted
// and combined (0x088294D0, 0x0885EDF8, 0x088D7794) before the assignment; v0 is the last release.

// --- static table walk, 0x08AC79B0 ---

// 0x08AC79B0 (a0 = object, a1 = forwarded argument): walks the six records at 0x08CFFD90 (stride 0x1C). The first record whose
// byte +0xD is clear is initialised (one flag, the object's two words into +0x10/+0x14, the argument into +0x18, a call on its
// +4) and the walk returns its first word; records already flagged are only notified. When all six are flagged, a four-word
// request block is filled and 0x08B1B92C is called; v0 is its result.

// --- intrusive-list teardown, 0x08AE740C ---

// 0x08AE740C (a0 = list node): resets the sub-object at +0x14, calls 0x08AEF874 / 0x08AEF1A8 for each of the (signed) +0x36
// halfword entries at +0x30 while there are any, releases the signed +0x34 index, unlinks the node unless it points at itself,
// then links it as the head of the global list at 0x08D409A4; v0 is that global head.

// --- five sub-list resets, 0x08B043D8 ---

// 0x08B043D8 (a0 = pointer to the object): initialises the five list pairs of the object (a halfword -1 and a zero word at
// +0x98, +0x1C, +0xC, +0x50, +0x6C, +0x88 and the +2 words) and disposes of each pair's range with its own function, the
// last one (+0x7C) as a tail call; v0 is that tail call's.

// --- allocation-block walk, 0x08B2BB74 ---

// 0x08B2BB74 (a0 = manager): after 0x08B2BB10, walks the 8-byte table at +0x44 for +0x48 entries from the block at +0x2C.
// A null entry only skips a table word; a free block (low bit of its size word clear) is handed to 0x08B79BAC and its table
// slot updated, an allocated one is given a size header and chained (the first at +0x38, the next through the previous +4);
// the walk advances by the block's masked size word. The end block lands at +0x3C; v0 is the last masked size word.

// --- virtual destructor, 0x08B4211C ---

// 0x08B4211C (a0 = object): resets +0x12C and +0x154, calls the object's virtual +0xA4 and, when it answered non-zero, +0x40;
// when the member at +0xB0 exists, its virtuals +0xC and +0 are called and it is released from +0xCC; then 0x08B41AF4(-1),
// +0x8DC, the +0x930 member released from +0xCC, and a tail call on 0x08B3457C with +0x12C.

// --- fixed-stride record copies, 0x08BAAAE0 ---

// 0x08BAAAE0 (a0 = first record, a1 = end, a2 = destination): copies the 0xAC-byte records of [a0, a1) into a2. Each record's
// 0xA0-byte body is copied word by word, +0xA4 gets the 0x08CC3528 vtable word and +0xA8 the source's; a null destination is
// advanced without being written. v0 is the final destination.

// --- counted range releases, 0x08BBF46C (stride 0x14) / 0x08BDEE7C (stride 0x1C) ---

// 0x08BBF46C (a0 = owner, a1 = destination, a2 = range start): the count is the low word of (end-start)>>2 times the magic,
// i.e. the element count only when the range is a whole number of 0x14-byte elements. Each element is copied field by field
// into a1, the new end is handed to 0x08BBF3A8 with the frame as out-parameter, and the owner's end shrinks by the range.

// 0x08BDEE7C: the same body with 0x1C-byte elements (magic 0xB6DB6DB7): the first word is copied here, then +4 and +0x10
// through their own calls, and the new end goes to 0x08BDDCC8.
void func_08BDEE7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[21] = self;
    ctx.gpr[20] = destination;
    ctx.gpr[22] = source;
    const u32 count = sra(word(rt, self + 4u) - source, 2) * 0xB6DB6DB7u;
    ctx.gpr[23] = count;
    u32 at = destination;
    u32 from = source;
    if (static_cast<s32>(count) > 0) {
        u32 done = 0u;
        do {
            put(rt, at, word(rt, from));
            call(rt, ctx, 0x08BDDFDCu, {at + 4u, from + 4u});
            call(rt, ctx, 0x08BDEC3Cu, {at + 0x10u, from + 0x10u});
            ++done;
            from += 0x1Cu;
            at += 0x1Cu;
        } while (count != done);
    }
    ctx.gpr[16] = at;
    call(rt, ctx, 0x08BDDCC8u, {at, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((source - destination) & ~3u));
    ctx.gpr[2] = destination;
}

// --- list-range erase, 0x08C286C4 ---

// 0x08C286C4 (a0 = list, a1 = first node, a2 = last node): when the cached node at +0xC is a1, the whole range case (a2 is the
// sentinel a0+4) clears the list through 0x08C28648 and re-arms the sentinel; otherwise it walks from a1 to a2, for each node
// fetching its successor (0x08B5F100) and releasing the node 0x08B5F444 returned (two destructors and 0x08A5BC54), decrementing
// +0x14 per node. A walk whose a2 is a1 returns the cached node; v0 is the last node's counter value on the walk.

// --- the streambuf inserter family, 0x08C576B4 .. 0x08C585C4 ---

// The eight functions differ only in the vtable slot of the callee. Body: build the sentry at sp (0x08C55FDC); a false sentry
// returns the stream; otherwise the object at base+0x84 (base = self + the virtual-base adjustment at -0xC of self's vtable)
// is called through the slot with the request block at sp+0x18 (word +0x78 of base, -1), the layout at sp+0x10 (0, -1), base,
// the flag word at sp+4 and the argument; the 64-bit answer is copied to sp+8 and sp+0x20; a zero flag word returns the stream,
// otherwise 0x08C54CFC is called on self+adjustment with *(that+0x14) | the flag. v0 is always self.
void stream_insert(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[16] = self;
    ctx.gpr[17] = argument;
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), self, 0u});
    if (rt.memory().load8(frame.at(0u)) == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 vtable = word(rt, self);
    put(rt, frame.at(4u), 0u);
    const u32 base = self + word(rt, vtable - 0xCu);
    const u32 object = word(rt, base + 0x84u);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {});
        ctx.gpr[2] = self;
        return;
    }
    put(rt, frame.at(0x18u), word(rt, base + 0x78u));
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), 0u);
    const GuestResult answer = call_indirect_result(
        rt, ctx, word(rt, word(rt, object) + slot),
        {object, frame.at(0x18u), frame.at(0x10u), base, frame.at(4u), argument});
    put(rt, frame.at(8u), answer.v0);
    put(rt, frame.at(0xCu), answer.v1);
    put(rt, frame.at(0x20u), answer.v0);
    put(rt, frame.at(0x24u), answer.v1);
    const u32 flag = word(rt, frame.at(4u));
    if (flag == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 adjusted = self + word(rt, word(rt, self) - 0xCu);
    call(rt, ctx, 0x08C54CFCu, {adjusted, word(rt, adjusted + 0x14u) | flag});
    ctx.gpr[2] = self;
}

void func_08C57A68(Runtime &rt, AllegrexContext &ctx) { stream_insert(rt, ctx, 0x24u); }

// --- 0x088EB868 ---

// 0x088EB868 (a0 = object, a1 = key): compares the key with the member +0x538's virtual +0x90 answer into the byte +0x522,
// flags +0xAC through 0x088EF438 (0x15, 1), and when the member's virtual +0xA0 answers non-zero sets its virtual +0x84 twice
// (from +0x558 and +0x55C) and its +0x58 from +0xA8. The object's own virtual +0x50 with the key selects the report at +0x38
// (0 when null), and the tail call 0x08B09FA0 gets the 0x08B0979C answer and that word.

// --- 0x08AF3084 (from batch 19) ---

// 0x08AF3084 (a0 = object, a1 = record): the record's +4 (or, when that is null, +8) is an object whose virtual +8 fills a
// stack vector; with a non-zero +0x14 the vector is scaled by sqrt(+0x14 * pi/360) * +0x10, then a rotated vector is built and
// handed to 0x08B4E734. The no-object path calls 0x08AF4294 and returns a0.

// --- 0x08B4485C (from batch 19) ---

// 0x08B4485C (a0 = self, a1 = flags): reads a 64-bit stamp through the member's virtual +0x1C, compares it with the one kept at
// self+0x910/+0x914 and, depending on how old it is and on the state at self+0x930, stores the new stamp and calls 0x08B429D0
// with the frame as its out-parameter; v0 is the state pointer on that early exit, else the comparison flag or the call.

// --- 0x08BF4728 (from batch 19) ---

// Two indexed lookups: a size/table pair at self+0x18/+0x14 and a second at self+0x20/+0x1C. An odd size means one more
// indirection: the table word at the halved index is an object whose word at the table offset is the target. Even: the table
// value is the target.
struct IndexedLookup {
    u32 at;
    u32 size;
    u32 table;
    u32 target;
};
IndexedLookup lookup_at(Runtime &rt, u32 self, u32 base, u32 size_offset, u32 table_offset) {
    const u32 size = word(rt, self + size_offset);
    const u32 table = word(rt, self + table_offset);
    const u32 at = base + sra(size, 1);
    const u32 target = (size & 1u) != 0u ? word(rt, word(rt, at) + table) : table;
    return {at, size, table, target};
}

// 0x08BF4728 (a0 = lookup object, a1 = destination, a2 = pointer to the source object, t0 = conversion argument): converts t0
// (0x08AA2A30), walks the two indexed lookups of a0 on the source object and calls the second target with the conversion's
// result, formats the returned float into a temporary and assigns it to the destination.

} // namespace
} // namespace new_batch_main_542
} // namespace gt::game

#define NEW542(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_542::name, gt::ReturnKind::kind)
NEW542(0x08BDEE7Cu, func_08BDEE7C, Word);
NEW542(0x08C57A68u, func_08C57A68, Word);
