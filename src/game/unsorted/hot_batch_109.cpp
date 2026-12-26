// Hot batch 109: functions of up to 40 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_109 {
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
inline std::uint32_t swapped(std::uint32_t value) { return __builtin_bswap32(value); }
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

// func_08AC0B50() -> tail jump to func_08B0E6B0(0x08CFFB80), a fixed object in .bss.
void func_08AC0B50(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, 0x08B0E6B0u, {0x08CFFB80u});
}

// func_08ADF910(...) -> func_08ADF880 with f12 = 0.0 and the other argument registers passed on.
void func_08ADF910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_setf(rt, ctx, 0x08ADF880u, {}, {0.0f});
}

// func_08B31960(...) -> func_08C7B1F8(...) == 1.
void func_08B31960(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t result = call_set(rt, ctx, 0x08C7B1F8u, {});
    ctx.gpr[2] = result == 1u ? 1u : 0u;
}

// func_08AD96D8(a0, f12): func_08AD95A0(a0, f12), then -> func_08AD95EC(0, f12).
void func_08AD96D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float value = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    call_setf(rt, ctx, 0x08AD95A0u, {}, {value});
    call_setf(rt, ctx, 0x08AD95ECu, {0u}, {value});
}

// func_08AD5524(self, pair) -> 1: func_08AD5394(self, pair); self->+0xC (byte) = 0, self->+4 = pair->+0, self->+8 = pair->+4.
void func_08AD5524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t pair = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08AD5394u, {});
    const std::uint32_t second = word(rt, pair + 4u);
    const std::uint32_t first = word(rt, pair);
    put8(rt, self + 0xCu, 0u);
    put(rt, self + 4u, first);
    put(rt, self + 8u, second);
    ctx.gpr[2] = 1u;
}

// func_08A30E48(target): func_08A97A6C(temp, func_08B31960(0x08D69170)) builds a value object that goes to target.
void func_08A30E48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t temporary = frame.at(0u);
    const std::uint32_t flag = call_set(rt, ctx, 0x08B31960u, {0x08D69170u});
    call_set(rt, ctx, 0x08A97A6Cu, {temporary, flag});
    keep_temporary(rt, ctx, target, temporary);
}

// func_08862BF8(self) -> 0 when func_08862A90(self) is 0; otherwise e = func_088915D4(self->+0 + 0x3F80),
// func_088DADAC(self->+0->+0x5AC, byte-swapped e->+0xE0), and 1.
void func_08862BF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    if (call_set(rt, ctx, 0x08862A90u, {}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t entry = call_set(rt, ctx, 0x088915D4u, {word(rt, self) + 0x3F80u});
    const std::uint32_t value = swapped(word(rt, entry + 0xE0u));
    call_set(rt, ctx, 0x088DADACu, {word(rt, word(rt, self) + 0x5ACu), value});
    ctx.gpr[2] = 1u;
}

// func_08B0E560(self, other): under the lock at self+4, other->+0x58 = self, func_08B1FBEC(self + 0xF8, other + 0x5C),
// self->+0xA4 = 0; the unlock (func_08B34B24) is a tail jump.
void func_08B0E560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t other = ctx.gpr[5];
    const std::uint32_t lock = self + 4u;
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B34888u, {lock});
    put(rt, other + 0x58u, self);
    call_set(rt, ctx, 0x08B1FBECu, {self + 0xF8u, other + 0x5Cu});
    put(rt, self + 0xA4u, 0u);
    tail_call(ctx, 0x08B34B24u, {lock});
}

// func_08B8DA64(a0, holder): nothing when holder is 0; when holder->+4 is set its virtual slot 0 runs with holder->+0 and
// both words are cleared; then a tail jump to func_08B64654(holder).
void func_08B8DA64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t holder = ctx.gpr[5];
    if (holder == 0u) return;
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = word(rt, holder + 4u);
    if (object != 0u) {
        call_virtual_at(rt, ctx, object, 0u, {object, word(rt, holder)});
        put(rt, holder + 4u, 0u);
        put(rt, holder, 0u);
    }
    tail_call(ctx, 0x08B64654u, {holder});
}

// func_088909BC(self, index) -> base + index x 32, where e = func_0888F550(self, index) and base = swapped(e->+0xDC),
// plus self->+0 when swapped(e->+4) is 0.
void func_088909BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t entry = call_set(rt, ctx, 0x0888F550u, {});
    std::uint32_t base = swapped(word(rt, entry + 0xDCu));
    if (swapped(word(rt, entry + 4u)) == 0u) base += word(rt, self);
    ctx.gpr[2] = base + (index << 5);
}

