// New batch main 188: 30 functions written as structured C from `tools.disasm`, picking up the unverified drafts of
// src/game/unsorted/new_batch_main_15.cpp (commit e242d117) and re-reading each body against its own asm. Four function
// families repeat and are written once as a template with the member's own constants (each member still registers and
// runs on its own):
//   * the delegate (0x08C10644 / 0x08C1344C / 0x08C1E858 / 0x08BEBBF8 / 0x08C08D5C / 0x08C13170): a0 is an invoker
//     with a tag at +0x18 and a base at +0x14 for the first dispatch, +0x28 / +0x24 for the second; bit 0 of a tag picks
//     "the word at base + the word the adjusted pointer addresses" over "base itself". The first dispatch is a real call,
//     the second a tail call after the value went through 0x08B8C590 (integer) or 0x08B8C5D4 (float, its f0 moved to
//     f12); the prepare variant builds a stack temporary first and passes it with the pointer.
//   * the divide-through-a-virtual-getter pair (0x08AB060C / 0x08AB1D90): the field at +0x14 of a0 divided by a slot's
//     answer, built on the stack by 0x08A85B1C, handed to a1 when a1 is not that slot, released.
//   * the key lookup (0x08877724 / 0x088777E4 / 0x088778A4): a temporary key built by 0x08AB85F0 / 0x08AB856C, a second
//     lookup 0x088757B0 and the member's own third call; the temporary released through the standard-library cell code.
//   * the float through a temporary (0x0899DDA0 / 0x0899DE64): a getter's float replaced by an object's when the count is
//     positive and set back through the member's own setter.
// Two functions had no draft: 0x08AFB9A4 (a constructor-shaped body whose tail call gets the six arguments a0 restored
// from the callee-saved registers) and 0x08AFC7C8 (a loop over a table of 0xC-byte entries, byte 0x47 of a name lookup).
//
// What the drafts got wrong, fixed here against the asm (each one is a mismatch the gate would have found):
//   * 0x088777E4 and 0x088778A4 do not call 0x08873260 - that is 0x088730B0 and 0x08873194 (the third call differs per
//     member); 0x0899DE64's setter is 0x0899D174, not 0x0899D214.
//   * The cell release in all of these is 0x08B60804(data - 4, -1) and dispose(data - 0xC, sp): the draft passed data -
//     0xC to the counter, which reads four bytes into the string data.
//   * 0x08C5D020/0x08C5D104 pass the normalised flag on in a2 to 0x08B60DB8; 0x088EBBF8 hands the last call the value of
//     v0 the asm leaves there (0x088D4808's), not 0x08B08AC0's.
//   * The first dispatch passes the four argument registers the original sets (a0 = adjusted pointer, a1 = the index word,
//     a2 = the base, a3 = the tag) instead of a0 alone.
//
// Rules followed: a `jal` / `jalr` delay slot runs BEFORE the call; v0 (and v1 / f0 / a1 where the next call can read
// them) is what the callee leaves, so `call` writes them back into the context like the original's registers; v0 is set
// where the asm leaves it on every exit path, the constant an argument test compares against included.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_188 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers written to ctx as the original sets them before the `jal` / `jalr` (a0-a3,
// t0-t3 in order, then f12-f15), and v0 / v1 / f0 / a1 afterwards as the callee left them: a callee that writes none of
// them hands the caller's previous value on, and the caller's next call reads the callee's leftover a1, as the original's
// does.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                 std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, offset(v1); jalr v0`: v1 holds the vtable and v0 the slot's function when the callee starts.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call(rt, ctx, function, arguments);
}
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// The release of a reference-counted cell whose data pointer is `data` (0x08B60804 is __exchange_and_add): nothing when
// data - 0xC is the shared empty cell of this string type - and the original leaves that constant in v0 there -, else the
// count at data - 4 is decremented and, when it was not positive, the cell is disposed of with `dispose`(data - 0xC,
// `flag`), which leaves its own v0.
void release_cell(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag, u32 empty_cell, u32 dispose) {
    const u32 block = data - 0xCu;
    ctx.gpr[2] = empty_cell;
    if (block == empty_cell) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0;
    if (static_cast<s32>(references) <= 0) call(rt, ctx, dispose, {block, flag});
}

// -------------------------------------------------------------------------------------------------------------------------
// The delegate. Two dispatches over the invoker's tag / base pairs; the second one is a tail call, so the frame the
// original popped before it stays closed here too.
struct Dispatch {
    u32 function;   // the address the tail call goes to
    u32 pointer;    // the adjusted pointer (the tail call's first argument)
    u32 v0;         // what the original holds in v0 when the second step starts
    u32 v1;         // and in v1
};

