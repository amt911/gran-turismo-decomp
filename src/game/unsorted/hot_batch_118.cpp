// Hot batch 118: functions of 240-300 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_118 {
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


// Copies `count` words from `source` to `destination`.
inline void copy_words(psprecomp::Runtime &rt, std::uint32_t destination, std::uint32_t source, std::uint32_t count) {
    for (std::uint32_t index = 0u; index < count; ++index) put(rt, destination + index * 4u, word(rt, source + index * 4u));
}

// One holder counted under the owner's lock: func_08B34888(owner), owner->+0x2C + 1, func_08B34B24(owner).
inline void lock_count_use(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t owner) {
    call_set(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call_set(rt, ctx, 0x08B34B24u, {owner});
}

// What follows func_08B34888(owner) when one use is dropped: count 0 -> unlock, the weak holder (+0x34 / +0x38) told (virtual
// slot 0), then func_08B28BE0 and the free func_08B64654; otherwise the count steps down and, when it reaches 0, the
// weak state is taken out (virtual slots 8 and 0 run after the unlock, func_08B34C1C first when byte +0x30 is set).
inline void lock_drop_use(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t owner) {
    if (word(rt, owner + 0x2Cu) == 0u) {
        call_set(rt, ctx, 0x08B34B24u, {owner});
        const std::uint32_t weak = owner + 0x34u;
        const std::uint32_t holder = word(rt, weak + 4u);
        if (holder != 0u) {
            call_virtual_at(rt, ctx, holder, 0u, {holder, word(rt, owner + 0x34u)});
            put(rt, weak + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call_set(rt, ctx, 0x08B28BE0u, {owner});
        call_set(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    std::uint32_t dropped_second = 0u;
    std::uint32_t dropped_first = 0u;
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    if (word(rt, owner + 0x2Cu) == 0u) {
        const std::uint32_t weak_object = word(rt, owner + 0x34u);
        if (weak_object != 0u) {
            dropped_second = word(rt, owner + 0x38u);
            dropped_first = weak_object;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (byte_u(rt, owner + 0x30u) != 0u) call_set(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call_set(rt, ctx, 0x08B34B24u, {owner});
    if (dropped_first != 0u) call_virtual_at(rt, ctx, dropped_first, 8u, {dropped_first});
    if (dropped_second != 0u) call_virtual_at(rt, ctx, dropped_second, 0u, {dropped_second, dropped_first});
}

// Puts `item` (when non-null) on the free chain of the size-class record that func_08BB1F48()'s table gives for `key`
// (looked up, or made with func_08BB1D0C(+0x24, +0x28, &key, 0x08BB1B40) when missing or of another class): the record's
// +0x1C count goes down and the chain head (+0xC) takes the item. v0 ends as the original's: the new count with an item, else
// the lookup result (or `key` when the cached record matched).
inline void return_to_class(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key, std::uint32_t item, std::uint32_t key_slot) {
    const std::uint32_t context = call_set(rt, ctx, 0x08BB1F48u, {});
    put(rt, key_slot, key);
    std::uint32_t record = word(rt, context + 0x34u);
    if (record != 0u) ctx.gpr[2] = word(rt, record + 0x10u);
    if (record == 0u || word(rt, record + 0x10u) != key) {
        const std::uint32_t found = call_set(rt, ctx, 0x08BB1D0Cu, {word(rt, context + 0x24u), word(rt, context + 0x28u), key_slot, 0x08BB1B40u});
        record = word(rt, found);
        put(rt, context + 0x34u, record);
    }
    if (item != 0u) {
        const std::uint32_t head = word(rt, record + 0xCu);
        const std::uint32_t count = word(rt, record + 0x1Cu) - 1u;
        put(rt, record + 0x1Cu, count);
        put(rt, item, head);
        put(rt, record + 0xCu, item);
        ctx.gpr[2] = count;
    }
}

// func_08BACB64(self): nothing when self->+0xC (record) is 0. Otherwise: when record->+0x68 (a) and record->+0x20 (b) are
// set and b->+8 (c) is set, a->+0x48 is cleared if it equals c->+0x48. Then the words at +0xB74 / 0xB68 / 0xB58 / 0xB4C /
// 0xB40 / 0xB30 / 0xB20 get 0x08CC1730 each followed by func_08AF20E8 on that field; +0xB14 / +0xB0C get 0x08CC22B0 /
// 0x08CC2288 with func_08AF86DC. func_08BAC238(record->+0x8E0, record->+0x8E4, frame), func_08B35254(record->+0x8E0) when
// set, func_08909D98 on +0x60, the shared pointer at +0x5C released, func_08909D98 on +0x48 and +0x38, on +0x28, the
// shared pointers at +0x24, +0x1C, +0x14, +0xC and +4 released and func_08B64654(record) frees it.
void func_08BACB64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t record = word(rt, ctx.gpr[4] + 0xCu);
    if (record == 0u) return;
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t a = word(rt, record + 0x68u);
    if (a != 0u) {
        const std::uint32_t b = word(rt, record + 0x20u);
        if (b != 0u) {
            const std::uint32_t c = word(rt, b + 8u);
            if (c != 0u && word(rt, a + 0x48u) == word(rt, c + 0x48u)) put(rt, a + 0x48u, 0u);
        }
    }
    const std::uint32_t kind = 0x08CC1730u;
    for (const std::uint32_t offset : {0xB74u, 0xB68u, 0xB58u, 0xB4Cu, 0xB40u, 0xB30u, 0xB20u}) {
        put(rt, record + offset, kind);
        call_set(rt, ctx, 0x08AF20E8u, {record + offset});
    }
    put(rt, record + 0xB14u, 0x08CC22B0u);
    call_set(rt, ctx, 0x08AF86DCu, {record + 0xB14u});
    put(rt, record + 0xB0Cu, 0x08CC2288u);
    call_set(rt, ctx, 0x08AF86DCu, {record + 0xB0Cu});
    call_set(rt, ctx, 0x08BAC238u, {word(rt, record + 0x8E0u), word(rt, record + 0x8E4u), frame.at(0u)});
    if (word(rt, record + 0x8E0u) != 0u) call_set(rt, ctx, 0x08B35254u, {word(rt, record + 0x8E0u)});
    call_set(rt, ctx, 0x08909D98u, {record + 0x60u});
    const auto release = [&](std::uint32_t slot) {
        const std::uint32_t object = word(rt, slot);
        if (object != 0u) release_shared(rt, ctx, object);
    };
    release(record + 0x5Cu);
    for (std::uint32_t element = record + 0x58u; element != record + 0x38u;) {
        element -= 0x10u;
        call_set(rt, ctx, 0x08909D98u, {element});
    }
    call_set(rt, ctx, 0x08909D98u, {record + 0x28u});
    release(record + 0x24u);
    release(record + 0x1Cu);
    release(record + 0x14u);
    release(record + 0xCu);
    release(record + 4u);
    call_set(rt, ctx, 0x08B64654u, {record});
}

// func_08A1ED68(holder): registers 18 callbacks on the object holder->+0 (func_08A5BB7C(0x08CAA488) first when it is null):
// each is func_08B86FB0(object, name, handler) with name 0x08CAA490 ... 0x08CAA5DC and handler a code address; after the
// 11th, a value object is built in the frame (func_08A85B1C(frame, 0x481907FF)), func_08B86E98(object, 0x08CAA56C, frame)
// takes it and it is destroyed (func_08A5B9EC).
void func_08A1ED68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const auto object_of_holder = [&]() {
        const std::uint32_t object = word(rt, holder);
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA488u});
        return object;
    };
    const auto bind = [&](std::uint32_t name, std::uint32_t handler) {
        const std::uint32_t object = object_of_holder();
        call_set(rt, ctx, 0x08B86FB0u, {object, name, handler});
    };
    bind(0x08CAA490u, 0x08A1EBE4u);
    bind(0x08CAA4A4u, 0x08A1EBECu);
    bind(0x08CAA4B8u, 0x08A1EBF4u);
    bind(0x08CAA4C8u, 0x08A1EBFCu);
    bind(0x08CAA4E0u, 0x08A1EC04u);
    bind(0x08CAA4F8u, 0x08A1FE40u);
    bind(0x08CAA50Cu, 0x08A1FCECu);
    bind(0x08CAA520u, 0x08A1FBA0u);
    bind(0x08CAA534u, 0x08A1FA54u);
    bind(0x08CAA54Cu, 0x08A1F8FCu);
    bind(0x08CAA55Cu, 0x08A1F7C0u);
    {
        const std::uint32_t object = object_of_holder();
        call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), 0x481907FFu});
        call_set(rt, ctx, 0x08B86E98u, {object, 0x08CAA56Cu, frame.at(0u)});
        call_set(rt, ctx, kDestroy, {frame.at(0u)});
    }
    bind(0x08CAA57Cu, 0x08A1ED00u);
    bind(0x08CAA588u, 0x08A1F130u);
    bind(0x08CAA598u, 0x08A1EC0Cu);
    bind(0x08CAA5A8u, 0x08A1F5D4u);
    bind(0x08CAA5B8u, 0x08A1F520u);
    bind(0x08CAA5C8u, 0x08A1F174u);
    bind(0x08CAA5DCu, 0x08A1F328u);
}

// func_0895FA54(self, mode): converts a byte table at 0x08CDE508 into float tables of self. With n = the byte at +0x23,
// mode = 0 when it was -1: self[0xC + 4i] = (table[0x24 + i] * 2) x (1/7.0625...) and self[0x2C + 4i] = table[0x2C + i] x
// 0.001 (i < n); func_08946734(self, n, self + 0xC, self + 0x2C, 0, 0). Then +0x4C = byte[0x34] / 100 + 1 (1 when 0);
// +0x50.. / +0x58.. / +0x60.. = the byte pairs at 0xC / 0x12 / 0x18 x 0.005; +0x68 / +0x6C / +0x70 = bytes 0x11 / 0x17 /
// 0x1D x 0.005; +0x134 = byte 0x1E / 10 (1 when 0); +0x138 = (100 - byte 0x1F) / 100 (0 when 0); +0x13C / +0x140 =
// 1 / (10 x byte 0x20 / 0x21) (0 when 0); +0x144 = byte 0x22 / 100 (1 when 0). Last, 24 entries i (the index is 0xF for
// entry 5 when mode is 3): +0x74 + 4i = byte[0x38 + i] / 100 (1 when 0), +0xD4 + 4i = 1 / (10 x byte[0x50 + i]) (0 when 0),
// +0x148 + 4i = halfword[0x80 + 2k] x 0.01, +0x1A8 + 4i = byte[0x68 + k] x 0.001, +0x208 + 4i = 6.28318... / (byte[0xB0 + k]
// x 0.1), and the bytes +0x268 + i / +0x280 + i = bytes [0xC8 + k] / [0xE0 + k]. v0 ends as the last byte [0xC8 + k].
void func_0895FA54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t mode = ctx.gpr[5];
    const std::uint32_t table = 0x08CDE508u;
    const std::uint32_t count = byte_u(rt, table + 0x23u);
    if (mode == 0xFFFFFFFFu) mode = 0u;
    const auto number = [&](std::uint32_t value) { return static_cast<float>(signed_of(value)); };
    if (signed_of(count) > 0) {
        const float scale_a = std::bit_cast<float>(0x3E8E38E4u);
        const float scale_b = std::bit_cast<float>(0x3A83126Fu);
        for (std::uint32_t index = 0u; index != count; ++index) {
            put_float(rt, self + 0xCu + index * 4u, psp_mul(number(byte_u(rt, table + 0x24u + index) << 1), scale_a));
            put_float(rt, self + 0x2Cu + index * 4u, psp_mul(number(byte_u(rt, table + 0x2Cu + index)), scale_b));
        }
    }
    call_set(rt, ctx, 0x08946734u, {self, count, self + 0xCu, self + 0x2Cu, 0u, 0u});
    const float one = 1.0f;
    const float hundred = std::bit_cast<float>(0x42C80000u);
    float value = one;
    std::uint32_t byte = byte_u(rt, table + 0x34u);
    if (byte != 0u) value = number(byte) / hundred + one;
    put_float(rt, self + 0x4Cu, value);
    const float half_percent = std::bit_cast<float>(0x3BA3D70Au);
    for (std::uint32_t index = 0u; index < 2u; ++index) {
        put_float(rt, self + 0x50u + index * 4u, psp_mul(number(byte_u(rt, table + 0xCu + index)), half_percent));
        put_float(rt, self + 0x58u + index * 4u, psp_mul(number(byte_u(rt, table + 0x12u + index)), half_percent));
        put_float(rt, self + 0x60u + index * 4u, psp_mul(number(byte_u(rt, table + 0x18u + index)), half_percent));
    }
    put_float(rt, self + 0x68u, psp_mul(number(byte_u(rt, table + 0x11u)), half_percent));
    put_float(rt, self + 0x6Cu, psp_mul(number(byte_u(rt, table + 0x17u)), half_percent));
    put_float(rt, self + 0x70u, psp_mul(number(byte_u(rt, table + 0x1Du)), half_percent));
    byte = byte_u(rt, table + 0x1Eu);
    put_float(rt, self + 0x134u, byte == 0u ? one : number(byte) / std::bit_cast<float>(0x41200000u));
    byte = byte_u(rt, table + 0x1Fu);
    put_float(rt, self + 0x138u, byte == 0u ? 0.0f : number(100u - byte) / hundred);
    byte = byte_u(rt, table + 0x20u);
    put_float(rt, self + 0x13Cu, byte == 0u ? 0.0f : one / number(byte * 10u));
    byte = byte_u(rt, table + 0x21u);
    put_float(rt, self + 0x140u, byte == 0u ? 0.0f : one / number(byte * 10u));
    byte = byte_u(rt, table + 0x22u);
    put_float(rt, self + 0x144u, byte == 0u ? one : number(byte) / hundred);
    const float centi = std::bit_cast<float>(0x3C23D70Au);
    const float milli = std::bit_cast<float>(0x3A83126Fu);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    const float turn = std::bit_cast<float>(0x40C90FDBu);
    std::uint32_t last = ctx.gpr[2];
    for (std::uint32_t index = 0u; index != 24u; ++index) {
        const std::uint32_t k = (mode == 3u && index == 5u) ? 0xFu : index;
        byte = byte_u(rt, table + 0x38u + index);
        put_float(rt, self + 0x74u + index * 4u, byte == 0u ? one : number(byte) / hundred);
        byte = byte_u(rt, table + 0x50u + index);
        put_float(rt, self + 0xD4u + index * 4u, byte == 0u ? 0.0f : one / number(byte * 10u));
        const std::uint32_t half = half_u(rt, table + k * 2u + 0x80u);
        put_float(rt, self + 0x148u + index * 4u, psp_mul(number(static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(half)))), centi));
        put_float(rt, self + 0x1A8u + index * 4u, psp_mul(number(byte_u(rt, table + k + 0x68u)), milli));
        byte = byte_u(rt, table + k + 0xB0u);
        put_float(rt, self + 0x208u + index * 4u, turn / psp_mul(number(byte), tenth));
        last = byte_u(rt, table + k + 0xC8u);
        put8(rt, self + 0x268u + index, last);
        put8(rt, self + 0x280u + index, byte_u(rt, table + k + 0xE0u));
    }
    ctx.gpr[2] = last;
}

