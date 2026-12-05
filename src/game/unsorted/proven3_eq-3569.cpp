// Main-session batch 3569: structured C from tools.disasm, drafted for formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3569_p3 {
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
void func_08B043D8(Runtime &rt, AllegrexContext &ctx) {
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = word(rt, ctx.gpr[4]);
        clear_mark(rt, object, 0x98u);
        put_half(rt, object + 0x98u, 0xFFFFu);
        put_half(rt, object + 0x1Cu, 0xFFFFu);
        clear_mark(rt, object, 0x1Cu);
        ctx.gpr[2] = object + 0x98u;
        ctx.gpr[3] = object + 0x1Cu;
        u32 extra = word(rt, object + 0x30u);
        call(rt, ctx, 0x08C49930u, {object + 0x2Cu, word(rt, object + 0x2Cu), extra});

        extra = word(rt, object + 0x3Cu);
        call(rt, ctx, 0x08C49DC0u, {object + 0x38u, word(rt, object + 0x38u), extra});

        clear_mark(rt, object, 0x0Cu);
        ctx.gpr[3] = object + 0x0Cu;
        const u32 first = word(rt, object);
        extra = word(rt, object + 4u);
        put_half(rt, object + 0x0Cu, 0xFFFFu);
        call(rt, ctx, 0x08C49A28u, {object, first, extra});

        clear_mark(rt, object, 0x50u);
        put_half(rt, object + 0x50u, 0xFFFFu);
        ctx.gpr[3] = object + 0x50u;
        extra = word(rt, object + 0x48u);
        call(rt, ctx, 0x08C49B00u, {object + 0x44u, word(rt, object + 0x44u), extra});

        clear_mark(rt, object, 0x6Cu);
        put_half(rt, object + 0x6Cu, 0xFFFFu);
        ctx.gpr[3] = object + 0x6Cu;
        extra = word(rt, object + 0x64u);
        call(rt, ctx, 0x08C49C28u, {object + 0x60u, word(rt, object + 0x60u), extra});

        clear_mark(rt, object, 0x88u);
        put_half(rt, object + 0x88u, 0xFFFFu);
        ctx.gpr[3] = object + 0x88u;
    }
    const u32 first = word(rt, object + 0x7Cu);
    const u32 extra = word(rt, object + 0x80u);
    call(rt, ctx, 0x08C49D08u, {object + 0x7Cu, first, extra});
}

// Vector erase of [from, to) for 0x14-byte elements: moves the tail down, destroys the leftovers, shrinks the end.

// Calls the member function pointer at t0 on the object func_08A23C8C answers (it fills a string) and assigns the
// string to `destination`.

} // namespace
} // namespace new_batch_main_3569_p3
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3569_p3::name, gt::ReturnKind::Word)
NEWM(0x08B043D8u, func_08B043D8);
