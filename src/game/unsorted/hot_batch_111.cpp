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

// func_0885BFE0(self) -> 0: picks one of five parameter blocks of o = self->+0 by its flag bytes (+0x18 chooses +0x100 over
// +0x90; with +0x14 set, +0x17 picks +0xE4, else +0x15 picks +0xC8 over +0xAC) and plays it on self->+4: with +0x17 set
// through func_08865A04(self->+4, b->+4, +8, +0xC, +0x10, +0x18); otherwise through func_08865B98(self->+4, n, b->+4, +8,
// +0xC, +0x10, +0x18, id) with n = func_088D5DA8(o->+0x7C), capped by b->+0 when that is set, and id = b->+0x14 unless
// +0x15 is set (then -1).
void func_0885BFE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t owner = word(rt, self);
    std::uint32_t block = byte_u(rt, owner + 0x18u) != 0u ? owner + 0x100u : owner + 0x90u;
    const std::uint32_t looped = byte_u(rt, owner + 0x17u);
    const std::uint32_t shared = byte_u(rt, owner + 0x15u);
    if (byte_u(rt, owner + 0x14u) != 0u) {
        if (looped != 0u) block = owner + 0xE4u;
        else block = shared == 0u ? owner + 0xACu : owner + 0xC8u;
    }
    const std::uint32_t id = shared != 0u ? 0xFFFFFFFFu : word(rt, block + 0x14u);
    GuestFrame frame(ctx, 0x10u);
    if (looped != 0u) {
        call_set(rt, ctx, 0x08865A04u, {word(rt, self + 4u), word(rt, block + 4u), word(rt, block + 8u), word(rt, block + 0xCu),
                                         word(rt, block + 0x10u), word(rt, block + 0x18u)});
    } else {
        const std::uint32_t count = call_set(rt, ctx, 0x088D5DA8u, {word(rt, owner + 0x7Cu)});
        const std::uint32_t cap = word(rt, block);
        const std::uint32_t used = cap != 0u ? static_cast<std::uint32_t>(std::min(signed_of(count), signed_of(cap))) : count;
        call_set(rt, ctx, 0x08865B98u, {word(rt, self + 4u), used, word(rt, block + 4u), word(rt, block + 8u), word(rt, block + 0xCu),
                                         word(rt, block + 0x10u), word(rt, block + 0x18u), id});
    }
    ctx.gpr[2] = 0u;
}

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

// func_088AAE08(self, a1, a2): a name is formatted by func_088A0DD4(10, 0, func_088A6088(a2), buffer, 0x20) into the frame;
// func_08BAC9EC(o + 0x4C, o, buffer, 0x08CA097C, a1, 0x08BAC228, 0x10, &result) with o = self->+0 fills a shared pointer
// (+0 / +4 in the frame, cleared first), which is then released.
void func_088AAE08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t second = ctx.gpr[5];
    const std::uint32_t third = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t buffer = frame.at(8u);
    const std::uint32_t id = call_set(rt, ctx, 0x088A6088u, {third});
    call_set(rt, ctx, 0x088A0DD4u, {0xAu, 0u, id, buffer, 0x20u});
    const std::uint32_t owner = word(rt, self);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call_set(rt, ctx, 0x08BAC9ECu, {owner + 0x4Cu, owner, buffer, 0x08CA097Cu, second, 0x08BAC228u, 0x10u, frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(4u));
    if (object != 0u) release_shared(rt, ctx, object);
}

// func_088D3DA0(self, holder, key, kind) -> self: func_088D2F9C(self, holder, key, kind); with s = holder->+0 + 4 (skipped
// unless func_088D4E08(s) agrees, for kinds other than 10, 13 and 14): self->+0x18 = func_088D61E0(s, key) (a float),
// func_088D390C(p, self, self + 0xC, 2 for kind 13, 1 for 14, else 6; f12 = func_088D2BC8(p, that), f13 = 0) with
// p = holder->+0->+0x61C, self->+0x1C = func_088D4E34(s, key) and self->+0x20 (byte) = 1.
void func_088D3DA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[5];
    const std::uint32_t key = ctx.gpr[6];
    const std::uint32_t kind = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x088D2F9Cu, {});
    const std::uint32_t base = word(rt, holder);
    const std::uint32_t player = word(rt, base + 0x61Cu);
    const std::uint32_t source = base + 4u;
    ctx.gpr[2] = self;
    if (kind != 0xAu && kind != 0xDu && kind != 0xEu && call_set(rt, ctx, 0x088D4E08u, {source}) == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    call_set(rt, ctx, 0x088D61E0u, {source, key});
    const float value = ctx.fpr[0];
    put_float(rt, self + 0x18u, value);
    call_setf(rt, ctx, 0x088D2BC8u, {player}, {value});
    const std::uint32_t mode = kind == 0xDu ? 2u : (kind != 0xEu ? 6u : 1u);
    call_setf(rt, ctx, 0x088D390Cu, {player, self, self + 0xCu, mode}, {ctx.fpr[0], 0.0f});
    const std::uint32_t result = call_set(rt, ctx, 0x088D4E34u, {source, key});
    put8(rt, self + 0x20u, 1u);
    put(rt, self + 0x1Cu, result);
    ctx.gpr[2] = self;
}

// func_08875138(holder): deletes holder->+0 (b) when set: the shared pointers of the 5-slot array at b + 0x830 (8 bytes
// each, object at +4) are released from the last down, then func_0887BEB0(b + 0x814), func_08AD0574(b + 0x3E0),
// func_08AD0700(b + 0x10) and a tail jump to func_08B64654(b) (the free).
void func_08875138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t block = word(rt, ctx.gpr[4]);
    if (block == 0u) return;
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t first = block + 0x830u;
    if (first != 0u) {
        for (std::uint32_t slot = block + 0x858u; slot != first;) {
            slot -= 8u;
            const std::uint32_t object = word(rt, slot + 4u);
            if (object != 0u) release_shared(rt, ctx, object);
        }
    }
    call_set(rt, ctx, 0x0887BEB0u, {block + 0x814u});
    call_set(rt, ctx, 0x08AD0574u, {block + 0x3E0u});
    call_set(rt, ctx, 0x08AD0700u, {block + 0x10u});
    tail_call(ctx, 0x08B64654u, {block});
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

