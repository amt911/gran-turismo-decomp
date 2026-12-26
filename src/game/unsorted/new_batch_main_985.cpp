// New batch (main session, 985): functions drafted from tools.disasm as structured C, hand-written, unverified until the
// gate runs. Every exit path leaves v0 as the asm does; delay slots are read as "before the branch / call".
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_985 {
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
// `srav`: the arithmetic shift the Allegrex does.
u32 arithmetic_shift(u32 value, u32 amount) {
    return static_cast<u32>(static_cast<s32>(value) >> (amount & 31u));
}
// `mult` / `mflo`: the low word of the signed 32 x 32 product.
u32 mult_low(u32 a, u32 b) {
    return static_cast<u32>(static_cast<std::int64_t>(static_cast<s32>(a)) *
                            static_cast<std::int64_t>(static_cast<s32>(b)));
}

// 0x08AE8FAC (a0 = an object, f12 = a scale): for the object at +0x1C (when its word +8 is not negative), walks the
// chain through the vtable word at +4 while 0x08AE8EAC's answer has bit 0x10 clear, and for an answer with bit 0 set
// merges the flag bits into the word at +0xC of the outer object, then runs six calls with the sub-object at +0x5C and
// the halfword pair at +0xA8, choosing between the "update" and the "clear" half by the bits of +0x98 and +0x9C at the
// signed byte +0xB. v0 = the word at +0x9C of the outer object when the chain is empty, else the last branch's value.

// 0x08C32AFC (a1 = a container, a2 = a pointer to a holder word): 0x08C319D8 prepares the local at sp+4; when the
// holder is null the iterator pair at sp is built with 0x08A98C1C / 0x08A5BAD8 / 0x08A5B9EC and each element runs
// through the virtual slot 0x88 of the object the holder points at; when it is not, slot 0x78 decides between a loop
// that only rebuilds the iterator (0x08A76AA0 / 0x08C32AD4 / 0x08A5B9EC) and one that also dispatches slot 0x8C and then
// slot 0x88 (when the iterator's second word survives). v0 = the loop test that ended it (0).

// 0x08C35A60 (a0 = first record, a1 = one past the last; 12 bytes each): the ordering insert over the records. Each
// record is copied into the local at sp+0x10 (0x08AAE214) and compared through the word at +0x14 of what its first word
// points at against the same word of the base's +4 object; when it does not belong before the base, 0x08B35FD8 decides.
// A record that belongs elsewhere shifts its predecessors up one slot at a time and is rebuilt through 0x08C35920.
// v0 = the last test's value: the input v0 or a0+4 when there are fewer than two records, else the last call's result.

// 0x0885CCDC (a0 = owner, a1 = slot index, a2 = a handle, a3 = an output, t0 = a fourth argument): reserves a record of
// the owner's table at data + index*392 (allocating and initialising it through 0x0885D480 / 0x0885DB04 when the table
// still has room; the count at +4 caps at 4), waits for the record's +0x1C state up to 21 times through 0x0885E4C4 (10 ms
// sleeps), then hands the record to 0x0885DB58 with the two 0x0888EBE0 / 0x0888EBF4 values and waits again (1001 times)
// before 0x0885E68C takes it. v0 = 1 when the record was dispatched, 0 on every failure.

// 0x08885F78 (a0 = object, a1 = a context, a2 = a filter, a3 = an argument): over the object's element table
// (word(word(a0+0x40)+0x30), 48 bytes each, the count from the virtual +0x48 or the halfword +0x10 of the +0x40
// object), skips the elements whose +0x2E has bit 4 and reports the rest through 0x08BA6BA4 / 0x08AF1DC8; the index
// comes from the virtual +0x4C. The a2 filter is reported once through 0x08BA6614 first. Two copies of the loop, one per
// shape of the +0x48 holder, at sp+0xC/sp+8 and sp+4/sp+0. v0 = the loop counter that ended it.

// 0x08A3E02C (a0 = a destination object): builds the holder at sp+0x10 with 0x08A3D8B0 and takes the count from the
// word at +0xC of the object it points at (byte-swapped when the holder word at +0 is null and the array at +4 is
// used). For each of the count entries it makes a string copy of the entry's +0x10 (or the byte-swapped +0x20) through
// 0x08B85EB8 / 0x08A6D2D4 into the temporary at sp+0x18, hands the entry's +0x18 (or byte-swapped +0x28) to 0x08A83160
// as a 64-bit value, and moves the temporary into the destination array element through 0x08A5BAD8.
// v0 = the destination object when there is nothing to copy, else the last destructor's result.

// 0x08C728CC (a0 = object, a1 = a string): 0x08C70314 fills the flag byte at the frame's +0; when it is clear and the
// string is present, the object's length at self+8 decides between a stack buffer ((length+0x1E) & ~15, filled by
// 0x08C5F3E4 after 0x08C5477C picks the mode byte at +0x74) and the caller's string. The virtual slot 0x30 of the
// holder at self+0x78 takes the buffer and the length; a disagreeing length sets bit 0 of the word at +0x14 through
// 0x08C54CFC and clears the state word at +8. A +0x2000 flag in the object at frame+4 leads to 0x08B62318 and, when it
// answers clear, a virtual +0x18 of -1 with the same flag fix-up. v0 = the object.

// 0x08C61010 (a0 = a context, a1/a2 = two iterators by reference, a3 = a table owner, t0 = a flags word, t1 = a value,
// plus the index from 0x08B5C2B0 over the 0x08D77478 type): looks the index up in the owner's table at +0x6C (+4 the
// entries, +8 the count; a miss goes to 0x08B5A9FC) and 0x08C5FBAC compares the two iterators with the entry's +0x10. The
// returned pair is the answer unless its second word is -1, in which case the first iterator advances (byte at +8, or the
// virtual +0x24 when at +0xC) — a -1 there zeroes the pair. The second iterator is advanced the same way, and a pair that
// did not advance gets bit 1 set in the flags word. v0/v1 = the pair.

} // namespace
} // namespace new_batch_main_985
} // namespace gt::game

#define NEW985(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_985::name, gt::ReturnKind::kind)
