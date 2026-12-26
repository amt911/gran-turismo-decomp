// Hot batch 110: functions of 41-60 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_110 {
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

// func_08ABC388(name, argument) -> walks the list at 0x08D7718C (next at +0, object at +4): for each object whose virtual
// slot 8 (a name) func_08B35FD8 calls equal to name, its virtual slot 0x28 runs with argument, and a nonzero answer ends
// the walk and is the result; otherwise the last answer (0 when none ran).
void func_08ABC388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t name = ctx.gpr[4];
    const std::uint32_t argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    std::uint32_t result = 0u;
    for (std::uint32_t node = word(rt, 0x08D7718Cu); node != 0u; node = word(rt, node)) {
        const std::uint32_t object = word(rt, node + 4u);
        const std::uint32_t own = call_virtual_at(rt, ctx, object, 8u, {object});
        const std::uint32_t differs = call_set(rt, ctx, 0x08B35FD8u, {own, name});
        ctx.gpr[4] = object;
        ctx.gpr[5] = argument;
        if (differs != 0u) continue;
        result = call_virtual_at(rt, ctx, object, 0x28u, {object, argument});
        if (result != 0u) break;
    }
    ctx.gpr[2] = result;
}

// func_08AC7EDC(self): a worker loop: func_08B2E0B0(), then func_08B28C44(self->+4) waits; it ends when the byte self->+0xC
// is clear. Each round takes (function +0x10, argument +0x14, value +0x18) under the lock self->+8, runs
// func_08B2E0EC(value) and function(argument) when set, then under the lock clears the byte +0xD and signals
// func_08B28BE8(lock).
void func_08AC7EDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    for (;;) {
        call_set(rt, ctx, 0x08B2E0B0u, {});
        call_set(rt, ctx, 0x08B28C44u, {word(rt, self + 4u)});
        if (byte_u(rt, self + 0xCu) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        std::uint32_t lock = word(rt, self + 8u);
        call_set(rt, ctx, 0x08B34888u, {lock});
        const std::uint32_t value = word(rt, self + 0x18u);
        const std::uint32_t argument = word(rt, self + 0x14u);
        const std::uint32_t function = word(rt, self + 0x10u);
        call_set(rt, ctx, 0x08B34B24u, {lock});
        call_set(rt, ctx, 0x08B2E0ECu, {value});
        ctx.gpr[4] = argument;
        if (function != 0u) call_set(rt, ctx, function, {argument});
        lock = word(rt, self + 8u);
        call_set(rt, ctx, 0x08B34888u, {lock});
        put8(rt, self + 0xDu, 0u);
        call_set(rt, ctx, 0x08B28BE8u, {lock});
        call_set(rt, ctx, 0x08B34B24u, {lock});
    }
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
    if (rep == empty) {
        ctx.gpr[2] = empty;  // the original compares the rep with v0 = the empty rep, which a Word caller returns (synthetic cases)
        return;
    }
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// func_08877354(self): a string built at frame +4 by func_08AB85F0 goes through func_08AB856C, func_08B77BF4 (64 bits) and
// func_08B71EC8 to a float; when the count at frame +0xC is positive and e = func_088757B0(self, 0x08CA0074) is set,
// func_08AF4458(e + 0xC, f12 = that float). The string is released last (empty rep 0x08D75298, func_08B93554).
void func_08877354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t text = frame.at(4u);
    call_set(rt, ctx, 0x08AB85F0u, {text});
    const std::uint32_t value = call_set(rt, ctx, 0x08AB856Cu, {text});
    const std::uint32_t low = call_set(rt, ctx, 0x08B77BF4u, {value});
    call_set(rt, ctx, 0x08B71EC8u, {low, ctx.gpr[3]});
    const float number = ctx.fpr[0];
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x08CA0074u;
    if (signed_of(word(rt, frame.at(0xCu))) > 0) {
        const std::uint32_t entry = call_set(rt, ctx, 0x088757B0u, {self, 0x08CA0074u});
        ctx.gpr[4] = entry + 0xCu;
        ctx.fpr[12] = number;
        if (entry != 0u) call_setf(rt, ctx, 0x08AF4458u, {entry + 0xCu}, {number});
    }
    release_string(rt, ctx, text, 0x08D75298u, 0x08B93554u, frame.at(0u));
}

