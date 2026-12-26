// Hot batch 131: functions of 500+ instructions the 11-route gate reaches, written by hand from `tools.disasm`;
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
namespace hot_batch_131 {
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

// A script class's method table: func_08B86FB0(*holder, name, method) for each pair, *holder read again each time (an
// empty one first reported through func_08A5BB7C(report)); with `tail` the last registration is the function's tail jump.
inline void register_methods(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder,
                             std::uint32_t report, const std::uint32_t (*methods)[2], std::size_t count, bool tail) {
    for (std::size_t index = 0u; index < count; ++index) {
        const std::uint32_t object = word(rt, holder);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {report});
        if (tail && index + 1u == count) return tail_call(ctx, 0x08B86FB0u, {object, methods[index][0], methods[index][1]});
        (void)call_set(rt, ctx, 0x08B86FB0u, {object, methods[index][0], methods[index][1]});
    }
}

} // namespace

// func_08B00770(body, world, context, all) -> 1 when a contact was made: the contact pass of body (flags +0xE2 bit 0x2000,
// else 0) against the shapes of world->+0x38 (a vector of pointers; from 1 when flag bit 0 or 0x200 is set, else from 0).
// With `all` clear any group, else body->+0xD0 (none when negative -> 0). Each shape whose slot 0x10(shape, body + 0x20,
// group; f12 = (body->+0xD8)->+0x20) answers goes into a bit mask; for those func_08B01804(world, context, -(first + 1) -
// i) opens a contact set, its +0 bit 0 cleared and func_08B01154(set, world) run. Then for each of the
// (body->+0xD8)->+0x7E parts: func_08B0066C / func_08B00764 fill two tables of 16-byte points (frame +0x120, +0x200);
// per shape and point, the shape's slot 0xC(shape, out, a, b, group) finds a hit (>= 0), func_08BAC270(b, body + 0x20)
// a 64-bit key copied by func_08BAC428, and func_08B01D1C (11 arguments, the rest on the stack) a contact whose normal
// (+0x30, negated func_08C46364), midpoint (+0x24, +0x28: the part's +0x68 / +0x64 plus the hit, halved) and depth (+0x2C)
// are written; the set is marked (+0 bit 0). The set's existing contacts (a chain at world->+0x60, 0x54 bytes each,
// linked through +0x52) of this part whose point was not hit this time are tested again the same way and refreshed
// (+0x51 = 1). Last, func_08B012D8(set, world) for every marked set.
void func_08B00770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t body = ctx.gpr[4];
    const std::uint32_t world = ctx.gpr[5];
    const std::uint32_t context = ctx.gpr[6];
    const std::uint32_t all = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x380u);
    const auto sp = [&](std::uint32_t offset) { return frame.at(offset); };
    const std::uint32_t flags = half_u(rt, body + 0xE2u);
    ctx.gpr[2] = 0u;
    if ((flags & 0x2000u) == 0u) return;
    const std::uint32_t shapes = world + 0x38u;
    const std::uint32_t count = static_cast<std::uint32_t>(signed_of(word(rt, shapes + 4u) - word(rt, shapes)) >> 2);
    const std::uint32_t first = ((flags & 1u) != 0u || (flags & 0x200u) != 0u) ? 1u : 0u;
    std::uint32_t group = 0xFFFFFFFFu;
    if (all != 0u) {
        group = word(rt, body + 0xD0u);
        if (signed_of(group) < 0) return;
    }
    if (!(signed_of(first) < signed_of(count))) return;
    const std::uint32_t center = body + 0x20u;
    const std::uint32_t sets = sp(0xA0u);  // a contact set per shape
    std::uint32_t hits = 0u;
    for (std::uint32_t index = first; index != count; ++index) {
        const std::uint32_t shape = word(rt, word(rt, shapes) + index * 4u);
        const std::uint32_t method = word(rt, word(rt, shape) + 0x10u);
        if (call_setf(rt, ctx, method, {shape, center, group}, {float_at(rt, word(rt, body + 0xD8u) + 0x20u)}).v0 != 0u)
            hits |= 1u << index;
    }
    if (hits == 0u) return;
    const std::uint32_t base_key = 0u - first - 1u;
    for (std::uint32_t index = first; index != count; ++index) {
        if ((hits & (1u << index)) == 0u) continue;
        const std::uint32_t set = call_set(rt, ctx, 0x08B01804u, {world, context, base_key - (index - first)});
        put(rt, sets + index * 4u, set);
        if (set == 0u) continue;
        put16(rt, set, half_u(rt, set) & ~1u);
        (void)call_set(rt, ctx, 0x08B01154u, {set, world});
    }
    std::uint32_t made = 0u;
    const std::uint32_t parts = half_u(rt, word(rt, body + 0xD8u) + 0x7Eu);
    for (std::uint32_t part = 0u; signed_of(parts) > 0 && part != parts; ++part) {
        (void)call_set(rt, ctx, 0x08B0066Cu, {body, sp(0x120u), part, body + 0x10u, body + 0x2Cu});
        const std::uint32_t points = call_set(rt, ctx, 0x08B00764u, {body, sp(0x200u), part});
        std::uint32_t key = base_key;
        for (std::uint32_t index = first; index != count; ++index, --key) {
            if ((hits & (1u << index)) == 0u) continue;
            const std::uint32_t slot = sets + index * 4u;
            const std::uint32_t shape = word(rt, word(rt, shapes) + index * 4u);
            std::uint32_t chain = 0xFFFFFFFFu;
            if (word(rt, slot) != 0u) chain = sext16(half_u(rt, word(rt, slot) + 4u));
            std::uint32_t touched = 0u;
            const auto vcall_hit = [&](std::uint32_t out, std::uint32_t a, std::uint32_t b) {
                const std::uint32_t method = word(rt, word(rt, shape) + 0xCu);
                return signed_of(call_set(rt, ctx, method, {shape, out, a, b, group}));
            };
            for (std::uint32_t point = 0u; signed_of(points) > 0 && point != points; ++point) {
                const std::uint32_t a = call_set(rt, ctx, 0x08C45D94u, {sp(0x120u) + point * 16u});
                const std::uint32_t b = call_set(rt, ctx, 0x08C45D94u, {sp(0x200u) + point * 16u});
                if (vcall_hit(sp(0x60u), a, b) < 0) continue;
                const GuestResult hash = call_keep(rt, ctx, 0x08BAC270u, {b, center}, {});
                put(rt, sp(0x2E4u), hash.v1);
                put(rt, sp(0x2E0u), hash.v0);
                put(rt, sp(0x20u), hash.v0);
                (void)call_set(rt, ctx, 0x08BAC428u, {sp(0x34u), hash.v0, hash.v1});
                put(rt, sp(0x28u), word(rt, sp(0x60u)));
                put(rt, sp(0x2Cu), word(rt, sp(0x64u)));
                put(rt, sp(0x30u), word(rt, sp(0x68u)));
                put(rt, sp(0x24u), hash.v1);
                put(rt, sp(0xCu), sp(0x28u));
                put(rt, sp(0x14u), sp(0x60u));
                put(rt, sp(0x0u), 0u);
                put(rt, sp(0x4u), 0u);
                put(rt, sp(0x8u), b);
                const std::uint32_t contact = call_set(rt, ctx, 0x08B01D1Cu, {world, slot, 0u, context, part, point, sp(0x34u), key});
                if (contact == 0u) {
                    ctx.gpr[2] = made;
                    return;
                }
                const std::uint32_t normal = call_set(rt, ctx, 0x08C45D9Cu, {b});
                const float depth = call_setf(rt, ctx, 0x08C46364u, {sp(0x60u), normal}, {}).f0;
                touched |= 1u << point;
                put_float(rt, contact + 0x30u, -depth);
                made = 1u;
                const std::uint32_t shape_data = word(rt, body + 0xD8u);
                const float half = 0.5f;
                put_float(rt, contact + 0x24u, psp_mul(float_at(rt, shape_data + 0x68u) + float_at(rt, sp(0x74u)), half));
                put_float(rt, contact + 0x28u, psp_mul(float_at(rt, shape_data + 0x64u) + float_at(rt, sp(0x70u)), half));
                put_float(rt, contact + 0x2Cu, psp_mul(float_at(rt, word(rt, body + 0xD8u) + 0x6Cu), float_at(rt, sp(0x78u))));
                const std::uint32_t set = word(rt, slot);
                put16(rt, set, half_u(rt, set) | 1u);
            }
            if (signed_of(chain) < 0) continue;
            const std::uint32_t list = world + 0x60u;
            std::uint32_t link = word(rt, list) + chain * 0x54u;
            const std::uint32_t head = word(rt, sp(0x40u));
            for (const std::uint32_t at : {0x60u, 0x50u}) put(rt, sp(at), head);
            for (const std::uint32_t at : {0x44u, 0x54u, 0x64u}) put(rt, sp(at), list);
            for (const std::uint32_t at : {0x48u, 0x58u, 0x68u}) put(rt, sp(at), link);
            for (const std::uint32_t at : {0x4Cu, 0x5Cu, 0x6Cu}) put(rt, sp(at), 0u);
            while (link != 0u) {
                const std::uint32_t point = byte_u(rt, link + 0x4Du);
                if (sext8(byte_u(rt, link + 0x4Cu)) == part && (touched & (1u << point)) == 0u) {
                    const std::uint32_t original = call_set(rt, ctx, 0x08C45DA4u, {sp(0x200u) + point * 16u});
                    const std::uint32_t moved = call_set(rt, ctx, 0x08C467D4u, {original});
                    if (vcall_hit(sp(0x80u), center, moved) >= 0) {
                        put8(rt, link + 0x51u, 1u);
                        const float depth = call_setf(rt, ctx, 0x08C46364u, {sp(0x80u), original}, {}).f0;
                        made = 1u;
                        put_float(rt, link + 0x30u, -depth);
                        const GuestResult hash = call_keep(rt, ctx, 0x08BAC270u, {moved, center}, {});
                        put(rt, sp(0x2E0u), hash.v0);
                        put(rt, sp(0x2E4u), hash.v1);
                        put(rt, sp(0x18u), hash.v0);
                        put(rt, sp(0x1Cu), hash.v1);
                        (void)call_set(rt, ctx, 0x08BAC428u, {link + 0xCu, hash.v0, hash.v1});
                        put(rt, sp(0x10u), sp(0x80u));
                        put(rt, link + 0u, word(rt, sp(0x80u)));
                        put(rt, link + 4u, word(rt, sp(0x84u)));
                        put(rt, link + 8u, word(rt, sp(0x88u)));
                        const std::uint32_t set = word(rt, slot);
                        put16(rt, set, half_u(rt, set) | 1u);
                    }
                }
                const std::uint32_t next = sext16(half_u(rt, link + 0x52u));
                if (signed_of(next) < 0) break;
                link = word(rt, list) + next * 0x54u;
            }
        }
    }
    for (std::uint32_t index = first; index != count; ++index) {
        if ((hits & (1u << index)) == 0u) continue;
        const std::uint32_t set = word(rt, sets + index * 4u);
        if (set == 0u || (half_u(rt, set) & 1u) == 0u) continue;
        (void)call_set(rt, ctx, 0x08B012D8u, {set, world});
    }
    ctx.gpr[2] = made;
}

