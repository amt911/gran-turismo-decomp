// New batch main 544 (functions main-session routes could not reach with useful inputs), structured C from tools.disasm.
// Shapes for their inputs are in config/synth_shapes.txt (address-keyed); the functions dereference an argument's object
// graph, so the synthetic cases need those fields to be valid pointers before anything can compare.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_544 {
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
// A call whose v0 and v1 the caller both reads afterwards (`jal` to a two-word-returning helper).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A call with float arguments ($f12-$f15 in order).
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `sra` (arithmetic) as the asm spells it; >> on an unsigned local would be a logical shift.
u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
// The asm's `ext value, position, width`: the bits [position, position+width).
u32 extract(u32 value, unsigned position, unsigned width) { return (value >> position) & ((1u << width) - 1u); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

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

// --- conversion through a temporary string (0x0884E278, 0x0884E7E4, 0x088560B8) ---

// a0 = output text, a2 = count, a3 = pointer to the holder: a lookup into a stack temporary (asserted non-null), a conversion
// of it, then either the count is positive and the holder object's virtual +0x3C is forwarded to `finish` (as a flag for the
// `flag` sites), or the temporary is built from `fallback` and assigned to the output. The temporary is always released;
// v0 is the last call's result.
void convert_from_source(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 missing_message, u32 convert,
                         u32 missing_source_message, u32 finish, u32 fallback, bool flag) {
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 local = frame.at(4u);
    ctx.gpr[20] = local;
    ctx.gpr[21] = out;
    ctx.gpr[19] = source;
    ctx.gpr[18] = count;
    call(rt, ctx, lookup, {local});
    const u32 holder = word(rt, local);
    ctx.gpr[16] = holder;
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_message});
    const u32 converted = call(rt, ctx, convert, {holder});
    ctx.gpr[17] = converted;
    call(rt, ctx, 0x08A5B9ECu, {local});
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(rt, source);
        ctx.gpr[16] = object;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_source_message});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
        ctx.gpr[2] = call(rt, ctx, finish, {converted, flag ? (value != 0u ? 1u : 0u) : value});
        return;
    }
    const u32 text = call(rt, ctx, fallback, {converted});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// --- script attribute accessors (0x0881F1DC, 0x0881F2D8, 0x0881F3D4, 0x0881F4D0) ---

// a0 = the text, a2 = 0 to read and > 0 to write, a3 = a pointer to the holder. The handle at sp+8 (write) or sp+4 (read)
// goes through 0x0881BD98 (0x08C98F48 reports a missing one) and 0x0881B068; write stores the holder object's virtual +0x3C
// result in the word at `field` and answers it, read appends that word to the text with 0x08A85B1C and assigns it over the
// output with 0x08A5BAD8. Both release the handle.
void member_accessor(Runtime &rt, AllegrexContext &ctx, u32 field) {
    GuestFrame frame(ctx, 0x30u);
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = ctx.gpr[29] + 8u;
        call(rt, ctx, 0x0881BD98u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
        const u32 object = call_result(rt, ctx, 0x0881B068u, {owner}).v0;
        call(rt, ctx, 0x08A5B9ECu, {handle});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98EFCu});
        ctx.gpr[3] = word(rt, subject);
        const u32 value = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 0x3Cu), {subject});
        put(rt, object + field, value);
        ctx.gpr[2] = value;
        return;
    }
    const u32 handle = ctx.gpr[29] + 4u;
    call(rt, ctx, 0x0881BD98u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 object = call(rt, ctx, 0x0881B068u, {owner});
    call(rt, ctx, 0x08A5B9ECu, {handle});
    call(rt, ctx, 0x08A85B1Cu, {ctx.gpr[29], word(rt, object + field)});
    if (text != ctx.gpr[29]) call(rt, ctx, 0x08A5BAD8u, {text, word(rt, ctx.gpr[29])});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {ctx.gpr[29]});
}


