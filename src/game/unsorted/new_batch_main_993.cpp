// New batch main 993: nine functions hand-written from `tools/disasm` as structured C. Every delay slot is read as
// "before the call / branch", every argument register a callee reads is passed explicitly, and v0 ends where the asm
// leaves it on every exit path. No names: none has evidence. Shapes: /home/andres/repos/gt-ops/shapes/shapes_main993.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_993 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
inline u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, address, arguments).v0;
}
// The argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order); the registers the list
// does not name keep what the previous callee left, as in the asm.
inline GuestResult call_set_keep(Runtime &rt, AllegrexContext &ctx, u32 address,
                                 std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_set_keep(rt, ctx, address, arguments).v0;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// s0 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedS0 {
public:
    explicit SavedS0(AllegrexContext &ctx) : ctx_(ctx), saved_(ctx.gpr[16]) {}
    ~SavedS0() { ctx_.gpr[16] = saved_; }
    SavedS0(const SavedS0 &) = delete;
    SavedS0 &operator=(const SavedS0 &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_;
};

// 0x088F587C (a0 = output record, a1 = object, a2 = stored halfword): with the object's +8 holder's +2 byte zero,
// 0x08949A08(object + 0xC) answers `base`, 0x08955300(object, tag) `klass` and 0x0893C780(object, tag) `model`. A set
// +0x10C byte on klass picks one of 0x08CE9C88's three 0x84-byte entries from the klass byte +0xE9 (bit masks 0x703C
// and 0x00700040 over 1 << byte), scales klass +0x104 by 0.8 when base is non-zero, folds the entry's +0x20 and +0x6C
// through 0x089467AC, 0x08B49D7C and the entry's +0x7C/+0x80/+0x78 terms (clamped to 1.0; klass byte 8 clears it),
// then fills the record from 0x089552F4 / 0x0893C780 and the two objects. v0 = 0x089552F4's.

// 0x08A14D6C (a0 = object): 0x08B2E924(object) then a tail call to 0x08A14B14(object); v0 is the tail call's.

// 0x08AFDA58 (a0 = object, a1..a3 = record fields, t0 = vector, t1 = count, t2 = arg, t3 = second object; the caller's
// 9th..12th words at entry sp + 0/4/8/0xC): for each of the count entries (0x10 bytes apart in the vector) 0x08B03170
// fills the frame's +0x18, a negative answer skipping the entry; 0x08C46034's word pair, its second word's first
// pointer's three floats (+0x6C in the frame) and 0x08BDCCB8 + 0x08BAE2FC, 0x08C45D8C + 0x08BAE278 + 0x08BAE28C,
// 0x08BAC284, 0x08BAE364 and 0x08BAC270 + 0x08BAC428 build the matrices, and 0x08B01F0C (eight register arguments plus
// four words on the stack) returns the record to store: the +0x18 float at +0x30, half of the two objects' +0xD8 table
// floats +0x64/+0x68 at +0x24/+0x28 and their +0x6C product at +0x2C, with 1 << index ORed into the 12th argument's
// word. v0 = the caller's 11th word.

// 0x08B8B0BC (first, last): libstdc++'s __insertion_sort over 24-byte elements {word +0, word +4, halfword vector at
// +8 (begin, end, capacity)}, compared by that vector (0x08B8A72C). Each element from the second on is copied (its
// vector duplicated through 0x08A5BC20 / 0x08B8A654), placed either in front of everything (the range rotates right by
// one) or by 0x08B8AFE8, and the copies' vectors are released (0x08B8A644, 0x08A5BC54).

// 0x08C2B7F0 (vector, position, value): insert a copy of `value` before `position` in a vector of 12-byte elements
// {refcounted pointer +0 (0x08A6972C / 0x08A6A23C), word +4, smart pointer +8 (0x08A76ABC / 0x08A5BAD8)}. With room,
// the last element is copied one slot further, [position, finish - 1) slides back, the copy of `value` goes into
// `position` and the temporary is destroyed. Without room the capacity becomes 1, twice the size or 0xFFFFFFFC bytes
// on overflow; 0x08C2B76C copies the head and tail around the gap, 0x08C2B500 destroys the old range and it is freed.

} // namespace
} // namespace new_batch_main_993
} // namespace gt::game

#define NEW993(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_993::name, gt::ReturnKind::kind)