// func_08C17E04(first, middle, last, compare): a partial sort's heap selection over 0x2C-byte elements (libstdc++
// std::__heap_select's shape): the heap [first, middle) is built with func_08C174D4(first, hole, length, &value, &compare)
// from the last parent down; each element of [middle, last) that func_08A15D54(compare, element, first) puts before the
// top replaces it (the top moved into its place) and sifts down from 0; last func_08C178B0(first, middle, &compare)
// sorts the heap. `compare` is passed by value each time: a 0x4C-byte object whose vector of 16-byte items at +0x3C
// is deep-copied (func_08A5BC20(bytes, 4) and func_08C15F9C(begin, end, copy, &tag)) and destroyed (func_08BF5B28,
// func_08A5BC54(begin, bytes, 4)) around every call. Elements are divided by 0x2C through the inverse 0xBA2E8BA3.
void func_08C17E04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t first = ctx.gpr[4];
    const std::uint32_t middle = ctx.gpr[5];
    const std::uint32_t last = ctx.gpr[6];
    const std::uint32_t compare = ctx.gpr[7];
    GuestFrame frame(ctx, 0x250u);
    const auto sp = [&](std::uint32_t offset) { return frame.at(offset); };
    // A by-value copy of the comparator at `to` (its vector deep-copied, `tag` the allocator's frame byte).
    const auto copy_compare = [&](std::uint32_t to, std::uint32_t from, std::uint32_t tag) {
        for (const std::uint32_t at : {0x0u, 0x4u, 0x8u, 0xCu}) put(rt, to + at, word(rt, from + at));
        put8(rt, to + 0x10u, byte_u(rt, from + 0x10u));
        put8(rt, to + 0x11u, byte_u(rt, from + 0x11u));
        for (std::uint32_t at = 0x14u; at <= 0x38u; at += 4u) put(rt, to + at, word(rt, from + at));
        const std::uint32_t begin = word(rt, from + 0x3Cu);
        const std::uint32_t bytes = (word(rt, from + 0x40u) - begin) & ~15u;
        put(rt, to + 0x3Cu, 0u);
        put(rt, to + 0x40u, 0u);
        put(rt, to + 0x44u, 0u);
        const std::uint32_t storage = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        put(rt, to + 0x44u, storage + bytes);
        put(rt, to + 0x3Cu, storage);
        put(rt, to + 0x40u, storage);
        put(rt, to + 0x40u, call_set(rt, ctx, 0x08C15F9Cu, {begin, word(rt, from + 0x40u), storage, tag}));
        put(rt, to + 0x48u, word(rt, from + 0x48u));
    };
    const auto destroy_compare = [&](std::uint32_t object, std::uint32_t tag) {
        (void)call_set(rt, ctx, 0x08BF5B28u, {word(rt, object + 0x3Cu), word(rt, object + 0x40u), tag});
        const std::uint32_t begin = word(rt, object + 0x3Cu);
        if (begin == 0u) return;
        const std::uint32_t bytes = static_cast<std::uint32_t>(signed_of(word(rt, object + 0x44u) - begin) >> 4) << 4;
        (void)call_set(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    };
    const auto copy_element = [&](std::uint32_t to, std::uint32_t from) {
        for (std::uint32_t at = 0u; at < 0x2Cu; at += 4u) put(rt, to + at, word(rt, from + at));
    };

    const std::uint32_t heap = sp(0x194u);
    copy_compare(heap, compare, sp(9u));
    const std::uint32_t length = static_cast<std::uint32_t>(signed_of(middle - first) >> 2) * 0xBA2E8BA3u;
    if (signed_of(length) >= 2) {
        const std::uint32_t top = static_cast<std::uint32_t>(signed_of(length - 2u) / 2);
        for (std::uint32_t step = 0u;; ++step) {
            const std::uint32_t parent = top - step;
            copy_element(sp(0x38u), first + parent * 0x2Cu);
            copy_compare(sp(0xB0u), heap, sp(8u));
            (void)call_set(rt, ctx, 0x08C174D4u, {first, parent, length, sp(0x38u), sp(0xB0u)});
            destroy_compare(sp(0xB0u), sp(7u));
            if (step == top) break;
        }
    }
    destroy_compare(heap, sp(6u));
    for (std::uint32_t element = middle; element < last; element += 0x2Cu) {
        if (call_set(rt, ctx, 0x08A15D54u, {compare, element, first}) == 0u) continue;
        std::uint32_t value[11];
        for (std::uint32_t index = 0u; index < 11u; ++index) value[index] = word(rt, element + index * 4u);
        copy_compare(sp(0x148u), compare, sp(5u));
        copy_element(element, first);
        copy_compare(sp(0x64u), sp(0x148u), sp(4u));
        for (std::uint32_t index = 0u; index < 11u; ++index) put(rt, sp(0xCu) + index * 4u, value[index]);
        (void)call_set(rt, ctx, 0x08C174D4u, {first, 0u, length, sp(0xCu), sp(0x64u)});
        destroy_compare(sp(0x64u), sp(3u));
        destroy_compare(sp(0x148u), sp(2u));
    }
    copy_compare(sp(0xFCu), compare, sp(1u));
    (void)call_set(rt, ctx, 0x08C178B0u, {first, middle, sp(0xFCu)});
    destroy_compare(sp(0xFCu), sp(0u));
}