// --- a block of a looked-up object copied into a fresh allocation and formatted (0x0884FF84, 0x08850080, 0x08850370) ---

// a0 = the text. Copies the object member [first, end) 0x10 bytes at a time into a fresh allocation (size = end - first) and
// hands it to 0x08A52AB8 (a1 = the word at `global`, a3 = -1, t0 = 0x0884F734, t1 = 0), then assigns the text over a0 and
// bumps the word at 0x08CE2CEC; v0 = the bumped counter.
void copy_block_text(Runtime &rt, AllegrexContext &ctx, u32 first, u32 end, u32 global) {
    GuestFrame frame(ctx, 0x20u);
    const u32 text = ctx.gpr[4];
    const u32 handle = ctx.gpr[29] + 4u;
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 middle = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 object = call(rt, ctx, 0x088A5D0Cu, {middle});
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {end - first});
    for (u32 offset = 0u; offset != end - first; offset += 0x10u) {
        put(rt, buffer + offset, word(rt, object + first + offset));
        put(rt, buffer + offset + 4u, word(rt, object + first + offset + 4u));
        put(rt, buffer + offset + 8u, word(rt, object + first + offset + 8u));
        put(rt, buffer + offset + 0xCu, word(rt, object + first + offset + 0xCu));
    }
    call(rt, ctx, 0x08A52AB8u, {ctx.gpr[29], word(rt, global), buffer, 0xFFFFFFFFu, 0x0884F734u, 0u});
    if (text != ctx.gpr[29]) call(rt, ctx, 0x08A5BAD8u, {text, word(rt, ctx.gpr[29])});
    call(rt, ctx, 0x08A5B9ECu, {ctx.gpr[29]});
    const u32 counter = word(rt, 0x08CE2CECu) + 1u;
    put(rt, 0x08CE2CECu, counter);
    ctx.gpr[2] = counter;
}


// --- 0x089FB168 ---
// (a0 = vector of 0x20-byte elements, a1 = new count): shrinks to a1 (0x08C0DBBC) or grows by the difference (0x08C0E3B8,
// a default element at sp); with one element already there and two or more wanted, every new element is a copy of the first
// (0x089641C4 and its +0x10 word). v0 = 1 when nothing was filled and the count was not below 2, else 0.

// --- 0x08B27780 ---
// (a0 = self): clamps three settings (0x08B26EB8 with their ranges), stores the halves at +0x44, +0x4C and +0x54, runs
// 0x08B276BC on the first two and 0x08B276B4 between them, then scans the byte table at 0x08CE0C76 downwards (index 0x12)
// for the first word base + table[i]*16 that is set. v0 = 1 when that index is below 4.

// --- 0x08B2C62C ---
// (a0 = tree, a1 = node, a2 = hint, a3 = an alignment mask): inserts the node below its masked parent (or rebalances
// through 0x08B2C42C/0x08B2C504 when the gap is not below the tree's +0x54 limit), links it and rebalances again when the
// inserted node's +4 is not below the limit. v0 = the inserted node (or where it ended up).

// --- 0x08BBF9B8 ---
// (a0 = first source record, a1 = one past the last, a2 = destination): copies the 0x14-byte records (0x08B9432C) and each
// one's inner vector (0x08B35DA0 / 0x08BBEC68, words at +4/+8/+0xC) plus the word at +0x10. v0 = the destination past the
// last copied record.

