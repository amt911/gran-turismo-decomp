// Main-session batch 3576: functions no route reaches, drafted from tools.disasm for formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3576_p13 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0, v1 and f0 in the context as the callee returned them.
GuestResult run(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The callee-saved registers these functions use: s0-s5 and f20-f22.
struct Saved {
    AllegrexContext &ctx;
    u32 s[6];
    float f[3];
    explicit Saved(AllegrexContext &c)
        : ctx(c), s{c.gpr[16], c.gpr[17], c.gpr[18], c.gpr[19], c.gpr[20], c.gpr[21]},
          f{c.fpr[20], c.fpr[21], c.fpr[22]} {}
    ~Saved() {
        for (int i = 0; i < 6; ++i) ctx.gpr[16 + i] = s[i];
        for (int i = 0; i < 3; ++i) ctx.fpr[20 + i] = f[i];
    }
};


// The null check the smart-pointer dereferences share: the assert is called and the read goes on.
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 message) {
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) run(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}


// The pair (low, high) turned into a double: converted directly when the compare says it is positive, else halved
// (keeping the low bit), converted and added to itself.
GuestResult to_double(Runtime &rt, AllegrexContext &ctx, u32 low, u32 high, u32 zero_low, u32 zero_high) {
    const u32 order = run(rt, ctx, 0x08B6EE4Cu, {low, high, zero_low, zero_high}).v0;
    if (static_cast<s32>(order) > 0) return run(rt, ctx, 0x08B6EE80u, {low, high});
    const u32 carry = high << 31;
    ctx.gpr[6] = carry;
    const u32 half_low = (low & 1u) | (carry | (low >> 1));
    const u32 half_high = high >> 1;
    const GuestResult half = run(rt, ctx, 0x08B6EE80u, {half_low, half_high});
    return run(rt, ctx, 0x08B71328u, {half.v0, half.v1, half.v0, half.v1});
}



void copy_pair(Runtime &rt, u32 to, u32 from) {
    rt.memory().store8(to, rt.memory().load8(from));
    rt.memory().store8(to + 1u, rt.memory().load8(from + 1u));
}

// Insert of one two-byte element into a vector {begin, end, capacity end}.
void func_08B8D1C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 element = ctx.gpr[6];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = position;
    ctx.gpr[17] = element;
    u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    ctx.gpr[2] = capacity;
    ctx.gpr[16] = self;
    if (end != capacity) {
        ctx.gpr[3] = end - 2u;
        if (end != 0u) {
            const std::uint8_t first = rt.memory().load8(end - 2u);
            ctx.gpr[2] = first;
            rt.memory().store8(end, first);
            const std::uint8_t next = rt.memory().load8(end - 1u);
            ctx.gpr[3] = next;
            rt.memory().store8(end + 1u, next);
            end = word(rt, self + 4u);
        }
        u32 to = end - 2u;
        ctx.gpr[2] = to - position;
        put(rt, self + 4u, end + 2u);
        const s32 moves = static_cast<s32>(to - position) >> 1;
        u32 from = to;
        const std::uint8_t low = rt.memory().load8(element);
        const std::uint8_t high = rt.memory().load8(element + 1u);
        if (moves > 0) {
            u32 done = 0u;
            while (true) {
                from -= 2u;
                const std::uint8_t first = rt.memory().load8(from);
                ctx.gpr[3] = first;
                ++done;
                rt.memory().store8(to, first);
                const std::uint8_t next = rt.memory().load8(from + 1u);
                ctx.gpr[2] = next;
                rt.memory().store8(to + 1u, next);
                if (static_cast<u32>(moves) == done) break;
                to -= 2u;
            }
        }
        rt.memory().store8(position, low);
        rt.memory().store8(position + 1u, high);
        return;
    }
    const u32 begin = word(rt, self);
    u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 1);
    ctx.gpr[2] = 0x7FFFFFFFu;
    ctx.gpr[3] = size;
    if (size == 0x7FFFFFFFu) size = run(rt, ctx, 0x08B5ADDCu, {0x08C9BA58u}).v1;
    u32 bytes = 2u;
    bool allocate = true;
    if (size != 0u) {
        const u32 grown = size << 1;
        if (grown < size) {
            bytes = 0xFFFFFFFEu;
        } else if (grown == 0u) {
            bytes = 0u;
            allocate = false;
        } else {
            bytes = grown << 1;
        }
        ctx.gpr[2] = grown < size ? 1u : 0u;
    }
    ctx.gpr[20] = bytes;
    u32 storage = 0u;
    ctx.gpr[19] = 0u;
    u32 old_begin = begin;
    if (allocate) {
        storage = run(rt, ctx, 0x08B35DA0u, {bytes}).v0;
        old_begin = word(rt, self);
        ctx.gpr[19] = storage;
    }
    u32 slot = run(rt, ctx, 0x08B8CFA8u, {old_begin, position, storage, frame.at(2u)}).v0;
    if (slot != 0u) copy_pair(rt, slot, element);
    const u32 old_end = word(rt, self + 4u);
    slot += 2u;
    const u32 new_end = run(rt, ctx, 0x08B8CFA8u, {position, old_end, slot, frame.at(1u)}).v0;
    const u32 destroy_begin = word(rt, self);
    const u32 destroy_end = word(rt, self + 4u);
    ctx.gpr[17] = new_end;
    run(rt, ctx, 0x08B8CF98u, {destroy_begin, destroy_end, frame.at(0u)});
    const u32 released = word(rt, self);
    if (released != 0u) run(rt, ctx, 0x08B35254u, {released});
    const u32 new_capacity = storage + bytes;
    ctx.gpr[2] = new_capacity;
    put(rt, self + 8u, new_capacity);
    put(rt, self + 4u, new_end);
    put(rt, self, storage);
}

