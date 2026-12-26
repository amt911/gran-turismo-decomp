// Hot batch 125: functions of 300-450 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>
#include <optional>

namespace gt::game {
namespace hot_batch_125 {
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
// The Allegrex div's quotient: -1 (numerator >= 0) or 1 when dividing by zero, 0x80000000 for 0x80000000 / -1.
inline std::int32_t allegrex_div(std::int32_t numerator, std::int32_t denominator) {
    if (denominator == 0) return numerator >= 0 ? -1 : 1;
    if (numerator == INT32_MIN && denominator == -1) return INT32_MIN;
    return numerator / denominator;
}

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

// The 0x4C-byte ordering state func_08A16708 sorts focus entries with (passed by value to the sort helpers): words +0
// and +0x34 / +0x38, floats +0x4..0xC and +0x14..0x30, bytes +0x10 / +0x11, a vector of 16-byte items at +0x3C
// (begin, end, capacity) and a word at +0x48. Its copy constructor writes the fields (not the padding after the
// bytes), then the vector (zeroed, func_08A5BC20 memory for the used bytes, items copied by func_08C15F9C with the
// allocator byte at `scratch`), then +0x48.
void copy_order_state(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t to, std::uint32_t from, std::uint32_t scratch) {
    put(rt, to, word(rt, from));
    for (std::uint32_t k = 4u; k != 0x10u; k += 4u) put(rt, to + k, word(rt, from + k));
    put8(rt, to + 0x10u, byte_u(rt, from + 0x10u));
    put8(rt, to + 0x11u, byte_u(rt, from + 0x11u));
    for (std::uint32_t k = 0x14u; k != 0x3Cu; k += 4u) put(rt, to + k, word(rt, from + k));
    for (std::uint32_t k = 0x3Cu; k != 0x48u; k += 4u) put(rt, to + k, 0u);
    const std::uint32_t bytes = (word(rt, from + 0x40u) - word(rt, from + 0x3Cu)) & ~0xFu;
    const std::uint32_t memory = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const std::uint32_t first = word(rt, from + 0x3Cu), last = word(rt, from + 0x40u);  // read again after the call
    put(rt, to + 0x44u, memory + bytes);
    put(rt, to + 0x3Cu, memory);
    put(rt, to + 0x40u, memory);
    put(rt, to + 0x40u, call_set(rt, ctx, 0x08C15F9Cu, {first, last, memory, scratch}));
    put(rt, to + 0x48u, word(rt, from + 0x48u));
}
// Its destructor: func_08BF5B28(begin, end, scratch) on the items, then func_08A5BC54(begin, capacity bytes, 4) unless
// the vector has no memory (v0 is then the capacity in items, as the asm leaves it).
void destroy_order_state(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t scratch) {
    (void)call_set(rt, ctx, 0x08BF5B28u, {word(rt, object + 0x3Cu), word(rt, object + 0x40u), scratch});
    const std::uint32_t memory = word(rt, object + 0x3Cu);
    const std::uint32_t items = static_cast<std::uint32_t>(signed_of(word(rt, object + 0x44u) - memory) >> 4);
    if (memory == 0u) {
        ctx.gpr[2] = items;
        return;
    }
    (void)call_set(rt, ctx, 0x08A5BC54u, {memory, items << 4, 4u});
}
// A 0x2C-byte focus entry is plain data (11 words); its assignment copies them all.
void copy_entry(psprecomp::Runtime &rt, std::uint32_t to, std::uint32_t from) {
    for (std::uint32_t k = 0u; k != 0x2Cu; k += 4u) put(rt, to + k, word(rt, from + k));
}

} // namespace


// func_089A3930(self, input, event): key handling of a focus view; func_0896ED94(self, input, event) answers first
// (non-zero = handled). The key code event+0x28 uses X11 keysym values (the diagonals 0xFEE4..0xFEE7 move by
// (+-0.7071, +-0.7071) in the order UpLeft, UpRight, DownLeft, DownRight): 0xFF0D and 0xFF1B take the target view
// (func_089A3130(self), else self) through func_08A11BF0 / func_08A0BE48 into a temporary and answer 2 when its slot
// 0x108 does, else 0. The others move the focus with func_089A3868(self, mode, f12 = dx, f13 = dy) (arrows and the
// keypad arrows by one unit, 0xFEFA by the event's (+0x34, +0x38), 0xFF09 mode 1, or 2 with event+0x2C bit 0x20, and
// 0xFE20 mode 2): pointer moves need self+0x138 bit 0x20, the others are refused while func_089AA910(input) is set
// and bit 0x80 is; a move that happened hands func_08A36C3C's object to func_08A34DA8(object, self+0x128). Answers 1
// once func_089A3868 ran, 0 for other keys.
void func_089A3930(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t input = ctx.gpr[5];
    const std::uint32_t event = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t handled = call_set(rt, ctx, 0x0896ED94u, {self, input, event});
    if (handled != 0u) {
        ctx.gpr[2] = handled;
        return;
    }
    const auto answer = [&](std::uint32_t value) { ctx.gpr[2] = value; };
    const auto locked = [&] {
        return call_set(rt, ctx, 0x089AA910u, {input}) != 0u && (word(rt, self + 0x138u) & 0x80u) != 0u;
    };
    const auto move = [&](std::uint32_t mode, float dx, float dy, std::uint32_t temp_offset) {
        if (call_setf(rt, ctx, 0x089A3868u, {self, mode}, {dx, dy}).v0 == 0u) return answer(1u);
        const std::uint32_t temp = frame.at(temp_offset);
        (void)call_set(rt, ctx, 0x08A36C3Cu, {temp});
        const std::uint32_t object = word(rt, temp);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA4D80u});
        (void)call_set(rt, ctx, 0x08A34DA8u, {object, word(rt, self + 0x128u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temp});
        answer(1u);
    };
    const auto step = [&](float dx, float dy, std::uint32_t temp_offset) {
        if (locked()) return answer(0u);
        move(0u, dx, dy, temp_offset);
    };
    const auto pointer = [&](float dx, float dy, std::uint32_t temp_offset) {
        if ((word(rt, self + 0x138u) & 0x20u) == 0u) return answer(0u);
        move(0u, dx, dy, temp_offset);
    };
    const auto activate = [&](std::uint32_t build, std::uint32_t message) {
        const std::uint32_t target = call_set(rt, ctx, 0x089A3130u, {self});
        const std::uint32_t temp = frame.at(0x2Cu);
        (void)call_set(rt, ctx, build, {temp, input, target != 0u ? target : self});
        const std::uint32_t object = word(rt, temp);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {message});
        const std::uint32_t result = call_set(rt, ctx, word(rt, word(rt, object) + 0x108u), {object}) != 0u ? 2u : 0u;
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temp});
        answer(result);
    };
    const float diagonal = std::bit_cast<float>(0x3F3504F3u);
    switch (word(rt, event + 0x28u)) {
    case 0xFF0Du: return activate(0x08A11BF0u, 0x08CA4D34u);
    case 0xFF1Bu: return activate(0x08A0BE48u, 0x08CA4D44u);
    case 0xFF52u:
    case 0xFF97u: return step(0.0f, -1.0f, 0x28u);
    case 0xFF54u:
    case 0xFF99u: return step(0.0f, 1.0f, 0x24u);
    case 0xFF51u:
    case 0xFF96u: return step(-1.0f, 0.0f, 0x20u);
    case 0xFF53u:
    case 0xFF98u: return step(1.0f, 0.0f, 0x1Cu);
    case 0xFEFAu: return pointer(float_at(rt, event + 0x34u), float_at(rt, event + 0x38u), 0x18u);
    case 0xFEE4u: return pointer(-diagonal, -diagonal, 0x14u);
    case 0xFEE5u: return pointer(diagonal, -diagonal, 0x10u);
    case 0xFEE6u: return pointer(-diagonal, diagonal, 0xCu);
    case 0xFEE7u: return pointer(diagonal, diagonal, 8u);
    case 0xFF09u:
        if (locked()) return answer(0u);
        return move((word(rt, event + 0x2Cu) & 0x20u) != 0u ? 2u : 1u, 0.0f, 0.0f, 4u);
    case 0xFE20u:
        if (locked()) return answer(0u);
        return move(2u, 0.0f, 0.0f, 0u);
    default: return answer(0u);
    }
}