// func_08A32F9C(self): pops the value object stack at self + 0x408 (end pointer at +4, 4-byte elements). When
// func_08A3233C(self) gives a name, the record (word of the value object func_08A40C24 copies from the top; func_08A5BB7C
// (0x08CACC60) when 0) gets it as a string at +0x44 (func_08B85EB8 builds it in the frame, func_08B855E0 assigns, then it
// is released). Then self's bytes +0 and +8 and word +4 are cleared and the top element is destroyed.
void func_08A32F9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t stack = self + 0x408u;
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t name = call_set(rt, ctx, 0x08A3233Cu, {self});
    if (name != 0u) {
        const std::uint32_t copy = frame.at(8u);
        const std::uint32_t text = frame.at(4u);
        call_set(rt, ctx, 0x08A40C24u, {copy, word(rt, stack + 4u) - 4u});
        const std::uint32_t record = word(rt, copy);
        if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACC60u});
        call_set(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
        call_set(rt, ctx, 0x08B855E0u, {record + 0x44u, text});
        release_string(rt, ctx, text, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
        call_set(rt, ctx, kDestroy, {copy});
    }
    put8(rt, self, 0u);
    put8(rt, self + 8u, 0u);
    put(rt, self + 4u, 0u);
    const std::uint32_t top = word(rt, stack + 4u) - 4u;
    put(rt, stack + 4u, top);
    call_set(rt, ctx, kDestroy, {top});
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

// func_08C48EC4(self, source, target): the 16-byte iterator source is copied into the frame. Without a node in target
// (+0xC), func_08C48CDC(self, &copy, target, source->+0xC). Otherwise, unless target->+8 is source->+8: func_08C46DAC(
// self->+0xC, index of source->+8, self) when self->+0xC is set, then a tail jump to func_08C46DAC(target->+0xC, index of
// self->+8, self, self).
void func_08C48EC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    const std::uint32_t target = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t copy = frame.at(0u);
    const std::uint32_t last = word(rt, source + 0xCu);
    const std::uint32_t node = word(rt, source + 8u);
    put(rt, copy, word(rt, source));
    put(rt, copy + 4u, word(rt, source + 4u));
    put(rt, copy + 0xCu, last);
    put(rt, copy + 8u, node);
    if (word(rt, target + 0xCu) == 0u) {
        call_set(rt, ctx, 0x08C48CDCu, {self, copy, target, last});
        return;
    }
    if (word(rt, target + 8u) == node) return;
    const std::uint32_t current = word(rt, self + 0xCu);
    if (current != 0u) call_set(rt, ctx, 0x08C46DACu, {current, node_index(rt, self, node), self});
    tail_call(ctx, 0x08C46DACu, {word(rt, target + 0xCu), node_index(rt, self, word(rt, self + 8u)), self, self});
}

// func_0888EA68(self): when the byte self->+0x1D4 is set, frees what it owns: the 4 objects at +0x1A0 (func_088A7548,
// then the free func_08B64654), the 4 x 2 objects at +0x1B0 (rows of 8 bytes; func_088978B4, then the free), and
// self->+0x184 through func_08B61FC0, each slot cleared; then the byte is cleared.
void func_0888EA68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    if (byte_u(rt, self + 0x1D4u) == 0u) return;
    GuestFrame frame(ctx, 0x30u);
    for (std::uint32_t index = 0u; index < 4u; ++index) {
        const std::uint32_t object = word(rt, self + 0x1A0u + index * 4u);
        if (object == 0u) continue;
        call_set(rt, ctx, 0x088A7548u, {object});
        call_set(rt, ctx, 0x08B64654u, {object});
        put(rt, self + 0x1A0u + index * 4u, 0u);
    }
    for (std::uint32_t row = 0u; row < 4u; ++row) {
        for (std::uint32_t column = 0u; column < 2u; ++column) {
            const std::uint32_t slot = self + 0x1B0u + row * 8u + column * 4u;
            const std::uint32_t object = word(rt, slot);
            if (object == 0u) continue;
            call_set(rt, ctx, 0x088978B4u, {object});
            call_set(rt, ctx, 0x08B64654u, {object});
            put(rt, slot, 0u);
        }
    }
    const std::uint32_t block = word(rt, self + 0x184u);
    if (block != 0u) {
        call_set(rt, ctx, 0x08B61FC0u, {block});
        put(rt, self + 0x184u, 0u);
    }
    put8(rt, self + 0x1D4u, 0u);
}

// func_08AF8AB0(self): when func_08AF7FEC(self) agrees: func_08AF75A0(self->+0x48) and func_08AFCA04(self->+0x4C) when set;
// func_08AF8A50 on each 0x30-byte element of self->+0x38 and func_08B537BC on each 0x20-byte element of self->+0xA8 (when
// set; the count is the halfword self->+0x14, re-read each step); then bit 15 of the halfword self->+0xE is cleared.
void func_08AF8AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    if (call_set(rt, ctx, 0x08AF7FECu, {self}) == 0u) return;
    if (word(rt, self + 0x48u) != 0u) call_set(rt, ctx, 0x08AF75A0u, {word(rt, self + 0x48u)});
    if (word(rt, self + 0x4Cu) != 0u) call_set(rt, ctx, 0x08AFCA04u, {word(rt, self + 0x4Cu)});
    if (word(rt, self + 0x38u) != 0u) {
        std::uint32_t offset = 0u;
        for (std::uint32_t index = 0u; signed_of(index) < signed_of(half_u(rt, self + 0x14u)); ++index, offset += 0x30u) {
            call_set(rt, ctx, 0x08AF8A50u, {word(rt, self + 0x38u) + offset});
        }
    }
    if (word(rt, self + 0xA8u) != 0u) {
        for (std::uint32_t index = 0u; signed_of(index) < signed_of(half_u(rt, self + 0x14u)); ++index) {
            call_set(rt, ctx, 0x08B537BCu, {word(rt, self + 0xA8u) + (index << 5)});
        }
    }
    put16(rt, self + 0xEu, half_u(rt, self + 0xEu) & 0x7FFFu);
}