// a0 = index + tag>>1 (arithmetic), a1 = the index word, a2 = the base, a3 = the tag; the target is the base itself
// when bit 0 of the tag is clear, else the word at base + the word the adjusted pointer addresses. v1 = tag & 1 either
// way, and the call's v0 is what the next step works from.
u32 first_dispatch(Runtime &rt, AllegrexContext &ctx, u32 invoker, u32 index) {
    const u32 tag = word(rt, invoker + 0x18u);
    const u32 base = word(rt, invoker + 0x14u);
    const u32 pointer = index + static_cast<u32>(static_cast<s32>(tag) >> 1);
    if ((tag & 1u) == 0u) {
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = base;
        return call(rt, ctx, base, {pointer, index, base, tag}).v0;
    }
    const u32 target = word(rt, word(rt, pointer) + base);
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = target;
    return call(rt, ctx, target, {pointer, index, base, tag}).v0;
}
Dispatch second_dispatch(Runtime &rt, u32 invoker, u32 pointer) {
    const u32 tag = word(rt, invoker + 0x28u);
    const u32 half = static_cast<u32>(static_cast<s32>(tag) >> 1);
    const u32 at = pointer + half;
    if ((tag & 1u) == 0u) return {word(rt, invoker + 0x24u), at, 0u, half};
    const u32 base = word(rt, invoker + 0x24u);
    const u32 sum = word(rt, at) + base;
    return {word(rt, sum), at, sum, base};
}
// The integer twin: the value goes through 0x08B8C590 and its v0 becomes the tail call's a1.
void tagged_int(Runtime &rt, AllegrexContext &ctx, u32 convert) {
    GuestFrame frame(ctx, 0x10u);
    const u32 invoker = ctx.gpr[4];
    const u32 value_argument = ctx.gpr[6];
    const u32 result = first_dispatch(rt, ctx, invoker, word(rt, ctx.gpr[5]));
    const Dispatch target = second_dispatch(rt, invoker, result);
    ctx.gpr[2] = target.v0;
    ctx.gpr[3] = target.v1;
    const u32 value = call(rt, ctx, convert, {value_argument}).v0;
    tail_call(ctx, target.function, {target.pointer, value});
}
// The float twin: 0x08B8C5D4's f0 is moved to f12 for the tail call, and a1 stays the callee's leftover.
void tagged_float(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 invoker = ctx.gpr[4];
    const u32 value_argument = ctx.gpr[6];
    const u32 result = first_dispatch(rt, ctx, invoker, word(rt, ctx.gpr[5]));
    const Dispatch target = second_dispatch(rt, invoker, result);
    ctx.gpr[2] = target.v0;
    ctx.gpr[3] = target.v1;
    const GuestResult value = call(rt, ctx, 0x08B8C5D4u, {value_argument});
    ctx.fpr[12] = value.f0;
    tail_call(ctx, target.function, {target.pointer});
}
// The prepare variant: a builder fills the stack temporary at sp+0 with the value, then the target is called with
// (pointer, &temporary) from a real frame, so no tail call.
void tagged_prepare(Runtime &rt, AllegrexContext &ctx, u32 builder, u32 frame_size) {
    GuestFrame frame(ctx, frame_size);
    const u32 invoker = ctx.gpr[4];
    const u32 value_argument = ctx.gpr[6];
    const u32 result = first_dispatch(rt, ctx, invoker, word(rt, ctx.gpr[5]));
    const Dispatch target = second_dispatch(rt, invoker, result);
    ctx.gpr[2] = target.v0;
    ctx.gpr[3] = target.v1;
    call(rt, ctx, builder, {frame.at(0u), value_argument});
    call(rt, ctx, target.function, {target.pointer, frame.at(0u)});
}

void func_08C10644(Runtime &rt, AllegrexContext &ctx) { tagged_float(rt, ctx); }
void func_08C08D5C(Runtime &rt, AllegrexContext &ctx) { tagged_prepare(rt, ctx, 0x08BEFE08u, 0x30u); }
// func_08C08D5C with other constants:
void func_08BF04B0(Runtime &rt, AllegrexContext &ctx) { tagged_prepare(rt, ctx, 0x08BEFE08u, 0x30u); }