// func_08A3BE8C(out, script, count, holder): a script method that lists music tracks (literals "MMusic", "HMap" and
// the keys below). Nothing when count <= 0. The held object's slot 0xC gives a string (sp+0x78), func_08A3A9D0 the
// MMusic object whose +0x14 is the track table; func_08ABCAA4(table, string) the number of tracks and func_08A98C1C an
// array of that size (sp+0x7C). Each track k becomes a map (func_08A813F4, sp+0x80) whose slot 0xA0 stores
// "index" = func_08A85B1C(k) and the strings "code" / "file" / "title" / "artist" / "genre" from func_08ABCB0C /
// func_08ABCB44 / func_08ABC8F4 / func_08ABCAD4 / func_08ABCB7C(table, string, k) ("" for a null answer), keys and
// strings made by func_08B85EB8 + func_08A6D2D4 and released in the asm's order; the map goes to array[k]
// (func_08A5BAD8). The array is copied to `out` the same way, then the temporaries are destroyed.
void func_08A3BE8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t script = ctx.gpr[5];
    const std::uint32_t count = ctx.gpr[6];
    const std::uint32_t holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0xD0u);
    if (signed_of(count) <= 0) return;
    constexpr std::uint32_t kEmpty = 0x08D74FD0u;
    constexpr std::uint32_t kRelease = 0x08B8542Cu;
    const auto checked = [&](std::uint32_t object, std::uint32_t message) {
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {message});
        return object;
    };
    const std::uint32_t held = checked(word(rt, holder), 0x08CAD518u);
    (void)call_set(rt, ctx, word(rt, word(rt, held) + 0xCu), {frame.at(0x78u), held});
    const std::uint32_t name = word(rt, frame.at(0x78u));
    (void)call_set(rt, ctx, 0x08A3A9D0u, {frame.at(0x74u), script});
    const std::uint32_t table = word(rt, checked(word(rt, frame.at(0x74u)), 0x08CAD544u) + 0x14u);
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x74u)});
    const std::uint32_t tracks = call_set(rt, ctx, 0x08ABCAA4u, {table, name});
    const std::uint32_t array = frame.at(0x7Cu);
    (void)call_set(rt, ctx, 0x08A98C1Cu, {array, tracks});
    const std::uint32_t map = frame.at(0x80u);
    // map[key] = value through the map's slot 0xA0: the key's string and value object at sp+at, sp+at+4, its
    // allocator byte at sp+scratch; the fields' strings sit at sp+at-8 / sp+at-4 and release with sp+scratch-0xB / -0xC
    const auto set = [&](std::uint32_t key, std::uint32_t at, std::uint32_t scratch) {
        const std::uint32_t object = checked(word(rt, map), 0x08CAD674u);
        const std::uint32_t store = word(rt, word(rt, object) + 0xA0u);
        (void)call_set(rt, ctx, 0x08B85EB8u, {frame.at(at), key, frame.at(scratch)});
        (void)call_set(rt, ctx, 0x08A6D2D4u, {frame.at(at + 4u), frame.at(at)});
        return std::pair{object, store};
    };
    for (std::uint32_t k = 0u; k != tracks; ++k) {
        (void)call_set(rt, ctx, 0x08A813F4u, {map});
        {
            const auto [object, store] = set(0x08CAD67Cu, 0x6Cu, 0x16u);
            (void)call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0x68u), k});
            (void)call_set(rt, ctx, store, {object, frame.at(0x70u), frame.at(0x68u)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x68u)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x70u)});
            release_string(rt, ctx, frame.at(0x6Cu), kEmpty, kRelease, frame.at(0xBu));
        }
        struct Field {
            std::uint32_t getter, key, at, scratch;
        };
        static constexpr Field kFields[] = {{0x08ABCB0Cu, 0x08CAD684u, 0x60u, 0x15u},
                                            {0x08ABCB44u, 0x08CAD68Cu, 0x50u, 0x13u},
                                            {0x08ABC8F4u, 0x08CAD694u, 0x40u, 0x11u},
                                            {0x08ABCAD4u, 0x08CAD69Cu, 0x30u, 0xFu},
                                            {0x08ABCB7Cu, 0x08CAD6A4u, 0x20u, 0xDu}};
        for (const Field &field : kFields) {
            const std::uint32_t text = call_set(rt, ctx, field.getter, {table, name, k});
            const auto [object, store] = set(field.key, field.at, field.scratch);
            const std::uint32_t value = field.at - 8u;
            (void)call_set(rt, ctx, 0x08B85EB8u, {frame.at(value), text != 0u ? text : 0x08C8E7CCu, frame.at(field.scratch - 1u)});
            (void)call_set(rt, ctx, 0x08A6D2D4u, {frame.at(value + 4u), frame.at(value)});
            (void)call_set(rt, ctx, store, {object, frame.at(field.at + 4u), frame.at(value + 4u)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(value + 4u)});
            release_string(rt, ctx, frame.at(value), kEmpty, kRelease, frame.at(field.scratch - 0xBu));
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(field.at + 4u)});
            release_string(rt, ctx, frame.at(field.at), kEmpty, kRelease, frame.at(field.scratch - 0xCu));
        }
        const std::uint32_t slot = word(rt, word(rt, array) + 0x14u) + k * 4u;
        if (slot != map) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, map)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {map});
    }
    if (out != array) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, array)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {array});
    release_string(rt, ctx, frame.at(0x78u), kEmpty, kRelease, frame.at(0u));
}

