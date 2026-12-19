// 0x08B07ACC: walks a record's chain of entries, their child nodes and the elements of each node, handing every element
// to one of five writers by its kind byte and keeping the results in the object's accumulators. (a0 = the object,
// a1 = the record, a2 = a short list, f12 = a speed). Written by hand from `tools/disasm`; the original's frame copies
// (the cursors it keeps of the tables it walks) are written in its order because the callees' memory check sees them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B07ACC {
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
inline float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}


void func_08B07ACC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 list = ctx.gpr[6];
    GuestFrame frame(ctx, 0xF0u);
    const float scale = psp_div(1.0f, ctx.fpr[12]);
    const float step = psp_mul(scale, float_at(rt, self + 0x4Cu));
    const s32 limit = signed_of(low_product(sra32(word(rt, self + 4u) - word(rt, self), 4), 0xB6DB6DB7u) - 6u);
    // The prologue's float spills are ordinary stores (the memory check at a call compares them): f21 and f20 are
    // saved before the body renames them.
    put_float(rt, frame.at(0xE4u), ctx.fpr[21]);
    put_float(rt, frame.at(0xE0u), ctx.fpr[20]);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    // A byte stored into the frame and read back as a word: the call's first argument word carries the stack's stale
    // upper bytes, as the original's does. put8 truncates 0xB6DB6DB7 to its low byte 0xB7, as the asm's `sb` does.
    put8(rt, frame.at(0x40u), 0xB6DB6DB7u);
    const u32 leader = word(rt, frame.at(0x40u));
    u32 element_base = word(rt, self + 0xCu);
    u32 accumulator = word(rt, self);
    u32 exported = word(rt, self + 0x18u);
    u32 entry = word(rt, record) + static_cast<u32>(signed_half(rt, list)) * 0xF0u;
    // The original's frame copies (the cursors it keeps of the tables it walks), in its order.
    put(rt, frame.at(0x9Cu), static_cast<u32>(limit));
    put(rt, frame.at(0x90u), element_base);
    put(rt, frame.at(0x98u), self + 0xCu);
    put(rt, frame.at(0x94u), self + 0x18u);
    put(rt, frame.at(0xA4u), record + 0x44u);
    put(rt, frame.at(0x60u), leader);
    put(rt, frame.at(0x68u), entry);
    put(rt, frame.at(0x4Cu), 0u);
    put(rt, frame.at(0x48u), entry);
    put(rt, frame.at(0x44u), record);
    put(rt, frame.at(0x50u), leader);
    put(rt, frame.at(0x54u), record);
    put(rt, frame.at(0x58u), entry);
    put(rt, frame.at(0x5Cu), 0u);
    put(rt, frame.at(0x64u), record);
    put(rt, frame.at(0x6Cu), 0u);
    while (entry != 0u) {
        const s32 first_child = signed_half(rt, entry + 0xECu);
        if (first_child >= 0) {
            put16(rt, entry + 0xE2u, half_u(rt, entry + 0xE2u) & ~4u);
            const u32 magic = low_product(sra32(entry - word(rt, record), 4), 0xEEEEEEEFu);
            u32 writer = call_set(rt, ctx, 0x08B05788u, {self, entry, magic});
            u32 node = word(rt, record + 0x44u) + (static_cast<u32>(first_child) << 3);
            {
                const u32 stale = word(rt, frame.at(0x20u));  // read before anything of this function writes it
                put(rt, frame.at(0x2Cu), 0u);
                put(rt, frame.at(0x70u), stale);
                put(rt, frame.at(0x28u), node);
                put(rt, frame.at(0x24u), record + 0x44u);
                put(rt, frame.at(0x30u), stale);
                put(rt, frame.at(0x34u), record + 0x44u);
                put(rt, frame.at(0x38u), node);
                put(rt, frame.at(0x3Cu), 0u);
                put(rt, frame.at(0x74u), record + 0x44u);
                put(rt, frame.at(0x78u), node);
                put(rt, frame.at(0x7Cu), 0u);
            }
            while (node != 0u) {
                u32 element = word(rt, record + 0x60u) + static_cast<u32>(signed_half(rt, node + 4u)) * 84u;
                {
                    const u32 stale = word(rt, frame.at(0u));
                    put(rt, frame.at(0x80u), stale);
                    put(rt, frame.at(0x0Cu), 0u);
                    put(rt, frame.at(0x08u), element);
                    put(rt, frame.at(0x04u), record + 0x60u);
                    put(rt, frame.at(0x10u), stale);
                    put(rt, frame.at(0x14u), record + 0x60u);
                    put(rt, frame.at(0x18u), element);
                    put(rt, frame.at(0x1Cu), 0u);
                    put(rt, frame.at(0x84u), record + 0x60u);
                    put(rt, frame.at(0x88u), element);
                    put(rt, frame.at(0x8Cu), 0u);
                }
                while (element != 0u) {
                    const s32 target = signed_half(rt, node + 2u);
                    const u32 kind = byte_u(rt, element + 0x50u);
                    u32 result;
                    if (target >= 0) {
                        const u32 item = word(rt, record) + static_cast<u32>(target) * 0xF0u;
                        const u32 previous = call_set(rt, ctx, 0x08B05788u, {self, item, static_cast<u32>(target)});
                        if (kind == 4u) {
                            result = call_setf(rt, ctx, 0x08B06C10u, {accumulator, element_base, element, entry, item, writer, previous},
                                               {step, float_at(rt, self + 0x54u)})
                                         .v0;
                        } else if (kind == 5u) {
                            result = call_setf(rt, ctx, 0x08B07048u, {accumulator, element_base, element, entry, item, writer, previous},
                                               {step, float_at(rt, self + 0x54u)})
                                         .v0;
                        } else {
                            result = call_setf(rt, ctx, 0x08B07630u,
                                               {accumulator, element_base, element, entry, item, writer, previous, word(rt, self + 0x3Cu)},
                                               {step, float_at(rt, self + 0x50u)})
                                         .v0;
                        }
                    } else if (kind == 4u) {
                        result = call_setf(rt, ctx, 0x08B063FCu, {accumulator, element_base, element, entry, writer},
                                           {step, float_at(rt, self + 0x54u)})
                                     .v0;
                    } else {
                        result = call_setf(rt, ctx, 0x08B066B8u,
                                           {accumulator, element_base, element, entry, writer, word(rt, self + 0x3Cu)},
                                           {step, float_at(rt, self + 0x50u)})
                                     .v0;
                    }
                    put16(rt, exported + 2u, result);
                    put16(rt, exported, low_product(sra32(element - word(rt, record + 0x60u), 2), 0x3CF3CF3Du));
                    accumulator += result * 112u;
                    exported += 4u;
                    const s32 accumulated = signed_of(result + word(rt, self + 0x3Cu));
                    put(rt, self + 0x38u, word(rt, self + 0x38u) + 1u);
                    put(rt, self + 0x3Cu, static_cast<u32>(accumulated));
                    if (!(accumulated < limit) ||
                        !(signed_of(word(rt, self + 0x34u)) < signed_of(word(rt, self + 0x30u)))) {
                        call_setf(rt, ctx, 0x08B05D24u, {self, record}, {scale});
                        element_base = word(rt, self + 0xCu);
                        exported = word(rt, self + 0x18u);
                        put(rt, self + 0x34u, 0u);
                        put(rt, self + 0x38u, 0u);
                        put(rt, self + 0x3Cu, 0u);
                        accumulator = word(rt, self);
                        writer = call_set(rt, ctx, 0x08B05788u, {self, entry, magic});
                    }
                    const s32 next_element = signed_half(rt, element + 0x52u);
                    element = next_element < 0 ? 0u : word(rt, record + 0x60u) + static_cast<u32>(next_element) * 84u;
                }
                const s32 next_node = signed_half(rt, node + 6u);
                node = next_node < 0 ? 0u : word(rt, record + 0x44u) + (static_cast<u32>(next_node) << 3);
            }
        }
        put(rt, frame.at(0x6Cu), entry);  // the delay slot's store, before the call
        const u32 next = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(call_set(rt, ctx, 0x08C46D74u, {entry, frame.at(0x60u), self}))));
        entry = signed_of(next) < 0 ? 0u : word(rt, record) + next * 0xF0u;
    }
    call_setf(rt, ctx, 0x08B05D24u, {self, record}, {scale});
}

} // namespace
} // namespace big_08B07ACC
} // namespace gt::game

GT_DECOMP(0x08B07ACCu, gt::game::big_08B07ACC::func_08B07ACC, gt::ReturnKind::Word);