// func_088F90CC(self): for each of 4 slots whose bit in the mask word at self + 0x2C is clear, the two objects at
// self + 8 x slot + 4 and + 8 (when set) get their virtual slot 0x40.
void func_088F90CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    for (std::uint32_t slot = 0u; slot < 4u; ++slot) {
        ctx.gpr[2] = self + 0x2Cu + ((slot >> 5) << 2);
        if (((word(rt, ctx.gpr[2]) >> (slot & 31u)) & 1u) != 0u) continue;
        for (std::uint32_t part = 0u; part < 2u; ++part) {
            const std::uint32_t object = word(rt, self + slot * 8u + 4u + part * 4u);
            ctx.gpr[2] = object;
            if (object != 0u) call_virtual_at(rt, ctx, object, 0x40u, {object});
        }
    }
}

// A C++ pointer to member function as this compiler lays it out: the function (or vtable offset) and the adjustment << 1,
// bit 0 set when the function is virtual. Returns the function to call for `object`, and sets `self` to the adjusted
// object.
inline std::uint32_t member_function(psprecomp::Runtime &rt, std::uint32_t &object, std::uint32_t function, std::uint32_t adjustment) {
    object += static_cast<std::uint32_t>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) return word(rt, word(rt, object) + function);
    return function;
}

// func_08ACB3B4(self): under the lock at self + 0x60, polls s = func_08C7B1A8(). When the byte self->+0x8C is set and s is
// not 1-4: self->+0x90 = func_08C7B190(self->+0x94) (self->+0x8D = 1 when that is 0) and +0x8C is cleared. Otherwise
// s = 2 -> func_08C7B1D8(1); s = 3 -> func_08C7B1C0(); s = 0 with the byte +0x8D set -> it is cleared and func_08B34CA0
// signals the lock. The unlock (func_08B34B24) is a tail jump.
void func_08ACB3B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t lock = self + 0x60u;
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B34888u, {lock});
    const std::uint32_t state = call_set(rt, ctx, 0x08C7B1A8u, {});
    if (byte_u(rt, self + 0x8Cu) != 0u && !(state - 1u < 4u)) {
        const std::uint32_t handle = call_set(rt, ctx, 0x08C7B190u, {word(rt, self + 0x94u)});
        put(rt, self + 0x90u, handle);
        if (handle == 0u) put8(rt, self + 0x8Du, 1u);
        put8(rt, self + 0x8Cu, 0u);
    } else if (state == 2u) {
        call_set(rt, ctx, 0x08C7B1D8u, {1u});
    } else if (state == 3u) {
        call_set(rt, ctx, 0x08C7B1C0u, {});
    } else if (state == 0u && byte_u(rt, self + 0x8Du) != 0u) {
        put8(rt, self + 0x8Du, 0u);
        call_set(rt, ctx, 0x08B34CA0u, {lock});
    }
    tail_call(ctx, 0x08B34B24u, {lock});
}