// --- 0x08BED6FC ---
// (a0 = vector of 0x30-byte elements, a1 = position, a2 = the element source): appends through 0x08BED390 unless the vector
// has room and the position is the end, in which case it copies the 0x30 bytes (vtable 0x08CCDE00, words +4/+8, floats
// +0xC..+0x2C) at the end and advances it. v0 = begin + index * 0x30 (index from the position).
void func_08BED6FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 element = ctx.gpr[6];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    const u32 index = sra(position - word(rt, self), 4) * 0xAAAAAAABu;
    ctx.gpr[17] = index;
    const u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    if (end != capacity && position == end) {
        if (end != 0u) {
            put(rt, end + 4u, word(rt, element + 4u));
            put(rt, end + 8u, word(rt, element + 8u));
            put_float(rt, end + 0xCu, float_at(rt, element + 0xCu));
            put_float(rt, end + 0x10u, float_at(rt, element + 0x10u));
            put_float(rt, end + 0x14u, float_at(rt, element + 0x14u));
            put_float(rt, end + 0x18u, float_at(rt, element + 0x18u));
            put_float(rt, end + 0x1Cu, float_at(rt, element + 0x1Cu));
            put(rt, end, 0x08CCDE00u);
            put_float(rt, end + 0x20u, float_at(rt, element + 0x20u));
            put_float(rt, end + 0x24u, float_at(rt, element + 0x24u));
            put_float(rt, end + 0x28u, float_at(rt, element + 0x28u));
            put_float(rt, end + 0x2Cu, float_at(rt, element + 0x2Cu));
        }
        put(rt, self + 4u, end + 0x30u);
    } else {
        call(rt, ctx, 0x08BED390u, {self, position, element, capacity});
    }
    ctx.gpr[2] = word(rt, self) + index * 0x30u;
}

// --- 0x08BE81A0 ---
// (a0 = self, a1 = index): builds the 0x50-byte default element at sp (vtable 0x08CCFF88, eight 1.0 floats, -1 at +0x30
// and +0x50) and inserts it at the index into the vector at +0xA8 (0x08BE6244) or past the end (0x08BE7DCC), then destroys
// the temporary (0x089D6684). v0 = that destroy call's result.

// --- 0x08BF8ECC ---
// (a0 = begin of 8-byte elements, a1 = end): an insertion step - each element whose object's +0x134 (and then its own +4)
// compares below the first element's is shifted to the front by moving [begin, element) up one slot (v0 = the first word it
// last loaded from begin); otherwise 0x08BF8E6C looks at it (v0 = that call's result).

// --- 0x08C2C1FC ---
// (a0 = container, a1 = destination, a2 = source): moves the (end - source)/12 elements from source to destination
// (0x08A6A23C plus the word at +4 and the text at +8 when the addresses differ), lets 0x08C2B500 fix what is left and
// shrinks the container's end by (source - destination) with the low two bits cleared. v0 = the entry destination.

// --- 0x0885FD54 ---
// (a0 = self, a2 = third, a3 = fourth): sets the byte at +0x3FDB of the object at word(a0), takes the handle at its +0x5AC,
// waits out two conditions (0x0885EBDC/0x0885E9B8, sleeping 0x3E80 between), then starts the handle (+4) with one call and
// hands third/fourth to 0x088D5ED0 (a1 is only an output there), finishing with 0x088DE9CC/0x088D9FB4/0x088D8154. v0 = 1.

// --- 0x088E7894 ---
// (a0 = self, a1..a3 = arguments, f12 = scale): the objects at word(a0)+0x148/+0x14C drive one virtual (vtable +0x30,
// eight arguments), then +0x44 with the scale times 0x3E8E38E4, then +0x1C with 1, and the function ends in a tail call of
// the first handle's +0x10 with 0.