// func_0883B950(holder) -> a 64-bit value of the object o = holder->+0 (func_08A5BB7C(0x08C9BD48) when it is 0): when
// func_08A76F20(o, func_08A6BF34()) says o is of that kind, func_08931014 of the string o's virtual slot 0xC fills (the
// string is released after); otherwise o's virtual slot 0x50.
void func_0883B950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t holder = ctx.gpr[4];
    const std::uint32_t object = word(rt, holder);
    GuestFrame frame(ctx, 0x20u);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
    const std::uint32_t kind = call_set(rt, ctx, 0x08A6BF34u, {});
    const std::uint32_t matches = call_set(rt, ctx, 0x08A76F20u, {object, kind});
    const std::uint32_t current = word(rt, holder);
    if (current == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
    if (matches != 0u) {
        const std::uint32_t text = frame.at(4u);
        ctx.gpr[3] = word(rt, current);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
        call_set(rt, ctx, ctx.gpr[2], {text, current});
        const std::uint32_t low = call_set(rt, ctx, 0x08931014u, {word(rt, text)});
        const std::uint32_t high = ctx.gpr[3];
        release_string(rt, ctx, text, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
        ctx.gpr[2] = low;
        ctx.gpr[3] = high;
        return;
    }
    call_virtual_at(rt, ctx, current, 0x50u, {current});
}

// func_08B33790(out): a one-time network bring-up (the call count at 0x08D6920C; only the first call works): until it
// settles, it polls the Sony stubs func_08C7B108 / func_08C7B128 / func_08C7B140 / func_08C7B100 / func_08C7A848 /
// func_08C7B120 in the asm's order (the flag 0x08D69210 marks the one-time func_08C7B140(1, 0x08CB54E0)); when the state
// word at frame +4 has bit 0x10 and out is set, func_08C7A848(out, frame + 8) fills it.
void func_08B33790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kCount = 0x08D6920Cu;
    constexpr std::uint32_t kStarted = 0x08D69210u;
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t count = word(rt, kCount) + 1u;
    put(rt, kCount, count);
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[4] = 1u;
    if (count != 1u) return;
    GuestFrame frame(ctx, 0x80u);
    for (;;) {
        if (call_set(rt, ctx, 0x08C7B108u, {}) == 0u && call_set(rt, ctx, 0x08C7B128u, {2u}) != 0u) continue;
        if (byte_u(rt, kStarted) == 0u) {
            if (call_set(rt, ctx, 0x08C7B140u, {1u, 0x08CB54E0u}) != 0u) continue;
            put8(rt, kStarted, 1u);
        }
        if (call_set(rt, ctx, 0x08C7B128u, {0x20u}) != 0u) continue;
        put(rt, frame.at(0u), 8u);
        if (call_set(rt, ctx, 0x08C7B100u, {frame.at(0u)}) != 0u) continue;
        if ((word(rt, frame.at(4u)) & 0x10u) != 0u) {
            if (out == 0u) return;
            if (call_set(rt, ctx, 0x08C7A848u, {out, frame.at(8u)}) == 0u) {
                if (call_set(rt, ctx, 0x08C7B120u, {}) != 0u) continue;
                return;
            }
        }
        call_set(rt, ctx, 0x08C7B128u, {4u});
    }
}

// func_08861B20(self, key, a2, a3, t0) -> r: func_08894098(o + 0x3F88, a2), func_08893C40(o + 0x3F90, a3) and
// func_088618E8(o, func_088D6310(key)) with o = self->+0; r = func_088DFB68(o->+0x5AC, key, t0, 0, 1). When r is set the
// byte o->+0x5A9 = 1, the callback block o->+0x5B8 gets {+0x20: 0x08861FD0, +0x24: 0x0885F550, +0x28: 0x08860C2C,
// +0x2C: 0x08860B3C, +0x30: self} and func_0885E7DC(self) runs.
void func_08861B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t key = ctx.gpr[5];
    const std::uint32_t third = ctx.gpr[6];
    const std::uint32_t fourth = ctx.gpr[7];
    const std::uint32_t fifth = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08894098u, {word(rt, self) + 0x3F88u, third});
    call_set(rt, ctx, 0x08893C40u, {word(rt, self) + 0x3F90u, fourth});
    const std::uint32_t owner = word(rt, self);
    const std::uint32_t mapped = call_set(rt, ctx, 0x088D6310u, {key});
    call_set(rt, ctx, 0x088618E8u, {owner, mapped});
    const std::uint32_t result = call_set(rt, ctx, 0x088DFB68u, {word(rt, word(rt, self) + 0x5ACu), key, fifth, 0u, 1u});
    if (result != 0u) {
        put8(rt, word(rt, self) + 0x5A9u, 1u);
        put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x30u, self);
        put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x2Cu, 0x08860B3Cu);
        const std::uint32_t block = word(rt, word(rt, self) + 0x5B8u);
        put(rt, block + 0x24u, 0x0885F550u);
        put(rt, block + 0x20u, 0x08861FD0u);
        put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x28u, 0x08860C2Cu);
        call_set(rt, ctx, 0x0885E7DCu, {self});
    }
    ctx.gpr[2] = result;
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

// func_0892063C(self): with K = the static float 0x08CF289C (set once to 0x3F860A92, about pi / 3, behind the guard
// 0x08CF2888) and o = func_089260EC(self->+8): a tail jump to func_089202A0(o; f12 = o's virtual slot 0x10, f13 = -K,
// f14 = -K when o's virtual slot 8 answers for 0x10, else K when it answers for 8, else 0; f15 = o's virtual slot 0x14).
void func_0892063C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kGuard = 0x08CF2888u;
    constexpr std::uint32_t kAngle = 0x08CF289Cu;
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    if (sext8(byte_u(rt, kGuard)) == 0u && call_set(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
        put(rt, kAngle, 0x3F860A92u);
        call_set(rt, ctx, 0x08B64494u, {kGuard});
    }
    const std::uint32_t object = call_set(rt, ctx, 0x089260ECu, {word(rt, self + 8u)});
    float turn = 0.0f;
    if (call_virtual_at(rt, ctx, object, 8u, {object, 8u}) != 0u) turn = float_at(rt, kAngle);
    if (call_virtual_at(rt, ctx, object, 8u, {object, 0x10u}) != 0u) turn = -float_at(rt, kAngle);
    const float angle = float_at(rt, kAngle);
    call_virtual_at(rt, ctx, object, 0x10u, {object});
    const float first = ctx.fpr[0];
    call_virtual_at(rt, ctx, object, 0x14u, {object});
    ctx.fpr[15] = ctx.fpr[0];
    ctx.fpr[12] = first;
    ctx.fpr[13] = -angle;
    ctx.fpr[14] = turn;
    tail_call(ctx, 0x089202A0u, {object});
}