// func_08ACEF04(self): a destructor body: vtable 0x08CD6B28; func_08ACDD14(self); func_08C7AD80(); func_08B2EE2C on
// self + 0x2C, + 0x18 and + 4; the two event groups at self + 0x420 (func_08B28DC4 on +0x4A0, func_08B28BE0 on +0x474 and
// +0x448, func_08B28DC4 on +0x420) and self + 0x334 (func_08B28DC4 on +0x3B8, func_08B28BE0 on +0x38C, +0x360 and +0x334);
// func_08B28DC4(self + 0x164); then a tail jump to func_08B0C808(self + 0x40).
void func_08ACEF04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t first = self + 0x420u;
    const std::uint32_t second = self + 0x334u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD6B28u);
    call_set(rt, ctx, 0x08ACDD14u, {self});
    call_set(rt, ctx, 0x08C7AD80u, {});
    call_set(rt, ctx, 0x08B2EE2Cu, {self + 0x2Cu});
    call_set(rt, ctx, 0x08B2EE2Cu, {self + 0x18u});
    call_set(rt, ctx, 0x08B2EE2Cu, {self + 4u});
    if (first != 0u && first != self + 0x510u) {
        call_set(rt, ctx, 0x08B28DC4u, {self + 0x4A0u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x474u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x448u});
        call_set(rt, ctx, 0x08B28DC4u, {first});
    }
    if (second != 0u && second != first) {
        call_set(rt, ctx, 0x08B28DC4u, {self + 0x3B8u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x38Cu});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x360u});
        call_set(rt, ctx, 0x08B28BE0u, {second});
    }
    call_set(rt, ctx, 0x08B28DC4u, {self + 0x164u});
    tail_call(ctx, 0x08B0C808u, {self + 0x40u});
}

// func_08AD3E70(): counts its calls at 0x08D404D0 and acts on the first only: a name is formatted by func_08B37640 with the
// pattern 0x08CB4A3C and func_08AD354C(), func_08B10204(record, name, 1) fills a 0x3C-byte record that is copied down the
// frame; its word +0x20 is kept at 0x08D404CC and goes to func_08AD3D7C.
void func_08AD3E70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kCount = 0x08D404D0u;
    const std::uint32_t count = word(rt, kCount) + 1u;
    put(rt, kCount, count);
    ctx.gpr[2] = 0x08D40000u;
    ctx.gpr[4] = 1u;
    if (count != 1u) return;
    GuestFrame frame(ctx, 0x490u);
    const std::uint32_t value = call_set(rt, ctx, 0x08AD354Cu, {1u});
    const std::uint32_t name = frame.at(0x40u);
    const std::uint32_t record = frame.at(0x440u);
    call_set(rt, ctx, 0x08B37640u, {name, 0x08CB4A3Cu, value});
    call_set(rt, ctx, 0x08B10204u, {record, name, 1u});
    for (std::uint32_t offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, frame.at(offset), word(rt, record + offset));
    const std::uint32_t handle = word(rt, frame.at(0x20u));
    put(rt, 0x08D404CCu, handle);
    call_set(rt, ctx, 0x08AD3D7Cu, {handle});
}

// func_08B0E6B0(self): under the lock at self + 4: self->+0xEC, +0x104 and +0x108 are cleared. With no list at
// self->+0xFC, the byte self->+0x68 is taken (and cleared) and self's virtual slot 0x24 runs; otherwise each node of the
// list (next at +8) has its object (+0)'s virtual slot 8 run and self->+0x104 counts them. After the unlock, a tail jump
// to func_08B0DEB0(self) when the taken byte was set.
void func_08B0E6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t lock = self + 4u;
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B34888u, {lock});
    const std::uint32_t list = word(rt, self + 0xFCu);
    put(rt, self + 0xECu, 0u);
    put(rt, self + 0x104u, 0u);
    put(rt, self + 0x108u, 0u);
    std::uint32_t pending = 0u;
    if (list == 0u) {
        pending = byte_u(rt, self + 0x68u);
        put8(rt, self + 0x68u, 0u);
        call_virtual_at(rt, ctx, self, 0x24u, {self});
    } else {
        for (std::uint32_t node = list; node != 0u; node = word(rt, node + 8u)) {
            const std::uint32_t object = word(rt, node);
            ctx.gpr[2] = word(rt, object);
            ctx.gpr[3] = word(rt, ctx.gpr[2] + 8u);
            call_set(rt, ctx, ctx.gpr[3], {object});
            put(rt, self + 0x104u, word(rt, self + 0x104u) + 1u);
        }
    }
    call_set(rt, ctx, 0x08B34B24u, {lock});
    if (pending != 0u) tail_call(ctx, 0x08B0DEB0u, {self});
}

