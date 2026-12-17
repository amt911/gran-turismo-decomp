// New batch main 3572 (draft only, verified by formal proof): structured C from `tools.disasm`; delay slots run before
// their call or branch, v0 / v1 / f0 are left as the asm leaves them, frame offsets are the original's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3572_s4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The data pointer of an empty string rep: such a string owns nothing.
constexpr u32 kEmptyString = 0x08D74FD0u;

// Sets a0.. like the original before its jal; v0 / v1 / f0 are then the callee's. Returns v0.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) ctx.gpr[reg++] = argument;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Drops one reference of the string whose data pointer is at `holder`; `scratch` is the allocator byte on the frame.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 scratch) {
    const u32 data = word(rt, holder);
    const u32 rep = data - 0x0Cu;
    if (rep == kEmptyString) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// Destructor: sets the two vtables, destroys the members and three strings, then the base.

// Picks the largest positive of `count` floats, notifies a change of the best index, then drives the object's three
// virtuals with it.
// mul.s with the asm's operand order: a NaN operand comes back quieted, fs first (as the host's mulss does).
float mul_fs_first(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u);
    return a * b;
}

void func_089128E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    const s32 count = static_cast<std::int8_t>(ctx.gpr[7]);
    const u32 table = ctx.gpr[8];
    const float scale = ctx.fpr[12];
    ctx.gpr[7] = static_cast<u32>(count);
    u32 object;
    u32 best = 0u;
    float largest = 0.0f;
    u32 tail_target;
    float tail_f12 = scale;
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[4] = owner;
        if (count > 0) {
            for (s32 index = 0; index < count; ++index) {
                const float value = float_at(rt, self + 4u + static_cast<u32>(index) * 4u);
                if (largest < value) {
                    largest = value;
                    best = static_cast<u32>(index);
                }
            }
            ctx.gpr[2] = self + static_cast<u32>(count) * 4u;
            ctx.gpr[3] = static_cast<u32>(count);
            ctx.fpr[0] = 0.0f;
            if (0.0f < largest) {
                const u32 current = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(self))));
                ctx.gpr[2] = best << 2;
                if (current != best) {
                    ctx.gpr[2] = (best << 2) + table;
                    rt.memory().store8(self, static_cast<std::uint8_t>(best));
                    ctx.gpr[5] = owner;
                    ctx.gpr[6] = holder;
                    ctx.gpr[7] = static_cast<u32>(count);
                    const GuestResult init = call_guest(rt, ctx, 0x08911F48u,
                                                        {owner, holder, word(rt, (best << 2) + table), static_cast<u32>(count)},
                                                        {scale});
                    ctx.gpr[2] = init.v0;
                    ctx.gpr[3] = init.v1;
                    ctx.fpr[0] = init.f0;
                }
            }
        }
        object = word(rt, holder);
        ctx.fpr[12] = largest;
        if (object == 0u) return;

        const u32 first_table = word(rt, object);
        const u32 first = word(rt, first_table + 0x48u);
        ctx.gpr[2] = first_table;
        ctx.gpr[3] = first;
        ctx.gpr[4] = object;
        const GuestResult one = call_guest(rt, ctx, first, {object}, {largest});
        ctx.gpr[2] = one.v0;
        ctx.gpr[3] = one.v1;
        ctx.fpr[0] = one.f0;

        const float scaled = mul_fs_first(float_at(rt, (best << 2) + self + 0x18u), scale);
        const u32 second_table = word(rt, object);
        const u32 second = word(rt, second_table + 0x44u);
        ctx.gpr[2] = second;
        ctx.gpr[3] = second_table;
        ctx.gpr[4] = object;
        ctx.fpr[12] = scaled;
        tail_f12 = scaled;
        const GuestResult two = call_guest(rt, ctx, second, {object}, {scaled});
        ctx.gpr[2] = two.v0;
        ctx.gpr[3] = two.v1;
        ctx.fpr[0] = two.f0;

        const u32 third_table = word(rt, object);
        ctx.gpr[3] = third_table;
        ctx.gpr[4] = object;
        tail_target = word(rt, third_table + 0x50u);
        ctx.gpr[25] = tail_target;
    }
    ctx.fpr[12] = tail_f12;
    { const GuestResult t = call_guest(rt, ctx, tail_target, {object}, {tail_f12}); ctx.gpr[2]=t.v0; ctx.gpr[3]=t.v1; ctx.fpr[0]=t.f0; }
}

// Whether `point` lies, on all three axes, inside the box `centre` +- `extent` after moving it into the object's frame.

// Builds a 0x18-byte node holding a copy of the name and of the word array of a temporary, links it into the list at
// self+list_offset and notifies it. The two functions below differ only in that offset.
void append_node(Runtime &rt, AllegrexContext &ctx, u32 list_offset) {
    const u32 self = ctx.gpr[4];
    const u32 extra = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(4u);
    const u32 begin = frame.at(8u);
    const u32 end = frame.at(0x0Cu);
    const u32 capacity = frame.at(0x10u);
    const u32 list = self + list_offset;

    call_set(rt, ctx, 0x08A696E4u, {name});
    put(rt, begin, 0u);
    put(rt, end, 0u);
    put(rt, capacity, 0u);
    const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 vector = node + 0x0Cu;
    ctx.gpr[2] = node + 8u;
    if (node + 8u != 0u) {
        call_set(rt, ctx, 0x08A6972Cu, {node + 8u, name});
        const u32 limit = word(rt, end);
        const u32 first = word(rt, begin);
        put(rt, vector + 4u, 0u);
        const u32 bytes = (limit - first) & ~3u;
        put(rt, node + 0x0Cu, 0u);
        put(rt, vector + 8u, 0u);
        ctx.gpr[2] = first;
        const u32 storage = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        put(rt, node + 0x0Cu, storage);
        put(rt, vector + 4u, storage);
        const u32 from = word(rt, begin);
        const u32 to = word(rt, end);
        put(rt, vector + 8u, storage + bytes);
        const u32 copied = call_set(rt, ctx, 0x08C2AA50u, {from, to, storage, frame.at(1u)});
        put(rt, vector + 4u, copied);
    }
    call_set(rt, ctx, 0x08B5C078u, {node, list});
    const u32 to = word(rt, end);
    const u32 from = word(rt, begin);
    call_set(rt, ctx, 0x08C2AA40u, {from, to, frame.at(0u)});
    const u32 data = word(rt, begin);
    const u32 size = static_cast<u32>(static_cast<s32>(word(rt, capacity) - data) >> 2) << 2;
    ctx.gpr[2] = data;
    ctx.gpr[4] = data;
    ctx.gpr[5] = size;
    ctx.gpr[6] = 4u;
    if (data != 0u) call_set(rt, ctx, 0x08A5BC54u, {data, size, 4u});
    call_set(rt, ctx, 0x08A69D68u, {name});
    call_set(rt, ctx, 0x08A6A23Cu, {word(rt, list + 4u) + 8u, extra});
}



// Looks a name up and, if it is registered, hands the found object to `self`; v0 = whether one was handed over.

// Replaces the child at self+0x24 with its successor, after registering a new entry and notifying the child.

// Projects `position` with the matrix of entry `index` into the 0..1 screen square at `out`; v0 = 0 when behind.

// Formats a message from the object's two strings and a counter, reloads the resource at self+0x150 and passes it on.

} // namespace
} // namespace new_batch_main_3572_s4
} // namespace gt::game

#define NEW3572(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3572_s4::name, gt::ReturnKind::kind)
NEW3572(0x089128E8u, func_089128E8, Word);