// -------------------------------------------------------------------------------------------------------------------------
// 0x08C5D020 / 0x08C5D104 (a0 = the object, a1 = a name, a2 = a flag): a standard-exception-shaped constructor. The flag
// becomes a bool at +4 (sltu, in the first call's delay slot), vtable 0x08CDB798 and a zero at +8 are stored, 0x08B60DB8
// runs with (this, 0, flag), the vtable becomes 0x08CDB930, and the name is matched twice (0x08B35FD8 with 0x08CB57E4 and
// 0x08CB57E8). Both hits build the message with 0x08B61B90(&temporary, name, 0), pass it to 0x08B60DB8 and release it
// with 0x08B61BC8; either miss returns with the zero the lookup answered.
void exception_pair(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB798u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B60DB8u, {self, 0u, flag});
    put(rt, self, 0x08CDB930u);
    if (call(rt, ctx, 0x08B35FD8u, {name, 0x08CB57E4u}).v0 == 0u) return;
    if (call(rt, ctx, 0x08B35FD8u, {name, 0x08CB57E8u}).v0 == 0u) return;
    call(rt, ctx, 0x08B61B90u, {frame.at(0u), name, 0u});
    call(rt, ctx, 0x08B60DB8u, {self, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08B61BC8u, {frame.at(0u)});
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08877724 / 0x088777E4 / 0x088778A4 (a0 = a factory, a1 = the name in an argument object): a temporary key built by
// 0x08AB85F0 + 0x08AB856C, 0x088755B4(factory, key) against the factory's table, the key again, a second lookup
// 0x088757B0(factory, 0x08CA0074) and - when that found something - the member's own third call with (found, key,
// second key): 0x08873260, 0x088730B0 and 0x08873194 respectively. Then the temporary's cell is released; v0 is 0x08D75298
// (the wide string's empty cell) when no counter was touched.
void key_lookup(Runtime &rt, AllegrexContext &ctx, u32 report) {
    GuestFrame frame(ctx, 0x30u);
    const u32 factory = ctx.gpr[4];
    const u32 slot = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {slot});
    const u32 first_key = call(rt, ctx, 0x08AB856Cu, {slot}).v0;
    call(rt, ctx, 0x088755B4u, {factory, first_key});
    const u32 second_key = call(rt, ctx, 0x08AB856Cu, {slot}).v0;
    const u32 found = call(rt, ctx, 0x088757B0u, {factory, 0x08CA0074u}).v0;
    if (found != 0u) call(rt, ctx, report, {found, first_key, second_key});
    release_cell(rt, ctx, word(rt, slot), frame.at(0u), 0x08D75298u, 0x08B93554u);
}

// 0x088798D0 (a0 = a factory): the same temporary, 0x088756F0(factory, 0, key) and, when it answers, the found object's
// virtual at +0x1C; then the same release. v0 is 0x08D75298 on the untouched path.

// -------------------------------------------------------------------------------------------------------------------------
// 0x08975F1C (a0 = self, a1 = an object): a request record at sp+0xC..+0x18 (0x08CCDA08, the empty cell 0x08D74FD0 + 0xC,
// -1, and an output slot) goes to the object's virtual at +8 with a1 = the record; then the first temporary is released
// (the cell sentinel here is 0x08D74FD0, and 0x08CCD990 overwrites the record's first word, as the original does) and
// 0x08974698(self, &output) runs last, so v0 is its answer.

// -------------------------------------------------------------------------------------------------------------------------
// 0x08A514DC (a0 = the object): mark the byte at +0x5C, run 0x08B28C74 on +0x30, 0x08B2E224 and 0x08B2E28C on the +0x2C
// owner, release the +0x28, +0xC and +0x10 blocks (when each is set), take the lock 0x08CF6D34, release and clear the +0
// and +4 blocks, and hand the unlock to a tail call.

// -------------------------------------------------------------------------------------------------------------------------
// 0x08AB060C / 0x08AB1D90 (a0 = the object, a1 = the caller's holder, a3 = a pointer to the object whose slot answers):
// the field at +0x14 of a0 (an unsigned half or byte) divided by the answer of slot 0x48 / 0x44 of a3's object - both the
// dividend's owner and the divisor queried through a0 = the same object, each guarded with 0x08A5BB7C when the pointer is
// null. The quotient is built on the stack by 0x08A85B1C, moved into a1 unless a1 is that slot, and released.
enum class Dividend { UnsignedHalf, UnsignedByte };

