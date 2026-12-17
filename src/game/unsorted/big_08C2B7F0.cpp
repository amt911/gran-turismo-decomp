// 0x08C2B7F0: synthetic-shape verified draft (equiv drafts, fixed against the asm). See config/synth_shapes.txt for the shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_08C2B7F0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The batch files' convention: a guest call whose result ends in v0.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call that leaves v0/v1/f0 as the callee left them (a 64-bit result, a float result).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call (`lw v1, 0(object); lw v0, slot(v1); jalr v0`), keeping v0/v1/f0 as the callee
// leaves them: the callee starts with v0 = its own address, as the original's `lw v0, slot(v1)` leaves it.
GuestResult call_slot_keep(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                           std::initializer_list<u32> arguments) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void store16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(load8(rt, address)); }
constexpr u32 kNodeSize = 0xCu;
constexpr u32 kNodeHolder = 8u;
// func_08C2B7F0(vector, position, value): insert a copy of `value` before `position`. With room left the last
// element is copy-constructed one slot further, the elements [position, finish - 2) slide back, the copy of
// `value` goes into `position` and the temporary is destroyed. Without room, the new capacity is 1 element (an
// empty vector), twice the size, or 0xFFFFFFFC bytes when that overflows; the head and tail are copied around
// the gap (0x08C2B76C), the old range is destroyed (0x08C2B500) and freed, and the control block is updated.
void func_08C2B7F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    u32 finish = word(rt, vector + 4u);
    if (finish != word(rt, vector + 8u)) {
        // Room: the last element is copy-constructed into the free slot, so that [position, finish) can move back.
        if (finish != 0u) {
            call(rt, ctx, 0x08A6972Cu, {finish, finish - kNodeSize});
            put(rt, finish + 4u, word(rt, finish - kNodeSize + 4u));
            call(rt, ctx, 0x08A76ABCu, {finish + kNodeHolder, finish - 4u});
        }
        finish = word(rt, vector + 4u) + kNodeSize;
        // The temporary copy of `value` at frame + 4 / + 8 / + 0xC.
        put(rt, vector + 4u, finish);
        call(rt, ctx, 0x08A6972Cu, {frame.at(4u), value});
        put(rt, frame.at(8u), word(rt, value + 4u));
        call(rt, ctx, 0x08A76ABCu, {frame.at(0xCu), value + kNodeHolder});
        // count = ((finish - 0x18) - position) / 0x0C (the exact-multiple divide), the elements to slide back.
        const u32 count = static_cast<u32>(signed_of((finish - kNodeSize - kNodeSize) - position) >> 2) * 0xAAAAAAABu;
        if (signed_of(count) > 0) {
            u32 destination = finish - kNodeSize;
            u32 source = finish - kNodeSize - kNodeSize;
            u32 word_from = finish - 0x20u;
            u32 word_to = finish - 0x14u;
            for (s32 done = 0; done < signed_of(count); ++done) {
                destination -= kNodeSize;
                source -= kNodeSize;
                call(rt, ctx, 0x08A6A23Cu, {destination, source});
                put(rt, word_to, word(rt, word_from));
                if (destination + kNodeHolder != source + kNodeHolder)
                    call(rt, ctx, 0x08A5BAD8u, {destination + kNodeHolder, word(rt, source + kNodeHolder)});
                word_from -= kNodeSize;
                word_to -= kNodeSize;
            }
        }
        call(rt, ctx, 0x08A6A23Cu, {position, frame.at(4u)});
        put(rt, position + 4u, word(rt, frame.at(8u)));
        if (position + kNodeHolder != frame.at(0xCu))
            call(rt, ctx, 0x08A5BAD8u, {position + kNodeHolder, word(rt, frame.at(0xCu))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
        call(rt, ctx, 0x08A69D68u, {frame.at(4u)});
        return;
    }
    // No room: grow.
    const u32 begin = word(rt, vector);
    const u32 count = static_cast<u32>(signed_of(finish - begin) >> 2) * 0xAAAAAAABu;
    if (count == 0x15555555u) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB1CA0u});  // the length-error throw: it does not return
        return;
    }
    const u32 capacity = count == 0u ? 1u : count << 1;
    // capacity * 0x0C bytes; the overflow arm keeps libstdc++'s npos-sized request (dead: max_size is checked).
    u32 bytes = (capacity << 4) - (capacity << 2);
    if (count != 0u && (count << 1) < count) bytes = 0xFFFFFFFCu;
    const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 head_end = call(rt, ctx, 0x08C2B76Cu, {begin, position, block, frame.at(2u)});
    if (head_end != 0u) {
        call(rt, ctx, 0x08A6972Cu, {head_end, value});
        put(rt, head_end + 4u, word(rt, value + 4u));
        call(rt, ctx, 0x08A76ABCu, {head_end + kNodeHolder, value + kNodeHolder});
    }
    const u32 tail_end = call(rt, ctx, 0x08C2B76Cu, {position, word(rt, vector + 4u), head_end + kNodeSize, frame.at(1u)});
    call(rt, ctx, 0x08C2B500u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    if (old_begin != 0u) {
        const u32 old_size = static_cast<u32>(signed_of(word(rt, vector + 8u) - old_begin) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {old_begin, old_size, 4u});
    }
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, tail_end);
    put(rt, vector, block);
    ctx.gpr[2] = block + bytes;
}

} // namespace
} // namespace big_08C2B7F0
} // namespace gt::game

GT_DECOMP(0x08C2B7F0u, gt::game::big_08C2B7F0::func_08C2B7F0, gt::ReturnKind::Word);
