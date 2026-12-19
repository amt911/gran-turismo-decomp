// 0x089FA424: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089FA424 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose result stays in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in f12-f15.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original
// sets them.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline float as_float(u32 bits) { return std::bit_cast<float>(bits); }
// The low 32 bits of a 32 x 32 product (`mult` / `mflo`), the same modulo 2^32 for signed and unsigned operands.
inline u32 low_product(u32 a, u32 b) { return a * b; }
// `sra`: the arithmetic right shift the asm uses for pointer differences (gcc and clang shift a signed value so).
inline u32 sra32(u32 value, unsigned shift) { return static_cast<u32>(signed_of(value) >> shift); }

// The FPU's add / subtract / divide: the results that are NaN only because an infinity met one (inf - inf, inf / inf,
// 0 / 0) are the PSP's default NaN (0x7FC00000), not the host's (0xFFC00000, as in `psp_mul`).
inline float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}
inline float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}
inline float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}

// A guest function called with a float argument in f12 (and f13) and a float result.
inline float call_float(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                        std::initializer_list<float> float_arguments) {
    return call_setf(rt, ctx, address, arguments, float_arguments).f0;
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: its count at -4, the
// 0xC-byte rep before it): unless the rep is `empty`, func_08B60804(&count, -1) steps the count and `release`(rep, frame)
// frees it when the old count was not positive.
inline void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(rt, slot);
    const u32 rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// func_089FA424(self, holder) -> self.
// holder's word is the source object (checked against 0x08CA8610 by func_08A5BB7C). Its virtual slot 0x84 fills the
// temporary at frame+0x14 with an element, and that element's slot 0x78 is asked for a count; the temporary is
// destroyed (func_08A5B9EC). With a count of 0 the four floats at frame+0x60 (started as 1.0, word +0x10 = -1) come
// from elements 0..3 of the same source: slot 0x84 into frame+0x10, the element's slot 0x3C gives a value, 0 below zero
// becomes 0.0, 0x100 and above 255.0, and that over 255.0 is the float; then func_089F9D80(self, frame + 0x60).
// Otherwise an 0x80-byte area from func_08B35840(0x10, 0x80) (frame+0x60 begin, +0x64 end, +0x68 capacity) is set up by
// func_08BE6028(area, 4, frame+0x20 {1.0, 1.0, 1.0, 1.0, -1}, frame+2) and four 0x20-byte records are filled from
// elements 0..3 of the source (slot 0x84, then the element's slot 0x7C decides): 1 copies the element's slot 0xC string
// (a value object built by func_08A0B0CC(frame+0x40, string), assigned by func_089641C4(record, value), record+0x10 = the
// value's word +0x10, the string released like a copy-on-write string, the element's temporary destroyed); 4 fills the
// record's four floats like the single vector above. The record loop's temporary is destroyed after each record. Then
// func_089FA398(self, frame + 0x60), func_08BE5888(area begin, area end, frame + 0), and the area freed
// (func_08B35254) when non-zero.
void func_089FA424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0xC0u);
    const auto check = [&](u32 object) {
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA8610u});
    };
    // An element's slot 0x3C as a float: 0.0 below zero, 1.0 at 0x100 and above, else the value, all over 255.0.
    const auto factor_of = [&](u32 element) {
        const s32 value = signed_of(call_virtual_at(rt, ctx, element, 0x3Cu, {element}));
        const float scaled = value < 0 ? 0.0f : (value >= 0x100 ? 255.0f : static_cast<float>(value));
        return psp_div(scaled, 255.0f);
    };
    // The element of the source at `index`, through the temporary at `slot`: slot 0x84, its word checked.
    const auto element_at = [&](u32 slot, u32 index) {
        const u32 source = word(rt, holder);
        check(source);
        call_virtual_at(rt, ctx, source, 0x84u, {slot, source, index});
        const u32 element = word(rt, slot);
        check(element);
        return element;
    };
    const u32 first = element_at(frame.at(0x14u), 0u);
    const u32 count = call_virtual_at(rt, ctx, first, 0x78u, {first});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    if (count == 0u) {
        put_float(rt, frame.at(0x60u), 1.0f);
        put(rt, frame.at(0x70u), 0xFFFFFFFFu);
        put_float(rt, frame.at(0x6Cu), 1.0f);
        put_float(rt, frame.at(0x68u), 1.0f);
        put_float(rt, frame.at(0x64u), 1.0f);
        for (u32 i = 0; i != 4u; ++i) {
            const float factor = factor_of(element_at(frame.at(0x10u), i));
            put_float(rt, frame.at(0x60u) + i * 4u, factor);
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        }
        call_set(rt, ctx, 0x089F9D80u, {self, frame.at(0x60u)});
        ctx.gpr[2] = self;
        return;
    }
    put(rt, frame.at(0x60u), 0u);
    put(rt, frame.at(0x64u), 0u);
    put(rt, frame.at(0x68u), 0u);
    const u32 area = call_set(rt, ctx, 0x08B35840u, {0x10u, 0x80u});
    put(rt, frame.at(0x68u), area + 0x80u);
    put(rt, frame.at(0x60u), area);
    put(rt, frame.at(0x64u), area);
    put_float(rt, frame.at(0x20u), 1.0f);
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x2Cu), 1.0f);
    put_float(rt, frame.at(0x28u), 1.0f);
    put_float(rt, frame.at(0x24u), 1.0f);
    call_set(rt, ctx, 0x08BE6028u, {area, 4u, frame.at(0x20u), frame.at(2u)});
    put(rt, frame.at(0x64u), word(rt, frame.at(0x60u)) + 0x80u);
    for (u32 record_index = 0; record_index != 4u; ++record_index) {
        const u32 offset = record_index * 0x20u;
        const u32 element = element_at(frame.at(0x18u), record_index);
        const u32 kind = call_virtual_at(rt, ctx, element, 0x7Cu, {element});
        if (kind == 1u) {
            const u32 reloaded = word(rt, frame.at(0x18u));  // s0, read again after the 0x7C answer
            const u32 record = word(rt, frame.at(0x60u)) + offset;
            check(reloaded);
            call_virtual_at(rt, ctx, reloaded, 0x84u, {frame.at(8u), reloaded, 0u});
            const u32 text = word(rt, frame.at(8u));
            check(text);
            call_virtual_at(rt, ctx, text, 0xCu, {frame.at(0xCu), text});  // a1 = the object, as for every slot call here
            call_set(rt, ctx, 0x08A0B0CCu, {frame.at(0x40u), frame.at(0xCu)});
            if (record != frame.at(0x40u)) {
                call_set(rt, ctx, 0x089641C4u, {record, frame.at(0x40u)});
                put(rt, record + 0x10u, word(rt, frame.at(0x50u)));
            }
            release_string(rt, ctx, frame.at(0xCu), 0x08D74FD0u, 0x08B8542Cu, frame.at(1u));
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        } else {
            // The original asks slot 0x7C of the element a second time for the comparison with 4.
            const u32 again = word(rt, frame.at(0x18u));
            check(again);
            if (call_virtual_at(rt, ctx, again, 0x7Cu, {again}) == 4u) {
                for (u32 i = 0; i != 4u; ++i) {
                    const u32 destination = word(rt, frame.at(0x60u)) + offset + i * 4u;
                    const u32 owner = word(rt, frame.at(0x18u));
                    check(owner);
                    call_virtual_at(rt, ctx, owner, 0x84u, {frame.at(4u), owner, i});
                    const u32 value = word(rt, frame.at(4u));
                    check(value);
                    put_float(rt, destination, factor_of(value));
                    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
                }
            }
        }
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
    }
    call_set(rt, ctx, 0x089FA398u, {self, frame.at(0x60u)});
    call_set(rt, ctx, 0x08BE5888u, {word(rt, frame.at(0x60u)), word(rt, frame.at(0x64u)), frame.at(0u)});
    const u32 storage = word(rt, frame.at(0x60u));
    if (storage != 0u) call_set(rt, ctx, 0x08B35254u, {storage});
    ctx.gpr[2] = self;
}


} // namespace
} // namespace big_089FA424
} // namespace gt::game

GT_DECOMP(0x089FA424u, gt::game::big_089FA424::func_089FA424, gt::ReturnKind::Word);