// The MIPS `wsbh`: the bytes of each halfword swapped.
inline std::uint32_t swap_halves(std::uint32_t value) { return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu); }

// func_088A6FB4(self): with o = self->+0: the 64-bit e = func_08932558(o + 0x38 + 0x180 x o->+8 (signed byte));
// func_088A61A4(self); func_088A5A48(self, &x, &y) fills two frame words. o->+0x4BA = trunc(x x 10) and o->+0x4BC =
// trunc(func_088A5AE4(self, that) x 10000) (byte-swapped halfwords; func_088A5A0C(self, that) after); o->+0x4BE = the
// byte-swapped x word when func_08930EBC(e, &y, &x) succeeds, else 0xFFFF.
void func_088A6FB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t first = frame.at(4u);
    const std::uint32_t second = frame.at(0u);
    const std::uint32_t owner = word(rt, self);
    const std::uint32_t slot = sext8(byte_u(rt, owner + 8u));
    const std::uint32_t low = call_set(rt, ctx, 0x08932558u, {(slot << 9) - (slot << 7) + owner + 0x38u});
    const std::uint32_t high = ctx.gpr[3];
    call_set(rt, ctx, 0x088A61A4u, {self});
    call_set(rt, ctx, 0x088A5A48u, {self, first, second});
    // f0 keeps x x 10 across the call: the asm scales whatever f0 holds when func_088A5AE4 returns.
    ctx.fpr[0] = psp_mul(float_at(rt, first), 10.0f);
    const std::uint32_t tenths = ctx.fpu_float_to_word(ctx.fpr[0], 1u);
    ctx.fpr[1] = std::bit_cast<float>(tenths);
    put16(rt, word(rt, self) + 0x4BAu, swap_halves(tenths & 0xFFFFu));
    call_set(rt, ctx, 0x088A5AE4u, {self, tenths});
    ctx.fpr[0] = psp_mul(ctx.fpr[0], 10000.0f);
    const std::uint32_t scaled = ctx.fpu_float_to_word(ctx.fpr[0], 1u);
    ctx.fpr[1] = std::bit_cast<float>(scaled);
    put16(rt, word(rt, self) + 0x4BCu, swap_halves(scaled & 0xFFFFu));
    call_set(rt, ctx, 0x088A5A0Cu, {self, scaled});
    if (call_set(rt, ctx, 0x08930EBCu, {low, high, second, first}) != 0u) put16(rt, word(rt, self) + 0x4BEu, swap_halves(word(rt, first)));
    else put16(rt, word(rt, self) + 0x4BEu, 0xFFFFu);
}

// func_08ACD2EC(self, flag): over the self->+0x32C slots of 0xF0 bytes, each under its lock at +0x4A0: the byte +0x50C is
// set to 1 when flag & 0xFF, otherwise cleared, and then each slot's event at +0x448 is signalled by func_08B28C74.
void func_08ACD2EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t flag = ctx.gpr[5] & 0xFFu;
    if (signed_of(word(rt, self + 0x32Cu)) <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    for (std::uint32_t index = 0u; signed_of(index) < signed_of(word(rt, self + 0x32Cu)); ++index) {
        const std::uint32_t lock = self + 0x4A0u + index * 0xF0u;
        call_set(rt, ctx, kLock, {lock});
        put8(rt, self + 0x50Cu + index * 0xF0u, flag != 0u ? 1u : 0u);
        call_set(rt, ctx, kUnlock, {lock});
    }
    if (flag != 0u) return;
    for (std::uint32_t index = 0u; signed_of(index) < signed_of(word(rt, self + 0x32Cu)); ++index) {
        call_set(rt, ctx, 0x08B28C74u, {self + 0x448u + index * 0xF0u});
    }
}

// func_0885F550(self) -> a tail jump to func_088D4D24(o->+0x3F50->+0x7C), o = self->+0: first func_0885F46C(self) when the
// byte o->+0x3FDB is set; o->+0x5B8->+0x34 and o->+0x3FD4 are cleared; when the byte d->+0x26 of d = o->+0x5AC is set, each
// of the 8 records of 24 bytes at o + 0x3E90 has +9 (byte) = -1 and, by its signed key byte +8: none (-1) -> +0xA counts up;
// else +0x12 counts up, +9 = func_088DB118(d, key) (signed byte) and +0x10 counts up when that is 0.
void func_0885F550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    if (byte_u(rt, word(rt, self) + 0x3FDBu) != 0u) call_set(rt, ctx, 0x0885F46Cu, {self});
    put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x34u, 0u);
    put(rt, word(rt, self) + 0x3FD4u, 0u);
    const std::uint32_t device = word(rt, word(rt, self) + 0x5ACu);
    if (byte_u(rt, device + 0x26u) == 0u) return;
    for (std::uint32_t index = 0u; index < 8u; ++index) {
        const std::uint32_t record = word(rt, self) + 0x3E90u + index * 24u;
        const std::uint32_t key = sext8(byte_u(rt, record + 8u));
        put8(rt, record + 9u, 0xFFu);
        if (key == 0xFFFFFFFFu) {
            put16(rt, record + 0xAu, half_u(rt, record + 0xAu) + 1u);
            continue;
        }
        put16(rt, record + 0x12u, half_u(rt, record + 0x12u) + 1u);
        const std::uint32_t slot = sext8(call_set(rt, ctx, 0x088DB118u, {device, key}));
        put8(rt, record + 9u, slot);
        if (slot == 0u) put16(rt, record + 0x10u, half_u(rt, record + 0x10u) + 1u);
    }
    tail_call(ctx, 0x088D4D24u, {word(rt, word(rt, word(rt, self) + 0x3F50u) + 0x7Cu)});
}

