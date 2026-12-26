// Hot batch 165: small shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every
// member of their family (rows from tools.family_rows), verified by synthetic cases; written by hand from
// `tools.disasm`; role words describe access shapes, none is a game name. Each family's own template is a named
// function elsewhere, so a pending member is the template here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_165 {
namespace {

using namespace gt::game::hot;

// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }

// global_address() with the member's global: its address (`lui; addiu`).
void global_address(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t global) { ctx.gpr[2] = global; }

// second_tail(_, x, ...) with the member's target: target(x, x, ...) (tail call; a0 = a1).
void second_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    tail_call(ctx, target, {ctx.gpr[5]});
}

// clear_two(this) with the member's offsets: both words 0.
void clear_two(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    put(rt, ctx.gpr[4] + first, 0u);
    put(rt, ctx.gpr[4] + second, 0u);
}

// clear_three(this) with the member's offsets: the three words 0.
void clear_three(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second,
                 std::uint32_t third) {
    put(rt, ctx.gpr[4] + first, 0u);
    put(rt, ctx.gpr[4] + second, 0u);
    put(rt, ctx.gpr[4] + third, 0u);
}

// clear_four(this) with the member's offsets: the four words 0.
void clear_four(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second,
                std::uint32_t third, std::uint32_t fourth) {
    put(rt, ctx.gpr[4] + first, 0u);
    put(rt, ctx.gpr[4] + second, 0u);
    put(rt, ctx.gpr[4] + third, 0u);
    put(rt, ctx.gpr[4] + fourth, 0u);
}

// swap_member_tail(this, x, ...) with the member's offset and target: target(x, this + offset, ...) (tail call; v0 =
// this + offset).
void swap_member_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t offset, std::uint32_t target) {
    ctx.gpr[2] = ctx.gpr[4] + offset;
    tail_call(ctx, target, {ctx.gpr[5], ctx.gpr[2]});
}

// swap_tail(this, x, ...) with the member's target: target(x, this, ...) (tail call; v0 = this).
void swap_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    ctx.gpr[2] = ctx.gpr[4];
    tail_call(ctx, target, {ctx.gpr[5], ctx.gpr[2]});
}

// store_global(x) with the member's global: *global = x (v0 = the address's `lui` half).
void store_global(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t global) {
    ctx.gpr[2] = high_half(global);
    put(rt, global, ctx.gpr[4]);
}

// field_zero_tail(this, x, ...) with the member's offset and target: target(this->[offset], 0, x, ...) (tail call).
void field_zero_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset, std::uint32_t target) {
    tail_call(ctx, target, {word(rt, ctx.gpr[4] + offset), 0u, ctx.gpr[5]});
}

// set_flag(this) with the member's value and offset: the byte = value (v0 = value).
void set_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t value, std::uint32_t offset) {
    ctx.gpr[2] = value;
    rt.memory().store8(ctx.gpr[4] + offset, static_cast<std::uint8_t>(value));
}

// store_three(this, a, b, c) with the member's offsets: this->[third] = c, this->[first] = a, this->[second] = b.
void store_three(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second,
                 std::uint32_t third) {
    put(rt, ctx.gpr[4] + third, ctx.gpr[7]);
    put(rt, ctx.gpr[4] + first, ctx.gpr[5]);
    put(rt, ctx.gpr[4] + second, ctx.gpr[6]);
}

// two_fields_tail(this, ...) with the member's offsets and target: target(this->[first], this->[second], ...) (tail
// call).
void two_fields_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t second, std::uint32_t target,
                     std::uint32_t first) {
    tail_call(ctx, target, {word(rt, ctx.gpr[4] + first), word(rt, ctx.gpr[4] + second)});
}

// word_at(this, i) with the member's base: the word i at this + base (a1 = its address less base).
void word_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t base) {
    ctx.gpr[5] = (ctx.gpr[5] << 2) + ctx.gpr[4];
    ctx.gpr[2] = word(rt, ctx.gpr[5] + base);
}

// field_set(this) with the member's offset: whether the word is non-zero.
void field_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + offset) != 0u ? 1u : 0u;
}

} // namespace

} // namespace hot_batch_165
} // namespace gt::game

#define HOT165(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_165::name, gt::ReturnKind::kind)