// func_08BF8B64(head): frees every node of the circular list at head (next at +0): its value object at +8 is destroyed and
// func_08A5BC54(node, 0xC, 4) releases the node.
void func_08BF8B64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t head = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    std::uint32_t node = word(rt, head);
    while (node != head) {
        const std::uint32_t next = word(rt, node);
        call_set(rt, ctx, kDestroy, {node + 8u});
        call_set(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
    }
}

// func_088F9C80(holder, key) -> the 15-bit signed value of the first (key, value) halfword pair in the array
// [holder->+0->+4, holder->+0->+8) whose signed key equals key, or -1.
void func_088F9C80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t table = word(rt, ctx.gpr[4]);
    const std::uint32_t end = word(rt, table + 8u);
    const std::uint32_t key = ctx.gpr[5];
    for (std::uint32_t entry = word(rt, table + 4u); entry != end; entry += 4u) {
        if (sext16(half_u(rt, entry)) == key) {
            ctx.gpr[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(half_u(rt, entry + 2u) << 17) >> 17);
            return;
        }
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// func_0888B5CC(self, byte, value): when self->+0x1C is 1, func_08891EF8(self->+0x14, byte); then func_088936A4(self->+0x18,
// message) with a frame message {0xB, byte at +8, value at +0xC}.
void func_0888B5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t byte = ctx.gpr[5] & 0xFFu;
    const std::uint32_t value = ctx.gpr[6];
    GuestFrame frame(ctx, 0xB0u);
    ctx.gpr[5] = byte;
    if (word(rt, self + 0x1Cu) == 1u) call_set(rt, ctx, 0x08891EF8u, {word(rt, self + 0x14u), byte});
    const std::uint32_t message = frame.at(0u);
    put8(rt, message + 8u, byte);
    put(rt, message + 0xCu, value);
    put(rt, message, 0xBu);
    call_set(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), message});
}

// func_088E0BE4(self, key) -> func_088F9C80(self->+0x5D4, key), after waiting on the lock at self + 0x5E8 (taken and
// released at once) unless both self->+0x5D0 and self->+0x5D4 are set.
void func_088E0BE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t key = ctx.gpr[5];
    const std::uint32_t lock = self + 0x5E8u;
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x5D0u) == 0u || word(rt, self + 0x5D4u) == 0u) {
        call_set(rt, ctx, kLock, {lock});
        call_set(rt, ctx, kUnlock, {lock});
    }
    tail_call(ctx, 0x088F9C80u, {word(rt, self + 0x5D4u), key});
}

// func_08AC45F4(): size = func_08C1A1B8(0x08CFFD10) x 0x9A00; func_08B2B760(0x08CFFCF4, func_08B2B4D8(0x80, size), size,
// 0x9A00); func_08B2EEB8(0x08CFFCB8); then a tail jump to func_08C7ACD0.
void func_08AC45F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t count = call_set(rt, ctx, 0x08C1A1B8u, {0x08CFFD10u});
    const std::uint32_t size = count * 0x9A00u;
    const std::uint32_t block = call_set(rt, ctx, 0x08B2B4D8u, {0x80u, size});
    call_set(rt, ctx, 0x08B2B760u, {0x08CFFCF4u, block, size, 0x9A00u});
    call_set(rt, ctx, 0x08B2EEB8u, {0x08CFFCB8u});
    tail_call(ctx, 0x08C7ACD0u, {});
}

// func_08ADC27C(a0, flag) -> 0 when func_08ADB278(a0, 0x08C90EA4) finds nothing; otherwise, while flag and the found
// record's +0x198 is positive, func_08AD96D8(f12 = 0); the result is (+0x198 > 0) at the end.
void func_08ADC27C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const bool flag = ctx.gpr[5] != 0u;
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t record = call_set(rt, ctx, 0x08ADB278u, {ctx.gpr[4], 0x08C90EA4u});
    if (record == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    for (;;) {
        const bool positive = signed_of(word(rt, record + 0x198u)) > 0;
        ctx.fpr[12] = 0.0f;
        if (!(flag && positive)) {
            ctx.gpr[2] = positive ? 1u : 0u;
            return;
        }
        call_setf(rt, ctx, 0x08AD96D8u, {}, {0.0f});
    }
}

