// Main-session batch 3577: structured C from tools.disasm for functions no route reaches (verified by formal proof).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3577_p45 {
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
void func_088809E8(Runtime &rt, AllegrexContext &ctx) {
    u32 tail = 0u;
    u32 last = 0u;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = self;
        for (u32 offset = 4u; offset <= 8u; offset += 4u) {
            const u32 owned = word(rt, self + offset);
            if (owned == 0u) continue;
            ctx.gpr[3] = word(rt, owned);
            call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 0x2Cu), {owned});
            put(rt, self + offset, 0u);
        }
        call(rt, ctx, 0x08880874u, {self});
        u32 block = word(rt, self + 0x34u);
        ctx.gpr[17] = block;
        ctx.gpr[3] = block + 4u;
        if (block != 0u) release(rt, ctx, block);
        block = word(rt, self + 0x18u);
        ctx.gpr[17] = block;
        ctx.gpr[2] = 0x08CBF368u;
        put(rt, self + 0x20u, 0x08CBF368u);
        ctx.gpr[16] = self + 0xCu;
        if (block != 0u) release(rt, ctx, block);
        block = word(rt, self + 0x10u);
        ctx.gpr[16] = block;
        ctx.gpr[3] = block + 4u;
        if (block != 0u) {
            const u32 strong = word(rt, block + 4u);
            put(rt, block + 4u, strong - 1u);
            ctx.gpr[2] = 1u;
            if (strong == 1u) {
                ctx.gpr[3] = word(rt, block);
                call_indirect(rt, ctx, word(rt, ctx.gpr[3] + 8u), {block});
                const u32 weak = word(rt, block + 8u);
                put(rt, block + 8u, weak - 1u);
                ctx.gpr[3] = block + 8u;
                ctx.gpr[2] = 1u;
                if (weak == 1u) {
                    const u32 table = word(rt, block);
                    ctx.gpr[2] = table;
                    tail = word(rt, table + 0xCu);
                    ctx.gpr[25] = tail;
                    last = block;
                }
            }
        }
    }
    if (last != 0u) tail_call(ctx, tail, {last});
}

// Receives a message into a local packet and forwards it, either to the registered handler or to the eight slots.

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
} // namespace new_batch_main_3577_p45
} // namespace gt::game

#define NEW3577(address, name) GT_DECOMP(address, gt::game::new_batch_main_3577_p45::name, gt::ReturnKind::Word)
NEW3577(0x088809E8u, func_088809E8);
