// Big function 0x0881B40C (a0 = the destination record, a1 = the source record): the record copy. The 0x30-byte head
// is copied (word by word, unaligned source words through lwl/lwr); the head's array at dest + 0x30 is released first
// (0x0881A774) and the source's count word is checked (0x0881A7AC). Then the count * 34 bytes of the source's inline
// array (from source + 0x30) go to the array at dest + 0x30 (0x08B79A88), the next 0x190 bytes after that array go to
// dest + 0x34, and the 0x190 bytes after those to dest + 0x1C4. Finally 30 entries at dest + 0x354 (8 bytes apart) are
// walked by 0x088A6DE4, each called with the previous answer as a1 (the first with the end of the copied source).
// The original's unaligned lwl/lwr copies read the same bytes as a byte copy; the stores stay word stores.
//
// Written by hand from `tools.disasm 0881B40C` as structured C.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0881B40C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest `jal` with its argument registers set as the original sets them (a0 in order); v0 / v1 / f0 are the
// callee's afterwards.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Little-endian word from four bytes (what lwl/lwr assemble for an unaligned address).
u32 unaligned_word(Runtime &rt, u32 address) {
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(rt.memory().load8(address + i)) << (8u * i);
    return value;
}

// Byte copy of `length` bytes (the original's 16-byte blocks; the source may be unaligned, the destination is stored
// as the original stores it).
void copy_bytes(Runtime &rt, u32 to, u32 from, u32 length) {
    for (u32 i = 0u; i < length; ++i) rt.memory().store8(to + i, rt.memory().load8(from + i));
}

// The callee-saved general registers s0..s2, restored on every exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.gpr[reg];
            ++index;
        }
    }
    ~SavedRegisters() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.gpr[registers_[index]] = saved_[index];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    u32 registers_[3]{};
    u32 saved_[3]{};
};

} // namespace

void func_0881B40C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16u, 17u, 18u});
    GuestFrame frame(ctx, 0x10u);
    const u32 dest = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.gpr[16] = source;             // s0
    ctx.gpr[17] = source + 0x30u;     // s1: the source's inline array
    ctx.gpr[18] = dest;               // s2

    call_set(rt, ctx, 0x0881A774u, {dest});
    call_set(rt, ctx, 0x0881A7ACu, {dest, word(rt, source)});

    // The 0x30-byte head, word by word.
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) {
        rt.memory().store32(dest + offset, unaligned_word(rt, source + offset));
    }

    const u32 count = word(rt, dest);
    call_set(rt, ctx, 0x08B79A88u, {word(rt, dest + 0x30u), source + 0x30u, count * 34u});

    // The 0x190 bytes after the array go to dest + 0x34, the next 0x190 to dest + 0x1C4.
    const u32 end = source + 0x30u + count * 34u;
    copy_bytes(rt, dest + 0x34u, end, 0x190u);
    const u32 next = end + 0x190u;
    copy_bytes(rt, dest + 0x1C4u, next, 0x190u);
    // The walk's first a1 is the last source cursor (end + 0x320); each call then takes the previous answer.
    u32 argument = end + 0x320u;
    for (u32 index = 0u; index < 30u; ++index) {
        argument = call_set(rt, ctx, 0x088A6DE4u, {dest + 0x354u + index * 8u, argument}).v0;
    }
}

} // namespace big_0881B40C
} // namespace gt::game

GT_DECOMP(0x0881B40Cu, gt::game::big_0881B40C::func_0881B40C, gt::ReturnKind::Word);
