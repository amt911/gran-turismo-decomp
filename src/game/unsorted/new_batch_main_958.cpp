// New batch, main session 958: functions drafted before that failed the gate or were skipped twice, re-derived from
// `tools.disasm` and written as structured C by hand; verified by the differential gate afterwards. No names: none has
// evidence yet. Grouped by shape where the asm repeats: the six-site float-field family (a3's virtual +0x54 into the
// looked-up holder at base + 0xBC and base + 0x40), the 0x0881F1xx word-field accessors, the 0x0884FFxx block copies,
// the two indexed-lookup conversions and the list/match helpers.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_958 {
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
// The same, keeping v1 and f0: a caller that passes the callee's v1 (or reads f0) on reads them after the jal.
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
// A `lw v0, slot(vtable); jalr v0` call, keeping v1 and f0.
GuestResult call_indirect_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                 std::initializer_list<u32> arguments = {}) {
    return call_indirect(rt, ctx, target, arguments, {});
}

// `sra` (arithmetic) as the asm spells it; >> on an unsigned local would be a logical shift.
u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
// The asm's `ext value, position, width`: the bits [position, position+width).
u32 extract(u32 value, unsigned position, unsigned width) { return (value >> position) & ((1u << width) - 1u); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The callee-saved registers s0-s7: the original saves and restores the ones it uses, so the body keeps them here and a
// nested callee that reads one it never wrote sees the caller's value.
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

// The same, for the functions whose prologue also stores the registers into its frame (a callee can read the stack below
// its caller's frame): each slot is written where the asm writes it and the values are given back when it returns.
class Saved {
public:
    Saved(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots)
        : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
        for (const auto &[reg, offset] : slots) put(rt, frame.at(offset), ctx.gpr[reg]);
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// The two indexed virtual lookups several functions here share: a size/table pair at self+0x18/+0x14 and a second at
// self+0x20/+0x1C. An odd size means one more indirection: the table word at the halved index is an object whose word at
// the table offset is the target. Even: the table value is the target.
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

// --- a float field of a looked-up object, 6 sites ---

// 0x08981620 family (a0 = the output text, a1 unused, a2 = a count, a3 = pointer to the source object): with a count of at
// most 0 a float of the looked-up object is formatted into a stack temporary and assigned to the output; otherwise the
// source object's virtual +0x54 supplies the float, which is written to the looked-up holder at `base` + 0xBC and `base` +
// 0x40 (and the flag byte at base + 0xC4 set). The two temporaries are released; v0 is the last release's result.
void update_float_field(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 read_offset, u32 base, u32 write_first,
                        u32 write_second, u32 check_message, u32 source_message) {
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = out;
    ctx.gpr[16] = source;
    if (static_cast<s32>(count) <= 0) {
        const u32 local = frame.at(4u);
        ctx.gpr[18] = local;
        call(rt, ctx, lookup, {local});
        const u32 object = word(rt, local);
        ctx.gpr[16] = object;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {check_message});
        const float value = float_at(rt, object + read_offset);
        const u32 text = frame.at(8u);
        ctx.gpr[16] = text;
        call_floats(rt, ctx, 0x08A87EECu, {text}, {value});
        if (out != text) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, text)});
        call(rt, ctx, 0x08A5B9ECu, {text});
        ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {local});
        return;
    }
    call(rt, ctx, lookup, {frame.at(0u)});
    const u32 holder = word(rt, frame.at(0u));
    ctx.gpr[17] = holder;
    const u32 object = word(rt, source);
    ctx.gpr[16] = object;
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {check_message});
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {source_message});
    const float value = call_indirect_result(rt, ctx, word(rt, word(rt, object) + 0x54u), {object}).f0;
    const u32 fields = holder + base;
    put8(rt, fields + 0xC4u, 1u);
    put_float(rt, fields + write_first, value);
    put_float(rt, fields + write_second, value);
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// --- one lookup, a virtual, two temporaries ---

// 0x0897BFEC (a0 unused, a1 unused, a2 = count, a3 = argument): a lookup at 0x08978000 into sp+8; with a positive count
// also one at 0x08A5D2D4 into sp+4, whose object's virtual +0xC4 receives a temporary string (0x089788A8/0x08A85B1C); then
// 0x0897BC08 on the first lookup and its release. v0 = that release.

// --- two stack keys and a record walk ---