// func_088DD870(self) -> how many of the first func_088D9F80(self) records (0x2F8 bytes each from self->+0xC0) have +4 == 1
// and a signed +0x1FC of at least -1.
void func_088DD870(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::int32_t count = signed_of(call_set(rt, ctx, 0x088D9F80u, {}));
    std::uint32_t matches = 0u;
    std::uint32_t offset = 0u;
    for (std::int32_t index = 0; index < count; ++index, offset += 0x2F8u) {
        const std::uint32_t record = word(rt, self + 0xC0u) + offset;
        if (word(rt, record + 4u) == 1u && signed_of(word(rt, record + 0x1FCu)) >= -1) ++matches;
    }
    ctx.gpr[2] = matches;
}

// func_08B34060(): once, while the word at 0x08D69274 is not positive, it becomes func_08B2ECAC(0x08CB54F0, 0x08B34270, 0)
// and func_08C7A820(0x08CB54FC, 0x02415821, &value, 4, 0, 0) gets it.
void func_08B34060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kHandle = 0x08D69274u;
    ctx.gpr[2] = word(rt, kHandle);
    if (signed_of(ctx.gpr[2]) > 0) return;
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t handle = call_set(rt, ctx, 0x08B2ECACu, {0x08CB54F0u, 0x08B34270u, 0u});
    put(rt, kHandle, handle);
    put(rt, frame.at(0u), handle);
    call_set(rt, ctx, 0x08C7A820u, {0x08CB54FCu, 0x02415821u, frame.at(0u), 4u, 0u, 0u});
}

// func_08A2B5DC(target): p = func_08B09A04(func_08B0979C()); func_08B3027C(p) when p->+4 (byte) is set; then
// func_08A97A6C(temp, func_08B327AC(0x08D69170, 0)) builds a value object that goes to target.
void func_08A2B5DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t temporary = frame.at(0u);
    const std::uint32_t object = call_set(rt, ctx, 0x08B0979Cu, {});
    const std::uint32_t part = call_set(rt, ctx, 0x08B09A04u, {object});
    ctx.gpr[4] = part;
    if (byte_u(rt, part + 4u) != 0u) call_set(rt, ctx, 0x08B3027Cu, {part});
    const std::uint32_t value = call_set(rt, ctx, 0x08B327ACu, {0x08D69170u, 0u});
    call_set(rt, ctx, 0x08A97A6Cu, {temporary, value});
    keep_temporary(rt, ctx, target, temporary);
}

// func_08AA22BC(result, holder) -> result: o = holder->+0 (func_08A5BB7C(0x08CB2B50) first when it is 0); the float of o's
// virtual slot 0x54 goes through func_08A87EEC into a value object handed to func_08A76ABC(result, temp).
void func_08AA22BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t result = ctx.gpr[4];
    const std::uint32_t object = word(rt, ctx.gpr[5]);
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t temporary = frame.at(0u);
    ctx.gpr[4] = 0x08CB2B50u;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    call_virtual_at(rt, ctx, object, 0x54u, {object});
    call_setf(rt, ctx, 0x08A87EECu, {temporary}, {ctx.fpr[0]});
    call_set(rt, ctx, 0x08A76ABCu, {result, temporary});
    call_set(rt, ctx, kDestroy, {temporary});
    ctx.gpr[2] = result;
}

// func_08AA2494(result, holder) -> result: like func_08AA22BC with the word of slot 0x3C through func_08A85B1C.
void func_08AA2494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t result = ctx.gpr[4];
    const std::uint32_t object = word(rt, ctx.gpr[5]);
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t temporary = frame.at(0u);
    ctx.gpr[4] = 0x08CB2B50u;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    const std::uint32_t value = call_virtual_at(rt, ctx, object, 0x3Cu, {object});
    call_set(rt, ctx, 0x08A85B1Cu, {temporary, value});
    call_set(rt, ctx, 0x08A76ABCu, {result, temporary});
    call_set(rt, ctx, kDestroy, {temporary});
    ctx.gpr[2] = result;
}

// func_08B2DEE4() -> (v0, v1) of func_08B2DE94(&b), or (-1, -1) when func_08C7B008(&a) or func_08C7B010(&b, &c) fails
// (func_08C7B000(&a, &c) between them); a, c and b sit at frame +0, +8 and +0x10.
void func_08B2DEE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t first = frame.at(0u);
    const std::uint32_t middle = frame.at(8u);
    const std::uint32_t last = frame.at(0x10u);
    const auto fail = [&ctx] {
        ctx.gpr[2] = 0xFFFFFFFFu;
        ctx.gpr[3] = 0xFFFFFFFFu;
    };
    if (call_set(rt, ctx, 0x08C7B008u, {first}) != 0u) {
        ctx.gpr[4] = first;
        ctx.gpr[5] = middle;
        return fail();
    }
    call_set(rt, ctx, 0x08C7B000u, {first, middle});
    if (call_set(rt, ctx, 0x08C7B010u, {last, middle}) != 0u) return fail();
    call_set(rt, ctx, 0x08B2DE94u, {last});
}

