// New batch, main session 956: functions earlier drafts left unverified (the two-indexed-lookup family around 0x08BF4728 and
// neighbours, the conversion-to-string family, the 64-bit stamp check and a few one-offs), rewritten as structured C from
// `tools.disasm` by hand. No names: none has evidence yet. Verified by the differential gate afterwards.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_956_p6 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v1 (a caller that passes the callee's v1 on reads it after the jal).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest call with float arguments ($f12-$f15 in order) as well.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A `lw v0, slot(vtable); jalr v0` call: keeps v1 and f0 as well (a caller reads the callee's v1 or f0).
GuestResult call_indirect_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                 std::initializer_list<u32> arguments = {}) {
    return call_indirect(rt, ctx, target, arguments, {});
}

// `sra` (arithmetic) as the asm spells it; >> on an unsigned local would be a logical shift.
u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The callee-saved registers s0-s7: the original saves and restores the ones it uses, so the body keeps them here and a nested
// callee that reads one it never wrote sees the caller's value.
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

// The two indexed virtual lookups the lookup family shares (0x08BF4728, 0x08BFE018, 0x08BF0784, 0x08C07510, 0x08C26328):
// a size/table pair at self+0x18/+0x14 and a second at self+0x20/+0x1C. An odd size means one more indirection: the word at
// base + (size >> 1) is an object whose word at the table offset is the target; even: the table value is the target.
struct IndexedLookup {
    u32 at;      // the pointer the call is made on (base + (size >> 1))
    u32 size;    // the size field (its low bit selects the indirection)
    u32 table;   // the table/base word
    u32 target;  // the function to call
};
IndexedLookup lookup_at(Runtime &rt, u32 self, u32 base, u32 size_offset, u32 table_offset) {
    const u32 size = word(rt, self + size_offset);
    const u32 table = word(rt, self + table_offset);
    const u32 at = base + sra(size, 1);
    const u32 target = (size & 1u) != 0u ? word(rt, word(rt, at) + table) : table;
    return {at, size, table, target};
}
IndexedLookup first_lookup(Runtime &rt, u32 self, u32 base) { return lookup_at(rt, self, base, 0x18u, 0x14u); }
IndexedLookup second_lookup(Runtime &rt, u32 self, u32 base) { return lookup_at(rt, self, base, 0x20u, 0x1Cu); }

// The block behind a filled string temporary: 0x08B60804 asks whether it is shared, 0x08B8542C frees it, and the shared empty
// block at 0x08D74FD0 is never freed. v0 = the answer (the block address on the shared path, as the asm leaves it).
u32 release_block(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 block = word(rt, address);
    const u32 inner = block - 0xCu;
    if (inner == 0x08D74FD0u) {
        ctx.gpr[2] = inner;
        return inner;
    }
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) > 0) return ctx.gpr[2];
    ctx.gpr[2] = call(rt, ctx, 0x08B8542Cu, {inner, ctx.gpr[29]});
    return ctx.gpr[2];
}

// --- conversion through a temporary string ---

// 0x088314BC (a0 = output string, a2 = count, a3 = pointer to the source object): a lookup into a stack temporary, its
// conversion (0x088294D0 then 0x0885EDEC), then -1 when the count is not positive, else the source object's virtual +0x3C;
// 0x088DF324 combines both into a string that is assigned to the output. v0 = the temporary's release.

// 0x0884308C / 0x08855B74 (a0 = the output string): a lookup (asserted non-null with a message) and its conversion, the
// converted object moved into a record at sp+4 through 0x08B85EB8, which 0x08A6D2D4 formats into the output; the record's
// block is released. v0 = that release.
void format_converted(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 message, u32 convert, u32 transform,
                      u32 transform_offset) {
    const u32 out = ctx.gpr[4];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 local = frame.at(0xCu);
    const u32 record = frame.at(4u);
    const u32 text_local = frame.at(8u);
    ctx.gpr[19] = local;
    ctx.gpr[18] = out;
    ctx.gpr[20] = record;
    ctx.gpr[17] = text_local;
    call(rt, ctx, lookup, {local});
    const u32 holder = word(rt, local);
    ctx.gpr[16] = holder;
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 converted = call(rt, ctx, convert, {holder});
    ctx.gpr[16] = converted;
    call(rt, ctx, 0x08A5B9ECu, {local});
    const u32 value = call(rt, ctx, transform, {converted});
    call(rt, ctx, 0x08B85EB8u, {record, value + transform_offset, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {text_local, record});
    if (out != text_local) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, text_local)});
    call(rt, ctx, 0x08A5B9ECu, {text_local});
    ctx.gpr[2] = release_block(rt, ctx, record);
}


