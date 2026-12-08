// Main-session batch 3577: structured C from tools.disasm for functions no route reaches (verified by formal proof).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3577_p16 {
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

// Constructor of a positioned object: copies the vectors given, sets the flags and runs the first update.
void func_08B00484(Runtime &rt, AllegrexContext &ctx) {
    Saved saved(ctx);
    const u32 stack = ctx.gpr[29];
    GuestFrame frame(ctx, 0x60u);
    const u32 self = ctx.gpr[4];
    const u32 model = ctx.gpr[5];
    const u32 direction = ctx.gpr[6];
    const u32 position = ctx.gpr[7];
    const u32 velocity = ctx.gpr[8];
    const u32 offset = ctx.gpr[9];
    const u32 flag_low = ctx.gpr[10] & 0xFFu;
    const u32 flag_high = ctx.gpr[11] & 0xFFu;
    const u32 heading = self + 0x20u;
    const u32 speed = self + 0x38u;
    ctx.gpr[12] = model;
    ctx.gpr[19] = heading;
    ctx.gpr[10] = flag_low;
    ctx.gpr[18] = offset;
    ctx.gpr[11] = flag_high;
    ctx.gpr[17] = self;
    // lwc1/swc1: the words travel as floats, as in the original (the flag bytes on the stack can alias the target).
    const auto load_float = [&rt](u32 from) { return std::bit_cast<float>(word(rt, from)); };
    const auto store_float = [&rt](u32 to, float value) { put(rt, to, std::bit_cast<u32>(value)); };
    const auto copy = [&](u32 to, u32 from) { store_float(to, load_float(from)); };
    copy(self, position);
    copy(self + 4u, position + 4u);
    const float third = load_float(position + 8u);
    const u32 flag_a = rt.memory().load8(stack);
    store_float(self + 8u, third);
    const float fourth = load_float(position + 0xCu);
    const u32 flag_b = rt.memory().load8(stack + 8u);
    store_float(self + 0xCu, fourth);
    copy(self + 0x20u, direction);
    copy(heading + 4u, direction + 4u);
    copy(heading + 8u, direction + 8u);
    if (velocity != 0u) {
        copy(self + 0x38u, velocity);
        copy(speed + 4u, velocity + 4u);
        copy(speed + 8u, velocity + 8u);
    } else {
        put(rt, self + 0x38u, 0u);
        put(rt, speed + 8u, 0u);
        put(rt, speed + 4u, 0u);
    }
    put(rt, self + 0x80u, 0u);
    put(rt, self + 0x88u, 0u);
    put(rt, self + 0x84u, 0u);
    put(rt, self + 0x8Cu, 0u);
    put(rt, self + 0x94u, 0u);
    put(rt, self + 0x90u, 0u);

    // movn a1, $zero, a3: a1 = 0 when flag_b != 0, so bit 0x80 is set when flag_b == 0.
    const u32 flags = (flag_a != 0u ? 0x20u : 0u) | flag_low | (flag_high != 0u ? 0x10u : 0u) | (flag_b == 0u ? 0x80u : 0u);
    const u32 kind = word(rt, stack + 4u);
    put(rt, self + 0xD8u, model);
    rt.memory().store16(self + 0xE2u, static_cast<std::uint16_t>(flags));
    rt.memory().store16(self + 0xECu, 0xFFFFu);
    put(rt, self + 0xD0u, 0xFFFFFFFFu);
    rt.memory().store16(self + 0xEAu, 0xFFFFu);
    rt.memory().store16(self + 0xE0u, static_cast<std::uint16_t>(kind));
    put(rt, self + 0xD4u, 0u);
    put(rt, self + 0xDCu, 0u);
    const float x = load_float(model + 0x24u);
    const float z = load_float(model + 0x2Cu);
    const float y = load_float(model + 0x28u);
    store_float(frame.at(0x14), x);
    store_float(frame.at(0x18), y);
    store_float(frame.at(0x1C), z);
    ctx.fpr[0] = y;
    ctx.fpr[1] = x;
    ctx.fpr[2] = z;
    const u32 box = frame.at(0x20);
    ctx.gpr[16] = box;
    call(rt, ctx, 0x08BAE278u, {self, frame.at(0x14), 0xFFFFFFFFu, flag_b});
    // 08BAE278 leaves a0-a3 alone (a3 is still flag_b) and returns v0 = a0, v1 = a1.
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0x14);
    ctx.gpr[6] = 0xFFFFFFFFu;
    ctx.gpr[7] = flag_b;
    const u32 low = ctx.gpr[2];
    const u32 high = ctx.gpr[3];
    put(rt, frame.at(0x30), low);
    put(rt, frame.at(0), low);
    put(rt, frame.at(0x34), high);
    put(rt, frame.at(4), high);
    ctx.gpr[4] = box;
    ctx.gpr[5] = low;
    ctx.gpr[6] = high;
    call(rt, ctx, 0x08BAC284u, {box, low, high});
    ctx.gpr[4] = heading;
    ctx.gpr[5] = box;
    call(rt, ctx, 0x08C46508u, {heading, box});
    rt.memory().store16(self + 0xE6u, 0x7FFFu);
    ctx.gpr[4] = self;
    call(rt, ctx, 0x08AFEA88u, {self});
    if (offset != 0u) {
        const float c = load_float(offset + 8u);
        const float a = load_float(offset);
        const float b = load_float(offset + 4u);
        store_float(frame.at(0x10), c);
        store_float(frame.at(8), a);
        store_float(frame.at(0xC), b);
        ctx.fpr[0] = c;
        ctx.fpr[1] = a;
        ctx.fpr[2] = b;
    } else {
        put(rt, frame.at(8), 0u);
        put(rt, frame.at(0xC), 0u);
        put(rt, frame.at(0x10), 0u);
    }
    ctx.gpr[5] = frame.at(8);
    call(rt, ctx, 0x08AFEB98u, {self, frame.at(8)});
    ctx.gpr[4] = self + 0xB0u;
    call(rt, ctx, 0x08B055ECu, {self + 0xB0u});
    ctx.gpr[4] = self;
    call(rt, ctx, 0x08AFFCF4u, {self});
}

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
} // namespace new_batch_main_3577_p16
} // namespace gt::game

#define NEW3577(address, name) GT_DECOMP(address, gt::game::new_batch_main_3577_p16::name, gt::ReturnKind::Word)
NEW3577(0x08B00484u, func_08B00484);