// The shared body of func_08894A88 / func_088966A8: func_088F891C(self, flag & 0xFF), then the 8-byte pair at self+pair
// copied to the frame goes to func_088B1658(&copy, flag ? value : 0), or to func_088B1418(&copy, value) when flag is set
// and value is negative.
inline void send_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pair) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t flag = ctx.gpr[5] & 0xFFu;
    const std::uint32_t value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x088F891Cu, {self, flag});
    const std::uint32_t copy = frame.at(0u);
    put(rt, copy, word(rt, self + pair));
    put(rt, copy + 4u, word(rt, self + pair + 4u));
    if (flag != 0u && signed_of(value) < 0) {
        call_set(rt, ctx, 0x088B1418u, {copy, value});
        return;
    }
    call_set(rt, ctx, 0x088B1658u, {copy, flag != 0u ? value : 0u});
}

// The shared body of func_088FDB9C / func_088FDC78 -> a float of a block tagged 'Gcif' (big-endian at +0): -1.0 unless the
// tag matches and index < func_088FDA60(block); otherwise the byte-swapped word at +field of func_088FDA84(block, index).
inline void tagged_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t field) {
    constexpr std::uint32_t kTag = 0x47636966u;
    const std::uint32_t block = ctx.gpr[4];
    const std::uint32_t index = ctx.gpr[5];
    ctx.fpr[0] = -1.0f;
    if (swapped(word(rt, block)) != kTag) {
        ctx.gpr[2] = kTag;
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t count = call_set(rt, ctx, 0x088FDA60u, {});
    ctx.fpr[0] = -1.0f;
    if (!(signed_of(index) < signed_of(count))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t entry = call_set(rt, ctx, 0x088FDA84u, {block, index});
    ctx.fpr[0] = std::bit_cast<float>(swapped(word(rt, entry + field)));
}

// func_08ADD674(self): with the counters at 0x08D40628: +0x40 goes down when self->+0x78 is set; when self->+0x70 is set,
// +0x48 goes down and func_08ADD504(self) runs; then, when neither +0x40 nor +0x44 is positive, func_08ADEB40(0).
void func_08ADD674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kCounters = 0x08D40628u;
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x78u) != 0u) put(rt, kCounters + 0x40u, word(rt, kCounters + 0x40u) - 1u);
    if (word(rt, self + 0x70u) != 0u) {
        put(rt, kCounters + 0x48u, word(rt, kCounters + 0x48u) - 1u);
        call_set(rt, ctx, 0x08ADD504u, {self});
    }
    ctx.gpr[2] = word(rt, kCounters + 0x40u);
    if (signed_of(ctx.gpr[2]) > 0) return;
    ctx.gpr[2] = word(rt, kCounters + 0x44u);
    ctx.gpr[4] = 0u;
    if (signed_of(ctx.gpr[2]) > 0) return;
    call_set(rt, ctx, 0x08ADEB40u, {0u});
}

// func_08B02FD4(list, link, other, item) -> link (a leaf): nothing when link is 0. When item->+0xE2 has bit 0x4000, a tail
// jump to func_08B02FA4(list, other, item). Otherwise item gets that bit, item->+0xEA = other->+0xEA and item->+0xEE =
// link->+0 (halfwords); link->+0 = item's index in list->+0 (0xF0-byte items: / 16, then exactly / 15 as the low word of
// the multiply by the inverse 0xEEEEEEEF), and the low 14 bits of link->+2 go up by one.
void func_08B02FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t list = ctx.gpr[4];
    const std::uint32_t link = ctx.gpr[5];
    const std::uint32_t other = ctx.gpr[6];
    const std::uint32_t item = ctx.gpr[7];
    ctx.gpr[2] = link;
    if (link == 0u) return;
    const std::uint32_t flags = half_u(rt, item + 0xE2u);
    if ((flags & 0x4000u) != 0u) return tail_call(ctx, 0x08B02FA4u, {list, other, item});
    put16(rt, item + 0xE2u, flags | 0x4000u);
    put16(rt, item + 0xEAu, half_u(rt, other + 0xEAu));
    put16(rt, item + 0xEEu, half_u(rt, link));
    const std::uint32_t units = static_cast<std::uint32_t>(signed_of(item - word(rt, list)) >> 4);
    const std::uint32_t count = half_u(rt, link + 2u);
    const std::uint32_t bumped = static_cast<std::uint32_t>(signed_of(count << 18) >> 18) + 1u;
    put16(rt, link, units * 0xEEEEEEEFu);
    put16(rt, link + 2u, (count & ~0x3FFFu) | (bumped & 0x3FFFu));
}

