// ---- from main-session batch 289 (draft a85be5f7d8e766fcdeab20ac0ca3768eac413336) ----
// Main-session batch 289: functions the gate could not run with useful inputs, drafted from `tools.disasm` as
// structured C. 0x08C65724 is libstdc++ locale code (the facet at 0x08D77494 formatter); 0x08AAEE04 is the engine's
// own declaration collector (the MDeclModule/MDeclValue/MDumpModule type names it throws). Role words describe the
// access shape where no evidence names a field. The third candidate, 0x08C5E4B0, is a ~400-instruction two-range
// iterator scanner whose state flow could not be transcribed with confidence and is left for a later batch.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
// sp_loads lists the `lw $s0, off($sp)` in 0x08AAEE04; each is a stack local the C++ reads through `fp + off`.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_289 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order):
// what the callee does not take stays as the caller had it; v0 / v1 / f0 of the callee stay in the registers.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A signed byte load, sign-extended into a word, as `lb` leaves it.
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// A four-byte value dropped into the guest stack at an unaligned address (the `swl`/`swr` pair), low byte first.
void store_unaligned_word(Runtime &rt, u32 address, u32 value) {
    for (unsigned i = 0u; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}

// The empty std::string representation the locale code compares against.
constexpr u32 kEmptyString = 0x08D77498u;
// The byte the string code writes after the last character (the value-initialized CharT).
constexpr u32 kStringTerminator = 0x08CDBE28u;

// The inlined std::string::push_back the locale formatter carries: grow through 0x08C75840 when the capacity is short
// or the representation is shared, then write the character, the new length, a zeroed reference count and the
// terminator byte. (0x08C65724 at 0x08C65928 and 0x08C65AA8.)
void string_push_back(Runtime &rt, AllegrexContext &ctx, u32 object, u32 character) {
    u32 data = word(rt, object);
    const u32 length = word(rt, data - 0xCu);
    const u32 new_length = length + 1u;
    bool grow = word(rt, data - 8u) < new_length;
    if (!grow) grow = static_cast<s32>(word(rt, data - 4u)) > 0;
    if (grow) {
        call_set(rt, ctx, 0x08C75840u, {object, new_length});
        data = word(rt, object);
    }
    rt.memory().store8(data + word(rt, data - 0xCu), static_cast<std::uint8_t>(character));
    const u32 base = word(rt, object);
    put(rt, base - 4u, 0u);
    put(rt, base - 0xCu, new_length);
    rt.memory().store8(base + new_length, rt.memory().load8(kStringTerminator));
}

// 0x08C65724 (a1 = handle: word +0 an object, byte +4 a flag; a2 = ios_base; a3 = fill character, sign-extended;
// t0 = pointer to the digit string): runs the locale facet 0x08D77494 over the digits into two temporary strings and
// returns {v0 = the handle's word, v1 = its flag (or 1 when the object's virtual slot 0x30 disagrees with the width)}.
// a0 is dead on entry. The facet has 0x44 bytes and is created lazily through the table at ios_base + 0x6C.

// 0x08AAEE04 (a0 = the caller's output handle, returned untouched; a1 = a module object; a2 = a flag container):
// collects the module's declarations (the map at +0x28 into the vector at +0x3C when that is empty, then sorted),
// wraps each one plus the module itself in 0x20/0x18-byte declaration values (vtables 0x08CD5E30 / 0x08CD5E80 /
// 0x08CD5E58) and appends them to the holder built at fp + 0x3C. The names thrown on a null declaration are the
// engine's own type names ("MDeclValue", "MDumpModule", "MDeclModule", at 0x08CB39CC / 0x08CB39D8 / 0x08CB39A4).
void func_08AAEE04(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 module = ctx.gpr[5];
    const u32 flags = ctx.gpr[6];
    GuestFrame frame(ctx, 0xA0u);
    const u32 fp = ctx.gpr[29];

    put(rt, fp + 0x60u, result);
    call_set(rt, ctx, 0x08A5BAB8u, {result, 0x08CF6ED8u});  // the type registry
    if (word(rt, module + 0x14u) == 7u) {
        ctx.gpr[2] = word(rt, fp + 0x60u);
        return;
    }

    if (word(rt, module + 0x38u) == 0u) {
        // 0x08AAEE68: the module has no declarations yet; register just the module value.
        put(rt, fp + 0x30u, module);
        call_set(rt, ctx, 0x08AAE20Cu, {fp + 0x34u, fp + 0x30u});
        const u32 value = call_set(rt, ctx, 0x08A5BC20u, {0x20u, 4u}).v0;
        call_set(rt, ctx, 0x08A5B828u, {value});
        put(rt, value, 0x08CD5E30u);
        call_set(rt, ctx, 0x08AAE214u, {value + 0xCu, fp + 0x34u});
        put(rt, value, 0x08CD5E80u);
        rt.memory().store8(value + 0x10u, 0u);
        put(rt, value + 0x14u, 0u);
        put(rt, value + 0x1Cu, 0u);
        put(rt, value + 0x18u, 0u);
        put(rt, fp + 0x10u, value);
        call_set(rt, ctx, 0x08AB6F54u, {fp + 0x38u, fp + 0x10u});
        if (result != fp + 0x38u) call_set(rt, ctx, 0x08A5BAD8u, {result, word(rt, fp + 0x38u)});
        call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x38u});
        call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x34u});
        ctx.gpr[2] = word(rt, fp + 0x60u);
        return;
    }

    // 0x08AAEF0C: an empty declaration vector is filled from the map at module + 0x28 (walked through 0x08B5F100).
    if (word(rt, module + 0x3Cu) == word(rt, module + 0x40u)) {
        const u32 sentinel = module + 0x28u;
        u32 node = word(rt, module + 0x30u);
        if (node != sentinel) {
            do {
                const u32 type = word(rt, word(rt, node + 0x10u) + 4u);
                call_set(rt, ctx, 0x08AAE214u, {fp + 0x50u, node + 0x14u});
                put(rt, fp + 0x4Cu, type);
                const u32 end = word(rt, module + 0x40u);
                const u32 capacity = word(rt, module + 0x44u);
                rt.memory().store8(fp + 0x54u, 0u);
                if (end == capacity) {
                    // 0x08AAEF94: the vector grows through 0x08C356C8.
                    call_set(rt, ctx, 0x08C356C8u, {module + 0x3Cu, word(rt, module + 0x40u), fp + 0x4Cu});
                } else {
                    if (end != 0u) {
                        put(rt, end, word(rt, fp + 0x4Cu));
                        call_set(rt, ctx, 0x08AAE214u, {end + 4u, fp + 0x50u});
                        rt.memory().store8(end + 8u, rt.memory().load8(fp + 0x54u));
                    }
                    put(rt, module + 0x40u, word(rt, module + 0x40u) + 0xCu);
                }
                call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x50u});
                node = call_set(rt, ctx, 0x08B5F100u, {node}).v0;
            } while (node != sentinel);
        }

        // 0x08AAEFBC: sort the gathered elements (12 bytes each; the asm divides by 12 through 0xAAAAAAAB).
        const u32 begin = word(rt, module + 0x3Cu);
        const u32 end = word(rt, module + 0x40u);
        if (begin != end) {
            u32 depth = static_cast<u32>((static_cast<u32>(end - begin) >> 2) * 0xAAAAAAABu);
            u32 shifts = 0u;
            if (depth != 1u) {
                do {
                    depth = static_cast<u32>(static_cast<s32>(depth) >> 1);
                    ++shifts;
                } while (depth != 1u);
                depth = shifts << 1;
            } else {
                depth = 0u;
            }
            call_set(rt, ctx, 0x08C366E8u, {begin, end, depth, begin});
            call_set(rt, ctx, 0x08C35C80u, {begin, end, begin});
        }
    }

    // 0x08AAF018: the holder built at fp + 0x3C starts with the module's own value.
    put(rt, fp + 0x28u, module);
    call_set(rt, ctx, 0x08AAE20Cu, {fp + 0x2Cu, fp + 0x28u});
    const u32 module_value = call_set(rt, ctx, 0x08A5BC20u, {0x20u, 4u}).v0;
    call_set(rt, ctx, 0x08A5B828u, {module_value});
    put(rt, module_value, 0x08CD5E30u);
    call_set(rt, ctx, 0x08AAE214u, {module_value + 0xCu, fp + 0x2Cu});
    put(rt, module_value, 0x08CD5E80u);
    rt.memory().store8(module_value + 0x10u, 0u);
    put(rt, module_value + 0x1Cu, 0u);
    put(rt, module_value + 0x14u, 0u);
    put(rt, module_value + 0x18u, 0u);
    put(rt, fp + 0x0Cu, module_value);
    call_set(rt, ctx, 0x08AB6F54u, {fp + 0x3Cu, fp + 0x0Cu});
    call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x2Cu});

    // 0x08AAF0A4: one pass over the (sorted) elements; the byte at +8 marks one already handled.
    u32 element_base = word(rt, module + 0x3Cu);
    u32 offset = 0u;  // s4, steps by 0xC
    u32 handled = 0u;  // s7
    for (;;) {
        const u32 count = (word(rt, module + 0x40u) - element_base) / 12u;
        if (!(handled < count)) break;
        const u32 element = element_base + offset;
        if (rt.memory().load8(element + 8u) == 0u) {
            rt.memory().store8(element + 8u, 1u);
            const u32 handle = word(rt, element + 4u);
            if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39CCu, handle});
            call_set(rt, ctx, 0x08AAE358u, {fp + 0x24u, handle});
            const u32 locked = word(rt, fp + 0x24u);
            call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x24u});
            if (locked == module) {
                // 0x08AAF0F8: the element is the module itself; its virtual slot 0x20 fills fp + 0x40.
                const u32 inner = word(rt, word(rt, module + 0x3Cu) + offset + 4u);
                if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39CCu});
                const u32 target = word(rt, word(rt, inner) + 0x20u);
                call_indirect(rt, ctx, target, {fp + 0x40u, inner, flags});
                const u32 produced = word(rt, fp + 0x40u);
                if (produced != 0u) {
                    const u32 holder = word(rt, fp + 0x3Cu);
                    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39D8u});
                    call_set(rt, ctx, 0x08AB70ECu, {holder, fp + 0x40u});
                }
            } else {
                // 0x08AAF168: another module's value, linked into the holder.
                const u32 holder = word(rt, fp + 0x3Cu);
                if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39D8u});
                if (word(rt, holder + 0x14u) != word(rt, holder + 0x18u)) {
                    const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0xCu, 4u}).v0;
                    if (node + 8u != 0u) call_set(rt, ctx, 0x08AB6F6Cu, {node + 8u, fp + 0x3Cu});
                    call_set(rt, ctx, 0x08B5C078u, {node, flags});
                }
                const u32 inner = word(rt, word(rt, module + 0x3Cu) + offset + 4u);
                if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39CCu});
                call_set(rt, ctx, 0x08AAE358u, {fp + 0x40u, inner});
                const u32 locked_other = word(rt, fp + 0x40u);
                if (locked_other == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39A4u});
                const u32 target = word(rt, word(rt, locked_other) + 0x20u);
                call_indirect(rt, ctx, target, {fp + 0x44u, locked_other, flags});
                if (word(rt, fp + 0x44u) != 0u) {
                    const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0xCu, 4u}).v0;
                    if (node + 8u != 0u) call_set(rt, ctx, 0x08AB6F6Cu, {node + 8u, fp + 0x44u});
                    call_set(rt, ctx, 0x08B5C078u, {node, flags});
                }

                // 0x08AAF248: when the flag container is not empty, its first node is dropped (or a fresh module
                // value replaces it at the holder).
                if (word(rt, flags) != flags) {
                    const u32 first = word(rt, flags + 4u);
                    if (word(rt, first + 8u) == word(rt, fp + 0x3Cu)) {
                        call_set(rt, ctx, 0x08B5C094u, {first});
                        call_set(rt, ctx, 0x08A5B9ECu, {first + 8u});
                        call_set(rt, ctx, 0x08A5BC54u, {first, 0xCu, 4u});
                    } else {
                        put(rt, fp + 0x18u, module);
                        call_set(rt, ctx, 0x08AAE20Cu, {fp + 0x1Cu, fp + 0x18u});
                        const u32 value = call_set(rt, ctx, 0x08A5BC20u, {0x20u, 4u}).v0;
                        call_set(rt, ctx, 0x08A5B828u, {value});
                        put(rt, value, 0x08CD5E30u);
                        call_set(rt, ctx, 0x08AAE214u, {value + 0xCu, fp + 0x1Cu});
                        put(rt, value, 0x08CD5E80u);
                        rt.memory().store8(value + 0x10u, 0u);
                        put(rt, value + 0x14u, 0u);
                        put(rt, value + 0x1Cu, 0u);
                        put(rt, value + 0x18u, 0u);
                        put(rt, fp + 0x08u, value);
                        call_set(rt, ctx, 0x08AB6F54u, {fp + 0x20u, fp + 0x08u});
                        call_set(rt, ctx, 0x08A5BAD8u, {fp + 0x3Cu, word(rt, fp + 0x20u)});
                        call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x20u});
                        call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x1Cu});
                    }
                }

                // 0x08AAF31C: the element's own declaration value (0x18 bytes, vtable 0x08CD5E58).
                const u32 key = word(rt, module + 0x3Cu) + offset;  // 0x08AAF318 reloads the element
                call_set(rt, ctx, 0x08B85EB8u, {fp + 0x14u, word(rt, key), fp + 1u});
                const u32 value = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u}).v0;
                call_set(rt, ctx, 0x08A5B828u, {value});
                put(rt, value, 0x08CD5E30u);
                call_set(rt, ctx, 0x08AAE214u, {value + 0xCu, key + 4u});
                put(rt, value, 0x08CD5E58u);
                call_set(rt, ctx, 0x08B88F44u, {value + 0x14u, fp + 0x14u});
                rt.memory().store8(value + 0x10u, 0u);
                put(rt, fp + 0x04u, value);
                call_set(rt, ctx, 0x08AB6F54u, {fp + 0x48u, fp + 0x04u});
                const u32 representation = word(rt, fp + 0x14u) - 0xCu;
                if (representation != 0x08D74FD0u) {
                    const u32 references =
                        call_set(rt, ctx, 0x08B60804u, {word(rt, fp + 0x14u) - 4u, 0xFFFFFFFFu}).v0;
                    if (static_cast<s32>(references) <= 0) call_set(rt, ctx, 0x08B8542Cu, {representation, fp});
                }
                const u32 last_holder = word(rt, fp + 0x3Cu);
                if (last_holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39D8u});
                call_set(rt, ctx, 0x08AB70ECu, {last_holder, fp + 0x48u});
                call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x48u});
                call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x44u});
            }

            // 0x08AAF3FC: the temporary at fp + 0x40 is released at the end of both branches.
            call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x40u});
        }

        element_base = word(rt, module + 0x3Cu);
        ++handled;
        offset += 0xCu;
    }

    // 0x08AAF438: release the holder and return the caller's handle.
    const u32 holder = word(rt, fp + 0x3Cu);
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39D8u});
    if (word(rt, holder + 0x14u) != word(rt, holder + 0x18u) && result != fp + 0x3Cu)
        call_set(rt, ctx, 0x08A5BAD8u, {result, word(rt, fp + 0x3Cu)});
    call_set(rt, ctx, 0x08A5B9ECu, {fp + 0x3Cu});
    ctx.gpr[2] = word(rt, fp + 0x60u);
}

} // namespace
} // namespace new_batch_main_289
} // namespace gt::game

