// Hot batch 111: functions of 61-100 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_111 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

// The end of a function that built a value object in its frame at `temporary`: assigned to `target` (skipped when the
// target is that temporary itself), then the temporary is destroyed.
inline void keep_temporary(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
}

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// A function-local static of three zero words at `object` behind the one-time guard `guard` (func_08B6441C acquires,
// func_08B64494 releases).
inline void static_zero3(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object) {
    if (sext8(byte_u(rt, guard)) != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object, 0u);
    call_set(rt, ctx, 0x08B64494u, {guard});
}

// The index of a 0xF0-byte node in the pool self->+4->+0 as a signed halfword: (node - base) / 16 times the inverse of
// 15 (0xEEEEEEEF), -1 for a null node.
inline std::uint32_t node_index(psprecomp::Runtime &rt, std::uint32_t self, std::uint32_t node) {
    if (node == 0u) return 0xFFFFFFFFu;
    const std::uint32_t units = static_cast<std::uint32_t>(signed_of(node - word(rt, word(rt, self + 4u))) >> 4);
    return sext16(units * 0xEEEEEEEFu);
}

// A C++ pointer to member function as this compiler lays it out: the function (or vtable offset) and the adjustment << 1,
// bit 0 set when the function is virtual. Returns the function to call for `object`, and adjusts `object`.
inline std::uint32_t member_function(psprecomp::Runtime &rt, std::uint32_t &object, std::uint32_t function, std::uint32_t adjustment) {
    object += static_cast<std::uint32_t>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) return word(rt, word(rt, object) + function);
    return function;
}

// The shared body of func_08BF2D6C / func_08C158D8 (self, objects, value): p = the member function (self->+0x14,
// self->+0x18) called on objects->+0; then the member function (self->+0x24, self->+0x28) is called on p with a string
// built from value by func_08BE9070 in the frame, which is released after.
inline void forward_as_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t value = ctx.gpr[6];
    const std::uint32_t object = word(rt, ctx.gpr[5]);
    GuestFrame frame(ctx, 0x30u);
    std::uint32_t first = object;
    const std::uint32_t getter = member_function(rt, first, word(rt, self + 0x14u), word(rt, self + 0x18u));
    ctx.gpr[2] = getter;
    const std::uint32_t part = call_set(rt, ctx, getter, {first, object, word(rt, self + 0x14u), word(rt, self + 0x18u)});
    std::uint32_t second = part;
    const std::uint32_t setter = member_function(rt, second, word(rt, self + 0x24u), word(rt, self + 0x28u));
    const std::uint32_t text = frame.at(4u);
    call_set(rt, ctx, 0x08BE9070u, {text, value});
    call_set(rt, ctx, setter, {second, text});
    release_string(rt, ctx, text, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
}

// The shared body of a script property of the object func_08846E50(w) finds, w being the word of the value object
// func_08847008 fills (func_08A5BB7C(0x08C9CBBC) when 0; destroyed after). With count > 0 the setter gets holder->+0's
// virtual slot 0x3C (func_08A5BB7C(0x08C9CB80) when that object is 0), as 0/1 when `as_flag`; otherwise
// func_08A85B1C(temp, getter(object)) builds a value object that goes to target.
inline void script_property(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t setter, bool as_flag, std::uint32_t getter) {
    const std::uint32_t target = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[7];
    const bool set = signed_of(ctx.gpr[6]) > 0;
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t source = frame.at(set ? 8u : 4u);
    call_set(rt, ctx, 0x08847008u, {source});
    const std::uint32_t value = word(rt, source);
    if (value == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const std::uint32_t object = call_set(rt, ctx, 0x08846E50u, {value});
    call_set(rt, ctx, kDestroy, {source});
    if (set) {
        const std::uint32_t argument = word(rt, holder);
        if (argument == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const std::uint32_t slot = call_virtual_at(rt, ctx, argument, 0x3Cu, {argument});
        call_set(rt, ctx, setter, {object, as_flag ? (slot != 0u ? 1u : 0u) : slot});
        return;
    }
    const std::uint32_t temporary = frame.at(0u);
    call_set(rt, ctx, 0x08A85B1Cu, {temporary, call_set(rt, ctx, getter, {object})});
    keep_temporary(rt, ctx, target, temporary);
}

// The shared body of func_089EFF1C / func_089F00BC (target, a1, count, holder), a script property of the record r, the
// word of the value object func_089EE140 fills (func_08A5BB7C(0x08CA7EB4) when 0): with count > 0 `setter`(r, &string),
// the string filled by holder->+0's virtual slot 0xC (func_08A5BB7C(0x08CA7E0C) first when that object is 0) and released
// after; otherwise func_08A6D2D4(temp, `getter`(r)) builds a value object that goes to target.
inline void record_string_property(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t getter, std::uint32_t setter) {
    const std::uint32_t target = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(ctx.gpr[6]) <= 0) {
        const std::uint32_t source = frame.at(0xCu);
        const std::uint32_t temporary = frame.at(0x10u);
        call_set(rt, ctx, 0x089EE140u, {source});
        const std::uint32_t record = word(rt, source);
        if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
        call_set(rt, ctx, 0x08A6D2D4u, {temporary, call_set(rt, ctx, getter, {record})});
        keep_temporary(rt, ctx, target, temporary);
        call_set(rt, ctx, kDestroy, {source});
        return;
    }
    const std::uint32_t source = frame.at(8u);
    const std::uint32_t text = frame.at(4u);
    call_set(rt, ctx, 0x089EE140u, {source});
    const std::uint32_t record = word(rt, source);
    if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
    const std::uint32_t object = word(rt, holder);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7E0Cu});
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
    call_set(rt, ctx, ctx.gpr[2], {text, object});
    call_set(rt, ctx, setter, {record, text});
    release_string(rt, ctx, text, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    call_set(rt, ctx, kDestroy, {source});
}

// A one-time static: when the guard byte is clear and func_08B6441C acquires it, `init` runs and func_08B64494 releases it.
template <typename Init>
inline void once(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, Init init) {
    if (sext8(byte_u(rt, guard)) != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    init();
    call_set(rt, ctx, 0x08B64494u, {guard});
}

} // namespace hot_batch_111
} // namespace gt::game

#define HOT111(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_111::name, gt::ReturnKind::kind)
// HOT111(0x0885BFE0u, func_0885BFE0, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x088AAE08u, func_088AAE08, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x088D3DA0u, func_088D3DA0, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08875138u, func_08875138, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08A32F9Cu, func_08A32F9C, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08C48EC4u, func_08C48EC4, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x0888EA68u, func_0888EA68, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08AF8AB0u, func_08AF8AB0, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x0883B950u, func_0883B950, DoubleWord);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B33790u, func_08B33790, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08861B20u, func_08861B20, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x088A6FB4u, func_088A6FB4, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08ACD2ECu, func_08ACD2EC, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x0885F550u, func_0885F550, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x0888EC10u, func_0888EC10, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B2EEB8u, func_08B2EEB8, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08AD31E0u, func_08AD31E0, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B1A284u, func_08B1A284, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x0881BAC0u, func_0881BAC0, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x089AEF20u, func_089AEF20, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08937918u, func_08937918, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B82420u, func_08B82420, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x088B4178u, func_088B4178, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08BBEA18u, func_08BBEA18, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B93734u, func_08B93734, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