// 0x0884DEA0 (a0 = the output string, a2 = count, a3 = pointer to the source object): a lookup (0x0884D660) and its
// conversion (0x0884D3D8); a positive count stores the source object's virtual +0x3C at +0x88 of the looked-up object, a
// non-positive one formats the stored value into the output. v0 = the stored value or the temporary's release.

// 0x08850B84 (a0 = the output string, a1 = the source object): converts the source (0x088547C4/0x08854678), takes a count and
// that many pairs of floats through 0x088A5B3C into a 0x804-byte buffer (the count first), formats the buffer with 0x08A44D9C
// and assigns it. v0 = the temporary's release.

// 0x08851670 (a0 = the output string, a1 = the first source object, a3 = the second source object): converts both sources
// (0x088547C4/0x08854678), combines them with 0x088A78B4 and assigns the formatted result. v0 = the release.

// 0x08891984 (a0 = self): fills +0x24/+0x28 from two calls over the object at +0xC, submits a whole record (the indexed entry
// at +0x44, the words at +4..+0x18, t2 = 1) to 0x0888FBD8, runs two more helpers on the same entry and 0x0889605C/0x088963C4
// on the value read from +0x24, then writes the command word into the indexed slot at +0x50 and sets the byte at +0x6B.

// 0x088BEB4C (a0 = self, f12 = scale): v0 of 0x088BE9C4 chooses; zero interpolates two angles of the object at self+0x14 by the
// scale and adds the scale in 0x088BB5C4, otherwise the value it leaves in the frame is clamped to [-1, 1], scaled by the float
// at +0x28C of that object, offset by the scale and floored at 0.1. f0 = the angle.

// 0x089C0270 (a0 = the output string, a2 = count, a3 = pointer to the source object): for a positive count the source
// object's virtual +0x3C (as a flag) is stored at +0x243 of the looked-up object; otherwise that flag is formatted into the
// output. v0 = the last release.

// 0x08A2D840 (a0 = the output string): a lookup and two conversions build a record into sp+8; a string is formatted from it
// into the output and the record is released (0x08B60804/0x08B8542C unless it is the shared empty block). v0 = the first
// temporary's release.

// 0x08A395B4 (a0 = the output string, a2 = count, a3 = pointer to the source object): for a positive count the source
// object's virtual +0x54 (a float) is handed to 0x08A38D28 with the looked-up object; otherwise the float at +0x20 of the
// looked-up object is formatted into the output. v0 = the last release.

// 0x08A6FD00 (a0 = self, a1 = offset, a2 = pointer to the source object): reads a character through the source object's
// virtual +0xC into a temporary and, when the temporary's header says so, settles the table at self+0x14 (0x08B88FF8 lazily
// builds it) and stores the character at table+offset; the temporary is released. v0 = the record's release.

// 0x08A8B4E4 (a0 = self, a1 = output string, a3 = pointer to the object): takes the object's virtual +0x58 twice (its patch
// words through 0x08B71EC8), combines the two floats (0x08B6728C, 0x08B70F28) and builds the string in a temporary that is
// assigned to a1. v0 = the temporary's release.

// 0x08AA3AF8 (a0 = the output string, a2 = pointer to the holder): three objects at holder+0/+4/+8 each answer float +0x54
// (a, b, c); the result a + c*(b - a) is formatted into the output. v0 = the release.

// 0x08AB6564 (a0 = the output string): a lookup (0x08AB61DC), its byte (0x08AB5EFC), a record built by 0x08C00AD4 from that
// byte and a one-byte range at sp+1, then 0x08A6D2D4 formats the record into the output; the record is released. v0 = the
// record's release, or the shared empty block's address.

// 0x08AB9B04 (no arguments): walks the global list at 0x08D7717C and inserts each node's record (the first table entry whose
// +8 value is not below the record's) into the global table at 0x08CFFA10, then runs +0x10 on every remaining entry and
// tail-calls 0x08ABA264.

// 0x08AC35F0 (a0 = source, a1 = output record, a2 = a value): clears the record and, when the source's first word is negative
// or the value is below its +8 field, prepares the source (0x08AC2D10, 0x08AC3570); 0x08C7A858 then writes into the record
// and a positive answer bumps the counter at +8. v0 = 1 when it was written, else 0.

// 0x08AF3084 (a0 = object, a1 = record): the record's +4 (or, when that is null, +8) is an object whose virtual +8 fills a
// stack vector; with a non-zero +0x14 the vector is scaled by sqrt(+0x14 * pi/360) * +0x10, then an angle is derived from
// +0xC/+0x18 and the vector is handed to 0x08B4E734. The no-object path calls 0x08AF4294 and returns a0.