#define MAIN289(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_289::name, gt::ReturnKind::kind)
MAIN289(0x08AAEE04u, func_08AAEE04, Word);

// ---- from main-session batch 290 (draft 663ffb0a1a049a1fbb976cc13e8354bc5a44e89f) ----
// New batch main-290 (draft, unverified): big functions the gate could not run with useful inputs, written as structured C
// from tools.disasm. 0x08C5EB14 is left out: its control flow is one loop body entered from a dozen places (each a
// different "next entry / virtual +0x24" flavour sharing 0xEC7C / 0xED58 / 0xEE00 / 0xEF54 / 0xEFCC), so no structured
// body reproduces it without guessing which block belongs to which state; it is skipped rather than drafted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_290 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 stay in the context like the original's (a callee that sets no v0 hands on the
// previous one, which the asm's `jal` also leaves behind).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}

constexpr float fbits(u32 bits) { return std::bit_cast<float>(bits); }
float fabs_bits(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) & 0x7FFFFFFFu); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// One of the object's two segment checks (0x088B5AB0 / 0x088B5BD8 differ only in their arguments): the buffer at frame +0x10
// is laid out by 0x088C50B8 for `mode`, 0x088C50D4 stores the answer for `mode` and the old half at out + quantized_slot back
// into that half, the holder's virtual at vtable +8 is asked with the query at frame +0x18 and, when it answers, dy =
// -word(frame +0x44) - out_z and dx = word(frame +0x40) - out_x are crossed with the sine and cosine of out's heading
// (0x08B498AC writes them to sin_out and cos_out): dy*sin - cos*dx is accumulated as sqrt(dx*dx + dy*dy) into
// out + accumulated_slot when it is above 0 (`positive`) or below 0. The last callee's v0 is what the caller then returns.
void run_segment_check(Runtime &rt, AllegrexContext &ctx, u32 frame, u32 object, u32 holder, u32 out, u32 quantized_slot,
                       u32 accumulated_slot, u32 mode, float travel, u32 sin_out, u32 cos_out, bool positive) {
    call(rt, ctx, 0x088C50B8u, {frame + 0x10u, object, mode});
    const s32 stored = signed_half(rt, out + quantized_slot);
    const float period = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
    const u32 answer =
        call_full(rt, ctx, 0x088C50D4u, {frame + 0x10u, static_cast<u32>(stored)}, {travel, period}).v0;
    put(rt, frame + 0x20u, mode);
    put(rt, frame + 0x24u, static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(answer))));
    put_half(rt, out + quantized_slot, answer);
    if (call_indirect(rt, ctx, word(rt, word(rt, holder) + 8u), {holder, object, frame + 0x18u}) == 0u) return;
    const float neg_y = -float_at(rt, frame + 0x44u);
    const float origin_y = float_at(rt, frame + 0x40u);
    const float hit_z = float_at(rt, out + 0xCu);
    const float hit_x = float_at(rt, out + 4u);
    const float heading = float_at(rt, out + 0x10u);
    const float dy = neg_y - hit_z;
    const float dx = origin_y - hit_x;
    // The word at frame +0x48 sits in 0x08B498AC's delay slot.
    put_float(rt, frame + 0x48u, neg_y);
    call_full(rt, ctx, 0x08B498ACu, {sin_out, cos_out}, {heading});
    const float sin_value = float_at(rt, sin_out);
    const float cos_value = float_at(rt, cos_out);
    const float cos_part = psp_mul(cos_value, dx);
    const float difference = psp_mul(dy, sin_value) - cos_part;
    if (positive ? (0.0f < difference) : (difference < 0.0f)) {
        const float length = call_full(rt, ctx, 0x08B49D7Cu, {}, {psp_mul(dx, dx) + psp_mul(dy, dy)}).f0;
        put_float(rt, out + accumulated_slot, float_at(rt, out + accumulated_slot) + length);
    }
}

// 0x088B5670 (out = a0, object = a1, f12 = distance travelled): advances along the object's rail. It clears out's flags bit 0
// (an `ins` of zero), gives up when the virtual at vtable +0x18 does not accept mode 6, fills the buffer at sp+8 with
// 0x088C50B8 and picks an entry index with 0x088C50D4 (from the half at out+0x70 and the object's period at vtable +0x14,
// `travel` as its first float argument); 0x088C50C4 resolves the entry before it (chosen - 1, wrapped to count - 1) and the
// chosen one. The word at the before entry +0 picks the position: 0 walks from its x/z along the chosen entry's x/z (atan2 of
// the segment), otherwise the arc of the before entry's angle +0x24 and radius +0x18, whose angle delta is wrapped by pi and
// whose point is placed from the cosine and sine of the rotated angle, scaled by the radius. The heading is then wrapped
// into (-pi, pi] and stored at +0x10. Then it asks the object's virtual +0x1C for a holder, walks the entries from the chosen
// index (wrapping at the count) while their byte +0 is 0 storing their x at +0x14 and -z at +0x1C, and runs the two segment
// checks (modes 9/2 into +0x20 and 8/1 into +0x24). v0 = 0 when the object or the holder answers 0, the old half when the
// chosen index did not change, and the last callee's otherwise.
void func_088B5670(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const float travel = ctx.fpr[12];
    GuestFrame frame_owner(ctx, 0xE0u);
    const u32 frame = ctx.gpr[29];
    const u32 buffer = frame + 8u;
    put(rt, out, word(rt, out) & ~1u);
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 6u}) == 0u) return;
    call(rt, ctx, 0x088C50B8u, {buffer, object, 6u});
    const s32 stored_mode = signed_half(rt, out + 0x70u);
    const float period = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
    const u32 chosen = call_full(rt, ctx, 0x088C50D4u, {buffer, static_cast<u32>(stored_mode)}, {travel, period}).v0;
    const u32 count = word(rt, buffer);
    // 0x088B5740: a1 = chosen - 1, or count - 1 when that is negative (movn).
    const s32 before_index = static_cast<s32>(chosen) - 1;
    const u32 previous_slot = before_index < 0 ? count - 1u : static_cast<u32>(before_index);
    put_half(rt, out + 0x70u, chosen);
    const u32 before_entry = call(rt, ctx, 0x088C50C4u, {buffer, previous_slot});
    const u32 chosen_entry = call(rt, ctx, 0x088C50C4u, {buffer, chosen});
    // Both positions are read in the jalr's delay slots, before the call.
    const float before_x = float_at(rt, before_entry + 0x14u);
    const float chosen_x = float_at(rt, chosen_entry + 0x14u);
    const float period_2 = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
    const float gap = chosen_x - before_x;
    float abs_gap = fabs_bits(gap);
    if (psp_mul(period_2, 0.5f) < abs_gap) abs_gap = period_2 - abs_gap;
    const float before_x_again = float_at(rt, before_entry + 0x14u);
    const float period_3 = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
    const float travelled = travel - before_x_again;
    float abs_travelled = fabs_bits(travelled);
    if (psp_mul(period_3, 0.5f) < abs_travelled) abs_travelled = period_3 - abs_travelled;
    float ratio = 0.0f;
    if (abs_travelled <= abs_gap && 0.0f < abs_gap) ratio = abs_travelled / abs_gap;
    float heading;
    // The asm's fp = out + 4; its +8 is out + 0xC.
    const u32 fp = out + 4u;
    if (rt.memory().load8(before_entry) == 0u) {
        const float previous_x = float_at(rt, before_entry + 4u);
        const float previous_z = float_at(rt, before_entry + 8u);
        const float delta_x = float_at(rt, chosen_entry + 4u) - previous_x;
        const float delta_z = float_at(rt, chosen_entry + 8u) - previous_z;
        put_float(rt, fp, previous_x + psp_mul(ratio, delta_x));
        put_float(rt, fp + 8u, -(psp_mul(ratio, delta_z) + previous_z));
        heading = call_full(rt, ctx, 0x08B4A430u, {}, {-delta_x, delta_z}).f0;
        put(rt, out, word(rt, out) | 1u);
    } else {
        float left = travel - float_at(rt, before_entry + 0x14u);
        if (left < 0.0f) left += call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
        heading = float_at(rt, before_entry + 0x24u);
        const float radius = float_at(rt, before_entry + 0x18u);
        // 0x08B498AC writes the sine to frame and the cosine to frame + 4.
        call_full(rt, ctx, 0x08B498ACu, {frame, frame + 4u}, {heading});
        const float previous_x = float_at(rt, before_entry + 4u);
        const float previous_z = float_at(rt, before_entry + 8u);
        const float along_x = psp_mul(radius, float_at(rt, frame + 4u));
        const float along_z = psp_mul(radius, float_at(rt, frame));
        const float centre_z = previous_z - along_z;
        const float centre_x = previous_x - along_x;
        const float first_angle = call_full(rt, ctx, 0x08B4A430u, {}, {centre_x - previous_x, previous_z - centre_z}).f0;
        const float second_angle =
            call_full(rt, ctx, 0x08B4A430u, {},
                      {centre_x - float_at(rt, chosen_entry + 4u), float_at(rt, chosen_entry + 8u) - centre_z})
                .f0;
        float turn = second_angle - first_angle;
        if (0.0f < radius) {
            if (second_angle < first_angle) turn = turn + fbits(0x40C90FDBu);
        } else if (first_angle < second_angle) {
            turn = turn - fbits(0x40C90FDBu);
        }
        const float radius_abs = fabs_bits(radius);
        const float angle = first_angle + psp_mul(ratio, turn);
        const float cos_angle = call_full(rt, ctx, 0x08B49CC8u, {}, {angle}).f0;
        put_float(rt, fp, centre_x - psp_mul(cos_angle, radius_abs));
        const float sin_angle = call_full(rt, ctx, 0x08B499B8u, {}, {angle}).f0;
        put_float(rt, fp + 8u, -(centre_z + psp_mul(sin_angle, radius_abs)));
        if (radius != 0.0f) heading = heading + travelled / radius;
    }
    const float pi = fbits(0x40C90FDBu);
    if (pi < heading) {
        heading = heading - pi;
    } else if (heading < -pi) {
        heading = heading + pi;
    }
    put_float(rt, out + 0x10u, heading);
    const u32 holder = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object});
    if (holder == 0u) return;
    if (chosen == static_cast<u32>(stored_mode)) {
        ctx.gpr[2] = static_cast<u32>(stored_mode);
        return;
    }
    u32 index = chosen;
    if (static_cast<s32>(count) > 0) {
        u32 visited = 0u;
        do {
            if ((index ^ count) == 0u) index = 0u;
            const u32 entry = call(rt, ctx, 0x088C50C4u, {buffer, index});
            visited += 1u;
            put_float(rt, out + 0x14u, float_at(rt, entry + 4u));
            put_float(rt, out + 0x1Cu, -float_at(rt, entry + 8u));
            const u32 flag = rt.memory().load8(entry);
            index += 1u;
            if (flag != 0u) break;
        } while (count != visited);
    }
    put(rt, frame + 0x18u, 1u);
    put(rt, frame + 0x1Cu, 0u);
    put_float(rt, frame + 0x28u, travel);
    put(rt, frame + 0x2Cu, 0u);
    u32 first_mode = 0u;
    bool run_first = true;
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 9u}) != 0u) {
        put_float(rt, out + 0x20u, 0.0f);
        first_mode = 9u;
    } else {
        run_first = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 2u}) != 0u;
        first_mode = 2u;
        if (run_first) put_float(rt, out + 0x20u, 1.0f);
    }
    if (run_first) {
        run_segment_check(rt, ctx, frame, object, holder, out, 0x72u, 0x20u, first_mode, travel, frame + 4u, frame,
                          true);
    }
    u32 last_mode = 0u;
    bool run_last = true;
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 8u}) != 0u) {
        put_float(rt, out + 0x24u, 0.0f);
        last_mode = 8u;
    } else {
        run_last = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, 1u}) != 0u;
        last_mode = 1u;
        if (!run_last) return;
        put_float(rt, out + 0x24u, 1.0f);
    }
    run_segment_check(rt, ctx, frame, object, holder, out, 0x74u, 0x24u, last_mode, travel, frame, frame + 4u, false);
}