// func_0888EC10(holder): holder->+0 = a new 0x1D8-byte block (func_08B62344) set up by func_088D65DC(+0x188),
// func_08894444(+0x190) and func_08893F7C(+0x198), with +0 = 0, +8..+0x17F zeroed (func_08B36018), +0x180, +0x184, the 4
// words at +0x1A0 and the 4 x 2 at +0x1B0 cleared, +0x1D0 = -1 and the byte +0x1D4 = 0; holder->+4 = the static object
// 0x08D75E90 (its vtable 0x08CC1D18 set once behind the guard 0x08D75E88).
void func_0888EC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kGuard = 0x08D75E88u;
    constexpr std::uint32_t kStatic = 0x08D75E90u;
    const std::uint32_t holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t block = call_set(rt, ctx, 0x08B62344u, {0x1D8u});
    call_set(rt, ctx, 0x088D65DCu, {block + 0x188u});
    call_set(rt, ctx, 0x08894444u, {block + 0x190u});
    call_set(rt, ctx, 0x08893F7Cu, {block + 0x198u});
    put(rt, block, 0u);
    call_set(rt, ctx, 0x08B36018u, {block + 8u, 0u, 0x178u});
    put(rt, block + 0x180u, 0u);
    put(rt, block + 0x184u, 0u);
    for (std::uint32_t index = 0u; index < 4u; ++index) put(rt, block + 0x1A0u + index * 4u, 0u);
    for (std::uint32_t row = 0u; row < 4u; ++row) {
        for (std::uint32_t column = 0u; column < 2u; ++column) put(rt, block + 0x1B0u + row * 8u + column * 4u, 0u);
    }
    put(rt, block + 0x1D0u, 0xFFFFFFFFu);
    put8(rt, block + 0x1D4u, 0u);
    put(rt, holder, block);
    if (sext8(byte_u(rt, kGuard)) == 0u && call_set(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
        put(rt, kStatic, 0x08CC1D18u);
        call_set(rt, ctx, 0x08B64494u, {kGuard});
    }
    put(rt, holder + 4u, kStatic);
}

// func_08B2EEB8(state): by state->+0: 1 -> when state->+8 is set, a path is built in a 0x100-byte frame buffer
// (func_08B23928 with 0x08CB5488, func_08B23A70 with state->+8, func_08B1CD8C with 0x08C93A74) and copied down
// (func_08B0EB48); the Sony stub func_08C7A900(path, 0, 0) is retried (func_08B2E064 between tries) until it gives a
// positive handle, kept at state->+0x10 and passed to func_08C7A8E8(handle, 0, 0, 0, 0); the byte state->+4 = 1.
// 2 -> r = func_08C7B168(state->+0xC); the byte state->+4 = 1 when r >= 0 (0x80111102 and 0x80020139 leave it).
void func_08B2EEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t state = ctx.gpr[4];
    const std::uint32_t mode = word(rt, state);
    if (mode != 1u && mode != 2u) return;
    GuestFrame frame(ctx, 0x220u);
    if (mode == 2u) {
        const std::uint32_t result = call_set(rt, ctx, 0x08C7B168u, {word(rt, state + 0xCu)});
        if (result == 0x80111102u || result == 0x80020139u) return;
        if (signed_of(result) >= 0) put8(rt, state + 4u, 1u);
        return;
    }
    if (word(rt, state + 8u) == 0u) return;
    const std::uint32_t builder = frame.at(0x100u);
    put(rt, builder + 4u, 0x100u);
    put(rt, builder, frame.at(0x10Cu));
    put(rt, builder + 8u, 0u);
    put8(rt, frame.at(0x10Cu), 0u);
    call_set(rt, ctx, 0x08B23928u, {builder, 0x08CB5488u});
    call_set(rt, ctx, 0x08B23A70u, {builder, word(rt, state + 8u)});
    call_set(rt, ctx, 0x08B1CD8Cu, {builder, 0x08C93A74u});
    call_set(rt, ctx, 0x08B0EB48u, {word(rt, builder), frame.at(0u), 0x100u});
    std::uint32_t handle;
    while (signed_of(handle = call_set(rt, ctx, 0x08C7A900u, {frame.at(0u), 0u, 0u})) <= 0) call_set(rt, ctx, 0x08B2E064u, {handle});
    put(rt, state + 0x10u, handle);
    call_set(rt, ctx, 0x08C7A8E8u, {handle, 0u, 0u, 0u, 0u});
    put8(rt, state + 4u, 1u);
}

// func_08AD31E0(self): resets a state block: func_08AD16C0(self), func_08AD1098(self + 0x1D0); +0x260 = 50.0, the floats
// +0x250..+0x25C, +0x264 and +0x268 = 1.0, the byte +0x27A = 1 and +0x26C..+0x279 cleared; func_08AD0FAC(self + 0x27C);
// +0x29C = a new 0xA0-byte block (func_08B62344) set up by func_08AD6AB8(block, 0x80, 0x18); +0x2A0 = the static object
// 0x08D77268 (vtable 0x08CD6CF0 set once behind the guard 0x08D77260); func_08C3DECC(self + 0x2A4),
// func_08B28DCC(self + 0x40B0); +0x240 = 1.0.
void func_08AD31E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kGuard = 0x08D77260u;
    constexpr std::uint32_t kStatic = 0x08D77268u;
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08AD16C0u, {self});
    call_set(rt, ctx, 0x08AD1098u, {self + 0x1D0u});
    put_float(rt, self + 0x260u, 50.0f);
    for (const std::uint32_t offset : {0x268u, 0x250u, 0x254u, 0x258u, 0x25Cu, 0x264u}) put_float(rt, self + offset, 1.0f);
    put8(rt, self + 0x27Au, 1u);
    put(rt, self + 0x26Cu, 0u);
    for (std::uint32_t offset = 0x270u; offset <= 0x276u; offset += 2u) put16(rt, self + offset, 0u);
    put8(rt, self + 0x278u, 0u);
    put8(rt, self + 0x279u, 0u);
    call_set(rt, ctx, 0x08AD0FACu, {self + 0x27Cu});
    const std::uint32_t block = call_set(rt, ctx, 0x08B62344u, {0xA0u});
    call_set(rt, ctx, 0x08AD6AB8u, {block, 0x80u, 0x18u});
    put(rt, self + 0x29Cu, block);
    if (sext8(byte_u(rt, kGuard)) == 0u && call_set(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
        put(rt, kStatic, 0x08CD6CF0u);
        call_set(rt, ctx, 0x08B64494u, {kGuard});
    }
    put(rt, self + 0x2A0u, kStatic);
    call_set(rt, ctx, 0x08C3DECCu, {self + 0x2A4u});
    call_set(rt, ctx, 0x08B28DCCu, {self + 0x40B0u});
    put_float(rt, self + 0x240u, 1.0f);
}

