// Hot batch 120: functions of 300-400 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_120 {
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
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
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

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}


// A virtual call `object->slot(f12)` with one float argument (`lw v1, 0(object); lw v0, slot(v1); jalr v0`).
inline float call_virtual_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                                std::uint32_t slot, float argument) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_setf(rt, ctx, ctx.gpr[2], {object}, {argument}).f0;
}

// The original's float-to-unsigned conversion: truncate, or for values from 2^31 on truncate value - 2^31 and set the
// top bit.
inline std::uint32_t float_to_unsigned(psprecomp::AllegrexContext &ctx, float value) {
    const float limit = std::bit_cast<float>(0x4F000000u);
    if (!(limit <= value)) return ctx.fpu_float_to_word(value, 1u);
    return ctx.fpu_float_to_word(value - limit, 1u) | 0x80000000u;
}
// The original's unsigned-to-float conversion (halve with the low bit kept, convert, double).
inline float unsigned_float(std::uint32_t value) {
    if (signed_of(value) >= 0) return static_cast<float>(signed_of(value));
    const float half = static_cast<float>(signed_of((value >> 1) | (value & 1u)));
    return half + half;
}

// func_088F4160(self, spec, layer): spawns one particle of the type 0x08C8A3A8[spec->+4] when its 0x38-byte record
// (self+0x38 x type) has a weight +0x4C of at least 0.01 and spec+0x2C is above 0.001; the type's counter self+0xC+4 x
// type wraps at record+0x74. The particle (64 bytes at self+4) comes from the free list self+0xA (13-bit links, pushed
// on the active list self+8) or from func_088F2D38(self). Its fields come from the random source self+0x198
// (func_08BB9130(0, 1)): a size class 0..7 (scale 0x08C8A388), colour (spec+0x18 blended with self+0x34, x self+0x1A0
// x record colour, packed with 255 caps), size, spin, life, rates, and the plane through spec+8..+0x28.
void func_088F4160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t spec = ctx.gpr[5];
    const std::uint32_t layer = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t type = word(rt, 0x08C8A3A8u + word(rt, spec + 4u) * 4u);
    const std::uint32_t record = self + type * 0x38u;
    if (float_at(rt, record + 0x4Cu) < std::bit_cast<float>(0x3C23D70Au)) {
        ctx.gpr[2] = type * 0x38u;
        return;
    }
    const std::uint32_t counter = self + type * 4u + 0xCu;
    const std::uint32_t next = word(rt, counter) + 1u;
    put(rt, counter, next);
    const std::uint32_t wrap = word(rt, record + 0x74u);
    if (wrap < next) put(rt, counter, 0u);
    const float strength = float_at(rt, spec + 0x2Cu);
    if (strength <= std::bit_cast<float>(0x3A83126Fu)) {
        ctx.gpr[2] = wrap;
        return;
    }
    std::uint32_t slot;
    const std::uint32_t free_head = sext16(half_u(rt, self + 0xAu));
    if (signed_of(free_head) >= 0) {
        slot = free_head;
        const std::uint32_t link = word(rt, self + 4u) + (slot << 6);
        const std::uint32_t active = half_u(rt, self + 8u);
        put16(rt, self + 0xAu, static_cast<std::uint32_t>(signed_of(word(rt, link) << 19) >> 19));
        put(rt, link, (word(rt, link) & ~0x1FFFu) | (active & 0x1FFFu));
        put16(rt, self + 8u, slot);
    } else {
        slot = call_set(rt, ctx, 0x088F2D38u, {self});
    }
    const std::uint32_t particle = word(rt, self + 4u) + (slot << 6);
    const std::uint32_t random = self + 0x198u;
    const auto roll = [&] { return call_setf(rt, ctx, 0x08BB9130u, {random}, {0.0f, 1.0f}).f0; };
    std::uint32_t size_class = ctx.fpu_float_to_word(psp_mul(roll(), 8.0f), 1u);
    if (!(signed_of(size_class) < 8)) size_class = 7u;
    put8(rt, particle + 2u, size_class & 0xFFu);
    const float scale = psp_mul(strength, float_at(rt, 0x08C8A388u + size_class * 4u));
    if ((half_u(rt, spec + 2u) & 1u) != 0u) put8(rt, particle + 2u, (size_class & 0xFFu) | 0x20u);
    put8(rt, particle + 2u, ((slot & 3u) << 6) | byte_u(rt, particle + 2u));
    put8(rt, particle + 3u, type);
    const float base = float_at(rt, self + 0x34u);
    const float blend = psp_mul(base + psp_mul(float_at(rt, spec + 0x18u), 1.0f - base), float_at(rt, self + 0x1A0u));
    const auto channel = [&](std::uint32_t offset) {
        return float_to_unsigned(ctx, psp_mul(psp_mul(blend, float_at(rt, record + offset)), 255.0f));
    };
    const std::uint32_t red = channel(0x40u);
    const std::uint32_t green = channel(0x44u);
    const std::uint32_t blue = channel(0x48u);
    put(rt, particle + 4u, (blue < 0x100u ? blue << 16 : 0x00FF0000u) | (green < 0x100u ? green << 8 : 0xFF00u) |
                               (red < 0x100u ? red : 0xFFu));
    put_float(rt, particle + 0xCu, scale);
    put_float(rt, particle + 8u, psp_mul(scale, float_at(rt, record + 0x50u)));
    put_float(rt, particle + 0x18u,
              psp_mul(psp_mul(roll() - std::bit_cast<float>(0x3E4CCCCDu), std::bit_cast<float>(0x3E99999Au)) + 1.0f,
                      float_at(rt, record + 0x58u)));
    put_float(rt, particle + 0x14u, psp_mul(roll(), 360.0f));
    put_float(rt, particle + 0x10u, scale + psp_mul(1.0f - scale, float_at(rt, record + 0x70u)));
    float life = psp_mul(roll(), unsigned_float(word(rt, record + 0x74u)) + std::bit_cast<float>(0x3E4CCCCDu)) + 1.0f;
    if (byte_u(rt, self + 0x197u) != 0u) life = psp_mul(life, std::bit_cast<float>(0x40133333u));
    const std::uint32_t ticks = 255.0f <= life ? ctx.fpu_float_to_word(65280.0f, 1u)
                                               : ctx.fpu_float_to_word(psp_mul(life, 256.0f), 1u);
    put16(rt, particle + 0x1Cu, ticks);
    put8(rt, particle + 0x1Fu, ctx.fpu_float_to_word(psp_mul(roll(), 64.0f), 1u));
    const float wobble = psp_mul(psp_mul(roll() - 0.5f, std::bit_cast<float>(0x3E4CCCCDu)) + 1.0f, 128.0f);
    const std::uint32_t head = (word(rt, particle) & ~0xE000u) | ((layer & 7u) << 13);
    const std::uint32_t wobble_byte = ctx.fpu_float_to_word(wobble, 1u);
    put8(rt, particle + 0x1Eu, wobble_byte);
    const float x = float_at(rt, spec + 8u);
    put_float(rt, particle + 0x20u, x);
    put(rt, particle + 0x24u, word(rt, spec + 0xCu));
    const float z = float_at(rt, spec + 0x10u);
    put_float(rt, particle + 0x28u, z);
    const float nx = float_at(rt, spec + 0x1Cu);
    put_float(rt, particle + 0x30u, nx);
    const float ny = float_at(rt, spec + 0x20u);
    put_float(rt, particle + 0x34u, ny);
    const float nz = float_at(rt, spec + 0x24u);
    put_float(rt, particle + 0x38u, nz);
    const float d = float_at(rt, spec + 0x28u);
    put(rt, particle, head);
    put_float(rt, particle + 0x3Cu, d);
    put_float(rt, particle + 0x2Cu, -(psp_mul(nx, x) + psp_mul(nz, z) + d) / ny);
    ctx.gpr[2] = wobble_byte;
}