// 0x08B0066C (a0 = self, a1 = destination, a2 = index, a3 = second, t0 = argument): builds two stack keys (0x08C45F08 with
// a3 and t0, 0x08C46184) and walks the records of the block at word(self+0xD8) + index*0x200 + 0x80: each one's key
// (0x08C45D84/0x08C45F1C) is written into the destination at 0x10-byte steps (0x08C46A5C takes the destination and the
// 64-bit key). v0 = the record's 4-bit count.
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
    ctx.gpr[16] = index << 9;
    ctx.gpr[20] = frame.at(0x14u);
    const GuestResult key = call_result(rt, ctx, 0x08C45F08u, {second, argument});
    put(rt, frame.at(0x60u), key.v0);
    put(rt, frame.at(0x64u), key.v1);
    put(rt, frame.at(0xCu), key.v0);
    put(rt, frame.at(0x10u), key.v1);
    call(rt, ctx, 0x08C46184u, {frame.at(0x14u), key.v0, key.v1});
    const u32 record = word(rt, self + 0xD8u) + (index << 9) + 0x80u;
    ctx.gpr[16] = record;
    const u32 end = record + extract(word(rt, record + 0x1FCu), 8, 4) * 16u;
    ctx.gpr[17] = end;
    put(rt, frame.at(0u), record);
    if (end != record) {
        u32 current = record;
        while (current != end) {
            const GuestResult item = call_result(rt, ctx, 0x08C45D84u, {frame.at(0u)});
            const GuestResult copy = call_result(rt, ctx, 0x08C45F1Cu, {frame.at(0x14u), item.v0});
            put(rt, frame.at(4u), copy.v0);
            put(rt, frame.at(8u), copy.v1);
            put(rt, frame.at(0x60u), copy.v0);
            put(rt, frame.at(0x64u), copy.v1);
            call(rt, ctx, 0x08C46A5Cu, {destination, copy.v0, copy.v1});
            destination += 0x10u;
            current = word(rt, frame.at(0u)) + 0x10u;
            put(rt, frame.at(0u), current);
        }
    }
    ctx.gpr[2] = extract(word(rt, record + 0x1FCu), 8, 4);
}

// --- a 0x3C-byte block copied through the stack ---

// 0x08B15268 (a0 = the output block, a1 unused, a2 = holder): fills the 0x3C-byte block at sp+0x40 (0x08B1837C with
// 0x08B17A98's word of the holder's +0x50), copies it to sp and from there into the output (0x3C bytes in 4-word rows plus
// a last 3), finishing the handle with 0x08B17AA8. v0 = the output.

// --- a conversion, two indexed lookups, the result formatted into the destination ---

// 0x08C282B0 / 0x08C2A304 (a0 = lookup object, a1 = destination, a2 = pointer to the source object, t0 = argument): fills
// a stack temporary through `convert(t0)`, walks the two indexed lookups of a0 on the source object with that temporary as
// a1 and hands the second target's result to 0x08B8C564 with a fresh temporary, which is assigned to the destination; both
// are released. v0 = the last release.
void converted_lookup_assign(Runtime &rt, AllegrexContext &ctx, u32 convert) {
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
    call(rt, ctx, convert, {local, argument});
    const u32 base = word(rt, source);
    ctx.gpr[16] = base;
    const IndexedLookup first = first_lookup(rt, self, base);
    const u32 value =
        call_indirect_result(rt, ctx, first.target, {first.at, first.size, first.table, first.target}).v0;
    const IndexedLookup second = second_lookup(rt, self, value);
    const u32 picked = call_indirect_result(rt, ctx, second.target, {second.at, local}).v0;
    call(rt, ctx, 0x08B8C564u, {frame.at(0u), picked});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {local});
}

// --- a word field of the object a holder points at ---

// 0x0881F1DC family through the 0x0881BD98 / 0x0881B068 builder pair: a0 = the text, a2 = 0 to read and > 0 to write, a3
// = a pointer to the holder of the object. Write: store the holder object's virtual +0x3C result in the field. Read: build
// the handle at sp+4, append the field to the text (0x08A85B1C) and assign it over the destination (0x08A5BAD8).
void member_accessor(Runtime &rt, AllegrexContext &ctx, u32 field) {
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = ctx.gpr[29] + 8u;
        call(rt, ctx, 0x0881BD98u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
        const u32 object = call_result(rt, ctx, 0x0881B068u, {owner}).v0;
        ctx.gpr[17] = object;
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
    const u32 object = call_result(rt, ctx, 0x0881B068u, {owner}).v0;
    call(rt, ctx, 0x08A5B9ECu, {handle});
    call(rt, ctx, 0x08A85B1Cu, {ctx.gpr[29], word(rt, object + field)});
    if (text != ctx.gpr[29]) call(rt, ctx, 0x08A5BAD8u, {text, word(rt, ctx.gpr[29])});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {ctx.gpr[29]});
}

// --- a block of an object copied into a fresh allocation and printed ---