// 0x0890835C (hit = a0, mesh = a1, segment = a2, indices = a3, count = t0, f12 = near limit, f13 = far limit): the closest
// crossing of the segment segment[0..2] + t * segment[0xC..0x14] through one of `count` triangles: mesh +0x80 holds the
// 16-byte vertices, mesh +0x88 the 20-byte records {vertex index, vertex index, vertex index, byte +0xC (masked with 0x1F),
// byte +0xD, byte +0xE, byte +0xF}; indices[k] names a record. Per record the two edges from vertex 0 and the determinant are
// built as in a Moller-Trumbore test, both facings (the determinant positive with u, v and u+v in [0, det], or negative with
// the mirrored bounds), t = dot(edge, segment x edge) / det within [f12 - 1e-6, f13 + 1e-6] and below the best so far. The
// crossing is clamped per axis to the bounding box of the three vertices, the bytes +0xE of the vertices are interpolated
// with u and v and clamped into +0x14 (scale 1/255) and the bytes +0xF masked with 0x7F into +0x18 (scale 1/127), the Newell
// normal is normalised into +0x1C..+0x24, its plane distance negated into +0x28, t into +0x2C and the record index into
// +0x30. v0 = v1: 1 when a crossing was found, 0 otherwise.
void func_0890835C(Runtime &rt, AllegrexContext &ctx) {
    const u32 hit = ctx.gpr[4];
    const u32 mesh = ctx.gpr[5];
    const u32 segment = ctx.gpr[6];
    const u32 indices = ctx.gpr[7];
    const s32 count = static_cast<s32>(ctx.gpr[8]);
    const float epsilon = fbits(0x358637BDu);
    const float near_limit = ctx.fpr[12] - epsilon;
    const float far_limit = ctx.fpr[13] + epsilon;
    u32 found = 0u;
    if (count > 0) {
        const u32 vertices = word(rt, mesh + 0x80u);
        const u32 records = word(rt, mesh + 0x88u);
        const float point_x = float_at(rt, segment);
        const float point_y = float_at(rt, segment + 4u);
        const float point_z = float_at(rt, segment + 8u);
        const float direction_x = float_at(rt, segment + 0xCu);
        const float direction_y = float_at(rt, segment + 0x10u);
        const float direction_z = float_at(rt, segment + 0x14u);
        float bary_u = 0.0f;
        float bary_v = 0.0f;
        float crossing_t = 0.0f;
        float best = fbits(0x7F7FFFFFu);
        s32 best_index = -1;
        for (s32 k = 0; k != count; ++k) {
            const u32 index = word(rt, indices + 4u * static_cast<u32>(k));
            const u32 record = records + index * 20u;
            const u32 at0 = vertices + word(rt, record) * 16u;
            const u32 at1 = vertices + word(rt, record + 4u) * 16u;
            const u32 at2 = vertices + word(rt, record + 8u) * 16u;
            const float v0x = float_at(rt, at0), v0y = float_at(rt, at0 + 4u), v0z = float_at(rt, at0 + 8u);
            const float v1x = float_at(rt, at1), v1y = float_at(rt, at1 + 4u), v1z = float_at(rt, at1 + 8u);
            const float v2x = float_at(rt, at2), v2y = float_at(rt, at2 + 4u), v2z = float_at(rt, at2 + 8u);
            // edge_a = vertex2 - vertex0, edge_b = vertex1 - vertex0.
            const float edge_a_x = v2x - v0x, edge_a_y = v2y - v0y, edge_a_z = v2z - v0z;
            const float edge_b_x = v1x - v0x, edge_b_y = v1y - v0y, edge_b_z = v1z - v0z;
            // pvec = direction x edge_a.
            const float pvec_x = psp_mul(edge_a_z, direction_y) - psp_mul(edge_a_y, direction_z);
            const float pvec_y = psp_mul(edge_a_x, direction_z) - psp_mul(edge_a_z, direction_x);
            const float pvec_z = psp_mul(edge_a_y, direction_x) - psp_mul(edge_a_x, direction_y);
            const float det = (psp_mul(edge_b_x, pvec_x) + psp_mul(edge_b_y, pvec_y)) + psp_mul(edge_b_z, pvec_z);
            const float inverse_det = 1.0f / det;
            const float offset_x = point_x - v0x;
            const float offset_y = point_y - v0y;
            const float offset_z = point_z - v0z;
            // qvec = offset x edge_b.
            const float qvec_x = psp_mul(edge_b_z, offset_y) - psp_mul(edge_b_y, offset_z);
            const float qvec_y = psp_mul(edge_b_x, offset_z) - psp_mul(edge_b_z, offset_x);
            const float qvec_z = psp_mul(edge_b_y, offset_x) - psp_mul(edge_b_x, offset_y);
            if (epsilon < det) {
                bary_u = (psp_mul(pvec_x, offset_x) + psp_mul(pvec_y, offset_y)) + psp_mul(pvec_z, offset_z);
                if (!(bary_u < 0.0f) && !(det < bary_u)) {
                    bary_v =
                        (psp_mul(direction_x, qvec_x) + psp_mul(direction_y, qvec_y)) + psp_mul(direction_z, qvec_z);
                    if (!(bary_v < 0.0f) && !(det < bary_u + bary_v)) {
                        const float t = inverse_det * ((psp_mul(edge_a_x, qvec_x) + psp_mul(edge_a_y, qvec_y)) +
                                                       psp_mul(edge_a_z, qvec_z));
                        const bool in_range = near_limit <= t;
                        bary_u = psp_mul(bary_u, inverse_det);
                        crossing_t = t;
                        if (in_range && t <= far_limit && t < best) {
                            best = t;
                            best_index = static_cast<s32>(index);
                        }
                    }
                }
            } else if (det < -epsilon) {
                bary_u = (psp_mul(pvec_x, offset_x) + psp_mul(pvec_y, offset_y)) + psp_mul(pvec_z, offset_z);
                if (!(0.0f < bary_u) && !(bary_u < det)) {
                    bary_v =
                        (psp_mul(direction_x, qvec_x) + psp_mul(direction_y, qvec_y)) + psp_mul(direction_z, qvec_z);
                    if (!(bary_v < 0.0f) && !(bary_u + bary_v < det)) {
                        const float t = inverse_det * ((psp_mul(edge_a_x, qvec_x) + psp_mul(edge_a_y, qvec_y)) +
                                                       psp_mul(edge_a_z, qvec_z));
                        const bool in_range = near_limit <= t;
                        bary_u = psp_mul(bary_u, inverse_det);
                        crossing_t = t;
                        if (in_range && t <= far_limit && t < best) {
                            best = t;
                            best_index = static_cast<s32>(index);
                        }
                    }
                }
            }
        }
        if (best_index >= 0) {
            const u32 record = records + static_cast<u32>(best_index) * 20u;
            const u32 at0 = vertices + word(rt, record) * 16u;
            const u32 at1 = vertices + word(rt, record + 4u) * 16u;
            const u32 at2 = vertices + word(rt, record + 8u) * 16u;
            put(rt, hit + 0x30u, static_cast<u32>(best_index));
            put_float(rt, hit, point_x + psp_mul(direction_x, crossing_t));
            put_float(rt, hit + 4u, point_y + psp_mul(direction_y, crossing_t));
            put_float(rt, hit + 8u, point_z + psp_mul(direction_z, crossing_t));
            for (u32 axis = 0u; axis < 3u; ++axis) {
                const float first = float_at(rt, at0 + axis * 4u);
                const float second = float_at(rt, at1 + axis * 4u);
                const float third = float_at(rt, at2 + axis * 4u);
                float lowest, highest;
                if (first < second) {
                    lowest = first < third ? first : third;
                    highest = second < third ? third : second;
                } else {
                    lowest = second < third ? second : third;
                    highest = first < third ? third : first;
                }
                float bound = float_at(rt, hit + axis * 4u);
                if (highest < bound) bound = highest;
                if (!(lowest < bound)) bound = lowest;
                put_float(rt, hit + axis * 4u, bound);
            }
            put(rt, hit + 0xCu, rt.memory().load8(record + 0xCu) & 0x1Fu);
            put(rt, hit + 0x10u, rt.memory().load8(record + 0xDu));
            const float scale_255 = fbits(0x3B808081u);
            const float byte0 = psp_mul(static_cast<float>(rt.memory().load8(at0 + 0xEu)), scale_255);
            const float byte1 = psp_mul(static_cast<float>(rt.memory().load8(at1 + 0xEu)), scale_255);
            const float byte2 = psp_mul(static_cast<float>(rt.memory().load8(at2 + 0xEu)), scale_255);
            float blended = (byte0 + psp_mul(byte1 - byte0, bary_u)) + psp_mul(byte2 - byte0, bary_v);
            if (blended < 0.0f) {
                blended = 0.0f;
            } else if (!(blended < 1.0f)) {
                blended = 1.0f;
            }
            put_float(rt, hit + 0x14u, blended);
            const float scale_127 = fbits(0x3C010204u);
            const float low0 = psp_mul(static_cast<float>(rt.memory().load8(at0 + 0xFu) & 0x7Fu), scale_127);
            const float low1 = psp_mul(static_cast<float>(rt.memory().load8(at1 + 0xFu) & 0x7Fu), scale_127);
            const float low2 = psp_mul(static_cast<float>(rt.memory().load8(at2 + 0xFu) & 0x7Fu), scale_127);
            float blended_low = (low0 + psp_mul(low1 - low0, bary_u)) + psp_mul(low2 - low0, bary_v);
            if (blended_low < 0.0f) {
                blended_low = 0.0f;
            } else if (!(blended_low < 1.0f)) {
                blended_low = 1.0f;
            }
            put_float(rt, hit + 0x18u, blended_low);
            const float p0x = float_at(rt, at0), p0y = float_at(rt, at0 + 4u), p0z = float_at(rt, at0 + 8u);
            const float p1x = float_at(rt, at1), p1y = float_at(rt, at1 + 4u), p1z = float_at(rt, at1 + 8u);
            const float p2x = float_at(rt, at2), p2y = float_at(rt, at2 + 4u), p2z = float_at(rt, at2 + 8u);
            // The Newell normal of the three vertices, then normalised.
            const float normal_x = (psp_mul(p0y - p1y, p0z + p1z) + psp_mul(p1y - p2y, p1z + p2z)) +
                                   psp_mul(p2y - p0y, p0z + p2z);
            const float normal_y = (psp_mul(p0z - p1z, p0x + p1x) + psp_mul(p1z - p2z, p1x + p2x)) +
                                   psp_mul(p2z - p0z, p0x + p2x);
            const float normal_z = (psp_mul(p0x - p1x, p0y + p1y) + psp_mul(p1x - p2x, p1y + p2y)) +
                                   psp_mul(p2x - p0x, p0y + p2y);
            const float length = std::sqrt((psp_mul(normal_x, normal_x) + psp_mul(normal_y, normal_y)) +
                                           psp_mul(normal_z, normal_z));
            put_float(rt, hit + 0x1Cu, normal_x / length);
            put_float(rt, hit + 0x24u, normal_z / length);
            put_float(rt, hit + 0x20u, normal_y / length);
            put_float(rt, hit + 0x2Cu, crossing_t);
            put_float(rt, hit + 0x28u,
                      -(psp_mul(float_at(rt, hit + 0x1Cu), p0x) + psp_mul(normal_y / length, p0y) +
                        psp_mul(normal_z / length, p0z)));
            found = 1u;
        }
    }
    ctx.gpr[3] = found;
    ctx.gpr[2] = found;
}
} // namespace
} // namespace new_batch_main_290
} // namespace gt::game

#define NEW290(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_290::name, gt::ReturnKind::kind)
NEW290(0x088B5670u, func_088B5670, Word);
NEW290(0x0890835Cu, func_0890835C, Word);

// ---- from main-session batch 291 (draft 51b1c851c3ff74129d18d3f604597eed54042b3d) ----
// Main-session batch 291: three 1,720-byte functions, hand-written from `tools.disasm` (structured C, no register
// emitter). They were never comparable before because their arguments are chained through a struct, a pool node and a
// pair of objects: the input shapes they need are in `shapes_main291` (see config/synth_shapes.txt for the format).
//   * func_08A3BE8C — a script method that appends one map per music track to a value array (config/symbol_addrs.txt
//     names it MMusic::getMusics; the func_ name stays until the naming pass).
//   * func_08ADEBA0 — takes a block out of one of the pool's intrusive lists, initialises a 0xF8-byte object on it and
//     links the object into the usage list.
//   * func_088ADD60 — a two-object contact test: box and radius filters, then an 8x8 sweep over both objects' 0x28-byte
//     sub-records, remembering the closest hit in the receiver (+0x3C8..+0x3F4, +0x439..+0x43D).
// Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_291 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` — the callee starts with v0 = its own address.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_indirect(rt, ctx, ctx.gpr[2], arguments);
}
// The `addiu v0, zero, -1` func_08ADEBA0 stores as a byte / halfword (no 0xFF immediate appears in its words).
constexpr u32 kByteMinusOne = 0xFFu;
constexpr u32 kHalfMinusOne = 0xFFFFu;
// `ext v0, s4, 16, 8` (an ext instruction, so no 0xFF immediate exists in the words).
constexpr u32 kByteField = 0xFFu;
// The 0x08A5xxxx value library's string temporary at `slot`: the block header sits 0xC bytes before the text, the
// reference count 4 before it. The shared empty block is left alone; an exhausted count goes to func_08B8542C.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(rt, slot);
    const u32 block = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (block == empty) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, release, {block, frame_base});
}

// --- 0x08A3BE8C ------------------------------------------------------------------------------------------------
// (out, script, count, holder): the MMusic object the script names is converted to a string (the virtual call through
// holder's slot 0xC) and looked up (func_08A3A9D0); its slot 0x14 is the track table. For every track func_08ABCAA4
// answers the track count and func_08A98C1C builds an array of that size; each track becomes a map (func_08A813F4) with
// the key "index" from func_08A85B1C and five string keys from func_08ABCB0C / 08ABCB44 / 08ABC8F4 / 08ABCAD4 /
// 08ABCB7C ("" for a null answer), stored through the map's vtable slot 0xA0, then into the array (func_08A5BAD8) and
// destroyed. Nothing when count <= 0.
void func_08A3BE8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 script = ctx.gpr[5];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0xD0u);
    if (static_cast<s32>(ctx.gpr[6]) <= 0) return;
    constexpr u32 kEmpty = 0x08D74FD0u;      // the shared empty string block
    constexpr u32 kRelease = 0x08B8542Cu;
    constexpr u32 kMapMissing = 0x08CAD674u;
    const u32 held = word(rt, holder);
    if (held == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
    (void)call_virtual(rt, ctx, held, 0xCu, {frame.at(0x78u), held});
    const u32 name = word(rt, frame.at(0x78u));
    (void)call(rt, ctx, 0x08A3A9D0u, {frame.at(0x74u), script});
    const u32 music = word(rt, frame.at(0x74u));
    if (music == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CAD544u});
    const u32 table = word(rt, music + 0x14u);
    (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x74u)});
    const u32 tracks = call(rt, ctx, 0x08ABCAA4u, {table, name});
    (void)call(rt, ctx, 0x08A98C1Cu, {frame.at(0x7Cu), tracks});
    // The map's key/value pair: the key at sp+slot and the value at sp+slot+4 are constructed by func_08B85EB8 and
    // func_08A6D2D4; the allocator byte each temporary carries sits at sp+scratch.
    const auto begin_entry = [&](u32 key, u32 slot, u32 scratch) {
        const u32 map = word(rt, frame.at(0x80u));
        if (map == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {kMapMissing});
        const u32 store = word(rt, word(rt, map) + 0xA0u);
        (void)call(rt, ctx, 0x08B85EB8u, {frame.at(slot), key, frame.at(scratch)});
        (void)call(rt, ctx, 0x08A6D2D4u, {frame.at(slot + 4u), frame.at(slot)});
        return std::pair<u32, u32>{map, store};
    };
    if (static_cast<s32>(tracks) > 0) {
        for (u32 track = 0u; track != tracks; ++track) {
            (void)call(rt, ctx, 0x08A813F4u, {frame.at(0x80u)});
            {
                const auto [map, store] = begin_entry(0x08CAD67Cu, 0x6Cu, 0x16u);
                (void)call(rt, ctx, 0x08A85B1Cu, {frame.at(0x68u), track});
                (void)call_indirect(rt, ctx, store, {map, frame.at(0x70u), frame.at(0x68u)});
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x68u)});
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x70u)});
                release_string(rt, ctx, frame.at(0x6Cu), kEmpty, kRelease, frame.at(0xBu));
            }
            struct Field {
                u32 getter, key, slot, scratch;
            };
            static constexpr Field kFields[] = {{0x08ABCB0Cu, 0x08CAD684u, 0x60u, 0x15u},
                                                {0x08ABCB44u, 0x08CAD68Cu, 0x50u, 0x13u},
                                                {0x08ABC8F4u, 0x08CAD694u, 0x40u, 0x11u},
                                                {0x08ABCAD4u, 0x08CAD69Cu, 0x30u, 0x0Fu},
                                                {0x08ABCB7Cu, 0x08CAD6A4u, 0x20u, 0x0Du}};
            for (const Field &field : kFields) {
                const u32 text = call(rt, ctx, field.getter, {table, name, track});
                const auto [map, store] = begin_entry(field.key, field.slot, field.scratch);
                const u32 value = field.slot - 8u;
                (void)call(rt, ctx, 0x08B85EB8u, {frame.at(value), text != 0u ? text : 0x08C8E7CCu,
                                                  frame.at(field.scratch - 1u)});
                (void)call(rt, ctx, 0x08A6D2D4u, {frame.at(value + 4u), frame.at(value)});
                (void)call_indirect(rt, ctx, store, {map, frame.at(field.slot + 4u), frame.at(value + 4u)});
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(value + 4u)});
                release_string(rt, ctx, frame.at(value), kEmpty, kRelease, frame.at(field.scratch - 0xBu));
                (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(field.slot + 4u)});
                release_string(rt, ctx, frame.at(field.slot), kEmpty, kRelease, frame.at(field.scratch - 0xCu));
            }
            const u32 element = word(rt, word(rt, frame.at(0x7Cu)) + 0x14u) + track * 4u;
            if (element != frame.at(0x80u)) (void)call(rt, ctx, 0x08A5BAD8u, {element, word(rt, frame.at(0x80u))});
            (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x80u)});
        }
    }
    if (out != frame.at(0x7Cu)) (void)call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x7Cu))});
    (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x7Cu)});
    release_string(rt, ctx, frame.at(0x78u), kEmpty, kRelease, frame.at(0u));
}