// func_08867268(self): nothing when self->+0x5AC (owner) is 0. func_088DB4F8(); with byte +0x9C set, s4 = self + 0x45D4 and
// func_088CE914(s4) selects between (0) the cleanup of the block record K = 0x08CE2E0C (+0 pointer, +4 size): func_08B59ADC(K[0])
// and func_08B52D70(0, 0, 0x10) when K[1] is set (after func_0890B5F0(self->+0x98) when that is set), and (non-0) the work path, which
// first replaces the K block by a fresh func_08B59AC8(0x42000) one (func_08B59ADC of the old, func_08B52D70(block, 0x42000, 0x10)) unless K[1]
// is already 0x42000. The work path copies 52 bytes of func_08AF4DF4(frame + 0xF0, func_08AFAA04(), 0) after func_0890B4FC(self->+0x98) into frame
// + 0x44, takes a float (func_08ACF14C(word 0x08CFFAAC)), steps the words +0x400C / +0x4010, finds an object via the owner's
// +0x5C8's virtual slots 0xC / 8 / 0xC, builds a small record in the frame (vtables 0x08CC58A8 / 0x08CD7168 / 0x08CD7200, floats from
// 0x08CE2DF4 when byte +0x3FCC is set, func_08AFD0EC), runs func_08866B40, func_0890B92C, func_08B4E734 (x2), func_08867D0C(self, s4),
// func_088D9CCC / func_08B2DBE0 and destroys the frame objects (func_08AFD06C x4, func_08AF484C x3 with vtable 0x08CD7310).
void func_08867268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    if (word(rt, self + 0x5ACu) == 0u) return;
    GuestFrame frame(ctx, 0x170u);
    const std::uint32_t key = 0x08CE2E0Cu;
    std::uint32_t s4 = ctx.gpr[20];
    call_set(rt, ctx, 0x088DB4F8u, {word(rt, self + 0x5ACu)});
    bool work = true;
    if (byte_u(rt, self + 0x9Cu) != 0u) {
        s4 = self + 0x45D4u;
        work = call_set(rt, ctx, 0x088CE914u, {s4}) != 0u;
    }
    if (!work) {
        const std::uint32_t current = word(rt, self + 0x98u);
        if (current != 0u) call_set(rt, ctx, 0x0890B5F0u, {current});
        if (word(rt, key + 4u) == 0u) return;
        call_set(rt, ctx, 0x08B59ADCu, {word(rt, key)});
        put(rt, key + 4u, 0u);
        put(rt, key, 0u);
        call_set(rt, ctx, 0x08B52D70u, {0u, 0u, 0x10u});
        return;
    }
    if (word(rt, key + 4u) != 0x42000u) {
        call_set(rt, ctx, 0x08B59ADCu, {word(rt, key)});
        put(rt, key + 4u, 0u);
        put(rt, key, 0u);
        const std::uint32_t block = call_set(rt, ctx, 0x08B59AC8u, {0x42000u});
        put(rt, key + 4u, 0x42000u);
        put(rt, key, block);
        call_set(rt, ctx, 0x08B52D70u, {block, 0x42000u, 0x10u});
    }
    const std::uint32_t s5 = frame.at(0x44u);
    call_set(rt, ctx, 0x0890B4FCu, {word(rt, self + 0x98u)});
    const std::uint32_t seed = call_set(rt, ctx, 0x08AFAA04u, {});
    call_set(rt, ctx, 0x08AF4DF4u, {frame.at(0xF0u), seed, 0u});
    copy_words(rt, s5, frame.at(0xF0u), 13u);
    const float f23 = call_setf(rt, ctx, 0x08ACF14Cu, {word(rt, 0x08CFFAACu)}, {}).f0;
    const std::uint32_t counter = word(rt, self + 0x400Cu);
    const std::uint32_t extra = byte_u(rt, self + 0x3FCCu);
    if (signed_of(counter) <= 0) {
        put8(rt, frame.at(0u), 0u);
        call_set(rt, ctx, 0x08B8E4E0u, {self + 0x4014u + counter, self + 0x4015u, frame.at(0u)});
    }
    const std::int32_t stepped = signed_of(word(rt, self + 0x4010u)) + 1;
    put(rt, self + 0x4010u, static_cast<std::uint32_t>(std::min(stepped, 0)));
    put(rt, self + 0x400Cu, 1u);
    put(rt, word(rt, self + 0x98u) + 0xE0u, 0u);
    if (extra != 0u) {
        const std::uint32_t current = word(rt, self + 0x98u);
        call_setf(rt, ctx, 0x08AF26C0u, {word(rt, current)}, {float_at(rt, 0x08CE2E00u)});
    }
    const std::uint32_t owner = word(rt, word(rt, self + 0x5ACu) + 0x5C8u);
    ctx.gpr[3] = word(rt, owner + 0x1Cu);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
    std::uint32_t found = call_set(rt, ctx, ctx.gpr[2], {owner + 0x1Cu, 0u, 0u});
    if (found == 0u) return;
    const std::uint32_t object = found;
    if (call_virtual_at(rt, ctx, object, 8u, {object}) == 0u) return;
    found = call_virtual_at(rt, ctx, object, 0xCu, {object, 0u});
    if (found == 0u) return;
    const std::uint32_t item = found;
    put(rt, frame.at(0xCu), 0x08CC58A8u);
    put(rt, frame.at(0x28u), 0x08CD7168u);
    put_float(rt, frame.at(0x3Cu), 52.0f);
    put(rt, frame.at(0x10u), item);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x30u), 0u);
    put(rt, frame.at(0x34u), 0u);
    const float one = 1.0f;
    put_float(rt, frame.at(0x38u), one);
    put(rt, frame.at(0x40u), 0u);
    float f22;
    float f20;
    float f21;
    float f24;
    float f2;
    if (extra != 0u) {
        f2 = float_at(rt, 0x08CE2E04u);
        f24 = float_at(rt, 0x08CE2DF4u);
        f22 = float_at(rt, 0x08CE2DF8u);
        f21 = float_at(rt, 0x08CE2DFCu);
        f20 = float_at(rt, 0x08CE2E00u);
    } else {
        f22 = 0.0f;
        f20 = one;
        f21 = one;
        f24 = f22;
        f2 = one;
    }
    float f0 = psp_mul(f21, f23);
    f0 = f0 / f20;
    const std::uint32_t temp_a = frame.at(0x14u);
    put_float(rt, frame.at(0x24u), f2);
    std::uint32_t s2 = 0u;
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, temp_a, 0x08CD7200u);
    put_float(rt, frame.at(0x20u), f0);
    if (!(f23 == 0.0f)) {
        ctx.gpr[2] = word(rt, 0x08CD7200u + 0x2Cu);
        call_set(rt, ctx, ctx.gpr[2], {temp_a, 0u});
        s2 = temp_a;
    }
    ctx.fpr[16] = one;
    ctx.fpr[17] = one;
    const std::uint32_t third = word(rt, frame.at(0x48u));
    const std::uint32_t second = word(rt, frame.at(0x44u));
    call_setf(rt, ctx, 0x08AFD0ECu, {frame.at(0x78u), second, third, 0u, 0u}, {f24, f22, f21, f20});
    const std::uint32_t temp_b = frame.at(0xCu);
    put(rt, frame.at(4u), item);
    put(rt, frame.at(8u), temp_b);
    call_set(rt, ctx, 0x08866B40u, {self, frame.at(4u)});
    call_set(rt, ctx, 0x0890B92Cu, {word(rt, self + 0x98u), s5, s2, 0u});
    put(rt, word(rt, self + 0x98u) + 0x30u, 0u);
    call_set(rt, ctx, 0x08B4E734u, {self + 0x4290u, word(rt, self + 0x98u) + 0x60u});
    call_set(rt, ctx, 0x08B4E734u, {self + 0x4390u, word(rt, self + 0x98u) + 0xA0u});
    call_set(rt, ctx, 0x08867D0Cu, {self, s4});
    if (call_set(rt, ctx, 0x088D9CCCu, {word(rt, self + 0x5ACu)}) == 0u) call_set(rt, ctx, 0x08B2DBE0u, {});
    call_set(rt, ctx, 0x08AFD06Cu, {frame.at(0xD0u)});
    call_set(rt, ctx, 0x08AFD06Cu, {frame.at(0xB4u)});
    call_set(rt, ctx, 0x08AFD06Cu, {frame.at(0x98u)});
    call_set(rt, ctx, 0x08AFD06Cu, {frame.at(0x7Cu)});
    const std::uint32_t vtable = 0x08CD7310u;
    put(rt, temp_a, vtable);
    call_set(rt, ctx, 0x08AF484Cu, {temp_a});
    put(rt, frame.at(0x28u), vtable);
    call_set(rt, ctx, 0x08AF484Cu, {frame.at(0x28u)});
    put(rt, temp_b, vtable);
    call_set(rt, ctx, 0x08AF484Cu, {temp_b});
}