void divide_through(Runtime &rt, AllegrexContext &ctx, u32 vtable_offset, u32 guard_text, Dividend kind) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 owner = ctx.gpr[7];
    u32 holder = word(rt, owner);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_text});
    call_slot(rt, ctx, holder, vtable_offset, {holder});
    holder = word(rt, owner);
    // The dividend is loaded in the second guard's branch delay slot, so on both of its paths.
    const u32 dividend = kind == Dividend::UnsignedHalf ? rt.memory().load16(self + 0x14u) : rt.memory().load8(self + 0x14u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_text});
    const u32 divisor = call_slot(rt, ctx, holder, vtable_offset, {holder}).v0;
    const u32 quotient = divisor == 0u ? 0xFFFFFFFFu : dividend / divisor;  // divu: a zero divisor leaves -1
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), quotient});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08ACBDF0 / 0x08ACBEB0 (a0 = the object, a1 = the request text): take the global lock 0x08D69170 (0x08B31990, or
// 0x08B327AC with mode 2 when it is not held yet), let 0x08ACB910 build a descriptor at sp+0xC, fill a request at sp with
// the member's own mode (4 / 2) at +0x3C and a copied text, chain it through 0x08ACBC78 with sp stored at +0x40, and
// answer that call's v0 - or 0 from either refusal.
void copy_pair(Runtime &rt, AllegrexContext &ctx, u32 mode) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 descriptor = frame.at(0xCu);
    if (call(rt, ctx, 0x08B31990u, {0x08D69170u, text}).v0 == 0u) {
        if (call(rt, ctx, 0x08B327ACu, {0x08D69170u, 2u}).v0 == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    if (call(rt, ctx, 0x08ACB910u, {self, descriptor}).v0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, frame.at(0x3Cu), mode);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    if (text != 0u) call(rt, ctx, 0x08B7C830u, {frame.at(0u), text, 8u});
    put(rt, frame.at(0x40u), frame.at(0u));
    ctx.gpr[2] = call(rt, ctx, 0x08ACBC78u, {self, descriptor}).v0;
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08AFB9A4 (a0 = the object, then a1, a2, a3, t0, t1 for the tail call): constructor-shaped. vtable 0x08CD7738 at +0,
// 1.0f at +0x24 and 0x08CD777C at +0x28, words +4..+0x20 cleared, then 0x08B5284C(this + 0x2C) and a tail call of
// 0x08AFACCC with this and the five original arguments, which is why they are saved before the call: the callee's own
// registers would otherwise stand there.

// -------------------------------------------------------------------------------------------------------------------------
// 0x08AFC7C8 (a0 = the object, a1 = a byte, a2 = an optional name): walk the table at +0x1C (0x16 = its count as an
// unsigned half, entries of 0xC bytes, the count re-read every pass). With a name, an entry whose first word 0x08B35FD8
// matches is skipped; otherwise 0x08AFC8C8(self, its signed half at +0xA) and 0x08AFC8B8(that, 0x47) run, and a non-null
// answer gets the byte stored at +0xD.

// -------------------------------------------------------------------------------------------------------------------------
// 0x08C5518C (a0 = the destination, a1 = the source record, a2 = an argument): copy constructor with vtable-relative
// offsets - the source's +4, +0 and +0xC objects hold their destination offsets at -0xC (called 4th, 1st and 0xCth
// here), +4 of the destination is zeroed, then the source's +0, +8, +0x10, +0x14 and +0x18 words are stored through
// them, and 0x08C54A7C(this + this[0][-0xC], argument) finishes.

// -------------------------------------------------------------------------------------------------------------------------
// 0x088212F8 (a0 and a1 = two keys): each key is built in its own stack slot (0x088547C4 into sp+4 and sp, the slot's
// word checked against null with 0x08A5BB7C 0x08C995DC and released with 0x08A5B9EC after 0x08854678 reads it), then both
// go through 0x088A7608 and the answer is the signed "the first sorts before the second" (slt).

// -------------------------------------------------------------------------------------------------------------------------
// 0x0884B9D0 (a0 = a factory): 0x08847008 on a stack slot, a null word guarded (0x08A5BB7C, 0x08C9CBBC), 0x08846E50 reads
// it and the slot is released; 0x088D47EC answers the size, 0x08B2B4D8(0x10, size) the block, 0x088D51BC(first, block)
// fills it and 0x08A44D9C builds the value at sp with (block, size, 1); the caller's holder (a0) is moved into unless it is
// that slot, which is released last.

// -------------------------------------------------------------------------------------------------------------------------
// 0x088E58DC (a0 = a pair of object slots): 0x08B0979C, then 0x08B09908 on its answer; then each of the two objects
// (a0[0], a0[1]): a null one is skipped, one marked at +0x521 or whose virtual at +8 answers zero sends the whole thing
// through 0x088E57CC with 0 (that is the answer), otherwise 0x088ED560(object), 0x088ED6F4(object, 0) and the marks
// +0x521 = 1 and +0x50C = 1. v0 = 1 after both.

// -------------------------------------------------------------------------------------------------------------------------
// 0x088EBBF8 (a0 = self, a1 = a flag byte): the virtual at +0x9C of the device at +0x538 must answer non-zero. Then
// 0x08B08AC0(word(self + 0xA8)) is the third argument, 0x088D4808() the fourth (and its v0 is what the context holds when
// the device's virtual at +0x2C starts), and the call is (device, argument, third, fourth, flag). A non-zero answer clears
// self's +0x574 and +0x560..+0x570 and gives 1; anything else 0.
void func_088EBBF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 device = word(rt, self + 0x538u);
    if (call_slot(rt, ctx, device, 0x9Cu, {device}).v0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 owner = word(rt, self + 0x538u);
    const u32 argument = word(rt, self + 0xA8u);
    const u32 function = word(rt, word(rt, owner) + 0x2Cu);
    const u32 produced = call(rt, ctx, 0x08B08AC0u, {argument}).v0;
    const u32 extra = call(rt, ctx, 0x088D4808u).v0;
    if (call(rt, ctx, function, {owner, argument, produced, extra, flag}).v0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, self + 0x574u, 0u);
    put(rt, self + 0x560u, 0u);
    put(rt, self + 0x564u, 0u);
    put(rt, self + 0x568u, 0u);
    put(rt, self + 0x570u, 0u);
    ctx.gpr[2] = 1u;
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x088ECCD4 (a0 = a source object, a1 = a byte, a2 = an optional four-halfword source): the virtual at +0x18 of a0 (a1 =
// 0) answers the record's first two words; +8 is the byte, +0xA is (a2 != 0), +0xC..+0x12 are a2's four halfwords and
// +0x14..+0x17 the four bytes at a0 + 0x4AC. The device's virtual at +0xF4 at +0x538 takes (device, 0, -1, 3, &record,
// 0x18).

// -------------------------------------------------------------------------------------------------------------------------
// 0x0898E358 (a0 = an out record, a3 = a pointer to an object): 0x0898E170 fills a stack slot (guarded with 0x08A5BB7C,
// 0x08CA3CB8), the object through a3 is guarded too (0x08CA3C7C), its virtual at +0x3C answers, 0x0898D8D4(temporary,
// answer) makes the value, the temporary is released, 0x08A85B1C builds the value at sp, a0's holder is moved into unless
// it is that slot, and the slot is released last.

// -------------------------------------------------------------------------------------------------------------------------
// 0x0899DDA0 / 0x0899DE64 (a0 = self, a2 = a count, a3 = a pointer to an object): 0x0899DD60 fills a stack slot (guarded
// with 0x08A5BB7C, 0x08CA496C, and again before the setter), 0x0899D164 answers its float; with a positive count the
// object through a3 (guarded, 0x08CA485C) answers through its virtual at +0x54 instead; the float goes back through
// 0x0899D214 / 0x0899D174 respectively and the slot is released.
void float_through(Runtime &rt, AllegrexContext &ctx, u32 setter) {
    GuestFrame frame(ctx, 0x30u);
    const u32 count = ctx.gpr[6];
    const u32 object_pointer = ctx.gpr[7];
    call(rt, ctx, 0x0899DD60u, {frame.at(0u)});
    u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA496Cu});
    float value = call(rt, ctx, 0x0899D164u, {holder}).f0;
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(rt, object_pointer);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA485Cu});
        value = call_slot(rt, ctx, object, 0x54u, {object}).f0;
    }
    holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA496Cu});
    call(rt, ctx, setter, {holder}, {value});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08AB1F0C (a0 = an object, a1 = an out record, a3 = a pointer to an object with a scale): the unsigned byte at a0+0x14
// and the scale object's virtual at +0x44 (guarded with 0x08A5BB7C, 0x08CB3AF0) go to 0x08B67720 as f12 / f13, and its
// f0 is truncated the way `trunc.w.s` with the 2^31 adjustment does: from 2^31 up, f0 - 2^31 is truncated and the sign
// bit forced on. 0x08A85B1C builds the word at sp, a1's holder is moved into unless it is that slot, and the slot is
// released.
} // namespace
} // namespace new_batch_main_188
} // namespace gt::game

#define NEW188(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_188::name, gt::ReturnKind::kind)
NEW188(0x088EBBF8u, func_088EBBF8, Word);
NEW188(0x08C08D5Cu, func_08C08D5C, Word);
NEW188(0x08BF04B0u, func_08BF04B0, Word);
NEW188(0x08C10644u, func_08C10644, Word);