// --- 0x08ADEBA0 ------------------------------------------------------------------------------------------------
// The pool's node lists: next link at +0, previous at +4, block size at +8 (a negative size marks the end of a walk).
// 0x08D40678 / 0x08D40688 are list sentinels, 0x08D4067C and 0x08D4068C head node pointers; 0x08D40674 + 0x18 is the
// list the node for an allocation is taken from, +0x134/+0x138 hold its size range per index, +0x28 the count.
u32 live_node(Runtime &rt, u32 node) { return static_cast<s32>(word(rt, node + 8u)) < 0 ? 0u : node; }
void unlink_node(Runtime &rt, u32 node) {
    const u32 next = word(rt, node);
    if (next == node) return;
    const u32 previous = word(rt, node + 4u);
    put(rt, next + 4u, previous);
    put(rt, node + 4u, node);
    put(rt, previous, next);
    put(rt, node, node);
}
void link_front(Runtime &rt, u32 sentinel, u32 node) {
    const u32 first = word(rt, sentinel);
    put(rt, node + 4u, sentinel);
    put(rt, first + 4u, node);
    put(rt, node, first);
    put(rt, word(rt, node + 4u), node);
}
// (kind, id, key, owner, flags, node). kind 3 or 4 keeps `node`, otherwise func_08ADC1CC decides whether the call is
// valid at all (its zero answer is -2, or an assert and -2). A zero node is asked from func_08ADC348. func_08ADD8D8
// fills the 0x20-byte record at sp from (id, node). flags bits: 16-23 pick the size range index, 0x20 sets/clears bit 6
// of the stored flags byte from the record's +0x18, bit 8 takes the stored "selector" from +0x10, bit 4 runs the
// duplicate counts against the record's +0xC limit (over the limit answers -3). The object then takes a node from the
// pool family (func_08AEB808 / func_08AEB82C guard it), is initialised, gets its four halfword ids either from
// func_08ADBD58(id) or -1, its name either 0x80 or func_08ADD800(id, node), and is linked into 0x08D40678. The node's
// block size is the answer; -1 when the pool has none.
void func_08ADEBA0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 kind = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    u32 node_arg = ctx.gpr[9];
    u32 flags = ctx.gpr[8];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), ctx.gpr[7]);
    if ((kind - 3u) >= 2u) {
        if (call(rt, ctx, 0x08ADC1CCu, {id}) == 0u) {
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
                (void)call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x316u, 0x08C9106Cu, id});
            }
            ctx.gpr[2] = 0xFFFFFFFEu;
            return;
        }
    }
    if (node_arg == 0u) node_arg = call(rt, ctx, 0x08ADC348u, {id, kind, key, word(rt, frame.at(0x20u))});
    (void)call(rt, ctx, 0x08ADD8D8u, {id, node_arg, frame.at(0u), word(rt, frame.at(0x20u))});
    const u32 info = word(rt, frame.at(0u));
    // fp: the record's index, clamped to 31 (`min fp, v1, 0x1F`); every path whose index stays negative reaches the
    // clamp through the `bltz` whose delay slot zeroes fp, so a negative index means 0.
    s32 index = static_cast<s32>((flags >> 16) & kByteField) - 1;
    if (index < 0) {
        bool resolved = false;
        if (static_cast<s32>(id) >= 0) {
            index = static_cast<s32>(call(rt, ctx, 0x08ADCD54u, {id}));
            resolved = index >= 0;
        }
        if (!resolved && (info & 2u) != 0u) index = static_cast<s32>(word(rt, frame.at(8u)));
    }
    const u32 index_value = index >= 0 ? static_cast<u32>(std::min(index, 31)) : 0u;
    // flags bit 6 follows the record's +0x18 word; the "selector" byte and the duplicate counts.
    if ((info & 0x20u) != 0u) {
        flags = word(rt, frame.at(0x18u)) == 0u ? (flags & ~0x40u) : (flags | 0x40u);
    }
    const u32 selector = (info & 8u) != 0u ? word(rt, frame.at(0x10u)) : 0u;
    if ((info & 4u) != 0u) {
        (void)call(rt, ctx, 0x08AEB808u);
        u32 count = 0u;
        if (static_cast<s32>(selector) >= 0x80) {
            for (u32 walk = live_node(rt, word(rt, 0x08D4067Cu)); walk != 0u; walk = live_node(rt, word(rt, walk + 4u)))
                if (rt.memory().load8(walk + 0x1Cu) == selector) ++count;
        } else if (static_cast<s32>(selector) > 0) {
            for (u32 walk = live_node(rt, word(rt, 0x08D4067Cu)); walk != 0u; walk = live_node(rt, word(rt, walk + 4u))) {
                const u32 at = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(walk + 0x12u))));
                if (at == id && rt.memory().load8(walk + 0x1Cu) == selector) ++count;
            }
        } else {
            for (u32 walk = live_node(rt, word(rt, 0x08D4067Cu)); walk != 0u; walk = live_node(rt, word(rt, walk + 4u))) {
                const u32 at = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(walk + 0x12u))));
                if (at == id && word(rt, walk + 0x14u) == key && word(rt, walk + 0x18u) == word(rt, frame.at(0x20u)))
                    ++count;
            }
        }
        (void)call(rt, ctx, 0x08AEB82Cu);
        put(rt, frame.at(0x24u), 0xFFFFFFFDu);
        if (count >= word(rt, frame.at(0xCu))) {
            // Over the limit: give back what was held (nothing on this path) and answer -3.
            if ((static_cast<s32>(id) >= 0)) (void)call(rt, ctx, 0x08ADC230u, {id});
            ctx.gpr[2] = word(rt, frame.at(0x24u));
            return;
        }
    }
    // Take a node of the pool family whose size lies in [low, high]; the last family entry takes the first live node of
    // 0x08D4068C instead.
    (void)call(rt, ctx, 0x08AEB808u);
    const u32 limits = kPool + 0x134u + index_value * 8u;
    const u32 low = word(rt, limits);
    const u32 high = word(rt, limits + 4u);
    u32 found = 0u;
    if (low == 0u && high == word(rt, kPool + 0x28u) - 1u) {
        found = live_node(rt, word(rt, kPool + 0x18u));
        if (found != 0u) unlink_node(rt, found);
    } else {
        for (u32 walk = live_node(rt, word(rt, kPool + 0x18u)); walk != 0u; walk = live_node(rt, word(rt, walk + 4u))) {
            const s32 size = static_cast<s32>(word(rt, walk + 8u));
            if (size >= static_cast<s32>(low) && static_cast<s32>(high) >= size) {
                found = walk;
                break;
            }
        }
    }
    (void)call(rt, ctx, 0x08AEB82Cu);
    if (found == 0u) {
        // No node: -1, with an assert first when the flag word asks for one.
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            (void)call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x39Du, 0x08C9104Cu, id, key,
                                              word(rt, frame.at(0x20u))});
        }
        put(rt, frame.at(0x24u), 0xFFFFFFFFu);
        if (static_cast<s32>(id) >= 0) (void)call(rt, ctx, 0x08ADC230u, {id});
        ctx.gpr[2] = word(rt, frame.at(0x24u));
        return;
    }
    put(rt, found + 0x0Cu, 1u);
    rt.memory().store8(found + 0x11u, static_cast<std::uint8_t>(flags));
    put(rt, found + 0x14u, key);
    rt.memory().store8(found + 0x1Cu, static_cast<std::uint8_t>(selector));
    put(rt, found + 0x18u, word(rt, frame.at(0x20u)));
    rt.memory().store8(found + 0x1Du, static_cast<std::uint8_t>(kByteMinusOne));
    rt.memory().store16(found + 0x20u, static_cast<u16>(index_value));
    rt.memory().store16(found + 0x2Cu, 0x1000u);
    rt.memory().store8(found + 0x10u, static_cast<std::uint8_t>(kind));
    rt.memory().store16(found + 0x12u, static_cast<u16>(id));
    rt.memory().store16(found + 0x24u, 0x1000u);
    rt.memory().store16(found + 0x26u, 0x1000u);
    put(rt, found + 0x38u, 0u);
    rt.memory().store16(found + 0x2Au, 0x1000u);
    rt.memory().store16(found + 0x2Eu, 0x1000u);
    put(rt, found + 0x30u, 0u);
    put(rt, found + 0x34u, 0u);
    rt.memory().store8(found + 0xE9u, 0u);
    put(rt, found + 0x94u, node_arg);
    put(rt, found + 0x90u, word(rt, 0x08CDFBB4u + kind * 4u));
    for (u32 i = 0u; i != 3u; ++i) {
        rt.memory().store16(found + 0x3Cu + i * 0x1Au, 0u);
        rt.memory().store16(found + 0x3Eu + i * 0x1Au, 0u);
        rt.memory().store8(found + 0x8Au + i * 2u, 0u);
        rt.memory().store8(found + 0x8Bu + i * 2u, 0u);
    }
    const u32 ids = static_cast<s32>(id) >= 0 ? call(rt, ctx, 0x08ADBD58u, {id}) : 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        rt.memory().store16(found + 0xA8u + i * 2u,
                                                              ids != 0u ? rt.memory().load16(ids + i * 2u)
                                                                        : static_cast<u16>(kHalfMinusOne));
    }
    rt.memory().store16(found + 0x22u, static_cast<u16>(kHalfMinusOne));
    put(rt, found + 0x98u, 0u);
    put(rt, found + 0x9Cu, 0u);
    put(rt, found + 0xA0u, 0u);
    put(rt, found + 0xA4u, 0u);
    for (u32 at = 0xB0u; at <= 0xD0u; at += 4u) put(rt, found + at, 0u);
    (void)call(rt, ctx, 0x08B36018u, {found + 0xD4u, 0x80u, 0x10u});
    rt.memory().store16(found + 0xEAu, static_cast<u16>(kHalfMinusOne));
    rt.memory().store8(found + 0xE4u, 0u);
    rt.memory().store8(found + 0xE5u, 0u);
    rt.memory().store8(found + 0xE6u, static_cast<std::uint8_t>(kByteMinusOne));
    rt.memory().store8(found + 0xE7u, static_cast<std::uint8_t>(kByteMinusOne));
    rt.memory().store8(found + 0xE8u, 0u);
    put(rt, found + 0xECu, 0u);
    put(rt, found + 0xF0u, 0u);
    if ((rt.memory().load8(found + 0x8Bu) & 1u) != 1u) {
        (void)call(rt, ctx, 0x08AEB808u);
        rt.memory().store8(found + 0x8Au, static_cast<std::uint8_t>(rt.memory().load8(found + 0x8Au) | 1u));
        rt.memory().store8(found + 0x8Bu, static_cast<std::uint8_t>(rt.memory().load8(found + 0x8Bu) | 1u));
        (void)call(rt, ctx, 0x08AEB82Cu);
    }
    if (word(rt, kPool + 0x2B4u) != 0u && static_cast<s32>(id) >= 0) {
        const u32 sub = word(rt, found + 0x94u);
        if (sub == 0u || rt.memory().load8(sub) == 0u) {
            rt.memory().store16(found + 0x28u, 0x80u);
        } else {
            rt.memory().store16(found + 0x28u, static_cast<u16>(call(rt, ctx, 0x08ADD800u, {id, sub})));
        }
    } else {
        rt.memory().store16(found + 0x28u, 0x80u);
    }
    (void)call(rt, ctx, 0x08ADDF88u, {found, 1u});
    (void)call(rt, ctx, 0x08AEB808u);
    unlink_node(rt, found);
    link_front(rt, 0x08D40678u, found);
    (void)call(rt, ctx, 0x08AEB82Cu);
    ctx.gpr[2] = word(rt, found + 8u);
}