// func_08BC728C(result, holder, key, item, tag): with the owner O = *holder (result = {0, 0} when null) locked (func_08B34888(holder->+0x6C))
// the list at O + 0x98 (nodes: next +0, string text +8) is searched for a node whose string equals the key text *key
// (length, func_08B36170 over the shorter, then the lengths). Not found: result {0, 0}. Found with item = 0: func_08BBFE68(list,
// node), result {0, 0}. Otherwise func_08B2CB18(O + 8, item, tag) = r under O + 0x6C's lock; a 0x18-byte control record
// {vtable 0x08CC52B8, 1, 1, r, O, shared} is made (func_08B62344) and shared (func_08B8E380(frame + 0xC, r, r)); when that failed
// the entry is erased (func_08B2CE7C, func_08B2D1A8, func_08B34CA0, func_08BBEA18); node->+0xC = r, the shared pointer node->+0x10 is replaced
// and result = {r, shared} (use counts stepped along). Ends with func_08BBCFA0(holder) and v0 = result.
void func_08BC728C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t result = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[5];
    const std::uint32_t key = ctx.gpr[6];
    const std::uint32_t item = ctx.gpr[7];
    const std::uint32_t tag = ctx.gpr[8];
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), holder);
    const std::uint32_t first = word(rt, holder);
    if (first == 0u) {
        put(rt, result, 0u);
        put(rt, result + 4u, 0u);
        ctx.gpr[2] = result;
        return;
    }
    call_set(rt, ctx, 0x08B34888u, {first + 0x6Cu});
    const std::uint32_t owner = word(rt, word(rt, frame.at(0x10u)));
    const std::uint32_t head = owner + 0x98u;
    std::uint32_t node = word(rt, head);
    bool found = false;
    if (node != head) {
        const std::uint32_t text = word(rt, key);
        for (;;) {
            const std::uint32_t node_length = word(rt, word(rt, node + 8u) - 0xCu);
            put(rt, frame.at(0u), node_length);
            const std::uint32_t text_length = word(rt, text - 0xCu);
            put(rt, frame.at(4u), text_length);
            const std::uint32_t chosen = text_length < node_length ? frame.at(4u) : frame.at(0u);
            const std::uint32_t order = call_set(rt, ctx, 0x08B36170u, {word(rt, node + 8u), text, word(rt, chosen)});
            if (order == 0u && node_length == text_length) {
                found = true;
                break;
            }
            node = word(rt, node);
            if (node == head) break;
        }
    }
    if (!found) node = head;
    ctx.gpr[4] = head;
    if (node == head) {
        put(rt, result, 0u);
        put(rt, result + 4u, 0u);
    } else if (item == 0u) {
        call_set(rt, ctx, 0x08BBFE68u, {head, node});
        put(rt, result, 0u);
        put(rt, result + 4u, 0u);
    } else {
        const std::uint32_t lock = owner + 0x6Cu;
        call_set(rt, ctx, 0x08B34888u, {lock});
        const std::uint32_t made = call_set(rt, ctx, 0x08B2CB18u, {owner + 8u, item, tag});
        call_set(rt, ctx, 0x08B34B24u, {lock});
        const std::uint32_t outer = word(rt, frame.at(0x10u));
        const std::uint32_t shared = word(rt, outer + 4u);
        const std::uint32_t object = word(rt, outer);
        if (shared != 0u) count_up(rt, ctx, shared + 4u);
        put(rt, frame.at(8u), made);
        if (shared != 0u) {
            count_up(rt, ctx, shared + 4u);
            count_up(rt, ctx, shared + 4u);
        }
        const std::uint32_t control = call_set(rt, ctx, 0x08B62344u, {0x18u});
        put(rt, control + 4u, 1u);
        put(rt, control, 0x08CC52B8u);
        put(rt, control + 8u, 1u);
        put(rt, control + 0xCu, made);
        put(rt, control + 0x10u, object);
        put(rt, control + 0x14u, shared);
        if (shared != 0u) count_up(rt, ctx, shared + 4u);
        put(rt, frame.at(0xCu), control);
        if (shared != 0u) release_shared(rt, ctx, shared);
        if (word(rt, frame.at(0xCu)) == 0u) {
            const std::uint32_t inner_lock = object + 0x6Cu;
            call_set(rt, ctx, 0x08B34888u, {inner_lock});
            const std::uint32_t table = object + 8u;
            call_set(rt, ctx, 0x08B2CE7Cu, {table, made});
            const std::uint32_t count = call_set(rt, ctx, 0x08B2D1A8u, {table});
            if (count == word(rt, object + 0x68u)) call_set(rt, ctx, 0x08B34CA0u, {inner_lock});
            call_set(rt, ctx, 0x08B34B24u, {inner_lock});
            call_set(rt, ctx, 0x08BBEA18u, {object + 0x98u, table});
        }
        ctx.gpr[5] = made;
        if (shared != 0u) release_shared(rt, ctx, shared);
        call_set(rt, ctx, 0x08B8E380u, {frame.at(0xCu), made, made});
        if (shared != 0u) release_shared(rt, ctx, shared);
        put(rt, node + 0xCu, word(rt, frame.at(8u)));
        std::uint32_t current = word(rt, frame.at(0xCu));
        const std::uint32_t slot = node + 0x10u;
        if (current != 0u) count_up(rt, ctx, current + 8u);
        const std::uint32_t previous = word(rt, slot);
        if (previous != 0u && count_down(rt, ctx, previous + 8u)) call_virtual_at(rt, ctx, previous, 0xCu, {previous});
        put(rt, slot, current);
        const std::uint32_t value = word(rt, frame.at(8u));
        current = word(rt, frame.at(0xCu));
        put(rt, result, value);
        put(rt, result + 4u, current);
        if (current != 0u) {
            count_up(rt, ctx, current + 4u);
            current = word(rt, frame.at(0xCu));
            if (current != 0u) release_shared(rt, ctx, current);
        }
    }
    call_set(rt, ctx, 0x08BBCFA0u, {word(rt, frame.at(0x10u))});
    ctx.gpr[2] = result;
}