// func_08B1A284(self): func_08B2E924(self), then a tail jump to func_08B1A17C(self).
void func_08B1A284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B2E924u, {self});
    tail_call(ctx, 0x08B1A17Cu, {self});
}

// func_0881BAC0(self, a1, low, high, value) -> 0 when one of the 30 entries of 8 bytes at self + 0x354 already holds the
// 64-bit key (low, high) (func_088A5EE0) with func_088A6164 equal to value; otherwise 1 after the first empty entry (key
// -1) -- or, when there is none, the last one after func_0881ACC0(self, 1, 1) -- gets a frame record built by
// func_088A79AC / func_088A58A4(rec, 0, low, high) / func_088A599C(rec, value), assigned by func_088A6C18 and destroyed
// by func_088A7548.
void func_0881BAC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t low = ctx.gpr[6];
    const std::uint32_t high = ctx.gpr[7];
    const std::uint32_t value = ctx.gpr[8];
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), value);
    std::uint32_t slot = 29u;
    bool found = false;
    for (std::uint32_t index = 0u; index < 30u; ++index) {
        const std::uint32_t entry = self + 0x354u + index * 8u;
        const std::uint32_t key_low = call_set(rt, ctx, 0x088A5EE0u, {entry});
        const std::uint32_t key_high = ctx.gpr[3];
        const std::uint32_t current = call_set(rt, ctx, 0x088A6164u, {entry});
        if (key_low == 0xFFFFFFFFu && key_high == 0xFFFFFFFFu) {
            slot = index;
            found = true;
            break;
        }
        if (key_low == low && key_high == high && word(rt, frame.at(0x10u)) == current) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    if (!found) call_set(rt, ctx, 0x0881ACC0u, {self, 1u, 1u});
    const std::uint32_t record = frame.at(0u);
    call_set(rt, ctx, 0x088A79ACu, {record, 0u});
    call_set(rt, ctx, 0x088A58A4u, {record, ctx.gpr[5], low, high});
    call_set(rt, ctx, 0x088A599Cu, {record, word(rt, frame.at(0x10u))});
    call_set(rt, ctx, 0x088A6C18u, {self + 0x354u + slot * 8u, record});
    call_set(rt, ctx, 0x088A7548u, {record});
    ctx.gpr[2] = 1u;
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

// func_089AEF20(a0, a1, mode, args): nothing unless mode is 2 (v0 = 2). With r the word of the value object func_089C9C34
// fills (func_08A5BB7C(0x08CA518C) when 0): func_089C8C70(r, &a, &b), a and b the strings args->+0's and args->+4's virtual
// slot 0xC fill (func_08A5BB7C(0x08CA50BC) first for a null object); b, a and the value object are released after.
void func_089AEF20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t args = ctx.gpr[7];
    ctx.gpr[2] = 2u;
    if (ctx.gpr[6] != 2u) return;
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t source = frame.at(0xCu);
    const std::uint32_t first = frame.at(8u);
    const std::uint32_t second = frame.at(4u);
    call_set(rt, ctx, 0x089C9C34u, {source});
    const std::uint32_t record = word(rt, source);
    if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA518Cu});
    const auto fill = [&](std::uint32_t text, std::uint32_t address) {
        const std::uint32_t object = word(rt, address);
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA50BCu});
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
        call_set(rt, ctx, ctx.gpr[2], {text, object});
    };
    fill(first, args);
    fill(second, args + 4u);
    call_set(rt, ctx, 0x089C8C70u, {record, first, second});
    release_string(rt, ctx, second, 0x08D74FD0u, 0x08B8542Cu, frame.at(1u));
    release_string(rt, ctx, first, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    call_set(rt, ctx, kDestroy, {source});
}

// func_08B66FBC(f12 = x, f13 = y) -> f0: the libm two-argument wrapper with SVID error handling: r = func_08B6A844(x, y);
// unless the mode word at 0x08C96698 is -1 or y or x is NaN (func_08B6ECB0), x = y = 0 raises a domain error record
// {type 1, name 0x08CB5E4C, arg1 = (double) x, arg2 = (double) y, retval 0, err 0}: in mode 2, or when func_08B6E524
// (matherr) does not handle it, errno (func_08B77D40) = 0x21 (EDOM); a nonzero record err goes to errno too; the result
// is (float) retval.
void func_08B66FBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const float y = ctx.fpr[13];
    GuestFrame frame(ctx, 0x50u);
    call_setf(rt, ctx, 0x08B6A844u, {}, {x, y});
    const float result = ctx.fpr[0];
    const std::uint32_t mode = word(rt, 0x08C96698u);
    const auto keep = [&] { ctx.fpr[0] = result; };
    if (mode == 0xFFFFFFFFu) return keep();
    if (call_setf(rt, ctx, 0x08B6ECB0u, {}, {y}).v0 != 0u) return keep();
    if (call_setf(rt, ctx, 0x08B6ECB0u, {}, {x}).v0 != 0u) return keep();
    if (!(y == 0.0f) || !(x == 0.0f)) return keep();
    const std::uint32_t record = frame.at(0u);
    const std::uint32_t x_low = call_setf(rt, ctx, 0x08B70F28u, {}, {x}).v0;
    put(rt, record + 8u, x_low);
    put(rt, record + 0xCu, ctx.gpr[3]);
    const std::uint32_t y_low = call_setf(rt, ctx, 0x08B70F28u, {}, {y}).v0;
    put(rt, record + 0x10u, y_low);
    put(rt, record + 0x14u, ctx.gpr[3]);
    put(rt, record, 1u);
    put(rt, record + 4u, 0x08CB5E4Cu);
    put(rt, record + 0x20u, 0u);
    put(rt, record + 0x18u, 0u);
    put(rt, record + 0x1Cu, 0u);
    if (mode == 2u || call_set(rt, ctx, 0x08B6E524u, {record}) == 0u) put(rt, call_set(rt, ctx, 0x08B77D40u, {}), 0x21u);
    if (word(rt, record + 0x20u) != 0u) {
        const std::uint32_t error = call_set(rt, ctx, 0x08B77D40u, {});
        put(rt, error, word(rt, record + 0x20u));
    }
    call_set(rt, ctx, 0x08B71EC8u, {word(rt, record + 0x18u), word(rt, record + 0x1Cu)});
}