// --- 0x088ADD60 ------------------------------------------------------------------------------------------------
// (receiver, other): contact test. Rejects on the +0x10 axis (|difference| > 4.0), on the two box gaps at
// +0x4C/+0x50 against other's +0x54/+0x58 and their +0x5C/+0x60 half sizes, and on the distance between the
// +0x2C/+0x30 points against the +0x3C4 radii. The +0x14/+0x28 angles of both objects then rotate the +8/+0xC and
// +0x1C/+0x20 directions; each of other's eight 0x44-byte records holding a zero at +0x84 is swept against the
// receiver's eight 0x28-byte records at +0x280, and the nearest accepted sweep point is kept in the receiver:
// +0x3C8 the parameter, +0x3CC the inner index, +0x3D0 the outer one, +0x3F0/+0x3F4 the point, +0x439 the "found"
// byte, +0x43D / other's +0x43C or +0x43D the "reported" bytes from the stored index. Answers 1 when a hit was kept,
// 0 otherwise (including when the receiver already holds a closer one).
void func_088ADD60(Runtime &rt, AllegrexContext &ctx) {
    const u32 receiver = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x110u);
    const auto f = [&](u32 offset) { return float_at(rt, frame.at(offset)); };
    const auto fs = [&](u32 offset, float value) { put_float(rt, frame.at(offset), value); };
    const auto answer0 = [&]() {
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = 0u;
    };
    if (4.0f < std::fabs(float_at(rt, receiver + 0x10u) - float_at(rt, other + 0x10u))) {
        answer0();
        return;
    }
    const float gap_x = float_at(rt, other + 0x54u) - float_at(rt, receiver + 0x4Cu);
    if (gap_x < 0.0f) {
        answer0();
        return;
    }
    const float gap_y = float_at(rt, other + 0x58u) - float_at(rt, receiver + 0x50u);
    if (gap_y < 0.0f) {
        answer0();
        return;
    }
    if ((float_at(rt, other + 0x5Cu) + float_at(rt, receiver + 0x5Cu)) < gap_x) {
        answer0();
        return;
    }
    if ((float_at(rt, other + 0x60u) + float_at(rt, receiver + 0x60u)) < gap_y) {
        answer0();
        return;
    }
    // The +0x2C/+0x30 gap vector and its squared length, then the +8/+0xC direction stepped towards it.
    fs(0x50u, float_at(rt, other + 0x2Cu));
    fs(0x54u, float_at(rt, other + 0x30u));
    (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x50u), frame.at(0x50u), receiver + 0x2Cu});
    const float span = call_f(rt, ctx, 0x08B4A708u, {frame.at(0x50u)}).f0;
    fs(0x58u, float_at(rt, other + 8u));
    fs(0x5Cu, float_at(rt, other + 0xCu));
    (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x58u), frame.at(0x58u), receiver + 8u});
    const float direction_x = f(0x58u);
    const float direction_y = f(0x5Cu);
    fs(0x60u, direction_x);
    fs(0x64u, direction_y);
    // -(direction . gap): only a positive magnitude is stepped.
    const float reach = psp_mul(-direction_x, f(0x50u)) - psp_mul(direction_y, f(0x54u));
    if (0.0f < reach) {
        if (span > reach) {
            const float step = reach / span;
            fs(0x48u, f(0x50u));
            fs(0x4Cu, f(0x54u));
            (void)call_f(rt, ctx, 0x08B4A560u, {frame.at(0x48u)}, {step});
            (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x60u), frame.at(0x60u), frame.at(0x48u)});
        } else {
            (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x60u), frame.at(0x60u), frame.at(0x50u)});
        }
    }
    const float distance = std::sqrt(call_f(rt, ctx, 0x08B4A708u, {frame.at(0x60u)}).f0);
    if ((float_at(rt, receiver + 0x3C4u) + float_at(rt, other + 0x3C4u)) < distance) {
        answer0();
        return;
    }
    // The +0x1C/+0x20 gap rotated by the two angle pairs of both objects.
    fs(0x68u, float_at(rt, other + 0x1Cu));
    fs(0x6Cu, float_at(rt, other + 0x20u));
    (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x68u), frame.at(0x68u), receiver + 0x1Cu});
    const float turn_x = float_at(rt, other + 0x14u) - float_at(rt, receiver + 0x14u);
    const float turn_y = float_at(rt, other + 0x28u) - float_at(rt, receiver + 0x28u);
    (void)call_f(rt, ctx, 0x08B67C24u, {frame.at(0x00u), frame.at(0x04u)}, {-float_at(rt, receiver + 0x14u)});
    (void)call_f(rt, ctx, 0x08B67C24u, {frame.at(0x08u), frame.at(0x0Cu)}, {-float_at(rt, receiver + 0x28u)});
    {
        const float v_x = f(0x58u), v_y = f(0x5Cu);
        const float d_x = f(0x68u), d_y = f(0x6Cu);
        const float s1 = f(0x00u), c1 = f(0x04u), s2 = f(0x08u), c2 = f(0x0Cu);
        fs(0x70u, psp_mul(v_x, c1) - psp_mul(v_y, s1));
        fs(0x74u, psp_mul(v_x, s1) + psp_mul(v_y, c1));
        fs(0x78u, psp_mul(d_x, c2) - psp_mul(d_y, s2));
        fs(0x7Cu, psp_mul(d_x, s2) + psp_mul(d_y, c2));
    }
    (void)call_f(rt, ctx, 0x08B67C24u, {frame.at(0x10u), frame.at(0x14u)}, {turn_x});
    (void)call_f(rt, ctx, 0x08B67C24u, {frame.at(0x18u), frame.at(0x1Cu)}, {turn_y});
    float best = 2.0f;             // f25: the parameter of the kept hit
    s32 best_outer = -1;           // fp
    u32 best_inner = 0u;           // sp+0xB0
    float best_x = 0.0f, best_y = 0.0f;   // f26 / f24
    for (u32 i = 0u; i != 8u; ++i) {
        if (word(rt, other + 0x84u + i * 0x44u) != 0u) continue;
        const u32 record = other + 0x280u + i * 0x28u;
        {
            const float x = float_at(rt, record + 4u);
            const float y = float_at(rt, record + 8u);
            const float s1 = f(0x14u), c1 = f(0x10u), s2 = f(0x1Cu), c2 = f(0x18u);
            fs(0x80u, psp_mul(x, s1) - psp_mul(y, c1));
            fs(0x84u, psp_mul(x, c1) + psp_mul(y, s1));
            fs(0x88u, psp_mul(x, s2) - psp_mul(y, c2));
            fs(0x8Cu, psp_mul(x, c2) + psp_mul(y, s2));
        }
        (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x80u), frame.at(0x80u), frame.at(0x70u)});
        (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x88u), frame.at(0x88u), frame.at(0x78u)});
        for (u32 j = 0u; j != 8u; ++j) {
            const u32 element = receiver + 0x280u + j * 0x28u;
            const float at_14 = float_at(rt, element + 0x14u);
            const float at_18 = float_at(rt, element + 0x18u);
            const float at_1c = float_at(rt, element + 0x1Cu);
            const float upper = at_1c + (psp_mul(f(0x88u), at_14) + psp_mul(f(0x8Cu), at_18));
            if (0.0f < upper) continue;
            const float lower = (psp_mul(f(0x80u), at_14) + psp_mul(f(0x84u), at_18)) + at_1c;
            if (lower < 0.0f) continue;
            // The element's +4/+8 and +0xC/+0x10 corners and the sweep point, all relative to sp+0x80.
            fs(0x40u, float_at(rt, element + 4u));
            fs(0x44u, float_at(rt, element + 8u));
            (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x40u), frame.at(0x40u), frame.at(0x80u)});
            fs(0x90u, f(0x40u));
            fs(0x94u, f(0x44u));
            fs(0x38u, float_at(rt, element + 0xCu));
            fs(0x3Cu, float_at(rt, element + 0x10u));
            (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x38u), frame.at(0x38u), frame.at(0x80u)});
            fs(0x98u, f(0x38u));
            fs(0x9Cu, f(0x3Cu));
            fs(0x30u, f(0x88u));
            fs(0x34u, f(0x8Cu));
            (void)call_f(rt, ctx, 0x08B4AC30u, {frame.at(0x30u), frame.at(0x30u), frame.at(0x80u)});
            fs(0xA0u, f(0x30u));
            fs(0xA4u, f(0x34u));
            const float side_a = call_f(rt, ctx, 0x08B4ABECu, {frame.at(0x90u), frame.at(0xA0u)}).f0;
            const float side_b = call_f(rt, ctx, 0x08B4ABECu, {frame.at(0x98u), frame.at(0xA0u)}).f0;
            if (side_a < 0.0f && side_b < 0.0f) continue;
            if (0.0f < side_a && 0.0f < side_b) continue;
            const float width = lower - upper;
            float step = 1.0f;
            if (width != 0.0f) step = lower / width;
            const float base = float_at(rt, receiver + 4u);
            const float top = float_at(rt, receiver + 0x18u);
            const float parameter = base + psp_mul(step, top - base);
            if (parameter < 0.0f) continue;
            if (1.0f < parameter) continue;
            if (!(parameter < best)) continue;
            fs(0x20u, f(0xA0u));
            fs(0x24u, f(0xA4u));
            (void)call_f(rt, ctx, 0x08B4A560u, {frame.at(0x20u)}, {step});
            fs(0x28u, f(0x80u));
            fs(0x2Cu, f(0x84u));
            (void)call_f(rt, ctx, 0x08B4AC0Cu, {frame.at(0x28u), frame.at(0x28u), frame.at(0x20u)});
            best = parameter;
            best_outer = static_cast<s32>(i);
            best_inner = j;
            best_x = f(0x28u);
            best_y = f(0x2Cu);
        }
    }
    if (best_outer < 0) {
        answer0();
        return;
    }
    if (rt.memory().load8(receiver + 0x439u) != 0u && float_at(rt, receiver + 0x3C8u) < best) {
        answer0();
        return;
    }
    put_float(rt, receiver + 0x3C8u, best);
    put(rt, receiver + 0x3CCu, best_inner);
    put(rt, receiver + 0x3D0u, static_cast<u32>(best_outer));
    put_float(rt, receiver + 0x3F0u, best_x);
    put_float(rt, receiver + 0x3F4u, best_y);
    rt.memory().store8(receiver + 0x439u, 1u);
    put(rt, receiver + 0x3D4u, other);
    if (best_inner < 3u) rt.memory().store8(receiver + 0x43Cu, 1u);
    else if (best_inner - 4u < 3u) rt.memory().store8(receiver + 0x43Du, 1u);
    if (word(rt, receiver + 0x3D0u) < 4u) rt.memory().store8(other + 0x43Cu, 1u);
    else rt.memory().store8(other + 0x43Du, 1u);
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace new_batch_main_291
} // namespace gt::game

#define MAIN291(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_291::name, gt::ReturnKind::kind)
MAIN291(0x088ADD60u, func_088ADD60, Word);
MAIN291(0x08A3BE8Cu, func_08A3BE8C, Word);
MAIN291(0x08ADEBA0u, func_08ADEBA0, Word);

// ---- from main-session batch 292 (draft b5b029a6e61f956f9d94d7c92a4442a6c0aa987d) ----
// New batch main 292 (draft, unverified): functions too large / too float-heavy for the hot batches, written by hand from
// `tools.disasm` with Ghidra's pseudocode as a reading aid only. Structured C: named typed locals, `G[n]` nowhere (arguments
// read from ctx once), every guest call through call_guest with the argument registers the callee reads.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_292 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with float arguments ($f12-$f19) and a float result ($f0); the caller's v0/v1/f0 end as the callee left them.
float call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
// The s16 sprite extents scale by 0x3F22E8BA (0.6363636) before the object's +0x20 / +0x24 factors.
constexpr float kTexelScale = 0.6363636f;
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// $f20-$f31 are callee-saved: saved at entry and put back on every return.
struct SavedFloats {
    AllegrexContext &ctx;
    float saved[12];
    explicit SavedFloats(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 12u; ++i) saved[i] = c.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0; i < 12u; ++i) ctx.fpr[20u + i] = saved[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;
};

// 0x08A50AB8(self, colour) is a forwarder that moves its a1 into a0: the graphics library's colour setter.
void set_colour(Runtime &rt, AllegrexContext &ctx, u32 self, u32 colour) {
    (void)call(rt, ctx, 0x08A50AB8u, {self, colour});
}
// 0x08A50CF4(self, x0, y0, x1, y1, u0, v0, u1, v1): a textured quad, the floats in $f12-$f19.
void textured_quad(Runtime &rt, AllegrexContext &ctx, u32 self, float x0, float y0, float x1, float y1, const float uv[4]) {
    (void)call_floats(rt, ctx, 0x08A50CF4u, {self}, {x0, y0, x1, y1, uv[0], uv[1], uv[2], uv[3]});
}
// 0x08A50EA8(self, x0, y0, x1, y1): the same quad without a texture (it forwards to 0x08A50CF4 with 0,0,1,1).
void flat_quad(Runtime &rt, AllegrexContext &ctx, u32 self, float x0, float y0, float x1, float y1) {
    (void)call_floats(rt, ctx, 0x08A50EA8u, {self}, {x0, y0, x1, y1});
}

// The four border quads of a sprite (at +-half_x / +-half_y around its box, in the object's colour at +0x44) and then the
// sprite itself in the colour at +0x3C. `textured` picks the callee; `uv` is only read when it is set.
void draw_outlined_sprite(Runtime &rt, AllegrexContext &ctx, u32 self, bool textured, float x0, float y0, float x1, float y1,
                          float half_x, float half_y, const float uv[4]) {
    const float left0 = x0 - half_x;
    const float right0 = x1 - half_x;
    const float right1 = x1 + half_x;
    const float left1 = x0 + half_x;
    const float top0 = y0 - half_y;
    const float bottom0 = y1 - half_y;
    const float bottom1 = y1 + half_y;
    const float top1 = y0 + half_y;
    set_colour(rt, ctx, self, word(rt, self + 0x44u));
    if (textured) {
        textured_quad(rt, ctx, self, left0, top0, right0, bottom0, uv);
        textured_quad(rt, ctx, self, left1, top0, right1, bottom0, uv);
        textured_quad(rt, ctx, self, left1, top1, right1, bottom1, uv);
        textured_quad(rt, ctx, self, left0, top1, right0, bottom1, uv);
    } else {
        flat_quad(rt, ctx, self, left0, top0, right0, bottom0);
        flat_quad(rt, ctx, self, left1, top0, right1, bottom0);
        flat_quad(rt, ctx, self, left1, top1, right1, bottom1);
        flat_quad(rt, ctx, self, left0, top1, right0, bottom1);
    }
    set_colour(rt, ctx, self, word(rt, self + 0x3Cu));
    if (textured) {
        textured_quad(rt, ctx, self, x0, y0, x1, y1, uv);
    } else {
        flat_quad(rt, ctx, self, x0, y0, x1, y1);
    }
}

