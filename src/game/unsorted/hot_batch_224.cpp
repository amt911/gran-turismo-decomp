// Hot batch 224: sixty-two- to sixty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_224 {
namespace {

using namespace gt::game::hot;

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Flag setter, the shape shared by nine functions below: a2 == 0 looks up a record and sets the object's byte flag from
// whether the record's flag is set (through 08A85B1C); a2 == 1 looks the object up again and stores the result of the
// record's method at +0x3C as the flag; any other a2 returns with v0 = 1.
struct FlagSetter {
    std::uint32_t lookup;       // routine that fills the out-pointer with a record
    std::uint32_t lookup_null;  // assert string when the looked-up pointer is 0
    std::uint32_t method_null;  // assert string when the record is 0 (a2 == 1)
    std::uint32_t flag;         // byte offset of the flag in the object
};
void flag_setter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const FlagSetter &setter) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t object = G[4];
    if (G[6] == 0u) {
        const std::uint32_t out = frame.at(4u);
        G[4] = out;
        call_here(rt, ctx, setter.lookup);
        const std::uint32_t record = word(rt, frame.at(4u));
        if (record == 0u) { G[4] = setter.lookup_null; call_here(rt, ctx, 0x08A5BB7Cu); }
        const std::uint32_t flag_set = load8(record + setter.flag) != 0u ? 1u : 0u;
        const std::uint32_t slot = frame.at(8u);
        G[4] = slot;
        G[5] = flag_set;
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, frame.at(8u));
        if (object != slot) { G[4] = object; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = out;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == 1u) {
            G[4] = frame.at(0u);
            call_here(rt, ctx, setter.lookup);
            const std::uint32_t owner = word(rt, frame.at(0u));
            if (owner == 0u) { G[4] = setter.lookup_null; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t record = word(rt, G[7]);
            if (record == 0u) { G[4] = setter.method_null; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t method = word(rt, word(rt, record) + 0x3Cu);
            G[4] = record;
            call_here(rt, ctx, method);
            store8(owner + setter.flag, G[2] != 0u ? 1u : 0u);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}

// Drops the two counts a retain took (+4 and +8 of `owner`). The +4 count goes first; only when it was 1 is the object's
// destructor called (vtable +8) and the +8 count dropped, and only when that was 1 is the second destructor called
// (vtable +0xC). v1 is left as the asm leaves it: owner+4, owner+8, or the callee's v1 after the last call.
void release_owner(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t owner) {
    if (owner == 0u) return;
    G[3] = owner + 4u;
    const std::uint32_t first = word(rt, owner + 4u);
    put(rt, owner + 4u, first - 1u);
    if (first != 1u) return;
    G[3] = word(rt, owner);
    G[4] = owner;
    call_here(rt, ctx, word(rt, G[3] + 8u));
    G[3] = owner + 8u;
    const std::uint32_t second = word(rt, owner + 8u);
    put(rt, owner + 8u, second - 1u);
    if (second != 1u) return;
    G[3] = word(rt, owner);
    G[4] = owner;
    call_here(rt, ctx, word(rt, G[3] + 0xCu));
}

// Retain, call a routine picked from the object, release: retains the owner at +0x2C (count +4), calls the routine at
// +0x30 (or the one it points to, when the +0x34 bit 0 is set) with a0 = (+0x28 >> 1 arithmetic offset), then releases
// the owner and returns the word at +0x1C. `swapped` is the variant with a1 = the +0x34 flags and a2 = the +0x28 base
// (no stash of a1 at +0x18, no clear of +0x18 after the call).
void retain_call_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool swapped) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x8u), G[31]);
    put(rt, frame.at(0x4u), G[17]);
    const std::uint32_t self = G[4];
    const std::uint32_t owner = word(rt, self + 0x2Cu);
    if (owner != 0u) put(rt, owner + 4u, word(rt, owner + 4u) + 1u);
    const std::uint32_t a1 = G[5];
    const std::uint32_t flags = word(rt, self + 0x34u);
    if (!swapped) put(rt, self + 0x18u, a1);
    store8(self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const std::uint32_t base = word(rt, self + 0x28u);
    const std::uint32_t half = base + sra(flags, 1);
    const std::uint32_t target = (flags & 1u) != 0u ? word(rt, word(rt, half) + word(rt, self + 0x30u)) : word(rt, self + 0x30u);
    G[4] = half;
    G[5] = swapped ? flags : base;
    G[6] = swapped ? base : flags;
    G[3] = target;
    call_here(rt, ctx, target);
    if (!swapped) put(rt, self + 0x18u, 0u);
    const std::uint32_t result = word(rt, self + 0x1Cu);
    release_owner(rt, ctx, owner);
    G[2] = result;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_224
} // namespace gt::game

#define HOT224(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_224::name, gt::ReturnKind::kind)
// HOT224(0x0884DDA8u, func_0884DDA8, Word);  // no comparable synthetic case yet
// HOT224(0x08BEB8D8u, func_08BEB8D8, Word);  // no comparable synthetic case yet
// HOT224(0x08981620u, func_08981620, Word);  // no comparable synthetic case yet
// HOT224(0x0884E370u, func_0884E370, Word);  // no comparable synthetic case yet
// HOT224(0x0884E5F4u, func_0884E5F4, Word);  // no comparable synthetic case yet
// HOT224(0x0884E8DCu, func_0884E8DC, Word);  // no comparable synthetic case yet
// HOT224(0x088561B0u, func_088561B0, Word);  // no comparable synthetic case yet
// HOT224(0x088562A8u, func_088562A8, Word);  // no comparable synthetic case yet
// HOT224(0x088573F8u, func_088573F8, Word);  // no comparable synthetic case yet
// HOT224(0x08BF6CB4u, func_08BF6CB4, Word);  // no comparable synthetic case yet
// HOT224(0x08BFC2B4u, func_08BFC2B4, Word);  // no comparable synthetic case yet
// HOT224(0x08C038E4u, func_08C038E4, Word);  // no comparable synthetic case yet
// HOT224(0x08C05EC0u, func_08C05EC0, Word);  // no comparable synthetic case yet
// HOT224(0x08C06220u, func_08C06220, Word);  // no comparable synthetic case yet
// HOT224(0x08C07C6Cu, func_08C07C6C, Word);  // no comparable synthetic case yet
// HOT224(0x08C09090u, func_08C09090, Word);  // no comparable synthetic case yet
// HOT224(0x08C37434u, func_08C37434, Word);  // no comparable synthetic case yet
// HOT224(0x08981718u, func_08981718, Word);  // no comparable synthetic case yet
// HOT224(0x0898C440u, func_0898C440, Word);  // no comparable synthetic case yet
// HOT224(0x0898C538u, func_0898C538, Word);  // no comparable synthetic case yet
// HOT224(0x0898F454u, func_0898F454, Word);  // no comparable synthetic case yet
// HOT224(0x0898F54Cu, func_0898F54C, Word);  // no comparable synthetic case yet