// func_08937918(self, a1, a2, a3, out) -> a buffer with a file's data, or 0: unless func_0893656C(self, a1, a2, a3) is set,
// v = func_08936578(self, .., a2, a3) and i = func_08939920(self + 0x1F4, v) (-1 -> 0) name the entry
// e = func_08938EF0(self + 0x1F4, i); the file self + 0xC + the suffix 0x08CA2220 (func_08B7BB6C / func_08B7B9AC into a
// frame path) is opened (func_08B0C99C on a frame file object from func_08B0CC04); when that works, it seeks to e->+4
// (func_08B0C5C0), e->+8 bytes go into a buffer from func_08937AF4 (func_08B0C650), the file is closed (func_08B0C778) and
// out = the size. func_08B0C808 ends the file object.
void func_08937918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t third = ctx.gpr[6];
    const std::uint32_t fourth = ctx.gpr[7];
    const std::uint32_t out = ctx.gpr[8];
    const std::uint32_t table = self + 0x1F4u;
    GuestFrame frame(ctx, 0x240u);
    const std::uint32_t skip = call_set(rt, ctx, 0x0893656Cu, {});
    const std::uint32_t name = call_set(rt, ctx, 0x08936578u, {self, ctx.gpr[5], third, fourth});
    ctx.gpr[2] = 0u;
    if (skip != 0u) return;
    const std::uint32_t index = call_set(rt, ctx, 0x08939920u, {table, name});
    if (index == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t entry = call_set(rt, ctx, 0x08938EF0u, {table, index});
    const std::uint32_t file = frame.at(0x108u);
    const std::uint32_t path = frame.at(8u);
    call_set(rt, ctx, 0x08B0CC04u, {file});
    call_set(rt, ctx, 0x08B7BB6Cu, {path, self + 0xCu});
    call_set(rt, ctx, 0x08B7B9ACu, {path, 0x08CA2220u});
    std::uint32_t buffer = 0u;
    if (signed_of(call_set(rt, ctx, 0x08B0C99Cu, {file, path, 0u, 0u})) >= 0) {
        call_set(rt, ctx, 0x08B0C5C0u, {file, 0u, word(rt, entry + 4u), 0u});
        buffer = call_set(rt, ctx, 0x08937AF4u, {word(rt, entry + 8u)});
        put(rt, frame.at(4u), word(rt, entry + 8u));
        put(rt, frame.at(0u), buffer);
        call_set(rt, ctx, 0x08B0C650u, {file, frame.at(0u)});
        call_set(rt, ctx, 0x08B0C778u, {file});
        put(rt, out, word(rt, entry + 8u));
    } else {
        ctx.gpr[5] = 0u;
    }
    call_set(rt, ctx, 0x08B0C808u, {file});
    ctx.gpr[2] = buffer;
}

// func_08B82420() -> 0, or 0x80440001 when already started (the flag 0x08D72E4C) or a kernel object cannot be made: the
// pointers 0x08D740E4 / 0x08D740E0 are set to 0x08D72E54 / 0x08D72EC4, the 0x200-byte areas at 0x08D73CD4 and 0x08D73ED4
// cleared, and the Sony stub func_08C7ABB0(-1, size, 0) makes one object of 0x1C0 (kept at 0x08D740D8) and three of 0x100
// (0x08D740EC..); on a failure the ones made are released by func_08C7ABB8 (the asm passes their indices).
void func_08B82420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kStarted = 0x08D72E4Cu;
    constexpr std::uint32_t kFailed = 0x80440001u;
    ctx.gpr[2] = kFailed;
    if (word(rt, kStarted) != 0u) return;
    GuestFrame frame(ctx, 0x20u);
    put(rt, 0x08D740E4u, 0x08D72E54u);
    put(rt, 0x08D740E0u, 0x08D72EC4u);
    for (std::uint32_t offset = 0u; offset < 0x200u; ++offset) put8(rt, 0x08D73CD4u + offset, 0u);
    for (std::uint32_t offset = 0u; offset < 0x200u; ++offset) put8(rt, 0x08D73ED4u + offset, 0u);
    const std::uint32_t main = call_set(rt, ctx, 0x08C7ABB0u, {0xFFFFFFFFu, 0x1C0u, 0u});
    put(rt, 0x08D740D8u, main);
    if (signed_of(main) < 0) {
        ctx.gpr[2] = kFailed;
        return;
    }
    for (std::int32_t index = 0; index < 3; ++index) {
        const std::uint32_t handle = call_set(rt, ctx, 0x08C7ABB0u, {0xFFFFFFFFu, 0x100u, 0u});
        put(rt, 0x08D740ECu + static_cast<std::uint32_t>(index) * 4u, handle);
        if (signed_of(handle) < 0) {
            for (std::int32_t made = index - 1; made >= 0; --made) call_set(rt, ctx, 0x08C7ABB8u, {static_cast<std::uint32_t>(made)});
            call_set(rt, ctx, 0x08C7ABB8u, {word(rt, 0x08D740D8u)});
            ctx.gpr[2] = kFailed;
            return;
        }
    }
    put(rt, kStarted, 1u);
    ctx.gpr[2] = 0u;
}

// The size in bytes of a bit vector of `bits` bits: whole 32-bit words.
inline std::uint32_t bit_bytes(std::uint32_t bits) { return ((bits + 0x1Fu) >> 5) << 2; }