// func_088D3D10(self, holder) -> self: func_088D2F9C(self, holder); when e = func_088DA4B0(holder->+0) is set:
// self->+0x18 = func_088FDD68(e) (a float), func_088D390C(holder->+0->+0x61C, self, self + 0xC, 6; f12 = that, f13 = 0),
// self->+0x1C = func_088FD9D0(e) and self->+0x20 (byte) = 1.
void func_088D3D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x088D2F9Cu, {});
    const std::uint32_t entry = call_set(rt, ctx, 0x088DA4B0u, {word(rt, holder)});
    if (entry != 0u) {
        call_set(rt, ctx, 0x088FDD68u, {entry});
        const float value = ctx.fpr[0];
        put_float(rt, self + 0x18u, value);
        call_setf(rt, ctx, 0x088D390Cu, {word(rt, word(rt, holder) + 0x61Cu), self, self + 0xCu, 6u}, {value, 0.0f});
        const std::uint32_t result = call_set(rt, ctx, 0x088FD9D0u, {entry});
        put8(rt, self + 0x20u, 1u);
        put(rt, self + 0x1Cu, result);
    }
    ctx.gpr[2] = self;
}

// func_088D6114(left, right) -> 1 when the records left->+0 and right->+0 have the same words at +0x28 and +0x2C and the
// same byte at +0x4C, otherwise 0 (a leaf; the right pair is copied through its frame first).
void func_088D6114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t left = word(rt, ctx.gpr[4]);
    const std::uint32_t right = word(rt, ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), word(rt, right + 0x28u));
    put(rt, frame.at(4u), word(rt, right + 0x2Cu));
    const bool same = word(rt, left + 0x2Cu) == word(rt, frame.at(4u)) && word(rt, left + 0x28u) == word(rt, frame.at(0u)) &&
                      byte_u(rt, left + 0x4Cu) == byte_u(rt, right + 0x4Cu);
    ctx.gpr[2] = same ? 1u : 0u;
}

// func_08B1D860(key, fallback) -> the integer value of the entry func_08B1DEB4(0x08D68A94, key) finds, or fallback when
// there is none or its type (+0) is 6 or more: types 0-3 hold it at +8, type 4 a float at +8 (trunc.w.s), type 5 a 64-bit
// value at +8 / +0xC converted by func_08B71DC8.
void func_08B1D860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t key = ctx.gpr[4];
    const std::uint32_t fallback = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t found = call_set(rt, ctx, 0x08B1DEB4u, {0x08D68A94u, key});
    ctx.gpr[2] = fallback;
    if (found == 0u) return;
    const std::uint32_t entry = word(rt, found);
    if (entry == 0u || word(rt, entry) >= 6u) return;
    switch (word(rt, entry)) {
    case 4u: ctx.gpr[2] = ctx.fpu_float_to_word(float_at(rt, entry + 8u), 1u); break;
    case 5u: ctx.gpr[2] = call_set(rt, ctx, 0x08B71DC8u, {word(rt, entry + 8u), word(rt, entry + 0xCu)}); break;
    default: ctx.gpr[2] = word(rt, entry + 8u); break;
    }
}

} // namespace hot_batch_109
} // namespace gt::game

#define HOT109(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_109::name, gt::ReturnKind::kind)

// HOT109(0x08AC0B50u, func_08AC0B50, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08ADF910u, func_08ADF910, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B31960u, func_08B31960, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AD96D8u, func_08AD96D8, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AD5524u, func_08AD5524, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08A30E48u, func_08A30E48, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08862BF8u, func_08862BF8, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B0E560u, func_08B0E560, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B8DA64u, func_08B8DA64, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088909BCu, func_088909BC, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08BF8B64u, func_08BF8B64, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088F9C80u, func_088F9C80, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x0888B5CCu, func_0888B5CC, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088E0BE4u, func_088E0BE4, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AC45F4u, func_08AC45F4, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08ADC27Cu, func_08ADC27C, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088DD870u, func_088DD870, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B34060u, func_08B34060, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08A2B5DCu, func_08A2B5DC, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AA22BCu, func_08AA22BC, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08AA2494u, func_08AA2494, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B2DEE4u, func_08B2DEE4, DoubleWord);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08ADD674u, func_08ADD674, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT109(0x08B02FD4u, func_08B02FD4, Word);
// HOT109(0x088D3D10u, func_088D3D10, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x088D6114u, func_088D6114, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT109(0x08B1D860u, func_08B1D860, Word);  // batch 109: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
