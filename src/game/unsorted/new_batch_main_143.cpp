// New batch main 143 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools.disasm` as structured C; a draft batch, not yet verified by the
// differential gate. The functions are large float / container routines; each is commented with what it does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <vector>

namespace gt::game {
namespace new_batch_main_143 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call with float arguments (f12...); returns the callee's f0.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
float bits(u32 value) { return std::bit_cast<float>(value); }
// The FPU's int-to-float of an unsigned byte read from memory.
// i * 280: the original builds it as (i * 40) * 8 - i * 40 with i * 40 = (i << 3) + (i << 5).
u32 stride_280(u32 i) {
    const u32 times_40 = (i << 3) + (i << 5);
    return (times_40 << 3) - times_40;
}
float byte_float(Runtime &rt, u32 a) { return static_cast<float>(static_cast<s32>(byte_at(rt, a))); }

constexpr u32 kEmptyRep = 0x08D74FD0u; // the shared empty string representation (refcounted strings: rep = data - 0xC)


// A function-local static float: when the guard byte is clear and 0x08B6441C (guard acquire) says to initialise, the
// value is stored and 0x08B64494 (guard release) called.
void init_static_float(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 value_address, u32 value_bits) {
    if (signed_byte(rt, guard) != 0) return;
    if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, value_address, value_bits);
    call(rt, ctx, 0x08B64494u, {guard});
}