// 0x0884FF84 family (a0 = the destination text): a handle at sp+4 (0x088547C4, the string 0x08C9D3BC reports a missing
// one), the object 0x088A5D0C hands out, a buffer of end-first bytes (0x08B2B5E0) filled with the object's [first, end) block,
// then 0x08A52AB8 formats it into the text (destination, word(global), buffer, -1, 0x0884F734, 0) and a global counter at
// 0x08CE2CEC is bumped. v0 = the counter.
void copy_block_text(Runtime &rt, AllegrexContext &ctx, u32 first, u32 end, u32 global) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 text = ctx.gpr[4];
    const u32 handle = ctx.gpr[29] + 4u;
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 middle = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 object = call(rt, ctx, 0x088A5D0Cu, {middle});
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {end - first});
    for (u32 offset = 0u; offset < end - first; offset += 0x10u) {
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

// --- a vector transform, then a 2-float result ---

// 0x08867150 (a0 = object, a1 = index, a2 = source vector of 3 floats, a3 = the 2-float output, t0 = the 1-float
// output): two 0x08B4A774 transforms of the source vector (w = 1.0f) through the object's index-th pair of tables (0x4390
// then 0x4290), the second result's z stored to t0 when it is non-null; a negative z zeroes the output and returns 0,
// otherwise x/2+0.5 and 0.5-y/2 (both divided by w) are stored and 1 is returned.
void func_08867150(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 out2 = ctx.gpr[7];
    const u32 out1 = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    Saved saved(rt, ctx, frame,
                {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {31u, 0x34u}});
    const u32 first = (index << 6) + 0x4390u;
    const u32 second = (index << 6) + 0x4290u;
    const u32 temp = ctx.gpr[29] + 0x10u;
    ctx.gpr[18] = temp;
    ctx.gpr[19] = out2;
    ctx.gpr[20] = out1;
    ctx.gpr[17] = self;
    put_float(rt, ctx.gpr[29], float_at(rt, source));
    put_float(rt, ctx.gpr[29] + 4u, float_at(rt, source + 4u));
    put_float(rt, ctx.gpr[29] + 8u, float_at(rt, source + 8u));
    put_float(rt, ctx.gpr[29] + 0xCu, 1.0f);
    call(rt, ctx, 0x08B4A774u, {temp, self + first, ctx.gpr[29]});
    call(rt, ctx, 0x08B4A774u, {ctx.gpr[29], self + second, temp});
    const float z = float_at(rt, ctx.gpr[29] + 8u);
    const float w = float_at(rt, ctx.gpr[29] + 0xCu);
    ctx.gpr[2] = 0u;
    if (out1 != 0u) put_float(rt, out1, z);
    if (z < 0.0f) {
        put_float(rt, out2 + 4u, 0.0f);
        put_float(rt, out2, 0.0f);
        return;
    }
    const float x = (float_at(rt, ctx.gpr[29]) / w) * 0.5f + 0.5f;
    const float y = 0.5f - (float_at(rt, ctx.gpr[29] + 4u) / w) * 0.5f;
    put_float(rt, out2, x);
    put_float(rt, out2 + 4u, y);
    ctx.gpr[2] = 1u;
}

// --- a vector insert/erase, then a rebuild of every element ---

// 0x0892A698 (a0 = the target vector {begin, end}, a1 = the source vector {count, array}): the temporary record at sp+4
// (0x0892A68C), then either an in-place move of the tail (0x08BDFA4C with begin + count*16 and the old end) or an insert of
// the missing tail (0x08BDFB84 with the old end, count - size and the temporary); 0x08BDD7D8 swaps the temporary's two
// halves into sp, 0x08B35254 releases it, and every one of the source vector's elements is rebuilt through 0x0892A58C at
// the target array's 16-byte slot. v0 = 0.

// --- a list of matches, removed and released ---

// 0x08B484CC (a0 = self, a1 = the key, -1 for every entry): self's virtual +0x14 first; then walk the list at self+0x30:
// an entry whose word 0 is the key (or any entry when the key is -1) is given to self's virtual +0xAC, its +0x40 to
// 0x08B2CE7C(self+0x28), itself to 0x08B2CE7C, the node is unlinked (0x08B1FC48 on self+0x2C) and released; a key other
// than -1 stops after the first match, -1 keeps going until the list empties. Ends in a tail call to self's virtual +0x18.

// --- a 0x30-byte element erase ---

// 0x08BE5A78 (a0 = a vector {begin, end, ...}, a1 = the destination, a2 = the source): erases the elements of 0x30 bytes
// between the source and the destination — the count is ((end - source) >> 4) * 0xAAAAAAAB (the low word of the product,
// exact because the distance is a multiple of 0x30) — moves them down with a word-by-word copy of offsets 4..0x2C, calls
// 0x08BE58F0 at the moved range's new end with the old end, and lowers the vector's end by (source - destination) rounded
// down to 16. v0 = the destination.

// --- a conversion, two indexed lookups, the float pair formatted into the destination ---

// 0x08BEC948 (a0 = lookup object, a1 = destination, a2 = pointer to the source object, t0 = argument): converts t0
// (0x08AA2A30), walks the two indexed lookups of a0 on the source object and calls the second target with the conversion's
// result, whose first two floats are formatted at sp+4 (0x08BE90D8) and assigned to the destination. v0 = the release.

} // namespace
} // namespace new_batch_main_958
} // namespace gt::game

#define NEW958(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_958::name, gt::ReturnKind::kind)
NEW958(0x08B0066Cu, func_08B0066C, Word);
NEW958(0x08867150u, func_08867150, Word);