// func_08B327AC(handle, mode) -> switches the mode kept at 0x08D69168: 1 at once when it is already mode. Otherwise
// func_08B324CC(handle, mode); mode 0 -> func_08B2DBF0(the word at 0x08CE0C80) and 1, the mode left unchanged; modes 1 and
// 2 first need func_08B322CC(handle) / func_08B3265C(handle) to succeed (0 otherwise); then the word at 0x08CE0C80 becomes
// max(it, func_08B2DC70()), func_08B2DBF0(0xDE) runs, the mode is stored and the result is 1.
void func_08B327AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kMode = 0x08D69168u;
    constexpr std::uint32_t kLevel = 0x08CE0C80u;
    const std::uint32_t handle = ctx.gpr[4];
    const std::uint32_t mode = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (word(rt, kMode) == mode) return;
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B324CCu, {});
    if (mode == 0u) {
        call_set(rt, ctx, 0x08B2DBF0u, {word(rt, kLevel)});
        ctx.gpr[2] = 1u;
        return;
    }
    if ((mode == 1u && call_set(rt, ctx, 0x08B322CCu, {handle}) == 0u) || (mode == 2u && call_set(rt, ctx, 0x08B3265Cu, {handle}) == 0u)) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t level = call_set(rt, ctx, 0x08B2DC70u, {});
    put(rt, kLevel, static_cast<std::uint32_t>(std::max(signed_of(level), signed_of(word(rt, kLevel)))));
    call_set(rt, ctx, 0x08B2DBF0u, {0xDEu});
    put(rt, kMode, mode);
    ctx.gpr[2] = 1u;
}

// func_088A61A4(self): once per owner o = self->+0 (unless the byte o->+0x4CC is set): a zeroed 0x1CB0-byte block from
// func_08B62344 becomes o->+0x4C8 and is set up: func_0892E51C(o + 0x38 + 0x180 x o->+8 (signed byte), block),
// func_08944100(block + 0x690, block, o + 0xC, -1), func_08951304(block, block + 0x1C30, block + 0x1B30, o + 0xC), and
// block->+0x1CAC = func_08948D04(block + 0x690, block + 0x1B30) (a float).
void func_088A61A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t owner = word(rt, self);
    ctx.gpr[2] = byte_u(rt, owner + 0x4CCu);
    if (ctx.gpr[2] != 0u) return;
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t block = call_set(rt, ctx, 0x08B62344u, {0x1CB0u});
    call_set(rt, ctx, 0x08B36018u, {block, 0u, 0x1CB0u});
    put(rt, owner + 0x4C8u, block);
    const std::uint32_t current = word(rt, self);
    const std::uint32_t slot = sext8(byte_u(rt, current + 8u));
    const std::uint32_t data = word(rt, current + 0x4C8u);
    call_set(rt, ctx, 0x0892E51Cu, {(slot << 9) - (slot << 7) + current + 0x38u, data});
    call_set(rt, ctx, 0x08944100u, {data + 0x690u, data, word(rt, self) + 0xCu, 0xFFFFFFFFu});
    call_set(rt, ctx, 0x08951304u, {data, data + 0x1C30u, data + 0x1B30u, word(rt, self) + 0xCu});
    call_set(rt, ctx, 0x08948D04u, {data + 0x690u, data + 0x1B30u});
    put_float(rt, data + 0x1CACu, ctx.fpr[0]);
}