// func_088B4178(self, stream): func_088B4080(self, 1); a count n (func_08BB1668) of bytes follows (func_08BB1694 each):
// those that fit (index < self->+4) go to self->+0, and +0x10 (halfword) tracks the length up to the last non-negative
// byte. Then, when n is nonzero, an n-bit vector read into a temporary block (func_08B6461C, func_088BA534) is copied over
// the bit vector at self + 8 (the smaller of both sizes; func_08B79A88) and freed (func_08B61FC0). Last, two bytes go to
// self + 0x12 (func_08BB1694) and self + 0x13 (func_08BB16C0).
void func_088B4178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t byte_slot = frame.at(0u);
    const std::uint32_t count_slot = frame.at(4u);
    const std::uint32_t vector = frame.at(8u);
    call_set(rt, ctx, 0x088B4080u, {self, 1u});
    call_set(rt, ctx, 0x08BB1668u, {stream, count_slot});
    if (word(rt, count_slot) != 0u) {
        for (std::uint32_t index = 0u; index < word(rt, count_slot); ++index) {
            call_set(rt, ctx, 0x08BB1694u, {stream, byte_slot});
            if (index < word(rt, self + 4u)) {
                put8(rt, word(rt, self) + index, byte_u(rt, byte_slot));
                if (signed_of(sext8(byte_u(rt, byte_slot))) >= 0) put16(rt, self + 0x10u, index + 1u);
            }
        }
        const std::uint32_t bits = word(rt, count_slot);
        if (bits != 0u) {
            put(rt, vector + 4u, bits);
            put(rt, vector, 0u);
            const std::uint32_t block = call_set(rt, ctx, 0x08B6461Cu, {bit_bytes(bits)});
            put(rt, vector, block);
            call_set(rt, ctx, 0x088BA534u, {stream, block, bit_bytes(word(rt, vector + 4u))});
            const std::uint32_t mine = bit_bytes(word(rt, self + 0xCu));
            const std::uint32_t theirs = bit_bytes(word(rt, vector + 4u));
            call_set(rt, ctx, 0x08B79A88u, {word(rt, self + 8u), word(rt, vector), mine < theirs ? mine : theirs});
            if (word(rt, vector) != 0u) call_set(rt, ctx, 0x08B61FC0u, {word(rt, vector)});
            put(rt, vector, 0u);
            put(rt, vector + 4u, 0u);
        }
    }
    const std::uint32_t next = call_set(rt, ctx, 0x08BB1694u, {stream, self + 0x12u});
    call_set(rt, ctx, 0x08BB16C0u, {next, self + 0x13u});
}

// func_08BBEA18(list): sweeps the circular list at list (next at +0): every node whose byte +0x14 is clear and whose shared
// object +0x10 is null or has no uses (+4) is unlinked (func_08B5C094) and freed: its chain at +0x18 (next at +4) is
// walked, each element handed to func_08BBD1B8(node + 0x18, &(element, previous)) and deleted through its virtual slot
// 4; the shared object's weak count (+8) steps down (slot 0xC on the last); the string at +8 is released (empty rep
// 0x08D75298, func_08B93554); then func_08B35254(node).
void func_08BBEA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t list = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    for (std::uint32_t node = word(rt, list); node != list;) {
        const std::uint32_t next = word(rt, node);
        const std::uint32_t shared = word(rt, node + 0x10u);
        if (byte_u(rt, node + 0x14u) != 0u || (shared != 0u && word(rt, shared + 4u) != 0u)) {
            node = next;
            continue;
        }
        call_set(rt, ctx, 0x08B5C094u, {node});
        std::uint32_t previous = 0u;
        for (std::uint32_t element = word(rt, node + 0x18u); element != 0u;) {
            const std::uint32_t following = word(rt, element + 4u);
            put(rt, frame.at(4u), element);
            put(rt, frame.at(8u), previous);
            const std::uint32_t low = call_set(rt, ctx, 0x08BBD1B8u, {node + 0x18u, frame.at(4u)});
            const std::uint32_t high = ctx.gpr[3];
            put(rt, frame.at(0xCu), low);
            put(rt, frame.at(0x10u), high);
            put(rt, frame.at(0x20u), low);
            put(rt, frame.at(0x24u), high);
            call_virtual_at(rt, ctx, element, 4u, {element});
            previous = element;
            element = following;
        }
        const std::uint32_t object = word(rt, node + 0x10u);
        if (object != 0u) {
            const std::uint32_t old = word(rt, object + 8u);
            put(rt, object + 8u, old - 1u);
            ctx.gpr[3] = object + 8u;
            ctx.gpr[5] = old;
            ctx.gpr[2] = 1u;
            if (old == 1u) call_virtual_at(rt, ctx, object, 0xCu, {object});
        }
        release_string(rt, ctx, node + 8u, 0x08D75298u, 0x08B93554u, frame.at(0u));
        call_set(rt, ctx, 0x08B35254u, {node});
        node = next;
    }
}

// A one-time static: when the guard byte is clear and func_08B6441C acquires it, `init` runs and func_08B64494 releases it.
template <typename Init>
inline void once(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, Init init) {
    if (sext8(byte_u(rt, guard)) != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    init();
    call_set(rt, ctx, 0x08B64494u, {guard});
}

// func_08B93734(object) -> 0 for a null object, otherwise a tail jump to func_08B93430(object, its virtual slot 8 (the
// dynamic type), the static type record 0x08D752B8, 0) (a dynamic cast); the type records 0x08D752A8 and 0x08D752B8
// ({0, name, vtable 0x08CBF670}, the second also pointing at the first from 0x08D752C4) are built once behind their
// guards 0x08D75068 / 0x08D750F0 / 0x08D75060.
void func_08B93734(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = ctx.gpr[4];
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t type = call_virtual_at(rt, ctx, object, 8u, {object});
    once(rt, ctx, 0x08D75068u, [&] {
        once(rt, ctx, 0x08D750F0u, [&] {
            put(rt, 0x08D752A8u + 8u, 0x08CBF670u);
            put(rt, 0x08D752A8u + 4u, 0x08D752B4u);
            put(rt, 0x08D752A8u, 0u);
        });
        put(rt, 0x08D752C4u, 0x08D752A8u);
    });
    once(rt, ctx, 0x08D75060u, [&] {
        put(rt, 0x08D752B8u + 8u, 0x08CBF670u);
        put(rt, 0x08D752B8u + 4u, 0x08D752C4u);
        put(rt, 0x08D752B8u, 0u);
    });
    tail_call(ctx, 0x08B93430u, {object, type, 0x08D752B8u, 0u});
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
HOT111(0x0892063Cu, func_0892063C, Word);
// HOT111(0x088A6FB4u, func_088A6FB4, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08ACD2ECu, func_08ACD2EC, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x0885F550u, func_0885F550, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x0888EC10u, func_0888EC10, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B2EEB8u, func_08B2EEB8, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08AD31E0u, func_08AD31E0, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B1A284u, func_08B1A284, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x0881BAC0u, func_0881BAC0, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x089AEF20u, func_089AEF20, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT111(0x08B66FBCu, func_08B66FBC, Float);
// HOT111(0x08937918u, func_08937918, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B82420u, func_08B82420, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x088B4178u, func_088B4178, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08BBEA18u, func_08BBEA18, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT111(0x08B93734u, func_08B93734, Word);  // batch 111: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