// --- 0x08B0066C ---
// (a0 = self, a1 = destination, a2 = index, a3 = second, t0 = argument): builds the two stack keys 0x08C45F08(a3, t0) and
// 0x08C46184, then walks the records of the block at word(self+0xD8) + index*0x200 + 0x80: each one's key
// (0x08C45D84/0x08C45F1C) is written into the destination at 0x10-byte steps (0x08C46A5C(destination, lo, hi)).
// v0 = the record's 4-bit count.
void func_08B0066C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 destination = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    const u32 argument = ctx.gpr[8];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x90u);
    ctx.gpr[18] = destination;
    ctx.gpr[17] = self;
    const GuestResult key = call_result(rt, ctx, 0x08C45F08u, {second, argument});
    put(rt, frame.at(0x60u), key.v0);
    put(rt, frame.at(0x64u), key.v1);
    put(rt, frame.at(0xCu), key.v0);
    put(rt, frame.at(0x10u), key.v1);
    call(rt, ctx, 0x08C46184u, {frame.at(0x14u), key.v0, key.v1});
    const u32 record = word(rt, self + 0xD8u) + (index << 9) + 0x80u;
    ctx.gpr[16] = record;
    const u32 end = record + extract(word(rt, record + 0x1FCu), 8, 4) * 16u;
    put(rt, frame.at(0u), record);
    while (word(rt, frame.at(0u)) != end) {
        const GuestResult item = call_result(rt, ctx, 0x08C45D84u, {frame.at(0u)});
        const GuestResult copy = call_result(rt, ctx, 0x08C45F1Cu, {frame.at(0x14u), item.v0});
        put(rt, frame.at(4u), copy.v0);
        put(rt, frame.at(8u), copy.v1);
        put(rt, frame.at(0x60u), copy.v0);
        put(rt, frame.at(0x64u), copy.v1);
        call(rt, ctx, 0x08C46A5Cu, {destination, copy.v0, copy.v1});
        destination += 0x10u;
        put(rt, frame.at(0u), word(rt, frame.at(0u)) + 0x10u);
    }
    ctx.gpr[2] = extract(word(rt, record + 0x1FCu), 8, 4);
}

// --- 0x08B15268 ---
// (a0 = output struct, a1, a2 = holder): starts the holder's +0x50 handle (0x08B0CE58), fills the 0x3C-byte block at sp+0x40
// (0x08B1837C with 0x08B17A98's word), copies it to sp and from there into the output (0x30 bytes plus a last 0xC), and
// finishes the handle with 0x08B17AA8. v0 = the output.

// --- 0x08C282B0 / 0x08C2A304 ---

// The two indexed lookups several functions here share: a size/table pair at self+0x18/+0x14 and a second at self+0x20/+0x1C.
// An odd size means one more indirection: the table word at the halved index is an object whose word at the table offset is
// the target. Even: the table value is the target.
struct IndexedLookup {
    u32 at;      // the object the call is made on
    u32 size;    // its size field (its low bit selects the indirection)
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

// a0 = lookup object, a1 = destination, a2 = pointer to the source object, t0 = argument: fills a stack temporary through
// `start` (0x08A80BAC / 0x08A87380, with t0), walks the two lookups of a0 on word(source) with that temporary as the second
// call's a1, and hands the second target's result to 0x08B8C564 with a fresh temporary, which is assigned to the destination;
// both temporaries are released. v0 = the last release.
void lookup_pair_text(Runtime &rt, AllegrexContext &ctx, u32 start) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 argument = ctx.gpr[8];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 local = frame.at(4u);
    ctx.gpr[18] = local;
    ctx.gpr[19] = destination;
    ctx.gpr[17] = self;
    ctx.gpr[16] = argument;
    call(rt, ctx, start, {local, argument});
    const u32 base = word(rt, source);
    ctx.gpr[16] = base;
    const IndexedLookup lookup1 = first_lookup(rt, self, base);
    const u32 value = call_indirect(rt, ctx, lookup1.target, {lookup1.at, lookup1.size, lookup1.table, lookup1.target});
    const IndexedLookup lookup2 = second_lookup(rt, self, value);
    const u32 picked = call_indirect(rt, ctx, lookup2.target, {lookup2.at, local});
    call(rt, ctx, 0x08B8C564u, {frame.at(0u), picked});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {local});
}


} // namespace
} // namespace new_batch_main_544
} // namespace gt::game

#define NEW544(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_544::name, gt::ReturnKind::kind)
NEW544(0x08BED6FCu, func_08BED6FC, Word);
NEW544(0x08B0066Cu, func_08B0066C, Word);