// func_088692E8(self): sets up the two parts at self + 0x74 (p) and self + 0x1B0 (q): func_0887BD88(0x1000),
// func_08869254(self), func_08869D40(q), func_08869F64(q, 2, 1), func_0887ACB0(p, 1, 0, 0), func_0887ACD0(p, self + 0x80),
// then q's setters func_08869D04 (+0x90), D10 (+0x28), D1C (+0x1A0), CCC (self->+0x1BC), CE8 (self->+0x1C0), D28 (p) and
// E60 (0x08C9F630); a tail jump to func_08869D58(q).
void func_088692E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t first = self + 0x74u;
    const std::uint32_t second = self + 0x1B0u;
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x0887BD88u, {0x1000u});
    call_set(rt, ctx, 0x08869254u, {self});
    call_set(rt, ctx, 0x08869D40u, {second});
    call_set(rt, ctx, 0x08869F64u, {second, 2u, 1u});
    call_set(rt, ctx, 0x0887ACB0u, {first, 1u, 0u, 0u});
    call_set(rt, ctx, 0x0887ACD0u, {first, self + 0x80u});
    call_set(rt, ctx, 0x08869D04u, {second, self + 0x90u});
    call_set(rt, ctx, 0x08869D10u, {second, self + 0x28u});
    call_set(rt, ctx, 0x08869D1Cu, {second, self + 0x1A0u});
    call_set(rt, ctx, 0x08869CCCu, {second, word(rt, self + 0x1BCu)});
    call_set(rt, ctx, 0x08869CE8u, {second, word(rt, self + 0x1C0u)});
    call_set(rt, ctx, 0x08869D28u, {second, first});
    call_set(rt, ctx, 0x08869E60u, {second, 0x08C9F630u});
    tail_call(ctx, 0x08869D58u, {second});
}

// func_0885F46C(self) -> 1 at once (after func_08893664(o + 0x600)) when the byte o->+0x5AA is set, o = self->+0;
// otherwise r = func_088D7158(d, 1) with d = o->+0x5AC; func_08893664(o + 0x600), func_08B1C47C(), func_08889CF0(o + 0x4584);
// up to 50 waits of 10000 us (func_08B2E2B8) while func_088DA0BC(d) is busy; func_08917AB0(o + 0x5CC); then waits of
// 100000 us while it stays busy; the result is r.
void func_0885F46C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t owner = word(rt, self);
    const std::uint32_t device = word(rt, owner + 0x5ACu);
    GuestFrame frame(ctx, 0x20u);
    if (byte_u(rt, owner + 0x5AAu) != 0u) {
        call_set(rt, ctx, 0x08893664u, {owner + 0x600u});
        ctx.gpr[2] = 1u;
        return;
    }
    const std::uint32_t result = call_set(rt, ctx, 0x088D7158u, {device, 1u});
    call_set(rt, ctx, 0x08893664u, {word(rt, self) + 0x600u});
    call_set(rt, ctx, 0x08B1C47Cu, {});
    call_set(rt, ctx, 0x08889CF0u, {word(rt, self) + 0x4584u});
    for (std::uint32_t tries = 50u; tries != 0u;) {
        const std::uint32_t busy = call_set(rt, ctx, 0x088DA0BCu, {device});
        --tries;
        ctx.gpr[4] = 10000u;
        if (busy == 0u) break;
        call_set(rt, ctx, 0x08B2E2B8u, {10000u});
    }
    call_set(rt, ctx, 0x08917AB0u, {word(rt, self) + 0x5CCu});
    while (call_set(rt, ctx, 0x088DA0BCu, {device}) != 0u) call_set(rt, ctx, 0x08B2E2B8u, {100000u});
    ctx.gpr[4] = 100000u;
    ctx.gpr[2] = result;
}

inline std::uint32_t unaligned_word(psprecomp::Runtime &rt, std::uint32_t address) {
    return byte_u(rt, address) | byte_u(rt, address + 1u) << 8 | byte_u(rt, address + 2u) << 16 | byte_u(rt, address + 3u) << 24;
}