// func_08ACDEF0(player, path, mode) -> 1 when opened (also when the file does not open), else func_08ACDD14(player)'s
// result after closing it: opens a PSMF movie. func_08B0CE58(frame) and func_08ACDD14(player) first; the file
// player+0x40 is opened by func_08B0C9AC (+0x160 = 1) and its 0x800-byte header read (func_08B0C650 with a {buffer,
// size} pair) and checked by the Sony stubs func_08C7AF88..; the decoder's memory (func_08C7ADC8(0x400) bytes at
// +0x310 / +0x314, func_08C7AD40 on +0x1C0 with the callback 0x08ACCDB4) and the ring buffer (+0x308 / +0x30C /
// +0x244 -> +0x240, func_08C7ADD0 with 0x200 packets) are set up; the stream offset +0x514 and the header sizes must
// agree (frame +0 = +8, +4 = +0xC); the header is copied into a buffer of func_08B35DA0(size) bytes at +0x31C (the rest
// read when it is over 0x800) and parsed at +0x2C8 (sizes to +0x320 / +0x324). With one video stream (type 0) and at
// most one audio stream (types 1 / 2) of the counted ones (+0x330), each stream gets the Sony stream handle, its 0x40-byte
// slot at +0x248 + 0x40 n and its record: the video's at +0x3E4 (buffer func_08B2B4D8(0x40, +0x518 * 0x22000)), the
// audio's at +0x4CC (+0x4EC = not type 1, gain +0x4F8 = 1.0); +0x161 marks a video that answers func_08C7AFC0, +0x162 =
// 1 and the counts go to +0x328 / +0x32C.
void func_08ACDEF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t player = ctx.gpr[4];
    const std::uint32_t path = ctx.gpr[5];
    const std::uint32_t mode = ctx.gpr[6];
    GuestFrame frame(ctx, 0x8E0u);
    const auto sp = [&](std::uint32_t offset) { return frame.at(offset); };
    const auto fail = [&]() { (void)call_set(rt, ctx, 0x08ACDD14u, {player}); };
    (void)call_set(rt, ctx, 0x08B0CE58u, {sp(0x50u)});
    (void)call_set(rt, ctx, 0x08ACDD14u, {player});
    const std::uint32_t file = player + 0x40u;
    if (signed_of(call_set(rt, ctx, 0x08B0C9ACu, {file, path, mode})) < 0) {
        ctx.gpr[2] = 1u;
        return;
    }
    put8(rt, player + 0x160u, 1u);
    const std::uint32_t header = sp(0x90u);
    put(rt, sp(0x30u), header);
    put(rt, sp(0x34u), 0x800u);
    if (call_set(rt, ctx, 0x08B0C650u, {file, sp(0x30u)}) != 0x800u) return fail();
    if (call_set(rt, ctx, 0x08C7AF88u, {header}) != 0u) return fail();
    const std::uint32_t work = call_set(rt, ctx, 0x08C7ADC8u, {0x400u});
    put(rt, player + 0x310u, work);
    put(rt, player + 0x314u, call_set(rt, ctx, 0x08B2B5E0u, {work}));
    if (call_set(rt, ctx, 0x08C7AD40u, {player + 0x1C0u, 0x400u, word(rt, player + 0x314u), word(rt, player + 0x310u),
                                        0x08ACCDB4u, player}) != 0u)
        return fail();
    const std::uint32_t ring_size = call_set(rt, ctx, 0x08C7ADB8u, {0u});
    put(rt, player + 0x308u, ring_size);
    const std::uint32_t ring = call_set(rt, ctx, 0x08B35840u, {0x40u, ring_size});
    put(rt, player + 0x30Cu, ring);
    put(rt, player + 0x244u, player + 0x240u);
    if (call_set(rt, ctx, 0x08C7ADD0u, {player + 0x240u, ring, word(rt, player + 0x308u), player + 0x1C0u, 0x200u, 0u, 0u}) != 0u)
        return fail();
    const std::uint32_t offset = word(rt, player + 0x514u);
    if (signed_of(offset) < 0) return fail();
    put(rt, sp(0x40u), 0xFFFFFFFFu);
    put(rt, sp(0x44u), offset);
    if (call_set(rt, ctx, 0x08C7AD90u, {word(rt, player + 0x244u), sp(0x40u)}) != 0u) return fail();
    if (call_set(rt, ctx, 0x08C7AD38u, {word(rt, player + 0x244u), header, sp(0u)}) != 0u) return fail();
    if (call_set(rt, ctx, 0x08C7AD68u, {header, sp(4u)}) != 0u) return fail();
    if (call_set(rt, ctx, 0x08C7AF98u, {header, sp(8u)}) != 0u) return fail();
    if (call_set(rt, ctx, 0x08C7AFB8u, {header, sp(0xCu)}) != 0u) return fail();
    if (word(rt, sp(0u)) != word(rt, sp(8u)) || word(rt, sp(4u)) != word(rt, sp(0xCu))) return fail();
    put(rt, player + 0x15Cu, word(rt, sp(4u)));
    put(rt, player + 0x158u, word(rt, sp(0u)));
    put(rt, player + 0x318u, word(rt, sp(0u)));
    const std::uint32_t copy = call_set(rt, ctx, 0x08B35DA0u, {word(rt, sp(0u))});
    put(rt, player + 0x31Cu, copy);
    for (std::uint32_t at = 0u; at < 0x800u; ++at) put8(rt, copy + at, byte_u(rt, header + at));
    const std::uint32_t size = word(rt, sp(8u));
    if (size >= 0x801u) {
        put(rt, sp(0x28u), word(rt, player + 0x31Cu) + 0x800u);
        put(rt, sp(0x2Cu), size - 0x800u);
        (void)call_set(rt, ctx, 0x08B0C650u, {file, sp(0x28u)});
    }
    const std::uint32_t psmf = player + 0x2C8u;
    if (call_set(rt, ctx, 0x08C7AFD0u, {psmf, word(rt, player + 0x31Cu)}) != 0u) return fail();
    (void)call_set(rt, ctx, 0x08C7AFE0u, {psmf});
    if (call_set(rt, ctx, 0x08C7AFA8u, {psmf, sp(0x10u)}) != 0u) return fail();
    if (call_set(rt, ctx, 0x08C7AFC8u, {psmf, sp(0x14u)}) != 0u) return fail();
    put(rt, player + 0x324u, word(rt, sp(0x14u)));
    put(rt, player + 0x320u, word(rt, sp(0x10u)));
    const std::uint32_t videos = call_set(rt, ctx, 0x08C7AFA0u, {psmf, 0u});
    (void)call_set(rt, ctx, 0x08C7AFA0u, {psmf, 1u});
    (void)call_set(rt, ctx, 0x08C7AFA0u, {psmf, 2u});
    const std::uint32_t audios = call_set(rt, ctx, 0x08C7AFA0u, {psmf, 0xFu});
    const std::uint32_t streams = videos + audios;
    if (signed_of(videos) <= 0 || signed_of(audios) < 0 || signed_of(videos) >= 2 || signed_of(audios) >= 2) return fail();
    std::uint32_t video_count = 0u;
    std::uint32_t audio_count = 0u;
    put(rt, player + 0x330u, streams);
    put8(rt, player + 0x161u, 0u);
    std::uint32_t slot = player + 0x248u;
    std::uint32_t video = player;
    std::uint32_t audio = player;
    for (std::uint32_t stream = 0u; signed_of(streams) > 0 && stream != streams; ++stream, slot += 0x40u) {
        if (call_set(rt, ctx, 0x08C7AF90u, {psmf, stream}) != 0u) return fail();
        if (call_set(rt, ctx, 0x08C7AFD8u, {psmf, sp(0x20u), sp(0x24u)}) != 0u) return fail();
        const std::uint32_t kind = word(rt, sp(0x20u));
        if (kind == 0u) {
            if (signed_of(video_count) > 0) continue;
            if (call_set(rt, ctx, 0x08C7AF90u, {psmf, stream}) == 0u && call_set(rt, ctx, 0x08C7AFC0u, {psmf}) == 0u)
                put8(rt, player + 0x161u, 1u);
            if (call_set(rt, ctx, 0x08C7AF80u, {psmf, sp(0x38u)}) != 0u) return fail();
            const std::uint32_t handle = call_set(rt, ctx, 0x08C7AD48u, {word(rt, player + 0x244u), 0u, word(rt, sp(0x24u))});
            if (handle == 0u) return fail();
            const std::uint32_t entry = call_set(rt, ctx, 0x08C7AD98u, {word(rt, player + 0x244u)});
            if (call_set(rt, ctx, 0x08C7AD30u, {word(rt, player + 0x244u), entry, slot}) != 0u) return fail();
            ++video_count;
            const std::uint32_t frames = word(rt, player + 0x518u);
            put(rt, video + 0x410u, call_set(rt, ctx, 0x08B2B4D8u, {0x40u, (frames << 13) + (frames << 17)}));
            put(rt, video + 0x3F4u, handle);
            put(rt, video + 0x3ECu, entry);
            put(rt, video + 0x3E4u, player);
            put(rt, video + 0x3F0u, slot);
            put(rt, video + 0x3F8u, stream);
            put(rt, video + 0x3E8u, word(rt, player + 0x244u));
            put(rt, video + 0x3FCu, word(rt, sp(0x38u)));
            put8(rt, video + 0x41Du, 0u);
            put(rt, video + 0x400u, word(rt, sp(0x3Cu)));
            put(rt, video + 0x408u, word(rt, sp(0x10u)));
            put(rt, video + 0x404u, 0x200u);
            put8(rt, video + 0x414u, 1u);
            put(rt, video + 0x418u, 0u);
            put8(rt, video + 0x41Cu, 0u);
            put(rt, video + 0x40Cu, 0u);
            put8(rt, video + 0x415u, 0u);
            put8(rt, video + 0x416u, 0u);
            video += 0xECu;
            continue;
        }
        if (signed_of(kind) < 0 || signed_of(kind) >= 3 || signed_of(audio_count) > 0) continue;
        const std::uint32_t handle = call_set(rt, ctx, 0x08C7AD48u, {word(rt, player + 0x244u), kind, word(rt, sp(0x24u))});
        if (handle == 0u) return fail();
        const std::uint32_t ring_handle = word(rt, player + 0x244u);
        (void)call_set(rt, ctx, kind == 1u ? 0x08C7ADE0u : 0x08C7ADB0u, {ring_handle, sp(0x18u), sp(0x1Cu)});
        const std::uint32_t memory = call_set(rt, ctx, 0x08B35840u, {0x40u, word(rt, sp(0x18u))});
        if (memory == 0u) return fail();
        if (call_set(rt, ctx, 0x08C7AD30u, {word(rt, player + 0x244u), memory, slot}) != 0u) return fail();
        put(rt, audio + 0x4DCu, handle);
        ++audio_count;
        put(rt, audio + 0x4ECu, kind != 1u ? 1u : 0u);
        put(rt, audio + 0x4D4u, memory);
        put(rt, audio + 0x4CCu, player);
        put(rt, audio + 0x4D8u, slot);
        put(rt, audio + 0x4E0u, stream);
        put(rt, audio + 0x4D0u, word(rt, player + 0x244u));
        put8(rt, audio + 0x4F5u, 0u);
        put8(rt, audio + 0x4F4u, 0u);
        put(rt, audio + 0x4E4u, word(rt, sp(0x10u)));
        put8(rt, audio + 0x50Eu, 0u);
        put8(rt, audio + 0x4E8u, 1u);
        put8(rt, audio + 0x50Du, 0u);
        put(rt, audio + 0x4F0u, 0u);
        put_float(rt, audio + 0x4F8u, 1.0f);
        put(rt, audio + 0x4FCu, 0u);
        put(rt, audio + 0x508u, 0u);
        put8(rt, audio + 0x50Cu, 0u);
        put(rt, audio + 0x500u, word(rt, sp(0x10u)));
        put8(rt, audio + 0x4E9u, 0u);
        put8(rt, audio + 0x4EAu, 0u);
        audio += 0xF0u;
    }
    put8(rt, player + 0x162u, 1u);
    put(rt, player + 0x328u, video_count);
    put(rt, player + 0x32Cu, audio_count);
    ctx.gpr[2] = 1u;
}

} // namespace hot_batch_131
} // namespace gt::game

#define HOT131(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_131::name, gt::ReturnKind::kind)
// HOT131(0x08B00770u, func_08B00770, Word);  // batch 131: compared 0 in the fast gate (no route reaches it)
// HOT131(0x08C17E04u, func_08C17E04, Word);  // batch 131: compared 0 in the fast gate (no route reaches it)
// HOT131(0x08ACDEF0u, func_08ACDEF0, Word);  // batch 131: compared 0 in the fast and the full gate (a movie open the routes do not compare)
