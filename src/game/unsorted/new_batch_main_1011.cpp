// New batch (main session 1011): functions an earlier draft mismatched or that two drafts skipped, written as structured C
// from `tools.disasm` (no recompiler output was read). Each body keeps the original's order of calls and stores (a store in
// a `jal`'s delay slot happens before the call and the callee may read it), leaves v0 as the original leaves it on every
// exit path and passes every argument register the callee reads. No names: none of these has evidence.
//
// 0x08900A38 continues the constructor body of 0x089006DC (byte-identical words, batch 27): the earlier draft dropped the
// 0x08BA1BA8(object + 0x10) call the original makes after the 0x08BA1E24(object + 0x28) one, which is why a global
// allocation count came out one lower (gate: 0x08D75AC0 05 -> 04).
// 0x08BA82A8 and 0x08BA996C are one body (identical words) whose eight callees and assert string differ.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1011 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set the way the original sets them before its `jal` (a0-a3, t0-t3 in order);
// v0 holds the callee's result afterwards, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, address, arguments);
    return ctx.gpr[2];
}
// A virtual call as the compiler wrote it: `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 sra(u32 value, unsigned bits) { return static_cast<u32>(signed_of(value) >> bits); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The `ll/sc` increment of a shared object's use count (single-threaded here): v1 = the address, v0 = 1 (the successful sc).
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// One use of a shared object is released: its count (+4) goes down; when that was the last one virtual slot 8 runs, then
// the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 old = word(rt, object + 4u);
    put(rt, object + 4u, old - 1u);
    if (old != 1u) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    const u32 weak = word(rt, object + 8u);
    put(rt, object + 8u, weak - 1u);
    if (weak == 1u) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// ---- functions ----

// The body 0x08BA82A8 / 0x08BA996C share: vector<{word +0, shared-pointer control block +4}>::insert(position, count, value).
// Nothing when count == 0. With room: the value is copied to a frame element (frame + 0xC, its control block's use count
// incremented); the elements after the position move up by count (the tail shift, then word and shared-pointer assignments
// backwards: the new block's count goes up, the old one is released) when more than `count` elements follow, else the
// spread / shift-tail / fill trio; the frame element is destroyed last. Full: size + max(size, count) elements (at most
// 0x1FFFFFFF), the three range helpers rebuild the vector, the old range is destroyed and its block freed, then begin /
// end / capacity are updated. v0 is the last call's result.
struct InsertOps {
    u32 tail_shift;    // 0x08BA8164 / 0x08BA9338
    u32 fill;          // 0x08BA7770 / 0x08BA9388
    u32 spread;        // 0x08BA8024 / 0x08BA91F8
    u32 shift_tail;    // 0x08BA8074 / 0x08BA9248
    u32 assign_range;  // 0x08BA8114 / 0x08BA92E8
    u32 fill_range;    // 0x08BA80C4 / 0x08BA9298
    u32 destroy_temp;  // 0x088875CC / 0x0888879C
    u32 destroy_old;   // 0x08B8E5D8 / 0x08B8E594
    u32 message;       // 0x08CA0718 / 0x08CA0740
};

void insert_vector(Runtime &rt, AllegrexContext &ctx, const InsertOps &ops) {
    const u32 vector = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), count);
    if (count == 0u) return;
    const u32 end = word(rt, vector + 4u);
    const u32 room = sra(word(rt, vector + 8u) - end, 3);
    if (room < count) {
        const u32 base = word(rt, vector);
        const u32 size = sra(end - base, 3);
        put(rt, frame.at(8u), size);
        if (0x1FFFFFFFu - size < count) call_set(rt, ctx, 0x08B5ADDCu, {ops.message});
        const u32 grow = size < count ? count : size;
        const u32 total = size + grow;
        u32 bytes = 0xFFFFFFF8u;
        u32 block = 0u;
        if (!(total < size)) bytes = total << 3;
        if (total < size || total != 0u) block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
        const u32 front = call_set(rt, ctx, ops.assign_range, {word(rt, vector), position, block, frame.at(3u)});
        call_set(rt, ctx, ops.fill_range, {front, count, value, frame.at(2u)});
        const u32 back = call_set(rt, ctx, ops.assign_range, {position, word(rt, vector + 4u), front + (count << 3), frame.at(1u)});
        call_set(rt, ctx, ops.destroy_old, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
        if (word(rt, vector) != 0u) call_set(rt, ctx, 0x08B35254u, {word(rt, vector)});
        ctx.gpr[2] = block + bytes;
        put(rt, vector + 8u, block + bytes);
        put(rt, vector + 4u, back);
        put(rt, vector, block);
        return;
    }
    const u32 temporary = frame.at(0xCu);
    const u32 control = word(rt, value + 4u);
    put(rt, temporary + 4u, control);
    put(rt, temporary, word(rt, value));
    if (control != 0u) count_up(rt, ctx, control + 4u);
    const u32 begin = word(rt, vector + 4u);
    const u32 before = sra(begin - position, 3);
    if (count < before) {
        call_set(rt, ctx, ops.tail_shift, {begin - (count << 3), begin, begin, frame.at(6u)});
        const u32 source_end = begin - (count << 3);
        const u32 middle = sra(source_end - position, 3);
        put(rt, vector + 4u, word(rt, vector + 4u) + (count << 3));
        if (signed_of(middle) > 0) {
            u32 source = source_end;
            u32 destination = begin;
            for (u32 index = 0u; index != middle; ++index) {
                source -= 8u;
                destination -= 8u;
                const u32 moved = word(rt, source);
                const u32 previous = word(rt, destination + 4u);
                put(rt, destination, moved);
                const u32 next = word(rt, source + 4u);
                const u32 slot = destination + 4u;
                if (next == previous) continue;
                if (next != 0u) count_up(rt, ctx, next + 4u);
                const u32 old = word(rt, slot);
                if (old != 0u) release_shared(rt, ctx, old);
                put(rt, slot, next);
            }
        }
        call_set(rt, ctx, ops.fill, {position, position + (count << 3), temporary});
    } else {
        call_set(rt, ctx, ops.spread, {begin, count - before, temporary, frame.at(5u)});
        const u32 new_begin = word(rt, vector + 4u) + ((count - before) << 3);
        put(rt, vector + 4u, new_begin);
        call_set(rt, ctx, ops.shift_tail, {position, begin, new_begin, frame.at(4u)});
        put(rt, vector + 4u, word(rt, vector + 4u) + (before << 3));
        call_set(rt, ctx, ops.fill, {position, begin, temporary});
    }
    call_set(rt, ctx, ops.destroy_temp, {temporary});
}

constexpr InsertOps kInsert82A8{0x08BA8164u, 0x08BA7770u, 0x08BA8024u, 0x08BA8074u,
                                0x08BA8114u, 0x08BA80C4u, 0x088875CCu, 0x08B8E5D8u, 0x08CA0718u};
constexpr InsertOps kInsert996C{0x08BA9338u, 0x08BA9388u, 0x08BA91F8u, 0x08BA9248u,
                                0x08BA92E8u, 0x08BA9298u, 0x0888879Cu, 0x08B8E594u, 0x08CA0740u};

} // namespace
} // namespace new_batch_main_1011
} // namespace gt::game

#define NEW1011(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1011::name, gt::ReturnKind::kind)
