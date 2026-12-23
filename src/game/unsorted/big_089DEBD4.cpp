// 0x089DEBD4: resizes one of two vectors of float pairs to an Adhoc list's length and fills it. Written by hand from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089DEBD4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using s32 = std::int32_t;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them: the instructions after it read the
// callee's registers, and a callee that never writes v0 hands the previous one on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: `lw v1, 0(object); lw v0, offset(v1); jalr v0` — v1 is the vtable at
// the call, v0 the slot, and afterwards both are the callee's.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// 0x089DEBD4 (a0 = object, a1 = a holder whose word is an object with a count): the object's +0x140
// word, xor 0x80 and shifted right 7, picks one of its 12-byte vectors at +0xE0 + 0xC * bit + 0xC
// (begin, end, capacity). The holder's object answers its count through the 0x7C virtual (a null one is
// reported by func_08A5BB7C first): with a count the vector is resized to it (func_08BF1080 when it
// already holds more, otherwise func_08BF1768), and for every index two floats are fetched: the object's
// 0x84 virtual fills a temporary (index), that temporary's 0x84 (0) fills another, whose 0x54 virtual
// answers the float stored at the entry's +0 (func_08A5B9EC releases it); then the first temporary's
// 0x84 (1) and 0x54 give the float at the entry's +4. Both temporaries are released each round. v0 is
// the holder when the loop ends. A zero count instead empties the vector (its three words swapped with
// a zero vector on the frame, func_08BF0BF0) and frees its storage (func_08B35254).
void func_089DEBD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x30u), ctx.gpr[5]);
    const u32 bit = (word(rt, self + 0x140u) ^ 0x80u) >> 7u & 1u;
    const u32 vector = self + 0xE0u + bit * 0xCu + 0xCu;
    const u32 null_key = 0x08CA74F8u;  // the report of a null object
    u32 holder = word(rt, word(rt, frame.at(0x30u)));
    if (holder == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {null_key});
    const u32 count = call_virtual(rt, ctx, holder, 0x7Cu, {holder}).v0;
    if (count == 0u) {
        put(rt, frame.at(0x18u), word(rt, vector + 0x0u));
        put(rt, vector + 0x0u, 0u);
        put(rt, frame.at(0x1Cu), word(rt, vector + 0x4u));
        put(rt, vector + 0x4u, 0u);
        put(rt, frame.at(0x20u), word(rt, vector + 0x8u));
        put(rt, vector + 0x8u, 0u);
        ctx.gpr[2] = vector - 0xCu; // the destroy loop leaves v0 alone for an empty range
        (void)call(rt, ctx, 0x08BF0BF0u, {word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu)), frame.at(0u)});
        const u32 storage = word(rt, frame.at(0x18u));
        if (storage != 0u) (void)call(rt, ctx, 0x08B35254u, {storage});
        return;
    }
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 size = (end - begin) >> 3u;
    if (count < size) (void)call(rt, ctx, 0x08BF1080u, {vector, begin + count * 8u, end});
    else (void)call(rt, ctx, 0x08BF1768u, {vector, end, count - size, frame.at(0x10u)});

    const u32 second_slot = frame.at(0x08u);  // fp
    const u32 index_slot = frame.at(0x0Cu);   // s6
    const u32 one_slot = frame.at(0x04u);     // s7
    for (u32 index = 0u; index != count; ++index) {
        u32 source = word(rt, word(rt, frame.at(0x30u)));
        if (source == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {null_key});
        (void)call_virtual(rt, ctx, source, 0x84u, {index_slot, source, index});
        const u32 entry = word(rt, vector) + index * 8u;
        u32 element = word(rt, index_slot);
        if (element == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {null_key});
        (void)call_virtual(rt, ctx, element, 0x84u, {second_slot, element, 0u});
        element = word(rt, second_slot);
        if (element == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {null_key});
        put_float(rt, entry, call_virtual(rt, ctx, element, 0x54u, {element}).f0);
        (void)call(rt, ctx, 0x08A5B9ECu, {second_slot});
        const u32 entry_hi = word(rt, vector) + index * 8u;  // the vector's begin is read again here, after the release
        element = word(rt, index_slot);
        if (element == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {null_key});
        (void)call_virtual(rt, ctx, element, 0x84u, {one_slot, element, 1u});
        element = word(rt, one_slot);
        if (element == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {null_key});
        put_float(rt, entry_hi + 4u, call_virtual(rt, ctx, element, 0x54u, {element}).f0);
        (void)call(rt, ctx, 0x08A5B9ECu, {one_slot});
        (void)call(rt, ctx, 0x08A5B9ECu, {index_slot});
        ctx.gpr[2] = word(rt, frame.at(0x30u));
    }
}

} // namespace
} // namespace big_089DEBD4
} // namespace gt::game

GT_DECOMP(0x089DEBD4u, gt::game::big_089DEBD4::func_089DEBD4, gt::ReturnKind::Word);
