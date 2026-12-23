// Main-session batch 3577: structured C from tools.disasm for functions no route reaches (verified by formal proof).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3577_p48 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct call: v0, v1 and f0 are the callee's afterwards.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The callee-saved registers s0-s7 and s8, restored on the way out.
struct Saved {
    AllegrexContext &ctx;
    u32 s[8];
    u32 s8;
    explicit Saved(AllegrexContext &c) : ctx(c), s8(c.gpr[30]) {
        for (int i = 0; i < 8; ++i) s[i] = c.gpr[16 + i];
    }
    ~Saved() {
        for (int i = 0; i < 8; ++i) ctx.gpr[16 + i] = s[i];
        ctx.gpr[30] = s8;
    }
};

u32 words_between(u32 end, u32 begin) { return static_cast<u32>(static_cast<s32>(end - begin) >> 2); }

// The common end of the two table builders: hand the temporary buffer over to the member at +0x100 and free what is left.
void commit_table(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 member) {
    if (member != frame.at(4)) call(rt, ctx, 0x08C12E58u, {member, frame.at(4)});
    call(rt, ctx, 0x08C12060u, {word(rt, frame.at(4)), word(rt, frame.at(8)), frame.at(0)});
    const u32 buffer = word(rt, frame.at(4));
    if (buffer != 0u) call(rt, ctx, 0x08B35254u, {buffer});
}

// Inserts a column (index a1) into the table of 16-byte cells.

// Inserts a row (index a1) into the same table.

// Drops one reference of the shared block at `block` (strong count at +4, weak count at +8), as __shared_count does.
void release(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 strong = word(rt, block + 4u);
    put(rt, block + 4u, strong - 1u);
    ctx.gpr[3] = block + 4u;
    ctx.gpr[2] = 1u;
    if (strong != 1u) return;
    ctx.gpr[3] = word(rt, block);
    call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 8u), {block});
    const u32 weak = word(rt, block + 8u);
    put(rt, block + 8u, weak - 1u);
    ctx.gpr[3] = block + 8u;
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    ctx.gpr[3] = word(rt, block);
    call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 0xCu), {block});
}

// Destructor: two owned objects, three shared blocks; the last block's disposal is a tail call.

// Receives a message into a local packet and forwards it, either to the registered handler or to the eight slots.
void func_08B46AA0(Runtime &rt, AllegrexContext &ctx) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x80u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 address = frame.at(2);
    ctx.gpr[22] = address;
    ctx.gpr[20] = self;
    ctx.gpr[17] = source;
    call(rt, ctx, 0x08B3FA98u, {address, source});
    const u32 socket = word(rt, source);
    ctx.gpr[16] = socket;
    const u32 raw = call(rt, ctx, 0x08B3F8A0u, {address});
    const u32 received = call(rt, ctx, 0x08C7AE38u, {socket, raw, frame.at(0), 0u, 1u});
    ctx.gpr[18] = received;
    if (static_cast<s32>(received) < 0) return;

    if (word(rt, self + 0x18u) != 0u) {
        const u32 packet_name = frame.at(0x1C);
        const u32 name = frame.at(0x32);
        ctx.gpr[16] = packet_name;
        ctx.gpr[17] = name;
        call(rt, ctx, 0x08B3FA98u, {packet_name});
        call(rt, ctx, 0x08B3FA98u, {name});
        put(rt, frame.at(0x18), 0u);
        ctx.gpr[21] = self + 0x70u;
        call(rt, ctx, 0x08B3F838u, {packet_name});
        call(rt, ctx, 0x08B3F838u, {name});
        rt.memory().store8(frame.at(0x48), 0u);
        const u32 packet = frame.at(0x18);
        ctx.gpr[16] = packet;
        rt.memory().store8(frame.at(0x49), 0u);
        rt.memory().store8(frame.at(0x4A), 0u);
        put(rt, frame.at(0x4C), 0u);
        put(rt, frame.at(0x50), 0u);
        put(rt, frame.at(0x54), 0u);
        put(rt, frame.at(0x58), 0u);
        put(rt, frame.at(0x18), received);
        call(rt, ctx, 0x08B3F8C0u, {packet_name, self + 0x70u});
        call(rt, ctx, 0x08B3F7CCu, {name, address});
        call(rt, ctx, 0x08B3FA3Cu, {name, rt.memory().load16(frame.at(0))});
        const u32 handler = word(rt, self + 0x18u);
        const u32 cookie = word(rt, self + 0x1Cu);
        rt.memory().store8(frame.at(0x4A), 0u);
        if (call_indirect(rt, ctx, handler, {packet, cookie}) == 0u) {
            ctx.gpr[3] = word(rt, self);
            call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 0xACu), {self, packet});
            return;
        }
    } else {
        ctx.gpr[21] = self + 0x70u;
    }

    const u32 table = word(rt, self);
    u32 slot = self + 0x489Cu;
    u32 count = 0u;
    ctx.gpr[17] = slot;
    ctx.gpr[19] = count;
    ctx.gpr[3] = table;
    const u32 entry = call_indirect(rt, ctx, word(rt, table + 0xA0u), {self, 0x2400u});
    put(rt, entry, received);
    const u32 entry_name = entry + 0x1Au;
    ctx.gpr[18] = entry_name;
    ctx.gpr[16] = entry;
    call(rt, ctx, 0x08B3F8C0u, {entry + 4u, self + 0x70u});
    call(rt, ctx, 0x08B3F7CCu, {entry_name, address});
    const u32 port = rt.memory().load16(frame.at(0));
    ctx.gpr[21] = 8u;
    call(rt, ctx, 0x08B3FA3Cu, {entry_name, port});
    rt.memory().store8(entry + 0x30u, 1u);
    rt.memory().store8(entry + 0x32u, 0u);
    call(rt, ctx, 0x08B46904u, {self, entry});
    do {
        const u32 matched = call(rt, ctx, 0x08B3F964u, {slot, entry_name});
        ++count;
        const u32 current = slot;
        slot += 0x16u;
        ctx.gpr[19] = count;
        ctx.gpr[17] = slot;
        if (matched != 0u) call(rt, ctx, 0x08B3F838u, {current});
    } while (count != 8u);
}

// Constructor of a positioned object: copies the vectors given, sets the flags and runs the first update.

// Copies `count` bytes in 16-byte chunks (by halfwords in 8-byte chunks when either side is not word aligned).
void copy_chunks(Runtime &rt, u32 &to, u32 &from, u32 count) {
    const u32 end = from + count;
    if (((from | to) & 3u) != 0u) {
        do {
            std::uint16_t h[4];
            for (u32 i = 0; i < 4u; ++i) h[i] = rt.memory().load16(from + i * 2u);
            for (u32 i = 0; i < 4u; ++i) rt.memory().store16(to + i * 2u, h[i]);
            from += 8u;
            to += 8u;
        } while (from != end);
    } else {
        do {
            u32 w[4];
            for (u32 i = 0; i < 4u; ++i) w[i] = word(rt, from + i * 4u);
            for (u32 i = 0; i < 4u; ++i) put(rt, to + i * 4u, w[i]);
            from += 16u;
            to += 16u;
        } while (from != end);
    }
}

// Constructor: allocates the 0x118-byte record, fills it from the source's and attaches the shared static object.

} // namespace
} // namespace new_batch_main_3577_p48
} // namespace gt::game

#define NEW3577(address, name) GT_DECOMP(address, gt::game::new_batch_main_3577_p48::name, gt::ReturnKind::Word)
NEW3577(0x08B46AA0u, func_08B46AA0);
