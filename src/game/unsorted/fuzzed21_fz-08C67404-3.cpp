// New batch main 3583 (draft only): functions no route reaches, written from `tools.disasm` as structured C for the formal
// proof (`tools.equiv`). Calls propagate v0 / v1 / f0 as the original's `jal` leaves them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3583_f21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
bool less(u32 left, u32 right) { return static_cast<s32>(left) < static_cast<s32>(right); }

// 0x08C51058: find in an ordered tree keyed by (flag byte, string {data, length}). a0 = tree (header at a0+4, root at
// a0+8), a1 = key {u8 flag; string at +4}; node {+8 left, +0xC right, +0x10 flag byte, +0x14 string}. v0 = the node found
// or the header. v1 is left as the last load / address the original put there.

// The comparison 0x08C28AC0 does twice: three locals constructed at sp, sp+0xC and sp+0x10, the two strings copied into the
// last two, the owner's comparator (+0x2C, virtual +0xCC) writes an object at sp, whose virtual +0x30 gives the answer.
u32 compare_strings(Runtime &rt, AllegrexContext &ctx, u32 stack, u32 owner, u32 first, u32 second) {
    call(rt, ctx, 0x08A76AA0u, {stack});
    for (u32 slot = stack + 0x0Cu; slot != stack + 0x14u; slot += 4u) call(rt, ctx, 0x08A76AA0u, {slot});
    if (stack + 0x0Cu != first) call(rt, ctx, 0x08A5BAD8u, {stack + 0x0Cu, word(rt, first)});
    if (stack + 0x10u != second) call(rt, ctx, 0x08A5BAD8u, {stack + 0x10u, word(rt, second)});
    const u32 comparator = word(rt, owner + 0x2Cu);
    if (comparator == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
    call(rt, ctx, word(rt, word(rt, comparator) + 0xCCu), {comparator, stack, 2u, stack + 0x0Cu});
    const u32 answer = word(rt, stack);
    if (answer == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
    const u32 result = call(rt, ctx, word(rt, word(rt, answer) + 0x30u), {answer});
    for (u32 slot = stack + 0x14u; slot != stack + 0x0Cu;) {
        slot -= 4u;
        call(rt, ctx, 0x08A5B9ECu, {slot});
    }
    call(rt, ctx, 0x08A5B9ECu, {stack});
    return result;
}

// 0x08C28AC0: unique insert in an ordered tree. a0 = tree {+0 owner of the comparator, +4 header, +8 root, +0xC leftmost},
// a1 = the key. v0/v1 = the pair {node, inserted byte} read back from the frame.

// 0x08C67404: writes an integer to a stream buffer. a0 = a word handed to the formatters, a1 = iterator {stream, u8 failed},
// a2 = the format state (+8 width, +0xC flags, +0x6C locale), a3 = fill char, t0 = the value. The locale's cache (created
// on first use) gives the digits; the buffers are carved out of the stack below the frame. v0/v1 = the iterator.
void func_08C67404(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 iterator = ctx.gpr[5];
    const u32 format = ctx.gpr[6];
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[7])));
    const u32 value = ctx.gpr[8];
    GuestFrame frame(ctx, 0x70u);
    const u32 base = frame.at(0u);
    // the prologue's saves of s0-s7, fp and ra, which the epilogue reloads through the frame
    for (u32 slot = 0u; slot < 7u; ++slot) put(rt, base + 0x40u + 4u * slot, ctx.gpr[16u + slot]);
    put(rt, base + 0x5Cu, ctx.gpr[23]);
    put(rt, base + 0x60u, ctx.gpr[30]);
    put(rt, base + 0x64u, ctx.gpr[31]);

    const u32 stream = word(rt, iterator);
    const u32 failed = byte_at(rt, iterator + 4u);
    put(rt, base + 0x18u, self);
    put(rt, base + 0x20u, value);
    put(rt, base + 0x1Cu, fill);
    put(rt, base + 0x14u, stream);
    put(rt, base + 0x10u, failed);

    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u, failed, format, fill});
    const u32 slot = word(rt, word(rt, format + 0x6Cu) + 0x0Cu) + index * 4u;
    u32 cache = word(rt, slot);
    if (cache == 0u) {
        const u32 locale = format + 0x6Cu;
        const u32 created = call(rt, ctx, 0x08B62344u, {0x68u});
        put(rt, created, 0x08CDBAD8u);
        put(rt, created + 4u, 0u);
        put(rt, created + 8u, 0u);
        put(rt, created + 0x0Cu, 0u);
        put_byte(rt, created + 0x10u, 0u);
        put(rt, created + 0x14u, 0u);
        put(rt, created + 0x18u, 0u);
        put(rt, created + 0x1Cu, 0u);
        put(rt, created + 0x20u, 0u);
        put_byte(rt, created + 0x24u, 0u);
        put_byte(rt, created + 0x25u, 0u);
        put_byte(rt, created + 0x64u, 0u);
        call(rt, ctx, 0x08C661C4u, {created, locale});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, locale), created, index});
        cache = word(rt, slot);
    }

    const u32 flags = word(rt, format + 0x0Cu);
    const u32 number = word(rt, base + 0x20u);
    u32 stack = base - 0x30u;
    ctx.gpr[29] = stack;
    const u32 atoms = cache + 0x26u;
    const u32 length = call(rt, ctx, 0x08C5B784u, {stack + 0x14u, number, atoms, flags, 0u});
    const u32 grouped = byte_at(rt, cache + 0x10u);
    u32 text = stack - length + 0x14u;
    put(rt, base, length);

    if (grouped != 0u) {
        stack -= (length * 2u + 0x20u) & ~15u;
        ctx.gpr[29] = stack;
        const u32 separator = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(byte_at(rt, cache + 0x25u))));
        const u32 groups = word(rt, cache + 8u);
        const u32 groups_size = word(rt, cache + 0x0Cu);
        const u32 word_self = word(rt, base + 0x18u);
        const u32 output = stack + 2u;
        call(rt, ctx, 0x08C59E34u, {word_self, groups, groups_size, separator, format, output, text, base});
        text = output;
    }

    const u32 base_flags = flags & 0x4Au;
    if (base_flags == 0x40u) {
        if ((flags & 0x200u) != 0u && word(rt, base + 0x20u) != 0u) {
            const u32 count = word(rt, base);
            const u32 zero_char = byte_at(rt, atoms + 4u);
            text -= 1u;
            put_byte(rt, text, zero_char);
            put(rt, base, count + 1u);
        }
    } else if (base_flags == 8u) {
        if ((flags & 0x200u) != 0u && word(rt, base + 0x20u) != 0u) {
            const u32 x_char = byte_at(rt, atoms + ((flags >> 14) & 1u) + 2u);
            const u32 count = word(rt, base);
            put_byte(rt, text - 1u, x_char);
            text -= 2u;
            const u32 zero_char = byte_at(rt, atoms + 4u);
            put(rt, base, count + 2u);
            put_byte(rt, text, zero_char);
        }
    }

    u32 size = word(rt, base);
    const u32 width = word(rt, format + 8u);
    if (less(size, width)) {
        const u32 first = word(rt, base + 0x18u);
        const u32 pad = word(rt, base + 0x1Cu);
        stack -= (width + 0x1Eu) & ~15u;
        ctx.gpr[29] = stack;
        call(rt, ctx, 0x08C5F858u, {first, pad, width, format, stack, text, base});
        size = word(rt, base);
        text = stack;
    }

    const u32 already_failed = word(rt, base + 0x10u);
    put(rt, format + 8u, 0u);
    bool short_write = false;
    if (already_failed == 0u) {
        const u32 target = word(rt, base + 0x14u);
        ctx.gpr[9] = text;  // t1 still holds the text pointer the formatters kept
        const u32 written = call(rt, ctx, word(rt, word(rt, target) + 0x30u), {target, text, size});
        short_write = size != written;
    }
    const u32 state = short_write ? 1u : word(rt, base + 0x10u);
    put_byte(rt, base + 8u, state);
    ctx.gpr[29] = base;
    // the epilogue's reloads: the callees may have changed the registers, the frame holds the entry values
    for (u32 slot = 0u; slot < 8u; ++slot) ctx.gpr[16u + slot] = word(rt, base + 0x40u + 4u * slot);
    ctx.gpr[30] = word(rt, base + 0x60u);
    ctx.gpr[31] = word(rt, base + 0x64u);
    ctx.gpr[2] = word(rt, base + 0x14u);
    ctx.gpr[3] = word(rt, base + 8u);
}

// 0x089B14F0: a0 = self, a1 = a vector of pointers, a2 = a word for 0x089AFA10. Copies the list under a lock, flags every
// object, then walks it backwards registering a per-object callback and calling its virtual +0x164.

}  // namespace
}  // namespace new_batch_main_3583_f21
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3583_f21::name, gt::ReturnKind::kind)
NEWM(0x08C67404u, func_08C67404, DoubleWord);
