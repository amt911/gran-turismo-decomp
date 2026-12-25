// Main-session batch 3569: structured C from tools.disasm, drafted for formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3569_p12 {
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
void func_08A7FBE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(4u);
    const u32 built = frame.at(8u);
    const u32 copy = frame.at(0x0Cu);

    call(rt, ctx, 0x08A7C3A4u, {holder});
    const u32 object = word(rt, holder);
    ctx.gpr[4] = 0x08CB1360u;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1360u});
    call(rt, ctx, 0x08A7F8E8u, {built, object, 0u, 0x08CB14B4u});
    call(rt, ctx, 0x08A6D2D4u, {copy, built});
    ctx.gpr[4] = destination;
    if (destination != copy) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, copy)});
    call(rt, ctx, 0x08A5B9ECu, {copy});
    release_string(rt, ctx, built, frame.at(0u));
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

// Takes the first free one of the six 0x1C-byte slots at 0x08CFFD90 and returns its first word; when all are busy,
// hands the request to func_08B1B92C.
void func_08AC79B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = ctx.gpr[4];
    const u32 extra = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);

    u32 slot = 0x08CFFD90u;
    for (u32 index = 0u; index != 6u; ++index, slot += 0x1Cu) {
        const u32 lock = word(rt, slot + 8u);
        call(rt, ctx, 0x08B34888u, {lock});
        const u32 busy = rt.memory().load8(slot + 0x0Du);
        ctx.gpr[2] = busy;
        ctx.gpr[4] = lock;
        if (busy == 0u) {
            ctx.gpr[2] = 1u;
            rt.memory().store8(slot + 0x0Du, 1u);
            const u32 second = word(rt, request + 4u);
            const u32 first = word(rt, request);
            const u32 target = word(rt, slot + 4u);
            put(rt, slot + 0x14u, second);
            put(rt, slot + 0x10u, first);
            put(rt, slot + 0x18u, extra);
            ctx.gpr[2] = first;
            ctx.gpr[3] = second;
            call(rt, ctx, 0x08B28C74u, {target});
            const u32 answer = word(rt, slot);
            call(rt, ctx, 0x08B34B24u, {lock});
            ctx.gpr[2] = answer;
            return;
        }
        call(rt, ctx, 0x08B34B24u, {lock});
    }
    const u32 arguments = frame.at(0u);
    ctx.gpr[2] = 0x3000u;
    put(rt, arguments + 4u, 0x3000u);
    put(rt, arguments, 0u);
    call(rt, ctx, 0x08B1B92Cu, {request, arguments, extra, 0u});
}

// Stops the object's voices (halfwords at +0x38), unlinks it and appends it to the free list at 0x08D409A4.

// Marks the entry at `base + offset` empty (halfwords -1, word 0 after the second).
void clear_mark(Runtime &rt, u32 base, u32 offset) {
    put_half(rt, base + offset + 2u, 0xFFFFu);
    put(rt, base + offset + 4u, 0u);
}

// Resets the six sub-lists of the object *a0; the last reset is a tail call.

// Vector erase of [from, to) for 0x14-byte elements: moves the tail down, destroys the leftovers, shrinks the end.
void func_08BBF46C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 from = ctx.gpr[5];
    const u32 to = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);

    const s32 quarter = static_cast<s32>(word(rt, self + 4u) - to) >> 2;
    const u32 count = static_cast<u32>(quarter) * 0xCCCCCCCDu;
    u32 destination = from;
    ctx.gpr[2] = 0xCCCCCCCDu;
    ctx.gpr[3] = static_cast<u32>(quarter);
    if (static_cast<s32>(count) > 0) {
        u32 source = to;
        for (u32 index = 0u; index != count; ++index) {
            call(rt, ctx, 0x08B957D8u, {destination, source});
            call(rt, ctx, 0x08BBECF0u, {destination + 4u, source + 4u});
            const u32 last = word(rt, source + 0x10u);
            ctx.gpr[3] = last;
            put(rt, destination + 0x10u, last);
            source += 0x14u;
            destination += 0x14u;
        }
    }
    call(rt, ctx, 0x08BBF3A8u, {destination, word(rt, self + 4u), frame.at(0u)});
    const u32 end = word(rt, self + 4u) - ((to - from) & ~3u);
    put(rt, self + 4u, end);
    ctx.gpr[3] = end;
    ctx.gpr[2] = from;
}

// Calls the member function pointer at t0 on the object func_08A23C8C answers (it fills a string) and assigns the
// string to `destination`.
void func_08C19A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 member = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(4u);
    const u32 built = frame.at(8u);
    const u32 copy = frame.at(0x0Cu);

    const u32 adjust = word(rt, member + 4u);
    const u32 function = word(rt, member);
    call(rt, ctx, 0x08A23C8Cu, {holder});
    const u32 object = word(rt, holder) + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    ctx.gpr[3] = word(rt, holder);
    u32 target = function;
    if ((adjust & 1u) != 0u) {
        const u32 entry = word(rt, object) + function;
        ctx.gpr[2] = entry;
        target = word(rt, entry);
    }
    ctx.gpr[8] = target;
    call(rt, ctx, target, {built, object});
    call(rt, ctx, 0x08A6D2D4u, {copy, built});
    ctx.gpr[4] = destination;
    if (destination != copy) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, copy)});
    call(rt, ctx, 0x08A5B9ECu, {copy});
    release_string(rt, ctx, built, frame.at(0u));
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

} // namespace
} // namespace new_batch_main_3569_p12
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3569_p12::name, gt::ReturnKind::Word)
NEWM(0x08A7FBE8u, func_08A7FBE8);
NEWM(0x08AC79B0u, func_08AC79B0);
NEWM(0x08BBF46Cu, func_08BBF46C);
NEWM(0x08C19A58u, func_08C19A58);