// func_08BC9A34(result, owner_arg, a, b, shared_ptr): the same construction as func_08BD25E4 with a 0xA4-byte object (vtable
// 0x08CC5200, +0x30 = 0x08BC7ED8, +0x38 = owner_arg) whose two 0x20-element members (+0x3C, +0x5C) are set up by func_08B3767C(member,
// 0x20, literal 0x08CA0F38 / 0x08CA0F40, func_089312DC(a, b)); control block vtable 0x08CC5240; the holders are counted under the
// owner's lock, result = {object, control} and the finish is func_08BBD79C(result + 4, object + 0x20, object). Returns result.
void func_08BC9A34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t result = ctx.gpr[4];
    const std::uint32_t owner_arg = ctx.gpr[5];
    const std::uint32_t a = ctx.gpr[6];
    const std::uint32_t b = ctx.gpr[7];
    const std::uint32_t owner_at = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t pair = result + 4u;
    const std::uint32_t object = call_set(rt, ctx, 0x08B62344u, {0xA4u});
    call_set(rt, ctx, 0x08AC0640u, {object});
    const std::uint32_t inner = object + 0x20u;
    put(rt, object + 0x20u, 0u);
    put(rt, inner + 4u, 0u);
    put(rt, object, 0x08CC5200u);
    put(rt, object + 0x30u, 0x08BC7ED8u);
    put(rt, object + 0x38u, owner_arg);
    for (const std::uint32_t offset : {0x28u, 0x2Cu, 0x34u, 0x80u, 0x84u, 0x88u, 0x8Cu, 0x94u, 0x98u, 0x9Cu, 0xA0u}) put(rt, object + offset, 0u);
    const std::uint32_t first = call_set(rt, ctx, 0x089312DCu, {a, b});
    call_set(rt, ctx, 0x08B3767Cu, {object + 0x3Cu, 0x20u, 0x08CA0F38u, first});
    const std::uint32_t second = call_set(rt, ctx, 0x089312DCu, {a, b});
    call_set(rt, ctx, 0x08B3767Cu, {object + 0x5Cu, 0x20u, 0x08CA0F40u, second});
    const std::uint32_t owner = word(rt, owner_at);
    lock_count_use(rt, ctx, owner);
    put(rt, result, object);
    call_set(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call_set(rt, ctx, 0x08B34B24u, {owner});
    lock_count_use(rt, ctx, owner);
    const std::uint32_t control = call_set(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, control + 4u, 1u);
    put(rt, control + 8u, 1u);
    put(rt, control, 0x08CC5240u);
    put(rt, control + 0xCu, object);
    put(rt, control + 0x10u, owner);
    call_set(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call_set(rt, ctx, 0x08B34B24u, {owner});
    put(rt, pair, control);
    call_set(rt, ctx, 0x08B34888u, {owner});
    lock_drop_use(rt, ctx, owner);
    if (word(rt, pair) == 0u) call_virtual_at(rt, ctx, object, 4u, {object});
    call_set(rt, ctx, 0x08B34888u, {owner});
    lock_drop_use(rt, ctx, owner);
    call_set(rt, ctx, 0x08BBD79Cu, {pair, inner, object});
    call_set(rt, ctx, 0x08B34888u, {owner});
    lock_drop_use(rt, ctx, owner);
    ctx.gpr[2] = result;
}

} // namespace hot_batch_118
} // namespace gt::game

#define HOT118(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_118::name, gt::ReturnKind::kind)
// HOT118(0x08BACB64u, func_08BACB64, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT118(0x08A1ED68u, func_08A1ED68, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT118(0x0895FA54u, func_0895FA54, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT118(0x08867268u, func_08867268, Word);  // batch 118: mismatched in the full gate (the 0x9C branch at 0x088672BC is read backwards: a non-zero func_088CE914 jumps to 0x08867654); to rewrite
// HOT118(0x08BC728Cu, func_08BC728C, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT118(0x08BC9A34u, func_08BC9A34, Word);  // batch 118: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