// A tween record (0x24 bytes): +4 exponent, +8 start, +0xC (start's second word), +0x10 target, +0x14 duration,
// +0x18 current, +0x1C elapsed, +0x20 flags (bit 0 restart, bit 1 running, bit 2 eased). Restart: start = value, the
// target / current / their second words follow it, bits 0-1 cleared.
inline void tween_restart(psprecomp::Runtime &rt, std::uint32_t tween, std::uint32_t value) {
    put(rt, tween + 8u, value);
    put(rt, tween + 0xCu, 0u);
    put(rt, tween + 0x20u, word(rt, tween + 0x20u) & ~3u);
    put(rt, tween + 0x10u, word(rt, tween + 8u));
    put(rt, tween + 0x14u, word(rt, tween + 0xCu));
    put(rt, tween + 0x18u, word(rt, tween + 8u));
    put(rt, tween + 0x1Cu, word(rt, tween + 0xCu));
}
// One tween step of `step` frames: past its duration it lands on the target (bit 0 moves to bit 1); otherwise current =
// start + (target - start) x func_08B67720(t, exponent) with t = elapsed / duration, eased by
// (func_08B66524((t - 0.5) x pi) + 1) x 0.5 when bit 2 is set; a pending restart (bit 0) holds the clock once.
inline void tween_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t tween, float step) {
    const float elapsed = float_at(rt, tween + 0x1Cu);
    const float duration = float_at(rt, tween + 0x14u);
    if (duration <= elapsed) {
        const std::uint32_t flags = word(rt, tween + 0x20u);
        put(rt, tween + 0x18u, word(rt, tween + 0x10u));
        put(rt, tween + 0x20u, ((flags & ~2u) | ((flags & 1u) << 1)) & ~1u);
        return;
    }
    const std::uint32_t flags = word(rt, tween + 0x20u);
    float t = elapsed / duration;
    if (((flags >> 2) & 1u) != 0u) {
        const float wave = call_setf(rt, ctx, 0x08B66524u, {}, {psp_mul(t - 0.5f, std::bit_cast<float>(0x40490FDBu))}).f0;
        t = psp_mul(wave + 1.0f, 0.5f);
    }
    const float start = float_at(rt, tween + 8u);
    const float shape = call_setf(rt, ctx, 0x08B67720u, {}, {t, float_at(rt, tween + 4u)}).f0;
    const std::uint32_t running = flags | 2u;
    put(rt, tween + 0x20u, running);
    put_float(rt, tween + 0x18u, start + psp_mul(shape, float_at(rt, tween + 0x10u) - start));
    if ((running & 1u) != 0u) put(rt, tween + 0x20u, running & ~1u);
    else put_float(rt, tween + 0x1Cu, step + elapsed);
}

// A 0xED-byte record copy (the original copies it in half-word or word chunks by alignment; the bytes are the same).
inline void copy_record(psprecomp::Runtime &rt, std::uint32_t to, std::uint32_t from) {
    for (std::uint32_t i = 0u; i < 0xEDu; ++i) put8(rt, to + i, byte_u(rt, from + i));
}

} // namespace hot_batch_120
} // namespace gt::game

#define HOT120(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_120::name, gt::ReturnKind::kind)
HOT120(0x088F4160u, func_088F4160, Word);