// 0x08A4E6F4 (a0 = sprite list object, a1 = a flag byte, a2 = a flag byte): updates a run of sprite entries, drawing the
// ones that survive the scroll/box tests. Two entry kinds: type 2 is textured (through the object at +0xA4) and any other
// goes through the sprite-table object at +0x78; both draw a shadow pass, a four-quad outline pass and the sprite.
// Scroll: +0xA0 is a pending dip; when it is positive the entries shift the other way for one frame.
void func_08A4E6F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag_a = ctx.gpr[5] & 0xFFu;
    const u32 flag_b = ctx.gpr[6] & 0xFFu;
    const SavedFloats saved_floats(ctx);
    GuestFrame frame(ctx, 0xA0u);
    ctx.gpr[5] = flag_a;

    float shift_x = 0.0f;
    float shift_y = 0.0f;
    if ((word(rt, self + 0x58u) & 0x300u) == 0x200u) {
        if (flag_a == 0u) {
            shift_y = 0.0f;
            shift_x = shift_y;
            put_float(rt, self + 0xA0u, float_at(rt, self + 0x28u));
        } else {
            const float pending = float_at(rt, self + 0xA0u);
            if (0.0f < pending) {
                const float base_x = float_at(rt, self + 0x68u);
                const float scale_y = float_at(rt, self + 0x24u);
                shift_x = -pending;
                put_float(rt, self + 0xA0u, 0.0f);
                shift_y = psp_mul(base_x + 14.0f, scale_y);
            } else {
                const float base_x = float_at(rt, self + 0x68u);
                const float scale_y = float_at(rt, self + 0x24u);
                put_float(rt, self + 0x28u, 0.0f);
                (void)call_floats(rt, ctx, 0x08A4CF24u, {self}, {psp_mul(base_x + 14.0f, scale_y)});
            }
        }
    } else {
        put_float(rt, self + 0xA0u, 0.0f);
    }

    if (flag_b != 0u) {
        const float origin_x = float_at(rt, self + 0x00u);
        const float edge_right = origin_x + float_at(rt, self + 0x08u);
        const float bound_x = float_at(rt, self + 0x04u);
        const float bound_y = float_at(rt, self + 0x0Cu);
        const float base_x = float_at(rt, self + 0x4Cu);
        const float base_y = float_at(rt, self + 0x48u);
        const u32 sprite_table = word(rt, self + 0x78u);
        u32 index = 0u;
        if (static_cast<s32>(word(rt, self + 0x9Cu)) > 0) {
            do {
                const u32 entry = word(rt, self + 0x98u) + (index << 4);
                put(rt, frame.at(8u), word(rt, entry + 8u));
                const u32 kind = rt.memory().load16(entry + 0xCu);
                rt.memory().store16(frame.at(0xCu), kind);
                const u32 texture = word(rt, self + 0xA4u);
                if (kind == 2u && texture != 0u) {
                    const u32 info = call(rt, ctx, 0x08A4DC8Cu, {texture, rt.memory().load16(frame.at(8u))});
                    const float entry_x = float_at(rt, entry);
                    const float entry_y = float_at(rt, entry + 4u);
                    const float centre_x = shift_x + entry_x;
                    const float centre_y = shift_y + entry_y;
                    const float texel_x = psp_mul(static_cast<float>(signed_half(rt, info + 6u)), kTexelScale);
                    const float far_x = centre_x + psp_mul(texel_x, float_at(rt, self + 0x20u));
                    const float texel_y = psp_mul(static_cast<float>(signed_half(rt, info + 8u)), kTexelScale);
                    const float far_y = centre_y + psp_mul(texel_y, float_at(rt, self + 0x24u));
                    const bool in_view = base_y + centre_x < edge_right && origin_x < base_y + far_x &&
                                         base_x + centre_y < bound_x + bound_y && bound_x < base_x + far_y;
                    if (in_view) {
                        const float width = call_floats(rt, ctx, 0x08A4DD0Cu, {texture}, {});
                        const float height = call_floats(rt, ctx, 0x08A4DD24u, {texture}, {});
                        const float u0 = static_cast<float>(signed_half(rt, info + 2u)) / width;
                        const float v0 = static_cast<float>(signed_half(rt, info + 4u)) / height;
                        const float u1 = u0 + static_cast<float>(signed_half(rt, info + 6u)) / width;
                        const float v1 = v0 + static_cast<float>(signed_half(rt, info + 8u)) / height;
                        const float uv[4] = {u0, v0, u1, v1};
                        (void)call(rt, ctx, 0x08A4DD3Cu, {texture});
                        put(rt, self + 0x84u, 0u);
                        put(rt, self + 0x8Cu, 0u);
                        const float shadow = float_at(rt, self + 0x5Cu);
                        const float shadow_x = psp_mul(shadow, float_at(rt, self + 0x20u));
                        const float shadow_y = psp_mul(shadow, float_at(rt, self + 0x24u));
                        if (0.0f < shadow_x || 0.0f < shadow_y) {
                            set_colour(rt, ctx, self, word(rt, self + 0x40u));
                            textured_quad(rt, ctx, self, centre_x + shadow_x, centre_y + shadow_y, far_x + shadow_x,
                                          far_y + shadow_y, uv);
                        }
                        const float outline = float_at(rt, self + 0x60u);
                        const float outline_x = psp_mul(outline, float_at(rt, self + 0x20u));
                        const float outline_y = psp_mul(outline, float_at(rt, self + 0x24u));
                        if (0.0f < outline_x || 0.0f < outline_y) {
                            draw_outlined_sprite(rt, ctx, self, true, centre_x, centre_y, far_x, far_y, outline_x,
                                                 outline_y, uv);
                        } else {
                            set_colour(rt, ctx, self, word(rt, self + 0x3Cu));
                            textured_quad(rt, ctx, self, centre_x, centre_y, far_x, far_y, uv);
                        }
                    }
                } else {
                    (void)call(rt, ctx, 0x08A50634u, {sprite_table, frame.at(8u), frame.at(0u), frame.at(4u)});
                    const float entry_x = float_at(rt, entry);
                    const float entry_y = float_at(rt, entry + 4u);
                    const float centre_x = shift_x + entry_x;
                    const float centre_y = shift_y + entry_y;
                    const float ratio = 14.0f / static_cast<float>(static_cast<s32>(word(rt, frame.at(4u))));
                    const float extent_x = psp_mul(psp_mul(ratio, static_cast<float>(static_cast<s32>(word(rt, frame.at(0u))))),
                                                   float_at(rt, self + 0x20u));
                    const float far_x = centre_x + extent_x;
                    const float far_y = centre_y + psp_mul(float_at(rt, self + 0x24u), 14.0f);
                    const bool in_view = base_y + centre_x < edge_right && origin_x < base_y + far_x &&
                                         base_x + centre_y < bound_x + bound_y && bound_x < base_x + far_y;
                    if (in_view) {
                        (void)call(rt, ctx, 0x08A50AC0u, {self, sprite_table, frame.at(8u)});
                        const float shadow = float_at(rt, self + 0x5Cu);
                        const float shadow_x = psp_mul(shadow, float_at(rt, self + 0x20u));
                        const float shadow_y = psp_mul(shadow, float_at(rt, self + 0x24u));
                        if (0.0f < shadow_x || 0.0f < shadow_y) {
                            set_colour(rt, ctx, self, word(rt, self + 0x40u));
                            flat_quad(rt, ctx, self, centre_x + shadow_x, centre_y + shadow_y, far_x + shadow_x,
                                      far_y + shadow_y);
                        }
                        const float outline = float_at(rt, self + 0x60u);
                        const float outline_x = psp_mul(outline, float_at(rt, self + 0x20u));
                        const float outline_y = psp_mul(outline, float_at(rt, self + 0x24u));
                        if (0.0f < outline_x || 0.0f < outline_y) {
                            draw_outlined_sprite(rt, ctx, self, false, centre_x, centre_y, far_x, far_y, outline_x,
                                                 outline_y, nullptr);
                        } else {
                            set_colour(rt, ctx, self, word(rt, self + 0x3Cu));
                            flat_quad(rt, ctx, self, centre_x, centre_y, far_x, far_y);
                        }
                    }
                }
            } while (static_cast<s32>(++index) < static_cast<s32>(word(rt, self + 0x9Cu)));
        }
    }

    const float next_x = shift_x + float_at(rt, self + 0x28u);
    const float next_y = shift_y + float_at(rt, self + 0x2Cu);
    put(rt, self + 0x9Cu, 0u);
    put_float(rt, self + 0x28u, next_x);
    put_float(rt, self + 0x2Cu, next_y);
}
// 0x088DFF0C (a0 = race object, a2/a3 = the new "now" as a 64-bit value, t0 = the frame duration; a1 is unused): the
// race's per-frame update. Pass 1 counts the entries at +0xC0 (0x2F8 bytes each) into the three halfwords of the state at
// +0x130, then the state's "now" (+0x38/+0x3C) and "next" (+0x40/+0x44) marks are normalised. 0x088DAA84(self) picks the
// branch: while the byte at +0x1C is set the update runs against the marks and the +0x134 callback's vtable slots 0x40 /
// 0x48 / 0x4C / 0x54; otherwise it starts or advances the run (the helper at +0x620 counts the objects under +0xC0). Both
// branches end in the same tail: 0x088DFDA0(self, running), the +0x134 slot-0x54 release, and 0x088D9CCC(self), which
// when it answers 0 adds the frame duration to +0x98.
// 0x08AACE40 (a0 = container object, a1 = a mode byte): mode 0 empties the container's slots; any other mode fills them.
// The static record table at 0x08CDF80C holds 0xC-byte records {index, text1, text2}; a record's word at +0x10 is the next
// record's text1, and a zero there ends the run. For every record the container gets a new node {refcount 0, string
// text1, index} at self[index], and the map at self+0x68 gets two insertions (text1 -> node and text2 -> node). After the
// table, a node for the constant text 0x08CB3374 with index 0x1A replaces self+0x80 and is inserted under the same text.
// The nodes are refcounted: 0x08A69520(0xC) allocates one, 0x08A69798(slot, value) stores it and bumps the count,
// 0x08A69D68(slot) releases the slot's node, 0x08A69638(node) bumps and 0x08A69D3C(node) drops a count.
namespace {
constexpr u32 kRecordTable = 0x08CDF80Cu;
constexpr u32 kEmptyRep = 0x08D74FD0u;  // the shared empty string's rep, the one the string dtor test compares against
constexpr u32 kConstantText = 0x08CB3374u;

// The libstdc++ string release idiom of this binary: `data` points into a rep whose header sits at data-0xC; the shared
// empty rep skips it, otherwise 0x08B60804(data-4, -1) drops the count and 0x08B8542C(data-0xC, scratch) frees the rep
// when it reaches zero.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    if (data - 0xCu == kEmptyRep) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, 0x08B8542Cu, {data - 0xCu, scratch});
}
void string_from(Runtime &rt, AllegrexContext &ctx, u32 dest, u32 text, u32 scratch) {
    (void)call(rt, ctx, 0x08B85EB8u, {dest, text, scratch});
}
void string_copy(Runtime &rt, AllegrexContext &ctx, u32 dest, u32 source) {
    (void)call(rt, ctx, 0x08B88F44u, {dest, source});
}
// The hash of the string at `data` (its length is the rep word at data-0xC): 0x08B29E88(0, data, length).
u32 string_hash(Runtime &rt, AllegrexContext &ctx, u32 data) {
    return call(rt, ctx, 0x08B29E88u, {0u, data, word(rt, data - 0xCu)});
}
// An inlined std::map insertion: find `key` in the map ending at `end_marker` (0x08C34770), and when its hash (at
// slots.hash) and the string compare say it is absent, copy the key into `slots.copy` with the hash and a zero and let
// 0x08C34C58 make room; then store `value` at node+0x18. The compare's length scratch is slots.len_a/len_b.
struct MapSlots {
    u32 key;
    u32 copy;
    u32 hash;
    u32 release;
    u32 len_a;
    u32 len_b;
};
void map_set(Runtime &rt, AllegrexContext &ctx, u32 map, u32 end_marker, const MapSlots &slots, u32 value) {
    const u32 found = call(rt, ctx, 0x08C34770u, {map, slots.key});
    bool insert = found == end_marker;
    if (!insert) {
        const u32 hash = word(rt, slots.hash);
        const u32 node_hash = word(rt, found + 0x14u);
        if (hash < node_hash) {
            insert = true;
        } else if (!(node_hash < hash)) {
            const u32 key_data = word(rt, slots.key);
            const u32 key_length = word(rt, key_data - 0xCu);
            const u32 node_key = word(rt, found + 0x10u);
            const u32 node_length = word(rt, node_key - 0xCu);
            put(rt, slots.len_a, key_length);
            put(rt, slots.len_b, node_length);
            const u32 shortest = key_length <= node_length ? key_length : node_length;
            const s32 compared = static_cast<s32>(call(rt, ctx, 0x08B36170u, {key_data, node_key, shortest}));
            const u32 order = compared != 0 ? static_cast<u32>(compared) : key_length - node_length;
            insert = static_cast<s32>(order) < 0;
        }
    }
    u32 node = found;
    if (insert) {
        string_copy(rt, ctx, slots.copy, slots.key);
        put(rt, slots.copy + 4u, word(rt, slots.hash));
        put(rt, slots.copy + 8u, 0u);
        node = call(rt, ctx, 0x08C34C58u, {map, found, slots.copy});
        release_string(rt, ctx, word(rt, slots.copy), slots.release);
    }
    put(rt, node + 0x18u, value);
}
} // namespace

void func_08AACE40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0xB0u);
    ctx.gpr[5] = mode;

    if (mode == 0u) {
        // Empty every slot self[record.index] and drop the node at self+0x80.
        const u32 holder = frame.at(0x10u);
        if (word(rt, kRecordTable + 4u) != 0u) {
            u32 record = kRecordTable;
            for (;;) {
                const u32 slot = self + (word(rt, record) << 2);
                (void)call(rt, ctx, 0x08A69798u, {holder, 0u});
                (void)call(rt, ctx, 0x08A6A23Cu, {slot, holder});
                (void)call(rt, ctx, 0x08A69D68u, {holder});
                const u32 next = word(rt, record + 0x10u);
                record += 0xCu;
                if (next == 0u) break;
            }
        }
        (void)call(rt, ctx, 0x08A69D3Cu, {word(rt, self + 0x80u)});
        return;
    }

    const u32 map = self + 0x68u;
    const u32 map_end = self + 0x6Cu;
    const u32 key = frame.at(0x3Cu);
    const MapSlots map_slots{key, frame.at(0x5Cu), frame.at(0x40u), frame.at(8u), frame.at(0x2Cu), frame.at(0x30u)};

    u32 text = word(rt, kRecordTable + 4u);
    if (text != 0u) {
        u32 record = kRecordTable;
        for (;;) {
            // The node under self[record.index]: {refcount 0, string text1, index}.
            string_from(rt, ctx, frame.at(0x28u), text, frame.at(0xFu));
            const u32 created = call(rt, ctx, 0x08A69520u, {0xCu});
            put(rt, created, 0u);
            string_copy(rt, ctx, created + 4u, frame.at(0x28u));
            put(rt, created + 8u, word(rt, record));
            release_string(rt, ctx, word(rt, frame.at(0x28u)), frame.at(0xAu));
            const u32 holder = frame.at(0x24u);
            (void)call(rt, ctx, 0x08A69798u, {holder, created});
            (void)call(rt, ctx, 0x08A6A23Cu, {self + (word(rt, record) << 2), holder});
            (void)call(rt, ctx, 0x08A69D68u, {holder});

            // The map insertion keyed by the record's first text.
            string_from(rt, ctx, frame.at(0x20u), word(rt, record + 4u), frame.at(0xEu));
            string_copy(rt, ctx, key, frame.at(0x20u));
            put(rt, frame.at(0x40u), string_hash(rt, ctx, word(rt, frame.at(0x20u))));
            release_string(rt, ctx, word(rt, frame.at(0x20u)), frame.at(9u));
            map_set(rt, ctx, map, map_end, map_slots, created);
            release_string(rt, ctx, word(rt, key), frame.at(7u));

            // The map insertion keyed by the record's second text.
            string_from(rt, ctx, frame.at(0x1Cu), word(rt, record + 8u), frame.at(0xDu));
            string_copy(rt, ctx, key, frame.at(0x1Cu));
            put(rt, frame.at(0x40u), string_hash(rt, ctx, word(rt, frame.at(0x1Cu))));
            release_string(rt, ctx, word(rt, frame.at(0x1Cu)), frame.at(6u));
            map_set(rt, ctx, map, map_end, MapSlots{key, frame.at(0x50u), frame.at(0x40u), frame.at(5u), frame.at(0x2Cu), frame.at(0x30u)},
                    created);
            release_string(rt, ctx, word(rt, key), frame.at(4u));

            text = word(rt, record + 0x10u);
            record += 0xCu;
            if (text == 0u) break;
        }
    }

    // The constant node at self+0x80: {refcount 0, string 0x08CB3374, index 0x1A}, then inserted under the same text.
    string_from(rt, ctx, frame.at(0x18u), kConstantText, frame.at(0xCu));
    const u32 special = call(rt, ctx, 0x08A69520u, {0xCu});
    put(rt, special, 0u);
    string_copy(rt, ctx, special + 4u, frame.at(0x18u));
    put(rt, special + 8u, 0x1Au);
    put(rt, self + 0x80u, special);
    release_string(rt, ctx, word(rt, frame.at(0x18u)), frame.at(3u));
    (void)call(rt, ctx, 0x08A69638u, {word(rt, self + 0x80u)});

    string_from(rt, ctx, frame.at(0x14u), kConstantText, frame.at(0xBu));
    string_copy(rt, ctx, frame.at(0x34u), frame.at(0x14u));
    put(rt, frame.at(0x38u), string_hash(rt, ctx, word(rt, frame.at(0x14u))));
    release_string(rt, ctx, word(rt, frame.at(0x14u)), frame.at(2u));
    map_set(rt, ctx, map, map_end,
            MapSlots{frame.at(0x34u), frame.at(0x44u), frame.at(0x38u), frame.at(0u), frame.at(0x2Cu), frame.at(0x30u)},
            word(rt, self + 0x80u));
    release_string(rt, ctx, word(rt, frame.at(0x34u)), frame.at(0u));
}
} // namespace
} // namespace new_batch_main_292
} // namespace gt::game