void func_088F0B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[19] = self;
    put(rt, self, 0x08CC3A50u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 0x20u, 0u);
    ctx.gpr[2] = 0xFFFFFFFEu;
    ctx.gpr[3] = self + 4u;
    run(rt, ctx, 0x088AFAF0u, {self + 0xBCu});
    rt.memory().store8(self + 0xC8u, 8u);
    ctx.gpr[18] = 1u;
    ctx.gpr[20] = self + 0xCCu;
    put(rt, self + 0xC4u, 0u);
    rt.memory().store8(self + 0xCBu, 0u);
    const u32 holder = run(rt, ctx, 0x08B62344u, {0x10u}).v0;
    put(rt, holder, 0u);
    ctx.gpr[16] = holder;
    put(rt, holder + 4u, 1u);
    const u32 first = run(rt, ctx, 0x08B6461Cu, {0x54u}).v0;
    ctx.gpr[17] = first;
    run(rt, ctx, 0x088F1310u, {first});
    put(rt, holder, first);
    put(rt, holder + 0xCu, 1u);
    put(rt, holder + 8u, 0u);
    const u32 second = run(rt, ctx, 0x08B6461Cu, {8u}).v0;
    ctx.gpr[17] = second;
    run(rt, ctx, 0x088F0EF4u, {second});
    put(rt, holder + 8u, second);
    constexpr u32 kGuard = 0x08D75FF8u;
    constexpr u32 kSingleton = 0x08D76000u;
    put(rt, self + 0xCCu, holder);
    const std::int8_t built = static_cast<std::int8_t>(rt.memory().load8(kGuard));
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(built));
    ctx.gpr[3] = 0x08D7C500u;
    ctx.gpr[17] = kGuard;
    if (built == 0 && run(rt, ctx, 0x08B6441Cu, {kGuard}).v0 != 0u) {
        ctx.gpr[3] = 0x08D7C500u;
        ctx.gpr[18] = kSingleton;
        ctx.gpr[2] = 0x08CC3B00u;
        put(rt, kSingleton, 0x08CC3B00u);
        run(rt, ctx, 0x08B64494u, {kGuard});
    }
    ctx.gpr[18] = kSingleton;
    ctx.gpr[16] = 1u;
    put(rt, self + 0xD0u, kSingleton);
    ctx.gpr[17] = self + 0xDCu;
    put(rt, self + 0xD8u, 1u);
    put(rt, self + 0xD4u, 0u);
    const u32 byte_buffer = run(rt, ctx, 0x08B6461Cu, {1u}).v0;
    put(rt, self + 0xD4u, byte_buffer);
    put(rt, self + 0xDCu, 0u);
    put(rt, self + 0xE0u, 1u);
    const u32 buffer = run(rt, ctx, 0x08B6461Cu, {2u}).v0;
    put(rt, self + 0xE8u, 0u);
    rt.memory().store8(self + 0xC9u, 0u);
    rt.memory().store8(self + 0xCAu, 0u);
    const u32 length = word(rt, self + 0xE0u);
    put(rt, self + 0xDCu, buffer);
    const u32 buffer_end = buffer + (length << 1);
    ctx.gpr[2] = 0xFFFFFFFFu;
    put(rt, frame.at(0u), 0xFFFFFFFFu);
    run(rt, ctx, 0x08BB8760u, {buffer, buffer_end, frame.at(0u)});
    const u32 filled = word(rt, self + 0xDCu);
    ctx.gpr[2] = filled;
    put(rt, self + 0xE4u, filled);
}

}  // namespace
}  // namespace new_batch_main_3576_p13
}  // namespace gt::game

#define NEW3576(address, name) GT_DECOMP(address, gt::game::new_batch_main_3576_p13::name, gt::ReturnKind::Word)
NEW3576(0x08B8D1C8u, func_08B8D1C8);
NEW3576(0x088F0B90u, func_088F0B90);