// Shared-pointer control blocks (the original's ll / sc loops, single thread): the use count is at +4, the weak count at +8,
// the virtual at +8 disposes the object and the one at +0xC destroys the block.
void add_reference(Runtime &rt, u32 control) {
    if (control != 0u) put(rt, control + 4u, word(rt, control + 4u) + 1u);
}
// Drops one use of a non-null control block; v0 ends as the original leaves it (1 after each counter update, else the callee's).
void release_reference(Runtime &rt, AllegrexContext &ctx, u32 control) {
    const u32 uses = word(rt, control + 4u);
    put(rt, control + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}
// *slot = control, taking a use of the new block and dropping one of the old (nothing when they are the same block).
void assign_reference(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 control) {
    if (word(rt, slot) == control) return;
    add_reference(rt, control);
    const u32 old = word(rt, slot);
    if (old != 0u) release_reference(rt, ctx, old);
    put(rt, slot, control);
}

constexpr u32 kMaxRecords = (0x0FFFu << 16) | 0xFFFFu; // the vector's max_size in 16-byte records

// 0x088AF3C8 (a0 = set, a1 = value): over the set's records (stride 0x440 at +0x10, count at +4, an index table at +8) it finds
// the highest word at +0x3F8 and collects the indices whose entry exists and whose +0x3F8 word equals a1; two rounds of
// pairwise contact tests and per-record updates follow, picking the closest hit each round (the float at +0x3C8); returns
// 1 when a1 < the highest word.
void func_088AF3C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 threshold = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x80u);
    const s32 count = static_cast<s32>(word(rt, self + 4u));
    s32 highest = -1;
    GuestFrame list_block(ctx, (static_cast<u32>(count) * 4u + 0x1Eu) & ~15u);  // where the original keeps `list`; the callees' frames go below
    std::vector<u32> list;
    auto record = [&](u32 index) { return word(rt, self + 0x10u) + index * 0x440u; };
    if (count > 0) {
        s32 limit = count;
        u32 offset = 0;
        for (s32 index = 0; index < limit; ++index) {
            const s32 value = static_cast<s32>(word(rt, word(rt, self + 0x10u) + offset + 0x3F8u));
            if (highest < value) highest = value;
            offset += 0x440u;
            const u32 entry = word(rt, word(rt, self + 8u) + static_cast<u32>(index) * 4u);
            if (entry != 0u && threshold == value) {
                list.push_back(static_cast<u32>(index));
                limit = static_cast<s32>(word(rt, self + 4u));
            }
        }
    }
    const u32 listed = static_cast<u32>(list.size());
    if (listed == 0u) {
        ctx.gpr[2] = threshold < highest ? 1u : 0u;
        return;
    }
    for (u32 i = 0; i < listed; ++i) {
        const u32 index = list[i];
        call(rt, ctx, 0x088ABCA8u, {record(index), word(rt, self + 0xCu) + index * 0x40u});
    }
    for (u32 round = 0; round != 2u; ++round) {
        if (byte_at(rt, self + 0x20u) != 0u) {
            // Contact pairs among the listed records, both orders.
            for (u32 i = 0; i + 1u < listed; ++i) {
                const u32 first = record(list[i]);
                for (u32 j = i + 1u; j < listed; ++j) {
                    const u32 second = word(rt, self + 0x10u) + list[j] * 0x440u;
                    if (byte_at(rt, first + 0x43Eu) != 0u && byte_at(rt, second + 0x43Eu) != 0u) {
                        call(rt, ctx, 0x088AC6DCu, {first, second});
                        call(rt, ctx, 0x088AC6DCu, {second, word(rt, self + 0x10u) + list[i] * 0x440u});
                    }
                }
            }
        }
        for (u32 i = 0; i < listed; ++i) {
            const u32 index = list[i];
            call(rt, ctx, 0x088ACD24u, {word(rt, self + 0x10u) + index * 0x440u});
            call(rt, ctx, 0x088AD9E0u, {index * 0x440u + word(rt, self + 0x10u)});
            call(rt, ctx, 0x088AC8F0u, {index * 0x440u + word(rt, self + 0x10u)});
        }
        // Scan the listed records for the first / closest one that passes 0x088AB884.
        float best = bits(0x40000000u);
        bool found = false;
        s32 best_index = -1;
        s32 partner = -1;
        for (u32 i = 0; i < listed; ++i) {
            const u32 index = list[i];
            const u32 shape = word(rt, self + 0xCu) + index * 0x40u;
            const u32 rec = word(rt, self + 0x10u) + index * 0x440u;
            const u32 hit = call(rt, ctx, 0x088AB884u, {rec, word(rt, self + 0x14u), word(rt, shape + 0x30u), word(rt, shape + 0x34u)});
            if (hit != 0u) {
                const float distance = float_at(rt, rec + 0x3C8u);
                if (distance < best) {
                    best = distance;
                    best_index = static_cast<s32>(index);
                    found = true;
                }
            }
        }
        if (byte_at(rt, self + 0x20u) != 0u) {
            for (u32 i = 0; i < listed; ++i) {
                const u32 outer = list[i];
                const u32 rec_outer = record(outer);
                if (byte_at(rt, rec_outer + 0x43Eu) == 0u) continue;
                for (u32 j = 0; j != listed; ++j) {
                    if (i == j) continue;
                    const u32 other = list[j];
                    const u32 rec_other = record(other);
                    if (byte_at(rt, rec_other + 0x43Eu) == 0u) continue;
                    if (call(rt, ctx, 0x088ADD60u, {rec_outer, rec_other}) == 0u) continue;
                    const float distance = float_at(rt, rec_outer + 0x3C8u);
                    if (best <= distance) continue;
                    best = distance;
                    partner = static_cast<s32>(other);
                    best_index = static_cast<s32>(outer);
                    found = true;
                }
            }
        }
        if (!found) break;
        if (best_index >= 0) {
            for (u32 i = 0; i < listed; ++i)
                call_float(rt, ctx, 0x088AC5ACu, {word(rt, self + 0x10u) + list[i] * 0x440u}, {best});
            const u32 rec = record(static_cast<u32>(best_index));
            u32 mode = 1u;
            if (partner < 0) {
                if (byte_at(rt, rec + 0x43Au) != 0u) {
                    best = call_float(rt, ctx, 0x088AE77Cu, {rec}, {});
                    mode = 0u;
                } else if (byte_at(rt, rec + 0x43Bu) == 0u) {
                    best = 0.0f;
                    mode = 0u;
                } else {
                    best = call_float(rt, ctx, 0x088AECC8u, {rec}, {});
                    mode = 0u;
                }
                partner = -1;
            } else {
                best = call_float(rt, ctx, 0x088AE41Cu, {rec, word(rt, self + 0x10u) + static_cast<u32>(partner) * 0x440u}, {});
            }
            const u32 rec_a = word(rt, rec + 0x3FCu);
            if (rec_a != 0u) call_float(rt, ctx, 0x0893B824u, {rec_a, mode, 0u}, {best});
            if (partner >= 0) {
                const u32 rec_b = word(rt, record(static_cast<u32>(partner)) + 0x3FCu);
                if (rec_b != 0u) call_float(rt, ctx, 0x0893B824u, {rec_b, mode, 0u}, {best});
            }
            const u32 callback = word(rt, self + 0x18u);
            if (callback != 0u)
                call_float(rt, ctx, callback, {static_cast<u32>(best_index), static_cast<u32>(partner), word(rt, self + 0x1Cu)}, {best});
        }
    }
    for (u32 i = 0; i < listed; ++i) {
        const u32 index = list[i];
        const u32 shape = word(rt, self + 0xCu) + index * 0x40u;
        call(rt, ctx, 0x088AB6C4u, {word(rt, self + 0x10u) + index * 0x440u, word(rt, self + 0x14u), word(rt, shape + 0x30u), word(rt, shape + 0x34u)});
        call(rt, ctx, 0x088AC10Cu, {index * 0x440u + word(rt, self + 0x10u), word(rt, self + 0xCu) + index * 0x40u});
    }
    ctx.gpr[2] = threshold < highest ? 1u : 0u;
}

} // namespace
} // namespace new_batch_main_143
} // namespace gt::game

#define NEW143(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_143::name, gt::ReturnKind::kind)
NEW143(0x088AF3C8u, func_088AF3C8, Word);