#define NEW292(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_292::name, gt::ReturnKind::kind)
NEW292(0x08A4E6F4u, func_08A4E6F4, Void);
NEW292(0x08AACE40u, func_08AACE40, Void);

// ---- from main-session batch 294 (draft 5c4b3904573e5ba73a715a911fcb20da03ceccfd) ----
// Main-session batch 294: functions the extra seeds emitted but the gate could not compare with useful inputs (the
// input shapes are as much of the work as the code). Structured C written from tools.disasm only, unverified until the
// synthetic gate runs: the shapes for the pointers each function dereferences are in
// /tmp/claude-1000/shapes_main294.txt (the same lines go into config/synth_shapes.txt).
//
// Written (2 of the 3 candidates): func_089823F8 (the 21-state driver) and func_08B67E04 (the soft-float
// arc-sine-shaped routine; it takes no pointer, so its shape line only says that). Left unwritten:
// 0x08C5C4B4 (495 instructions) — a variadic routine: it spills a3 / t0 / t3 into its frame at fp+0x24 / +0x28 /
// +0x2C and reads them back as arguments (08C5C588 sets bit 2 of the word *t3), builds a variable-size local array
// with `subu sp, sp, align16(4*t1 + 0x1E)` (its base stored at fp+0x30) and drives three iterator objects through
// their vtable slots +0x24 / +0x28 with -1 end sentinels. Reproducing that needs the frame layout and the alloca
// exactly (the spilled words are read as argument storage) and a reading of the iterator protocol that I could not
// make with confidence without a gate to check it — skipping it is cheaper than a draft the gate has to disprove.
//
// Conventions as in the other batch files: the delay slot of a `jal` runs BEFORE the call, the callee-saved registers
// are never written here (the original restores them), `$f20`-`$f23` are locals, and v0 / v1 / f0 are left as the
// original leaves them on every path (call_keep copies a callee's three results into the context, like the jal does).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_294 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of a callee are what the instruction after its jal sees; a callee that sets no v0 hands the previous
// one on, which call_guest reproduces by starting it with the caller's own registers.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {}).v0;
}
// The same without float arguments, for the callers that read v1 too.
inline GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {});
}

inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline u32 add_state(Runtime &rt, u32 self) {
    return static_cast<u32>(signed_byte(rt, self + 0x206u) + 1);
}

// 0x08CF68E8 holds the frame clock object; its +0x20 is the frame length the states 0 and 20 scale by 96.
constexpr u32 kFrameClock = 0x08CF68E8u;
// The empty smart-pointer singleton the release path compares the handle's object against.
constexpr u32 kEmptyHandle = 0x08D74FD0u;

// The handle func_0897F134 writes into the frame slot: the reference is dropped with 08B60804(handle - 4, -1) and,
// when that answers "last reference" (<= 0), 08B8542C(handle - 0xC, scratch) destroys it; the empty handle is never
// released. The scratch word is the frame byte 1 in state 0 and the frame word 0 in state 20, exactly as the asm.
void release_handle(Runtime &rt, AllegrexContext &ctx, u32 handle, u32 scratch) {
    const u32 object = handle - 0xCu;
    if (object == kEmptyHandle) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {handle - 4u, 0xFFFFFFFFu})) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {object, scratch});
}

// 0x08982B44 (the tail every state reaches): the sub-timers at +0x21C / +0x228 take 0.1 / 0.3 of the way to the
// values the state stored at +0x214 / +0x218; v0 is the second call's answer (08B29034 answers its `this`).
void step_sub_timers(Runtime &rt, AllegrexContext &ctx, u32 self) {
    call_keep(rt, ctx, 0x08B29034u, {self + 0x21Cu}, {float_at(rt, self + 0x214u), 0.1f});
    call_keep(rt, ctx, 0x08B29034u, {self + 0x228u}, {float_at(rt, self + 0x218u), 0.3f});
}

// 0x089825EC (also 0x089826A8, 0x08982790, 0x08982928 and, after its release, state 0): the timer at +0x23C less
// func_089A8E8C(context), stored back; true when it has gone below zero. func_089A8E8C reads a0 and answers in f0.
bool count_timer(Runtime &rt, AllegrexContext &ctx, u32 self, u32 context) {
    float timer = float_at(rt, self + 0x23Cu);
    timer -= call_keep(rt, ctx, 0x089A8E8Cu, {context}, {}).f0;
    const bool finished = timer < 0.0f;
    put_float(rt, self + 0x23Cu, timer);
    return finished;
}

// States 4, 10 and 11 (0x08982718, 0x08982854, 0x089828C8): the leg value at +0x214 falls by 0x234 * 0x238 * delta
// each frame and is stored back; the answer is whether it has passed -(0x208 [- 0x20C] + addend).
bool leg_passed(Runtime &rt, AllegrexContext &ctx, u32 self, u32 context, bool subtract_width, float addend) {
    const float before = float_at(rt, self + 0x214u);
    float speed = float_at(rt, self + 0x234u) * float_at(rt, self + 0x238u);
    speed *= call_keep(rt, ctx, 0x089A8E8Cu, {context}, {}).f0;
    float limit = float_at(rt, self + 0x208u);
    if (subtract_width) limit -= float_at(rt, self + 0x20Cu);
    limit = -(limit + addend);
    const float moved = before - speed;
    put_float(rt, self + 0x214u, moved);
    return moved < limit;
}

// Shape: reg:a0=struct:576 (the object runs to +0x23C; 0x1EC is the mode word the states compare with 2, 3, 4, 5).
//
// 0x089823F8 (a0 = self, a1 = context, f12 / f13 / f14 = floats): one frame of a 21-state driver over the sub-timers
// at +0x21C / +0x228 (word +0, float +4, float +8 each) and the timers at +0x214 / +0x218 / +0x23C. The state byte
// +0x206 indexes the jump table at 0x08C8BF38 (read from the ELF): 0 -> 0x08982468, 1 -> 0x089825E0,
// 2 -> 0x08982624, 3 -> 0x089826A8, 4 -> 0x08982718, 5 -> 0x08982790, 6 -> 0x089827CC, 7-9 -> 0x08982B3C,
// 10 -> 0x08982854, 11 -> 0x089828C8, 12 -> 0x08982928, 13-19 -> 0x08982B3C, 20 -> 0x08982A38; a state above 0x14
// (signed byte, compared unsigned) goes straight to the tail. f20 is the saved f14 (states 2 and 6), f21 the saved f12
// (state 0's timer) and f23 the saved f13 (the timer states 6 and 11 store).
void func_089823F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 context = ctx.gpr[5];
    const float step = ctx.fpr[14];   // $f20
    const float hold = ctx.fpr[12];   // $f21
    const float reset = ctx.fpr[13];  // $f23
    const s32 state = signed_byte(rt, self + 0x206u);
    if (static_cast<u32>(state) < 0x15u) {
        switch (static_cast<u32>(state)) {
        case 0u: {
            call_keep(rt, ctx, 0x08983E84u, {self + 0xF0u});
            const float speed = float_at(rt, word(rt, kFrameClock) + 0x20u) * 96.0f;
            put_float(rt, self + 0x234u, speed);
            if (speed <= 0.0f) put_float(rt, self + 0x234u, 8.0f);
            call_keep(rt, ctx, 0x0897F134u, {frame.at(4u), self});
            const u32 handle = word(rt, frame.at(4u));
            const float value_now = call_keep(rt, ctx, 0x08A4DA48u, {word(rt, kFrameClock), handle}, {}).f0;
            put_float(rt, self + 0x208u, value_now);
            call_keep(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, self + 0x20Cu, self + 0x210u});
            const float width = float_at(rt, self + 0x20Cu);
            const float value = float_at(rt, self + 0x208u);
            if (value <= width * 0.9f) {
                put8(rt, self + 0x204u, 1u);
                put_float(rt, self + 0x214u, (width - value) * 0.5f);
            } else {
                put8(rt, self + 0x204u, 0u);
                put_float(rt, self + 0x214u, width * 0.05f);
            }
            put_float(rt, self + 0x218u, word(rt, self + 0x1ECu) == 5u ? 0.0f : float_at(rt, self + 0x210u));
            put_float(rt, self + 0x21Cu + 8u, float_at(rt, self + 0x214u));
            put_float(rt, self + 0x21Cu + 4u, 0.0f);
            put(rt, self + 0x21Cu, 0u);
            put_float(rt, self + 0x228u + 8u, float_at(rt, self + 0x218u));
            put_float(rt, self + 0x228u + 4u, 0.0f);
            put(rt, self + 0x228u, 0u);
            put_float(rt, self + 0x23Cu, hold);
            put8(rt, self + 0x206u, add_state(rt, self));
            release_handle(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
            if (count_timer(rt, ctx, self, context)) {
                put8(rt, self + 0x205u, 1u);
                put8(rt, self + 0x206u, add_state(rt, self));
            }
            break;
        }
        case 1u:
            if (count_timer(rt, ctx, self, context)) {
                put8(rt, self + 0x205u, 1u);
                put8(rt, self + 0x206u, add_state(rt, self));
            }
            break;
        case 2u: {
            float target = float_at(rt, self + 0x218u);
            if (0.0f < target) {
                target -= step * call_keep(rt, ctx, 0x089A8E8Cu, {context}, {}).f0;
                put_float(rt, self + 0x218u, target);
            }
            if (target <= 0.0f) {
                put_float(rt, self + 0x218u, 0.0f);
                if (rt.memory().load8(self + 0x204u) != 0u && word(rt, self + 0x1ECu) != 4u) {
                    put8(rt, self + 0x206u, 0x64u);
                } else {
                    put_float(rt, self + 0x23Cu, 1.0f);
                    put8(rt, self + 0x206u, add_state(rt, self));
                }
            }
            break;
        }
        case 3u:
            if (count_timer(rt, ctx, self, context)) {
                const u32 mode = word(rt, self + 0x1ECu);
                put8(rt, self + 0x206u, mode == 2u ? 4u : mode == 0x64u ? 0x64u : 0xAu);
            }
            break;
        case 4u:
            if (leg_passed(rt, ctx, self, context, true, 0.0f)) {
                put8(rt, self + 0x206u, add_state(rt, self));
                put_float(rt, self + 0x23Cu,
                          0.75f * float_at(rt, self + 0x20Cu) / float_at(rt, self + 0x234u) / float_at(rt, self + 0x238u));
            }
            break;
        case 5u:
            if (count_timer(rt, ctx, self, context)) put8(rt, self + 0x206u, add_state(rt, self));
            break;
        case 6u: {
            float value = float_at(rt, self + 0x218u);
            float target = float_at(rt, self + 0x210u);
            if (value < target) {
                value += step * call_keep(rt, ctx, 0x089A8E8Cu, {context}, {}).f0;
                put_float(rt, self + 0x218u, value);
                target = float_at(rt, self + 0x210u);
            }
            if (target <= value) {
                put_float(rt, self + 0x218u, target);
                const float width = float_at(rt, self + 0x20Cu) * 0.05f;
                put_float(rt, self + 0x214u, width);
                put_float(rt, self + 0x21Cu + 8u, width);
                put_float(rt, self + 0x21Cu + 4u, 0.0f);
                put(rt, self + 0x21Cu, 0u);
                put_float(rt, self + 0x228u + 8u, float_at(rt, self + 0x218u));
                put_float(rt, self + 0x228u + 4u, 0.0f);
                put(rt, self + 0x228u, 0u);
                put_float(rt, self + 0x23Cu, reset);
                put8(rt, self + 0x206u, 1u);
            }
            break;
        }
        case 10u:
            if (leg_passed(rt, ctx, self, context, true, 20.0f)) {
                put8(rt, self + 0x206u, add_state(rt, self));
                call_keep(rt, ctx, 0x08982268u, {self, context});
            }
            break;
        case 11u:
            if (leg_passed(rt, ctx, self, context, false, 20.0f)) {
                put8(rt, self + 0x206u, add_state(rt, self));
                put_float(rt, self + 0x23Cu, reset);
            }
            break;
        case 12u:
            if (count_timer(rt, ctx, self, context)) {
                if (rt.memory().load8(self + 0x204u) != 0u) {
                    const float eased = (float_at(rt, self + 0x20Cu) - float_at(rt, self + 0x208u)) * 0.5f;
                    put_float(rt, self + 0x214u, eased);
                    put_float(rt, self + 0x218u, float_at(rt, self + 0x210u));
                    put_float(rt, self + 0x21Cu, 0.0f);
                    put_float(rt, self + 0x21Cu + 8u, eased);
                    put_float(rt, self + 0x21Cu + 4u, 0.0f);
                    put_float(rt, self + 0x228u, 0.0f);
                    put_float(rt, self + 0x228u + 4u, 0.0f);
                    put_float(rt, self + 0x228u + 8u, float_at(rt, self + 0x218u));
                } else {
                    const float eased = float_at(rt, self + 0x20Cu) * 0.05f;
                    put_float(rt, self + 0x214u, eased);
                    put_float(rt, self + 0x218u, float_at(rt, self + 0x210u));
                    put_float(rt, self + 0x21Cu + 8u, eased);
                    put_float(rt, self + 0x21Cu + 4u, 0.0f);
                    put_float(rt, self + 0x21Cu, 0.0f);
                    put_float(rt, self + 0x228u + 4u, 0.0f);
                    put_float(rt, self + 0x228u + 8u, float_at(rt, self + 0x218u));
                    put_float(rt, self + 0x228u, 0.0f);
                    put_float(rt, self + 0x23Cu, reset);
                }
                if (rt.memory().load8(self + 0x1FCu) != 0u) {
                    put8(rt, self + 0x206u, 0x64u);
                } else {
                    const u32 mode = word(rt, self + 0x1ECu);
                    put8(rt, self + 0x206u, mode == 3u || mode == 5u ? 0x14u : 1u);
                }
                call_keep(rt, ctx, 0x08982330u, {self, context});
            }
            break;
        case 20u: {
            call_keep(rt, ctx, 0x08983E84u, {self + 0xF0u});
            const float speed = float_at(rt, word(rt, kFrameClock) + 0x20u) * 96.0f;
            put_float(rt, self + 0x234u, speed <= 0.0f ? 8.0f : speed);
            call_keep(rt, ctx, 0x0897F134u, {frame.at(4u), self});
            const float value_now = call_keep(rt, ctx, 0x08A4DA48u, {word(rt, kFrameClock), word(rt, frame.at(4u))}, {}).f0;
            put_float(rt, self + 0x208u, value_now);
            call_keep(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, self + 0x20Cu, self + 0x210u});
            const float nearest = float_at(rt, self + 0x20Cu) + 20.0f;
            put_float(rt, self + 0x218u, 0.0f);
            put_float(rt, self + 0x214u, nearest);
            put_float(rt, self + 0x21Cu + 8u, nearest);
            put_float(rt, self + 0x21Cu + 4u, 0.0f);
            put_float(rt, self + 0x228u + 4u, 0.0f);
            put_float(rt, self + 0x228u + 8u, float_at(rt, self + 0x218u));
            put8(rt, self + 0x204u, 0u);
            put8(rt, self + 0x206u, 0xAu);
            put_float(rt, self + 0x21Cu, 0.0f);
            put_float(rt, self + 0x23Cu, 0.0f);
            put8(rt, self + 0x205u, 1u);
            put_float(rt, self + 0x228u, 0.0f);
            release_handle(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
            break;
        }
        default:
            break;
        }
    }
    step_sub_timers(rt, ctx, self);
}

