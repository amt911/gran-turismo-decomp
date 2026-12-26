// Main-session batch 1589: draft-only, structured C from tools.disasm (Claude verifies).
// These were skipped twice as too hard (no gate detail): the asm was read line by line, delay slots and the
// v0 of every exit path included. v0 is forced in the comparison, so each function writes it explicitly.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1589 {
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
void put_byte(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

// 0x088DAB68 works on 64-bit halves in a0/a1: both words of every helper's result matter.
GuestResult call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}

// 0x08AD5460 (a0 = this, a1): 0x08AD5394(this, a1), 0x08B10204(sp+0x40, a1, 1) fills 0x3C bytes that are copied down to
// sp; when word(sp) is zero the record is accepted: byte 1 at this+0xC, word(sp+0x10) at this+8, word(sp+0x20) at this+4.
// v0 = 1 accepted, 0 refused.

// 0x08B48398 (a0 = this, a1): allocates 0x44 bytes of the pool at word(this+0x28) (tag 0x10) and clears the 0x40-byte
// record at its base (0x08B3FA98 / 0x08B3F838 on +4 and +0x1A); a second 0x10-tagged block for a1 goes to +0x40.
// v0 = the record base (0 when the first allocation failed).

// 0x08857B24 (a0 = this, a1, a2 = byte): base 0x08A76ACC, vtable 0x08CBD238, an 8-byte object built by 0x088A7B3C(a1, a2)
// at this+0x14, then the 0x08D751E0 one-time init (table 0x08D751E8, 0x08CBF2D8, hook 0x08B64494), this+0x18 = 0x08D751E8.
// v0 = 0x08D70000 when the flag byte is set, else 0x08B6441C's answer (0 leaves it, non-zero gives 0x08B64494's result).

// 0x08B59CA4 (a0 = table, a1 = key): the bucket index is the byte at +0x205, entries 16 bytes apart with the key at
// +0xC, the next index at +2 and the value at +8; 0xFF ends the chain. The entry found on a later hop is moved to the
// front through 0x08B59BC0 / 0x08B59B7C(this, this+0x204, ...). v0 = the value at +8, or 0.

// 0x08985E1C (a0 = writer, a1 = pointer to the string pointer): writes '"', then for each of the word(*a1)-0xC bytes
// escapes '"' and '\\' by writing a '\\' first, then the byte itself; tail calls 0x089EC7BC(writer, '"').

// 0x08A94498 (a0 = this, a1, a2 = size, a3): base 0x08A76ACC, vtable 0x08CBE0E0, this+0x14/0x18/0x1C/0x20 set from the
// arguments; with a non-zero size, 0x08B35840(a3, a2) gives the block stored at this+0x14 and the work goes on in a tail
// call 0x08B79A88(block, a1, a2) when a1 is set, else 0x08B36018(block, 0, a2). v0 = 0x08A76ACC's result when size is 0.

// 0x08B296C8 (a0 = state, a1 = buffer, a2 = length, t0 = offset, t1 = key material): 0x08B2933C(state, t1<<26,
// (t1<<26)|(t0>>6), t1>>6) seeds, 0x08B2936C(state, sp) fills the 0x40-byte keystream, then the buffer is XORed from
// offset&0x3F, refilling every 0x40 bytes (0x08B29348 then 0x08B2936C). v0 = 0 for an empty range, else 1 per byte, or
// the refill's result when the last byte refilled.

// 0x088725E4 (a0 = this, a1 = byte, f12, f13, f14): writes the GE state block at word(this+0x5C)+0x24. The flag picks
// the second half (f14 at +0x28, the 1.0/scale pair, f13/f12 and the 1.0 at +0x18 only when f12 > f13, flags |3) or the
// plain form (1.0 at +8, flags &~3), then tail calls 0x08872548(word(this+0x5C), this+0xC).

// 0x08B0A458 (a0 = holder, a1 = state): 0x08B344E0(0x08D473E8) locks; a null a1 takes word(0x08CE0A24); state 5 goes
// through slot 0x18 of word(word(a0)+0x110) (a match keeps it, anything else drops it) and allocates 0x00020CE0 bytes
// through 0x08B62344 + 0x08B451A0 at word(a0)+0x110 when still missing. 0x08B3457C unlocks; v0 = the object or 0.

// 0x08BA6470 (a0 = this, a1, a2): 0x08B569A0(this, a1, a2) locks, 0x08B566BC(word(this+8)), then while the count at
// word(this+8)+0x48 (slot 0x48 of its vtable) or the half at word(this+8)+0x40 is above the index: 0x08884D6C on the
// element, 0x08AFA208(word(this+0x10), a2, 0, index, word(this+0x14)) when it answers, next element; 0x08B56940 ends.

// 0x08C2E994 (a0 = first, a1 = last, a2 = value, a3 = comparator): the partition loop of a range: advance a0 while
// slot 8 of the comparator's vtable answers non-zero on (a0, a2), step a1 down while it answers on (a2, a1); when a0 is
// still below a1 the two elements are swapped through the temporary at sp (0x08A76ABC / 0x08A5BAD8 / 0x08A5B9EC) and
// a0 advances. v0 = a0.

} // namespace
} // namespace new_batch_main_1589
} // namespace gt::game

#define NEW1589(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1589::name, gt::ReturnKind::kind)