// func_08C1667C(first, last, pivot, order): libstdc++'s __unguarded_partition of the focus entries:
// func_08A15D54(order, a, b) is "a before b"; entries are swapped through a copy at sp+0. Answers the cut.
void func_08C1667C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t first = ctx.gpr[4];
    std::uint32_t last = ctx.gpr[5];
    const std::uint32_t pivot = ctx.gpr[6];
    const std::uint32_t order = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    for (;;) {
        while (call_set(rt, ctx, 0x08A15D54u, {order, first, pivot}) != 0u) first += 0x2Cu;
        last -= 0x2Cu;
        while (call_set(rt, ctx, 0x08A15D54u, {order, pivot, last}) != 0u) last -= 0x2Cu;
        if (!(first < last)) break;
        copy_entry(rt, frame.at(0u), first);
        copy_entry(rt, first, last);
        copy_entry(rt, last, frame.at(0u));
        first += 0x2Cu;
    }
    ctx.gpr[2] = first;
}

} // namespace hot_batch_125
} // namespace gt::game

#define HOT125(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_125::name, gt::ReturnKind::kind)
HOT125(0x089A3930u, func_089A3930, Word);
// HOT125(0x08A3BE8Cu, func_08A3BE8C, Word);  // batch 125: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT125(0x08C1667Cu, func_08C1667C, Word);  // batch 125: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