// --- the soft-float double routines of 0x08B6xxxx-0x08B72xxx (evidence: hot_batch_112 and hot_batch_117 read the same
// four entry points as multiply / add / subtract / divide over (a0, a1) and (a2, a3), the answer in (v0, v1)) ---------

// A double as those helpers take it: the low word in a0 (v0 out), the high word in a1 (v1 out). Every constant is read
// from the ELF's table, as the original's `lui`/`lw` pairs do.
struct Double {
    u32 low;
    u32 high;
};

inline Double double_at(Runtime &rt, u32 address) { return {word(rt, address), word(rt, address + 4u)}; }
inline void give(AllegrexContext &ctx, Double value) {
    ctx.gpr[2] = value.low;
    ctx.gpr[3] = value.high;
}

// 0x08B71328 add
inline Double double_add(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    const GuestResult result = call_full(rt, ctx, 0x08B71328u, {a.low, a.high, b.low, b.high});
    return {result.v0, result.v1};
}
// 0x08B712B0 subtract
inline Double double_sub(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    const GuestResult result = call_full(rt, ctx, 0x08B712B0u, {a.low, a.high, b.low, b.high});
    return {result.v0, result.v1};
}
// 0x08B71394 multiply
inline Double double_mul(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    const GuestResult result = call_full(rt, ctx, 0x08B71394u, {a.low, a.high, b.low, b.high});
    return {result.v0, result.v1};
}
// 0x08B71720 divide
inline Double double_div(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    const GuestResult result = call_full(rt, ctx, 0x08B71720u, {a.low, a.high, b.low, b.high});
    return {result.v0, result.v1};
}
// 0x08B71A90 compare: a negative, zero or positive v0 as in the asm's `bgtz` / `slt` on its answer.
inline s32 double_compare(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    return static_cast<s32>(call_keep(rt, ctx, 0x08B71A90u, {a.low, a.high, b.low, b.high}));
}
// 0x08B6E268: the pair (a0, a1 with bit 31 cleared) — the absolute value (hot_batch_101).
inline Double double_abs(Runtime &rt, AllegrexContext &ctx, Double a) {
    const GuestResult result = call_full(rt, ctx, 0x08B6E268u, {a.low, a.high});
    return {result.v0, result.v1};
}
// 0x08B69EBC (188 instructions, masks the exponent with 0x7FF0): the |x| >= 0.5 branch uses it where asin takes the
// square root of its argument. The role is not proven, so it keeps its address.
inline Double helper_08B69EBC(Runtime &rt, AllegrexContext &ctx, Double a) {
    const GuestResult result = call_full(rt, ctx, 0x08B69EBCu, {a.low, a.high});
    return {result.v0, result.v1};
}

// The ten coefficients both polynomials use (0x08CB6660 pS5, +8 pS4, +0x10 pS3, +0x18 pS2, +0x20 pS1, +0x28 pS0,
// +0x30 qS4, +0x38 qS3, +0x40 qS2, +0x48 qS1; 0x08CB6658 the 1.0, 0x08CB66B0 the 0.5): the instructions after each
// call are read below, including the `sub` for the coefficients whose table entry is positive and whose asin term is
// negative. p and q are then p/q's numerator and denominator in the |x| < 0.5 and 0.5 <= |x| < 1 branches.
struct Quotient {
    Double p;
    Double q;
};
Quotient polynomial(Runtime &rt, AllegrexContext &ctx, Double t) {
    Double step = double_mul(rt, ctx, t, double_at(rt, 0x08CB6660u));
    step = double_add(rt, ctx, step, double_at(rt, 0x08CB6668u));
    step = double_mul(rt, ctx, t, step);
    step = double_sub(rt, ctx, step, double_at(rt, 0x08CB6670u));
    step = double_mul(rt, ctx, t, step);
    step = double_add(rt, ctx, step, double_at(rt, 0x08CB6678u));
    step = double_mul(rt, ctx, t, step);
    step = double_sub(rt, ctx, step, double_at(rt, 0x08CB6680u));
    step = double_mul(rt, ctx, t, step);
    step = double_add(rt, ctx, step, double_at(rt, 0x08CB6688u));
    const Double p = double_mul(rt, ctx, t, step);
    step = double_mul(rt, ctx, t, double_at(rt, 0x08CB6690u));
    step = double_sub(rt, ctx, step, double_at(rt, 0x08CB6698u));
    step = double_mul(rt, ctx, t, step);
    step = double_add(rt, ctx, step, double_at(rt, 0x08CB66A0u));
    step = double_mul(rt, ctx, t, step);
    step = double_sub(rt, ctx, step, double_at(rt, 0x08CB66A8u));
    step = double_mul(rt, ctx, t, step);
    const Double q = double_add(rt, ctx, step, double_at(rt, 0x08CB6658u));
    return {p, q};
}

// 0x08B67E04 (a0:a1 = a double, a1 its high word): double -> double, a soft-float routine shaped like the arc sine of
// the C library: |x| == 1 answers x*pio2_hi + x*pio2_lo (0x08CB6640 / 0x08CB6648), |x| > 1 answers (x*x)/(x*x), the
// tiny |x| < 2^-27 answers x itself when huge + x (huge = 1e300 at 0x08CB6650) is above 1.0, |x| < 0.5 and
// 0.5 <= |x| < 1 evaluate the same rational polynomial of t (t = x*x / t = (1 - |x|)*0.5) and differ in what follows:
// x + x*(p/q), or the two branches at 0x08B68160 (|x| > 0.975: pio2_hi - (2*(s + s*(p/q)) - pio2_lo)) and 0x08B68454
// (as written there); both end in 0x08B681D4, which subtracts the result from 0x08CB6640 / 0x08CB66C0 and negates it
// when the argument's sign bit was set (`bgtz $fp`, $fp = the entry a1). The constants live in .rodata and are read
// through word() like the original's loads. No argument is dereferenced: no synthetic shape is needed.

} // namespace
} // namespace new_batch_main_294
} // namespace gt::game

#define MAIN294(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_294::name, gt::ReturnKind::kind)
MAIN294(0x089823F8u, func_089823F8, Word);

// ---- from main-session batch 296 (draft e27bcfcabe2fc8b3e4f0be2cfcc27bfacea912b4) ----
// Main-session batch 296: one 496-instruction object-builder, present twice in the binary, word for word identical
// (0x0889C2C0 and 0x0889CA80 = 0x0889C2C0 + 0x7C0; the two bodies are byte-identical, so every constant below,
// including the call targets, is the same for both). Written by hand from `tools.disasm`; no names — none has evidence.
//
// What it does (a0 = a two-word output block, a1 = the manager object, a2/a3 = two {pointer, counted block} pair
// structs, t0 = a byte flag, t1 = an owner object):
//   object = allocate(0xBA0); construct(object, a2, a3); a0[0] = object;
//   holder = allocate(0x10)  (an intrusive {vtable, 1, 1, object} wrapper); a0[1] = holder;
//   if the holder allocation answered 0 the whole destructor of `object` runs and the object is freed — the
//   original's own `sw`s into the null holder happen first (they land at guest 0x0..0xF), so the stores below are
//   kept unconditional; no real heap ever takes this path;
//   then four parts under the manager: its vtable slot 0x104 answers the count, 0x088A0DD4 formats a label for each
//   (types 4/5 and 6/7 picked by the flag, then 0xA and 3) and the manager builds the parts through
//   0x0890A188 / 0x0890A78C / 0x08BAC9EC. Three of them pass a copy of {a0[0], a0[1]} on the stack, retaining the
//   counted block, and release that copy afterwards; slot 0xFC answers whether the last part is built at all.
// The counted objects are released inline: one strong reference off +4, the last one disposes through vtable slot 2,
// then one weak reference off +8, and the last one deletes through slot 3 (src/core/refcount.cpp has the semantics;
// the ll/sc loops are plain read-modify-write here, as there). v0 at every exit is the asm's: the last call's result,
// the counter loop's 1, or the 0 that ends the function when the manager's slot 0xFC answers 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_296 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call with its argument registers set in a0-a3, t0-t3 order; v0 holds the result afterwards, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers s0-s7 and fp: the original saves them in its 0x80-byte frame and restores them at the
// end, so the decompiled body must leave the caller's values in them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30u];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// One strong reference on a counted object: the count at +4, v0 = 1 as the original's `sc` loop leaves it.
void retain(Runtime &rt, AllegrexContext &ctx, u32 object) {
    put(rt, object + 4u, word(rt, object + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// The release the original inlines for every member it lets go of: one strong reference off +4; the last one
// disposes through vtable slot 2 (offset 8), then one weak reference off +8, and the last one deletes through slot 3
// (offset 0xC). v0 keeps the loop's 1 on every path that makes no call, otherwise the call's result.
void release(Runtime &rt, AllegrexContext &ctx, u32 object) {
    u32 before = word(rt, object + 4u);
    put(rt, object + 4u, before - 1u);
    ctx.gpr[2] = 1u;
    if (before != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    before = word(rt, object + 8u);
    put(rt, object + 8u, before - 1u);
    ctx.gpr[2] = 1u;
    if (before != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// The destructor the original runs when the 0x10-byte holder allocation fails (0x0889C350..0x0889C6E0): the vtable
// 0x08CC1730 into each of seven members, then their destructors, then the member objects are released, the array at
// +0x38..+0x58 walked down with 0x08909D98, the members at +4..+0x24 released and the object freed by the caller.
void destroy_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 table = 0x08CC1730u;
    const u32 member = word(rt, object + 0x68u);
    if (member != 0u) {
        const u32 holder = word(rt, object + 0x20u);
        if (holder != 0u) {
            const u32 inner = word(rt, holder + 8u);
            if (inner != 0u) {
                const u32 theirs = word(rt, inner + 0x48u);
                if (word(rt, member + 0x48u) == theirs) put(rt, member + 0x48u, 0u);
            }
        }
    }
    static constexpr u32 kMembers[7] = {0xB74u, 0xB68u, 0xB58u, 0xB4Cu, 0xB40u, 0xB30u, 0xB20u};
    for (const u32 offset : kMembers) {
        put(rt, object + offset, table);  // the store sits in the call's delay slot: before the callee runs
        call_set(rt, ctx, 0x08AF20E8u, {object + offset});
    }
    put(rt, object + 0xB14u, 0x08CC22B0u);
    call_set(rt, ctx, 0x08AF86DCu, {object + 0xB14u});
    put(rt, object + 0xB0Cu, 0x08CC2288u);
    call_set(rt, ctx, 0x08AF86DCu, {object + 0xB0Cu});
    const u32 array_begin = word(rt, object + 0x8E0u);
    call_set(rt, ctx, 0x08BAC238u, {array_begin, word(rt, object + 0x8E4u), ctx.gpr[29]});
    const u32 freed = word(rt, object + 0x8E0u);  // read again, as the original does
    if (freed != 0u) call_set(rt, ctx, 0x08B35254u, {freed});
    call_set(rt, ctx, 0x08909D98u, {object + 0x60u});
    if (word(rt, object + 0x5Cu) != 0u) release(rt, ctx, word(rt, object + 0x5Cu));
    for (u32 element = object + 0x58u; element != object + 0x38u;) {
        element -= 0x10u;
        call_set(rt, ctx, 0x08909D98u, {element});
    }
    call_set(rt, ctx, 0x08909D98u, {object + 0x28u});
    if (word(rt, object + 0x24u) != 0u) release(rt, ctx, word(rt, object + 0x24u));
    if (word(rt, object + 0x1Cu) != 0u) release(rt, ctx, word(rt, object + 0x1Cu));
    if (word(rt, object + 0x14u) != 0u) release(rt, ctx, word(rt, object + 0x14u));
    if (word(rt, object + 0xCu) != 0u) release(rt, ctx, word(rt, object + 0xCu));
    if (word(rt, object + 4u) != 0u) release(rt, ctx, word(rt, object + 4u));
}

// 0x0889C2C0 = 0x0889CA80: the builder. Frame 0x80, locals at sp+0x04..sp+0x44; s7 keeps the byte flag, s6 the owner,
// s5 the manager, s4 a2's pair, fp a3's pair and s2 the object (later the manager's count).

// The same body again: 0x0889CA80 is a word-for-word copy of 0x0889C2C0 (checked against the ELF words).

} // namespace
} // namespace new_batch_main_296
} // namespace gt::game

#define MAIN296(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_296::name, gt::ReturnKind::kind)