// 0x08B4485C (a0 = self, a1 = flags): reads a 64-bit stamp through the member's virtual +0x1C, compares it with the one kept
// at self+0x910/+0x914 and, depending on how old it is and on the state at self+0x930, stores the new stamp and calls
// 0x08B429D0 with the frame as its out-parameter; v0 is the state pointer on that early exit, else the comparison flag or the
// call's result.

// 0x08BF0784 (a0 = lookup object, a1 = destination, a2 = pointer to the source object): the two indexed lookups over the
// source object's first word; the second target's result is formatted through 0x0896418C/0x08BEFE64 (with the word at +0x10)
// and assigned to the destination. v0 = the release.
void func_08BF0784(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 base = word(rt, ctx.gpr[6]);
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[18] = destination;
    ctx.gpr[16] = self;
    const IndexedLookup first = first_lookup(rt, self, base);
    const u32 value = call_indirect_result(rt, ctx, first.target, {first.at, first.table, base, first.size}).v0;
    const IndexedLookup second = second_lookup(rt, self, value);
    const u32 selected = call_indirect_result(rt, ctx, second.target, {second.at, value}).v0;
    const u32 local = frame.at(0x10u);
    ctx.gpr[17] = selected;
    call(rt, ctx, 0x0896418Cu, {local, selected});
    put(rt, frame.at(0x20u), word(rt, selected + 0x10u));
    call(rt, ctx, 0x08BEFE64u, {frame.at(0u), local});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// func_08BF0784 with other constants:
void func_08C08C6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 base = word(rt, ctx.gpr[6]);
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[18] = destination;
    ctx.gpr[16] = self;
    const IndexedLookup first = first_lookup(rt, self, base);
    const u32 value = call_indirect_result(rt, ctx, first.target, {first.at, first.table, base, first.size}).v0;
    const IndexedLookup second = second_lookup(rt, self, value);
    const u32 selected = call_indirect_result(rt, ctx, second.target, {second.at, value}).v0;
    const u32 local = frame.at(0x10u);
    ctx.gpr[17] = selected;
    call(rt, ctx, 0x0896418Cu, {local, selected});
    put(rt, frame.at(0x20u), word(rt, selected + 0x10u));
    call(rt, ctx, 0x08BEFE64u, {frame.at(0u), local});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// func_08BF0784 with other constants:
void func_08C13080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 base = word(rt, ctx.gpr[6]);
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[18] = destination;
    ctx.gpr[16] = self;
    const IndexedLookup first = first_lookup(rt, self, base);
    const u32 value = call_indirect_result(rt, ctx, first.target, {first.at, first.table, base, first.size}).v0;
    const IndexedLookup second = second_lookup(rt, self, value);
    const u32 selected = call_indirect_result(rt, ctx, second.target, {second.at, value}).v0;
    const u32 local = frame.at(0x10u);
    ctx.gpr[17] = selected;
    call(rt, ctx, 0x0896418Cu, {local, selected});
    put(rt, frame.at(0x20u), word(rt, selected + 0x10u));
    call(rt, ctx, 0x08BEFE64u, {frame.at(0u), local});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08BF4728 (a0 = lookup object, a1 = destination, a2 = pointer to the source object, t0 = conversion argument): converts
// t0 (0x08AA2A30), walks the two indexed lookups of a0 on the source object and calls the second target with the conversion's
// result, formats the returned float through 0x08B8C5AC and assigns it to the destination. v0 = the temporary's release.

// 0x08BFE018: the same body as 0x08BF4728, but the second target's integer result is handed to 0x08B8C564 with the temporary.

// 0x08C0CA90 (a0 = container, a1 = record buffer): copies (end - (a1+0x40)) / 0x40 records of 0x40 bytes from a1+0x40 down
// to a1 (a word at +4 and +8, five floats, two objects via 0x089FB570), then shrinks the container's end by one record and
// destroys that record through its vtable's first virtual. v0 = a1, the buffer.

// 0x08C07510 (a0 = lookup object, a2 = pointer to the source object, t0 = three-word argument): converts the three words at
// t0 (0x08AA2AFC), then tail-calls the second indexed target with them in a1-a3.

// 0x08C26328 (a0 = lookup object, a2 = pointer to the source object, t0 = two-word argument): fills two stack temporaries
// from t0's two words (0x08A76ABC), calls the second indexed target with them, then releases both temporaries (sp first).

} // namespace
} // namespace new_batch_main_956_p6
} // namespace gt::game

#define NEW956(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_956_p6::name, gt::ReturnKind::kind)

NEW956(0x08BF0784u, func_08BF0784, Word);
NEW956(0x08C08C6Cu, func_08C08C6C, Word);
NEW956(0x08C13080u, func_08C13080, Word);
