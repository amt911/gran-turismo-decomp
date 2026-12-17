// Main-session batch 3569: structured C from tools.disasm, drafted for formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3569_p16 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of the callee are what the next instruction sees, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 signed_half(Runtime &rt, u32 a) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(a)))); }
void put_half(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }

// Releases the string whose data pointer is stored at `slot` (reference count at data - 4, header at data - 0xC).
// `scratch` is the caller's sp.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    constexpr u32 kEmptyHeader = 0x08D74FD0u;
    const u32 data = word(rt, slot);
    const u32 header = data - 0x0Cu;
    ctx.gpr[2] = kEmptyHeader;
    ctx.gpr[3] = data;
    ctx.gpr[4] = data - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (header == kEmptyHeader) return;
    const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Looks up entry `index` of self and copies the quad its virtual getter (+0x40 with the flag, else +0x38) answers.
void func_088E060C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    // Prologue saves, as the original's `sw` before any branch: s3, s2, s1, s0, ra.
    put(rt, frame.at(0x0Cu), ctx.gpr[19]);
    put(rt, frame.at(0x08u), ctx.gpr[18]);
    put(rt, frame.at(0x04u), ctx.gpr[17]);
    put(rt, frame.at(0x00u), ctx.gpr[16]);
    put(rt, frame.at(0x10u), ctx.gpr[31]);

    // The callees see (and may spill) the s-registers the original loads before its calls.
    ctx.gpr[16] = index;
    ctx.gpr[17] = out;
    ctx.gpr[18] = self;
    ctx.gpr[19] = flag;
    // Epilogue: the original reloads ra and s3..s0 from its frame on every exit.
    const auto leave = [&](u32 answer) {
        ctx.gpr[2] = answer;
        ctx.gpr[31] = word(rt, frame.at(0x10u));
        ctx.gpr[19] = word(rt, frame.at(0x0Cu));
        ctx.gpr[18] = word(rt, frame.at(0x08u));
        ctx.gpr[17] = word(rt, frame.at(0x04u));
        ctx.gpr[16] = word(rt, frame.at(0x00u));
    };

    if (static_cast<s32>(index) < 0) {
        leave(0u);
        return;
    }
    ctx.gpr[31] = 0x088E0640u;
    const u32 count = call(rt, ctx, 0x088D9F80u, {self, index, out, ctx.gpr[7]});
    if (!(static_cast<s32>(index) < static_cast<s32>(count))) {
        leave(0u);
        return;
    }
    const u32 entries = word(rt, self + 0xC0u);
    const u32 entry = index * 760u + entries;
    const u32 object = word(rt, entry + 0x0Cu);
    ctx.gpr[3] = entry;
    ctx.gpr[4] = entries;
    ctx.gpr[16] = object;
    if (object == 0u) {
        leave(0u);
        return;
    }
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    const u32 method = word(rt, table + (flag != 0u ? 0x40u : 0x38u));
    ctx.gpr[4] = object;
    ctx.gpr[31] = 0x088E0678u;
    const u32 quad = call_indirect(rt, ctx, method, {object});
    const u32 first = word(rt, quad);
    put(rt, out, first);
    const u32 second = word(rt, quad + 4u);
    put(rt, out + 4u, second);
    const u32 third = word(rt, quad + 8u);
    put(rt, out + 8u, third);
    const u32 fourth = word(rt, quad + 0x0Cu);
    put(rt, out + 0x0Cu, fourth);
    ctx.fpr[0] = std::bit_cast<float>(third);
    ctx.fpr[1] = std::bit_cast<float>(fourth);
    leave(1u);
}

// Appends a copy of every node of the source list (sentinel at source + 0x18) to the vector at (*self) + 0x14.

// Builds a string from the one func_08A7C3A4 answers and assigns it to `destination`.

// Takes the first free one of the six 0x1C-byte slots at 0x08CFFD90 and returns its first word; when all are busy,
// hands the request to func_08B1B92C.

// Stops the object's voices (halfwords at +0x38), unlinks it and appends it to the free list at 0x08D409A4.

// Marks the entry at `base + offset` empty (halfwords -1, word 0 after the second).
void clear_mark(Runtime &rt, u32 base, u32 offset) {
    put_half(rt, base + offset + 2u, 0xFFFFu);
    put(rt, base + offset + 4u, 0u);
}

// Resets the six sub-lists of the object *a0; the last reset is a tail call.

// Vector erase of [from, to) for 0x14-byte elements: moves the tail down, destroys the leftovers, shrinks the end.

// Calls the member function pointer at t0 on the object func_08A23C8C answers (it fills a string) and assigns the
// string to `destination`.

} // namespace
} // namespace new_batch_main_3569_p16
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3569_p16::name, gt::ReturnKind::Word)
NEWM(0x088E060Cu, func_088E060C);