// The shared body of func_088BA534 / func_088F19DC (cursor, dst, size): reads size bytes at the byte cursor cursor->+0 into
// dst (1, 2, 4 and 8 bytes inline and unaligned, any other size through func_08B79A88(dst, cursor, size)) and advances it.
inline void read_at_cursor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t cursor = ctx.gpr[4];
    const std::uint32_t dst = ctx.gpr[5];
    const std::uint32_t size = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t source = word(rt, cursor);
    switch (size) {
    case 1u: put8(rt, dst, byte_u(rt, source)); break;
    case 2u: put16(rt, dst, byte_u(rt, source) | byte_u(rt, source + 1u) << 8); break;
    case 4u: put(rt, dst, unaligned_word(rt, source)); break;
    case 8u: {
        const std::uint32_t low = unaligned_word(rt, source);
        const std::uint32_t high = unaligned_word(rt, source + 4u);
        put(rt, dst, low);
        put(rt, dst + 4u, high);
        break;
    }
    default: call_set(rt, ctx, 0x08B79A88u, {dst, source, size}); break;
    }
    ctx.gpr[2] = word(rt, cursor) + size;
    put(rt, cursor, ctx.gpr[2]);
}

// func_088BA534(cursor, dst, size): read_at_cursor.
void func_088BA534(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_at_cursor(rt, ctx); }

// func_088F19DC(cursor, dst, size): read_at_cursor (a second copy of the same code).
void func_088F19DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { read_at_cursor(rt, ctx); }

// func_08B1F2B8(self) -> takes the first node of a lock-free queue (head part at self + 0x10, tail at self, the sentinel at
// self + 0x20), retrying until the compare-and-swap steps succeed: n = func_08B1F67C(self + 0x10, &tag),
// next = func_08B1F4DC(n); 0 when next is 0; the head moves with func_08B1F5DC(self + 0x10, n, next, tag, tag + 1), the
// tail is swung the same way when it still points at n; the sentinel is put back (func_08B1F1C4) and the loop goes on when
// n was it, otherwise n is the result.
void func_08B1F2B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t head = self + 0x10u;
    const std::uint32_t sentinel = self + 0x20u;
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t tag = frame.at(0u);
    for (;;) {
        const std::uint32_t node = call_set(rt, ctx, 0x08B1F67Cu, {head, tag});
        const std::uint32_t next = call_set(rt, ctx, 0x08B1F4DCu, {node});
        if ((call_set(rt, ctx, 0x08B1F4F4u, {head, node, word(rt, tag)}) & 0xFFu) == 0u) continue;
        if (next == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        if ((call_set(rt, ctx, 0x08B1F5DCu, {head, node, next, word(rt, tag), word(rt, tag) + 1u}) & 0xFFu) == 0u) continue;
        if (call_set(rt, ctx, 0x08B1F67Cu, {self, tag}) == node) {
            call_set(rt, ctx, 0x08B1F5DCu, {self, node, next, word(rt, tag), word(rt, tag) + 1u});
        }
        if (node != sentinel) {
            ctx.gpr[2] = node;
            return;
        }
        call_set(rt, ctx, 0x08B1F1C4u, {self, node});
    }
}

} // namespace hot_batch_110
} // namespace gt::game

#define HOT110(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_110::name, gt::ReturnKind::kind)
// HOT110(0x08ABC388u, func_08ABC388, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08AC7EDCu, func_08AC7EDC, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08877354u, func_08877354, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT110(0x088F90CCu, func_088F90CC, Word);
// HOT110(0x08ACB3B4u, func_08ACB3B4, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08ACEF04u, func_08ACEF04, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08AD3E70u, func_08AD3E70, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08B0E6B0u, func_08B0E6B0, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08B327ACu, func_08B327AC, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x088A61A4u, func_088A61A4, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x088692E8u, func_088692E8, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x0885F46Cu, func_0885F46C, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x088BA534u, func_088BA534, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x088F19DCu, func_088F19DC, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT110(0x08B1F2B8u, func_08B1F2B8, Word);  // batch 110: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
