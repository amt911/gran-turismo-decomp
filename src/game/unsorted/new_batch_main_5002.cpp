
// ===== merged from draft batch 48 (mergedrafts.sh) =====
// Main-session batch 48: five of the ten seeded functions (the extra seeds made them emittable), written by hand as
// structured C from `tools.disasm` (a reading aid only, never the source). No names: none has evidence.
// Left recompiled (not written, not registered — the reading was not certain enough to hand over for the gate):
//   0x08BB35FC, 0x08BB4C74 — the pool allocator's vector growth: a free-list search whose duplicated blocks (0x8BB3858 /
//     0x8BB3878, exits through 0x8BB3890 / 0x8BB3894) I could not pin down with confidence. One body, two instances.
//   0x08B789A4 — a stdio read loop (0x08B789A4) with twelve labels sharing state in the FILE at a1; the same doubt.
//   0x08C66844, 0x08C67F3C — the vsscanf-shaped formatter pair: an in-loop stack allocation (subu sp, sp, v0 with ins
//     rounding) plus a character-scanning state machine; not certain enough.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_48 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }
float f32(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call that also keeps $f0 flowing: the original reads $f0 left over from a callee that may not write it, so the
// caller's $f0 has to be the one the callee starts from (call_guest hands the callee the caller's registers).
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats, float &f0) {
    ctx.fpr[0] = f0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    f0 = result.f0;
    return result;
}

// A 64-bit value as the guest passes it: low word in the first argument, high word in the second.
struct DoublePair {
    u32 low;
    u32 high;
};

// 0x08951F24: rebuilds a block of tunable globals from the byte configuration at 0x08CDE230; no argument register is read.
// Six factors (100 / (byte * 120), each capped at 1.0) go to the six-float table at 0x08CDE10C, then a set of
// percentage/degree conversions from the same block, two tables filled through 0x08951944 and four tacho/pedal helpers.
void func_08951F24(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    constexpr u32 kConfig = 0x08CDE230u;
    constexpr u32 kFactors = 0x08CDE10Cu;
    const float seconds = f32(0x42700000u);    // 120.0
    const float hundred = f32(0x42C80000u);    // 100.0
    const float one = f32(0x3F800000u);        // 1.0
    const float percent = f32(0x3C23D70Au);    // 0.01
    const float per_tenth = f32(0x3E8E38E4u);  // 1 / 3.6
    const float degrees = f32(0x3C8EFA35u);    // pi / 180
    const float tenth = f32(0x3DCCCCCDu);      // 0.1

    put_float(rt, kFactors + 0x00u, hundred / (static_cast<float>(byte(rt, kConfig + 0x14u)) * seconds));
    put_float(rt, kFactors + 0x14u, hundred / (static_cast<float>(byte(rt, kConfig + 0x19u)) * seconds));
    put_float(rt, kFactors + 0x04u, hundred / (static_cast<float>(byte(rt, kConfig + 0x15u)) * seconds));
    put_float(rt, kFactors + 0x08u, hundred / (static_cast<float>(byte(rt, kConfig + 0x16u)) * seconds));
    put_float(rt, kFactors + 0x0Cu, hundred / (static_cast<float>(byte(rt, kConfig + 0x17u)) * seconds));
    put_float(rt, kFactors + 0x10u, hundred / (static_cast<float>(byte(rt, kConfig + 0x18u)) * seconds));
    for (const u32 slot : {0x00u, 0x04u, 0x08u, 0x0Cu, 0x10u, 0x14u}) {
        if (one < float_at(rt, kFactors + slot)) put_float(rt, kFactors + slot, one);
    }

    // The speed limits: ten times the byte count, in km/h, with a floor of 2.7777 (10 / 3.6).
    const float floor_speed = f32(0x4031C71Du);
    const float speed_a = static_cast<float>(byte(rt, kConfig + 0x1C2u) * 10u) * per_tenth;
    const float speed_b = static_cast<float>(byte(rt, kConfig + 0x1C3u) * 10u) * per_tenth;
    put_float(rt, 0x08CDE108u, static_cast<float>(byte(rt, kConfig + 0x00u)) * percent);
    put_float(rt, 0x08CF3014u, static_cast<float>(byte(rt, kConfig + 0x1C1u)) * percent);
    put_float(rt, 0x08CF2FECu, f32(0x3DE3C879u));  // 0.1111
    put_float(rt, 0x08CF2FECu + 0x04u, f32(0x3E2AD65Bu));  // 0.1666
    put(rt, 0x08CF2FECu + 0x08u, word(rt, kFactors + 0x08u));
    put(rt, 0x08CF2FECu + 0x0Cu, word(rt, kFactors + 0x0Cu));
    put(rt, 0x08CF2FECu + 0x10u, word(rt, kFactors + 0x10u));
    put(rt, 0x08CF2FECu + 0x14u, word(rt, kFactors + 0x14u));
    put_float(rt, 0x08CF3018u, speed_a < floor_speed ? floor_speed : speed_a);
    put_float(rt, 0x08CF3010u, speed_b < floor_speed ? floor_speed : speed_b);

    // A heading in radians (0 leaves a quarter turn there) and three more angles, the first at +0x1C7.
    const float heading = static_cast<float>(byte(rt, kConfig + 0x1C6u)) * degrees;
    put_float(rt, 0x08CF3008u, static_cast<float>(byte(rt, kConfig + 0x1C4u)) * percent);
    put_float(rt, 0x08CF3004u, heading == 0.0f ? f32(0x3F490FDBu) : heading);
    put_float(rt, 0x08CF300Cu, static_cast<float>(byte(rt, kConfig + 0x1C7u)) * degrees);
    put_float(rt, 0x08CF2F90u, static_cast<float>(byte(rt, 0x08CDE508u + 0x184u)) * tenth);
    put_float(rt, 0x08CF2F88u, static_cast<float>(byte(rt, 0x08CDE508u + 0x181u)) * tenth);
    put_float(rt, 0x08CF2F8Cu, static_cast<float>(byte(rt, 0x08CDE508u + 0x180u)) * tenth);
    call(rt, ctx, 0x08951944u, {0x08CF323Cu, 0x08CDE24Cu});
    call(rt, ctx, 0x08951944u, {0x08CF312Cu, 0x08CDE2A0u});
    call(rt, ctx, 0x08951944u, {0x08CF301Cu, 0x08CDE2F4u});

    put_float(rt, 0x08CDE12Cu, static_cast<float>(byte(rt, kConfig + 0x1D0u)) * degrees);
    put_float(rt, 0x08CDE128u, static_cast<float>(byte(rt, kConfig + 0x1D1u)) * degrees);
    put_float(rt, 0x08CDE124u, static_cast<float>(byte(rt, kConfig + 0x1D2u)) * degrees);
    // Two gears' ratio: 900 / (60 * byte * 8192), or the tiny constant when the byte is 0.
    const u32 teeth_5 = byte(rt, kConfig + 0x1D5u);
    put_float(rt, 0x08CDE104u, teeth_5 == 0u
                                   ? f32(0x39000000u)
                                   : f32(0x44610000u) / (static_cast<float>(teeth_5 * 60u) * f32(0x46000000u)));
    const u32 teeth_6 = byte(rt, kConfig + 0x1D6u);
    put_float(rt, 0x08CDE100u, teeth_6 == 0u
                                   ? f32(0x39000000u)
                                   : f32(0x44610000u) / (static_cast<float>(teeth_6 * 60u) * f32(0x46000000u)));

    put_float(rt, 0x08CF2F94u, static_cast<float>(byte(rt, kConfig + 0x1DDu)) * f32(0x393702D3u));
    rt.memory().store8(0x08CF2F98u, static_cast<std::uint8_t>(byte(rt, kConfig + 0x1DCu)));
    call(rt, ctx, 0x08960A48u, {0x08CF2FDCu, byte(rt, kConfig + 0x0Eu), byte(rt, kConfig + 0x0Fu)});
    call(rt, ctx, 0x08960A48u, {0x08CF2FCCu, byte(rt, kConfig + 0x10u), byte(rt, kConfig + 0x11u)});
    call(rt, ctx, 0x08960A48u, {0x08CF2FBCu, byte(rt, kConfig + 0x12u), byte(rt, kConfig + 0x13u)});
    call(rt, ctx, 0x08960A48u, {0x08CF2FACu, byte(rt, kConfig + 0x1E0u), byte(rt, kConfig + 0x1E1u)});
    tail_call(ctx, 0x08960A48u, {0x08CF2F9Cu, byte(rt, kConfig + 0x1E4u), byte(rt, kConfig + 0x1E5u)});
}

// A parameter field of the 24-byte block: a '-' in the field's head negates the entry, and the two bytes after it are the
// column and row of the float table (entry 4 * (4 * first + second)).
float table_entry(Runtime &rt, u32 table, u32 field) {
    const u32 first = byte(rt, field + 1u);
    const u32 second = byte(rt, field + 2u);
    const float value = float_at(rt, table + 4u * (4u * first + second));
    return byte(rt, field) == 0x2Du ? -value : value;
}

// The shared clamp-and-convert step: the value clamped to [-1, 1] through 0x08B70F28 (a float -> a double pair in v0:v1),
// then 0x08B666E8 and 0x08B71EC8 on the pair. A value at the top of the range skips the first call, which is given the
// constant pair 0 / 0x3FF00000 instead. $f0 is the chain's own (it is read after it, before the next call).
DoublePair unit_pair(Runtime &rt, AllegrexContext &ctx, float value, float &f0) {
    DoublePair pair{0u, 0x3FF00000u};
    if (value < -1.0f) {
        f0 = -1.0f;
        const GuestResult first = call_f(rt, ctx, 0x08B70F28u, {0u, 0x3FF00000u}, {-1.0f}, f0);
        pair = {first.v0, first.v1};
    } else if (value < 1.0f) {
        f0 = 1.0f;
        const GuestResult first = call_f(rt, ctx, 0x08B70F28u, {0u, 0x3FF00000u}, {value}, f0);
        pair = {first.v0, first.v1};
    } else {
        f0 = 1.0f;
    }
    const GuestResult second = call_f(rt, ctx, 0x08B666E8u, {pair.low, pair.high}, {}, f0);
    const GuestResult third = call_f(rt, ctx, 0x08B71EC8u, {second.v0, second.v1}, {}, f0);
    return {third.v0, third.v1};
}

// 0x08A517B4 (a0 = output, a1 = float table, a2 = parameter index): out[0..2] = the three components named by the block's
// three index bytes, out[3] = 1.0. The block at 0x08C8E910 + 24 * a2 holds three byte-pairs into the table (a '-' negates),
// a scale, and two angles; the components come out of a clamp/inverse/atan2 chain (0x08B66FBC) with a +/-pi wrap.
void func_08A517B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    const u32 field = 0x08C8E910u + ctx.gpr[6] * 24u;
    GuestFrame frame(ctx, 0x30u);
    float f0 = f32(0xBF800000u);  // -1.0: the first value the original writes into $f0

    // The first angle, clamped and converted to a unit pair, then through 0x08B662C4 (kept for the last component).
    (void)unit_pair(rt, ctx, table_entry(rt, table, field + 3u), f0);
    const float kept = f0;  // the call's delay slot stores it before 0x08B662C4 runs
    float f2 = call_f(rt, ctx, 0x08B662C4u, {}, {f0}, f0).f0;
    if (f2 < -1.0f) {
        f2 = -1.0f;
    } else if (!(f2 < 1.0f)) {
        f2 = 1.0f;
    }

    float angle = 0.0f;  // $f20 at the end: what the first component gets
    float polar = 0.0f;  // $f22: 0x08B66FBC's result
    if (f32(0x358637BDu) < std::fabs(f2)) {
        const float inverse = 1.0f / f2;
        const float first = table_entry(rt, table, field + 6u) * inverse;
        const float second = table_entry(rt, table, field + 9u) * inverse;
        polar = call_f(rt, ctx, 0x08B66FBCu, {}, {first, second}, f0).f0;
        const float third = table_entry(rt, table, field + 0x0Cu) * inverse;
        const float fourth = table_entry(rt, table, field + 0x0Fu) * inverse;
        (void)unit_pair(rt, ctx, third, f0);
        angle = f0;
        if (fourth < 0.0f) {
            // A negative angle turns a half turn before the wrap below.
            const GuestResult half = call_f(rt, ctx, 0x08B70F28u, {0u, 0x3FF00000u}, {angle}, f0);
            const GuestResult shifted = call_f(rt, ctx, 0x08B712B0u,
                                               {0x54442D18u, 0x400921FBu, half.v0, half.v1}, {}, f0);
            (void)call_f(rt, ctx, 0x08B71EC8u, {shifted.v0, shifted.v1}, {}, f0);
            angle = f0;
        }
        // Wrap into [-pi, pi]: a positive difference from pi gets one 2*pi taken off.
        const GuestResult pair = call_f(rt, ctx, 0x08B70F28u, {0u, 0x3FF00000u}, {angle}, f0);
        const GuestResult over_pi = call_f(rt, ctx, 0x08B71A90u,
                                           {pair.v0, pair.v1, 0x54442D18u, 0x400921FBu}, {}, f0);
        if (static_cast<s32>(over_pi.v0) > 0) {
            const GuestResult wrapped = call_f(rt, ctx, 0x08B712B0u,
                                               {pair.v0, pair.v1, 0x54442D18u, 0x401921FBu}, {}, f0);
            (void)call_f(rt, ctx, 0x08B71EC8u, {wrapped.v0, wrapped.v1}, {}, f0);
            angle = f0;
        }
    } else {
        // The near-zero path leaves $f20 at 0 and takes both angles straight from the block.
        const float first = table_entry(rt, table, field + 0x12u);
        const float second = table_entry(rt, table, field + 0x15u);
        angle = 0.0f;
        polar = call_f(rt, ctx, 0x08B66FBCu, {}, {first, second}, f0).f0;
    }

    put_float(rt, out + 0x0Cu, f32(0x3F800000u));
    put(rt, out + 0x00u, 0u);
    put(rt, out + 0x04u, 0u);
    put(rt, out + 0x08u, 0u);
    put_float(rt, out + 4u * byte(rt, field + 0u), angle);
    put_float(rt, out + 4u * byte(rt, field + 1u), kept);
    put_float(rt, out + 4u * byte(rt, field + 2u), polar);
    ctx.gpr[2] = out;
}

// A `lw v0, slot(vtable); jalr v0` call: v0 starts as the target (a callee that never writes it answers its own address),
// and $f0 flows in and out as the original's does.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float &f0) {
    ctx.fpr[0] = f0;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    f0 = result.f0;
    return result;
}

// The shared count's release, which the original inlines: the counter at +4 counted down, and at 1 slot 8 of the object's
// table is called, then the counter at +8 the same way and at 1 slot 0xC (the deleting destructor). The PSP's ll/sc loop
// only re-reads on contention, so one read and one store stand for it here.
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

void release_object(Runtime &rt, AllegrexContext &ctx, u32 object, float &f0) {
    if (object == 0u) return;
    if (decrement(rt, object + 4u) != 1u) return;
    (void)call_virtual(rt, ctx, word(rt, word(rt, object) + 8u), {object}, f0);
    if (decrement(rt, object + 8u) != 1u) return;
    (void)call_virtual(rt, ctx, word(rt, word(rt, object) + 0x0Cu), {object}, f0);
}

// A pair of stack slots: 0x08B8FE44 takes both and the flag byte, then the first is freed when it is still there.
void cleanup_pair(Runtime &rt, AllegrexContext &ctx, u32 slots, u32 flag_slot) {
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B8FE44u, {word(rt, slots), word(rt, slots + 4u), flag_slot});
    const u32 first = word(rt, slots);
    if (first != 0u) ctx.gpr[2] = call_guest(rt, ctx, 0x08B35254u, {first});
}

// 0x088813A8 (a0 = a context object, a1 = the object it drives): when the driven object's flag bit 1 is set it is cleared
// (after two 0x0886XXXX checks), then the first virtual of a1 and 0x0886B0F8 give a scale, a 0x30-byte callback block is
// filled on the stack (scaled factor at +0x48, sub-block pointers), the driver's virtual at slot 8 consumes it, and every
// counted object the block held is released.

// The copy-on-write string release the original inlines everywhere: unless the buffer is the shared empty one at
// 0x08D74FD0, the count at -4 is counted down and the block at -0xC freed when it reaches 0.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag_slot) {
    const u32 block = data - 0x0Cu;
    if (block == 0x08D74FD0u) return;
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(ctx.gpr[2]) > 0) return;
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B8542Cu, {block, flag_slot});
}

// One of 0x08A4BCF0's four case bodies: build a string from the literal, copy it over the collected string at `target`,
// then drop the temporaries (the copy at temp + 4 and the literal's buffer at temp).
void emit_case(Runtime &rt, AllegrexContext &ctx, u32 target, u32 literal, u32 build_flag, u32 temp, u32 release_flag) {
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B85EB8u, {temp, literal, build_flag});
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A6D2D4u, {temp + 4u, temp});
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {target, word(rt, temp + 4u)});
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {temp + 4u});
    release_string(rt, ctx, word(rt, temp), release_flag);
}

// 0x08A4BCF0 (a0 = an object, a1 = count, a2 = an array of 0x40-byte entries): asks the object for a list (its virtual at
// slot 0xC fills a stack slot), allocates 0x40 bytes per item, and for every item appends the 0x08CAF034 header, the case
// text selected by the item's first word, its +8 and +4 fields, and pushes the result into the vector at holder + 0x14.
void func_08A4BCF0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    put(rt, frame.at(0x58u), ctx.gpr[4]);
    if (static_cast<s32>(ctx.gpr[5]) <= 0) return;
    float f0 = ctx.fpr[0];

    const u32 first = word(rt, ctx.gpr[6]);
    if (first == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CAED38u});
    (void)call_virtual(rt, ctx, word(rt, word(rt, first) + 0x0Cu), {frame.at(0x40u), first}, f0);

    const s32 total = static_cast<s32>(call(rt, ctx, 0x08B0F82Cu, {word(rt, frame.at(0x40u))}));
    put(rt, frame.at(0x54u), static_cast<u32>(total));
    if (total <= 0) {
        release_string(rt, ctx, word(rt, frame.at(0x40u)), frame.at(0x00u));
        return;
    }

    const u32 allocated = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(total) << 6});
    put(rt, frame.at(0x50u), allocated);
    (void)call(rt, ctx, 0x08B0F838u, {word(rt, frame.at(0x40u)), allocated, static_cast<u32>(total)});
    (void)call(rt, ctx, 0x08A98A70u, {frame.at(0x44u)});

    u32 entry = word(rt, frame.at(0x50u));
    for (s32 index = 0; index != total; ++index, entry += 0x40u) {
        (void)call(rt, ctx, 0x08A6BA44u, {frame.at(0x48u)});
        const u32 stream = call(rt, ctx, 0x08A6BBE8u, {frame.at(0x48u), 0x08CAF034u});
        (void)call(rt, ctx, 0x08B85EB8u, {frame.at(0x38u), entry + 0x0Cu, frame.at(0x0Au)});
        (void)call(rt, ctx, 0x08A6D2D4u, {frame.at(0x3Cu), frame.at(0x38u)});
        if (stream != frame.at(0x3Cu)) {
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {stream, word(rt, frame.at(0x3Cu))});
        }
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x3Cu)});
        release_string(rt, ctx, word(rt, frame.at(0x38u)), frame.at(0x05u));
        (void)call(rt, ctx, 0x08A6D2D4u, {frame.at(0x4Cu), 0x08CFF348u});
        switch (word(rt, entry)) {
        case 2u: emit_case(rt, ctx, frame.at(0x4Cu), 0x08CAF044u, frame.at(0x08u), frame.at(0x28u), frame.at(0x03u)); break;
        case 3u: emit_case(rt, ctx, frame.at(0x4Cu), 0x08CAF050u, frame.at(0x07u), frame.at(0x20u), frame.at(0x02u)); break;
        case 1u: emit_case(rt, ctx, frame.at(0x4Cu), 0x08CAF03Cu, frame.at(0x09u), frame.at(0x30u), frame.at(0x04u)); break;
        default: emit_case(rt, ctx, frame.at(0x4Cu), 0x08CAF05Cu, frame.at(0x06u), frame.at(0x18u), frame.at(0x01u)); break;
        }

        const GuestResult header = call_guest(rt, ctx, 0x08A6BBE8u, {frame.at(0x48u), 0x08CAEFE0u}, {});
        ctx.gpr[2] = header.v0;
        if (header.v0 != frame.at(0x4Cu)) {
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {header.v0, word(rt, frame.at(0x4Cu))});
        }

        const GuestResult offset_text = call_guest(rt, ctx, 0x08A6BBE8u, {frame.at(0x48u), 0x08CAF004u}, {});
        ctx.gpr[2] = offset_text.v0;
        const GuestResult offset_string = call_guest(rt, ctx, 0x08A83160u,
                                                     {frame.at(0x14u), offset_text.a1, word(rt, entry + 8u), 0u}, {});
        ctx.gpr[2] = offset_string.v0;
        if (offset_text.v0 != frame.at(0x14u)) {
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {offset_text.v0, word(rt, frame.at(0x14u))});
        }
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});

        const GuestResult count_text = call_guest(rt, ctx, 0x08A6BBE8u, {frame.at(0x48u), 0x08CAEFF4u}, {});
        ctx.gpr[2] = count_text.v0;
        const GuestResult count_string = call_guest(rt, ctx, 0x08A83160u,
                                                    {frame.at(0x10u), count_text.a1, word(rt, entry + 4u), 0u}, {});
        ctx.gpr[2] = count_string.v0;
        if (count_text.v0 != frame.at(0x10u)) {
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {count_text.v0, word(rt, frame.at(0x10u))});
        }
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});

        // The collected string into the holder's vector (end at +0x14 + 4, capacity at +0x14 + 8).
        const u32 holder = word(rt, frame.at(0x44u));
        if (holder == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CAF064u});
        const u32 slot = holder + 0x14u;
        (void)call(rt, ctx, 0x08A76ABCu, {frame.at(0x0Cu), frame.at(0x48u)});
        const u32 end = word(rt, slot + 4u);
        if (end == word(rt, slot + 8u)) {
            (void)call(rt, ctx, 0x08B8A03Cu, {slot, word(rt, holder + 0x18u), frame.at(0x0Cu)});
        } else if (end == 0u) {
            put(rt, slot + 4u, 4u);
        } else {
            (void)call(rt, ctx, 0x08A76ABCu, {end, frame.at(0x0Cu)});
            put(rt, slot + 4u, word(rt, slot + 4u) + 4u);
        }
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x0Cu)});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x4Cu)});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x48u)});
    }

    const u32 block = word(rt, frame.at(0x50u));
    if (block != 0u) (void)call(rt, ctx, 0x08B61FC0u, {block});
    const u32 stored = word(rt, frame.at(0x58u));
    if (stored != frame.at(0x44u)) {
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {stored, word(rt, frame.at(0x44u))});
    }
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x44u)});
    release_string(rt, ctx, word(rt, frame.at(0x40u)), frame.at(0x00u));
}

// 0x08820DF8 (a0 = a record): a debug dump. It builds a string at sp + 0x28, then dispatches on the record's first word:
// 2 and 3 print the text behind one of its members, 4 and 5 format its +4 word (a number and a flag), and 0x20 prints the
// sub-record's table index (its own 15-way switch), its +8/+0xC fields, optional +0x10/+0x14 data and its +4 word.
void func_08820DF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    if (call(rt, ctx, 0x08820B14u, {self}) == 0u) return;
    if (call(rt, ctx, 0x08820AC0u) == 0u) return;
    (void)call(rt, ctx, 0x08A98C1Cu, {frame.at(0x28u), 8u});

    const u32 kind = word(rt, self);
    if (kind < 0x21u) {
        switch (kind) {
        case 2u: {
            const u32 target = word(rt, word(rt, frame.at(0x28u)) + 0x14u);
            (void)call(rt, ctx, 0x08A85B1Cu, {frame.at(0x24u), word(rt, word(rt, self + 0x14u))});
            if (target != frame.at(0x24u)) {
                ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0x24u))});
            }
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x24u)});
            (void)call(rt, ctx, 0x08820D1Cu, {0x08C99418u, frame.at(0x28u)});
            break;
        }
        case 3u: {
            const u32 target = word(rt, word(rt, frame.at(0x28u)) + 0x14u);
            (void)call(rt, ctx, 0x08A2DCE0u, {frame.at(0x20u), word(rt, self + 0x14u)});
            if (target != frame.at(0x20u)) {
                ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0x20u))});
            }
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
            (void)call(rt, ctx, 0x08820D1Cu, {0x08C9942Cu, frame.at(0x28u)});
            break;
        }
        case 4u: {
            const u32 target = word(rt, word(rt, frame.at(0x28u)) + 0x14u);
            (void)call(rt, ctx, 0x08B85EB8u, {frame.at(0x10u), word(rt, self + 0x04u), frame.at(0x04u)});
            (void)call(rt, ctx, 0x08A6D2D4u, {frame.at(0x14u), frame.at(0x10u)});
            if (target != frame.at(0x14u)) {
                ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0x14u))});
            }
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
            release_string(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0x01u));
            (void)call(rt, ctx, 0x08820D1Cu, {0x08C99558u, frame.at(0x28u)});
            break;
        }
        case 5u: {
            const u32 target = word(rt, word(rt, frame.at(0x28u)) + 0x14u);
            (void)call(rt, ctx, 0x08B85EB8u, {frame.at(0x08u), word(rt, self + 0x04u), frame.at(0x03u)});
            (void)call(rt, ctx, 0x08A6D2D4u, {frame.at(0x0Cu), frame.at(0x08u)});
            if (target != frame.at(0x0Cu)) {
                ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0x0Cu))});
            }
            ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x0Cu)});
            release_string(rt, ctx, word(rt, frame.at(0x08u)), frame.at(0x00u));
            (void)call(rt, ctx, 0x08820D1Cu, {0x08C99564u, frame.at(0x28u)});
            break;
        }
        case 0x20u: {
            const u32 sub = word(rt, self + 0x14u);
            put(rt, frame.at(0x2Cu), 0x08D74FD0u + 0x0Cu);
            u32 text = 0u;
            u32 length = 0u;
            bool known = true;
            switch (word(rt, sub)) {
            case 1u: text = 0x08C9943Cu; length = 0x14u; break;
            case 2u: text = 0x08C99454u; length = 0x16u; break;
            case 3u: text = 0x08C9946Cu; length = 0x14u; break;
            case 4u: text = 0x08C99484u; length = 0x13u; break;
            case 5u: text = 0x08C99498u; length = 0x15u; break;
            case 6u: text = 0x08C994B0u; length = 0x15u; break;
            case 7u: text = 0x08C994C8u; length = 0x1Au; break;
            case 8u: text = 0x08C994E4u; length = 0x16u; break;
            case 10u: text = 0x08C994FCu; length = 0x12u; break;
            case 11u: text = 0x08C99510u; length = 0x13u; break;
            case 13u: text = 0x08C99524u; length = 0x1Au; break;
            case 14u: text = 0x08C99540u; length = 0x14u; break;
            default: known = false; break;
            }
            if (known) {
                const GuestResult copied = call_guest(rt, ctx, 0x08B8A4C0u, {frame.at(0x2Cu), text, length}, {});
                const u32 record = word(rt, frame.at(0x28u));
                const u32 target = word(rt, record + 0x14u);
                // The 0x08A5DEE8 argument register a1 is the one 0x08B8A4C0 left behind.
                const GuestResult filled = call_guest(rt, ctx, 0x08A5DEE8u,
                                                      {frame.at(0x1Cu), copied.a1, word(rt, sub + 8u),
                                                       word(rt, sub + 0x0Cu)}, {});
                ctx.gpr[2] = filled.v0;
                if (target != frame.at(0x1Cu)) {
                    ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0x1Cu))});
                }
                ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
                const s32 count = static_cast<s32>(word(rt, sub + 0x10u));
                if (count > 0) {
                    const u32 data = call(rt, ctx, 0x08B2B5E0u, {static_cast<u32>(count)});
                    (void)call(rt, ctx, 0x08B79A88u, {data, word(rt, sub + 0x14u), static_cast<u32>(count)});
                    (void)call(rt, ctx, 0x08A44D9Cu, {frame.at(0x30u), data, static_cast<u32>(count), 1u});
                    const u32 record2 = word(rt, frame.at(0x28u));
                    const u32 dest = word(rt, record2 + 0x14u) + 4u;
                    if (dest != frame.at(0x30u)) {
                        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {dest, word(rt, frame.at(0x30u))});
                    }
                    ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x30u)});
                }
                const u32 record3 = word(rt, frame.at(0x28u));
                const u32 tail = word(rt, record3 + 0x14u) + 8u;
                (void)call(rt, ctx, 0x08A85B1Cu, {frame.at(0x18u), word(rt, sub + 0x04u)});
                if (tail != frame.at(0x18u)) {
                    ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BAD8u, {tail, word(rt, frame.at(0x18u))});
                }
                ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
                (void)call(rt, ctx, 0x08820D1Cu, {word(rt, frame.at(0x2Cu)), frame.at(0x28u)});
                release_string(rt, ctx, word(rt, frame.at(0x2Cu)), frame.at(0x02u));
            }
            break;
        }
        default: break;
        }
    }
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0x28u)});
}

} // namespace
} // namespace new_batch_main_48
} // namespace gt::game

#define MAIN48(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_48::name, gt::ReturnKind::kind)
MAIN48(0x08951F24u, func_08951F24, Word);
MAIN48(0x08A517B4u, func_08A517B4, Word);
MAIN48(0x08A4BCF0u, func_08A4BCF0, Word);
MAIN48(0x08820DF8u, func_08820DF8, Word);

// ===== merged from draft batch 51 (mergedrafts.sh) =====
// New batch (main session 51): functions the extra seeds made emittable, written as structured C from
// `tools.disasm`. Every body keeps the original's call order, its delay slots (a value a delay slot sets is
// set before the call), the argument registers each callee gets, and the register v0 ends in on every exit
// path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_51 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original's `jal` sets them (a0-a3, t0-t3 in order);
// v0 / v1 / f0 afterwards are the callee's, as after the call.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The callee-saved registers a function keeps live, given back when it returns (its epilogue reloads them).
class SavedRegs {
public:
    SavedRegs(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0) {
        for (const unsigned reg : registers) {
            entry_[count_].reg = reg;
            entry_[count_].value = reg < 32u ? ctx.gpr[reg] : std::bit_cast<u32>(ctx.fpr[reg - 32u]);
            ++count_;
        }
    }
    ~SavedRegs() {
        for (unsigned i = count_; i > 0u; --i) {
            if (entry_[i - 1u].reg < 32u) ctx_.gpr[entry_[i - 1u].reg] = entry_[i - 1u].value;
            else ctx_.fpr[entry_[i - 1u].reg - 32u] = std::bit_cast<float>(entry_[i - 1u].value);
        }
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    struct Entry {
        unsigned reg;
        u32 value;  // float registers keep their bits
    };
    AllegrexContext &ctx_;
    Entry entry_[24]{};
    unsigned count_;
};

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call with float arguments ($f12, $f13, ...) and/or a float result; $f0 / v0 afterwards are the
// callee's.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
float slot(Runtime &rt, const GuestFrame &frame, u32 offset) { return float_at(rt, frame.at(offset)); }
void put_slot(Runtime &rt, const GuestFrame &frame, u32 offset, float value) { put_float(rt, frame.at(offset), value); }

// 0x08B73410 (a0 = byte stream, a1 = its end, a2 = state, a3 = out object): a byte-code interpreter. Each
// round reads one opcode byte; 0x40..0x7F add (opcode & 0x3F) * word(out+0x9B8) to the accumulator at
// out+0x9AC, 0x80..0xBF store a decoded value in entry[opcode & 0x3F], 0xC0..0xFF clear entry[opcode & 0x3F],
// and 0x00..0x2F is a jump table of 48 entries. The loop ends when the read position reaches `end` or the
// accumulator stops being below word(state+0x4D0); v0 is then 0, or the unknown-opcode handler's result.
// a3+0x998 is cleared on entry. An entry is {value at +0, type at +4} (eight bytes); `out` doubles as the
// accumulator/state block (0x9A0..0x9C0) and as the saved copy case 0x0A pushes onto the stack.

// 0x088046AC (a0 = 1 builds the table, a0 = 0 destroys it, a1 = 0xFFFF is the mode word): 21 registrations of
// one script class. A build round registers `object + 0x18` with its name (0x08B1D5B0, or 0x08B1D4DC with 2
// for one row), then has 0x08B1DDEC bind it to `object` with the common 0x08D68A94 and a second name; the last
// row is a tail call. The destroy path releases the 21 objects at 0x08CE1450 + 0x28 * i in ascending order and
// tail-calls the last. Any other (a0, a1) returns 0xFFFF.
namespace batch_51_table {
struct Row {
    u32 object;  // the second object; the registered one is object + 0x18
    u32 name;
    u32 second_name;
    bool add_two;  // the first call is 0x08B1D4DC(object + 0x18, 2)
};
constexpr u32 kObjects = 0x08CE1450u;
constexpr u32 kObjectStride = 0x28u;
constexpr u32 kRowCount = 21u;
constexpr Row kRows[kRowCount] = {
    {0x08CE1770u, 0x08C97760u, 0x08C97768u, false},
    {0x08CE1748u, 0x08C97760u, 0x08C97774u, false},
    {0x08CE1720u, 0x08C97784u, 0x08C97788u, false},
    {0x08CE16F8u, 0x08C977A0u, 0x08C977ACu, false},
    {0x08CE16D0u, 0x08C977A0u, 0x08C977C0u, false},
    {0x08CE16A8u, 0x08C977A0u, 0x08C977D4u, false},
    {0x08CE1680u, 0x08C977E8u, 0x08C977F4u, false},
    {0x08CE1658u, 0x08C977E8u, 0x08C9780Cu, false},
    {0x08CE1630u, 0x08C977E8u, 0x08C97824u, false},
    {0x08CE1608u, 0x08C9783Cu, 0x08C97860u, false},
    {0x08CE15E0u, 0x08C9786Cu, 0x08C97870u, false},
    {0x08CE15B8u, 0x08C9786Cu, 0x08C97880u, false},
    {0x08CE1590u, 0x00000002u, 0x08C97890u, true},
    {0x08CE1568u, 0x08C978A0u, 0x08C978A4u, false},
    {0x08CE1540u, 0x08C978B8u, 0x08C978C0u, false},
    {0x08CE1518u, 0x08C9786Cu, 0x08C978D0u, false},
    {0x08CE14F0u, 0x08C978E0u, 0x08C978E4u, false},
    {0x08CE14C8u, 0x08C978F4u, 0x08C978FCu, false},
    {0x08CE14A0u, 0x08C97910u, 0x08C97918u, false},
    {0x08CE1478u, 0x08C97928u, 0x08C97930u, false},
    {0x08CE1450u, 0x08C9793Cu, 0x08C97958u, false},
};
} // namespace batch_51_table


// 0x08AA9D84 (a0 = object): eleven table registrations of one script class. Each round builds a string in a
// stack slot from the word at a global (0x08B85EB8), asks the map at object + 8 for that key's value slot
// (0x08C338D4), allocates an eight-byte node (0x08B62344: vtable at +0, zero at +4), stores the node into the
// slot, then drops the string (0x08B60804 / 0x08B8542C; the shared empty representation 0x08D74FD0 is left
// alone). The rows are the original's (slot, global, vtable, string byte, free byte), in call order.
namespace batch_51_registrations {
struct Row {
    u32 slot;       // stack offset of the four-byte slot the string handle goes in
    u32 global;     // the word loaded as the string's source
    u32 vtable;     // first word of the new node
    u32 string_byte;  // stack byte 0x08B85EB8 gets as its third argument
    u32 free_byte;    // stack byte 0x08B8542C gets as its second argument
};
constexpr Row kRows[] = {
    {0x40u, 0x08CDF804u, 0x08CD53A8u, 0x15u, 0x0Au},
    {0x3Cu, 0x08CDF7FCu, 0x08CD53E8u, 0x14u, 0x09u},
    {0x38u, 0x08CDF7F8u, 0x08CD5408u, 0x13u, 0x08u},
    {0x34u, 0x08CDF7F4u, 0x08CD5428u, 0x12u, 0x07u},
    {0x30u, 0x08CDF7F0u, 0x08CD5448u, 0x11u, 0x06u},
    {0x2Cu, 0x08CDF7DCu, 0x08CD54E8u, 0x10u, 0x05u},
    {0x28u, 0x08CDF7D4u, 0x08CD5528u, 0x0Fu, 0x04u},
    {0x24u, 0x08CDF7D0u, 0x08CD5548u, 0x0Eu, 0x03u},
    {0x20u, 0x08CDF7CCu, 0x08CD5568u, 0x0Du, 0x02u},
    {0x1Cu, 0x08CDF7C8u, 0x08CD55C8u, 0x0Cu, 0x01u},
    {0x18u, 0x08CDF7C4u, 0x08CD55A8u, 0x0Bu, 0x00u},
};
constexpr u32 kEmptyString = 0x08D74FD0u;
} // namespace batch_51_registrations


// 0x088AE77C (a0 = object): advances one object's motion state. It builds a rotation basis at sp+0x5C, the
// per-index record's transform at sp+0x30 (0x088AB868), a scaled vector (0x08B4A560), a direction at sp+0x28
// (0x088AD4C4), a second at sp+0x40 (0x088ACA78) and a third at sp+0x38 (0x08B4AD90), combines them
// (0x088AD340), marks and seeds the per-index record at +0x90..+0x98, scales and clamps the accumulator at +0x44,
// builds a matrix at sp+0xD0, applies four rotations to it, multiplies it twice into sp+0xBC and writes the
// resulting axis at +0x40C..+0x414 and +0x418; then, when the pointer at +0x3FC is set, it turns yaw/pitch/roll
// into a matrix at sp+0xBC and writes the position at +0x400..+0x408. f0 returns the square root of 0x08B4A708's
// measurement. The scratch floats live in the frame at the offsets the original uses.

} // namespace
} // namespace new_batch_main_51
} // namespace gt::game
#define MAIN51(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_51::name, gt::ReturnKind::kind)

// ===== merged from draft batch 52 (mergedrafts.sh) =====
// Main-session batch 52: ten large functions (340-350 instructions each) written by hand as structured C from
// `tools.disasm`. Draft only: no gate has verified them yet. Every literal below is read from its own function's
// disassembly; nothing here comes from the recompiler.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_52 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal` (a callee that never writes v0
// leaves it what it was called with, and call_guest does the same).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-$f19 and a float result in $f0; v0, v1 and f0 land in the context as after
// the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// s0 is callee-saved: the original keeps `this` in it and restores the caller's value.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};

// The empty-object check 0x08A5BB7C (gt::core::null_object_check) the game's release build calls with a class name
// before dereferencing a smart pointer; it is called only when the pointer is null.
void require_object(Runtime &rt, AllegrexContext &ctx, u32 object, u32 name) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {name});
}

// 0x089645C4 (a0 = holder): registers the handler groups on the object at *a0 (0x08B86FB0 / 0x08BE6098 / 0x08BE6154
// with a group name and the handler code), then, once, builds the 75-entry handler table at 0x08CF3908 (its lazy-build
// byte is 0x08CF3900 and the builder is 0x08B6441C) and registers every non-null entry; two more single registrations
// and a temporary object follow. v0 is the last call's.

// A holder assignment: the result takes the scratch holder's object (skipping self-assignment), then the scratch holder
// is destroyed. The game's `hand_back` idiom (src/game/adhoc/value.cpp).
void hand_back(Runtime &rt, AllegrexContext &ctx, u32 result, u32 scratch) {
    if (result != scratch) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, scratch)});
    call(rt, ctx, 0x08A5B9ECu, {scratch});
}

// The colour conversion the original applies to each component: below zero gives 0, up to one scales by 255 (truncated
// toward zero), above one clamps at 255. NaN takes the scaling path, as `c.lt.s` against 0 and 1 both answer false.
u32 component_byte(AllegrexContext &ctx, float value) {
    if (value < 0.0f) return ctx.fpu_float_to_word(0.0f, 1u);
    if (!(1.0f < value)) return ctx.fpu_float_to_word(psp_mul(value, 255.0f), 1u);
    return ctx.fpu_float_to_word(255.0f, 1u);
}

// The reference-counted release of a std::string's representation (value.cpp's string_release).
void string_release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 representation = chars - 0xCu;
    if (representation == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {representation, allocator});
}

// 0x089FA8B4 (a0 = out holder, a1 = source): *out = nil, then out gets a new Adhoc array of four entries.
// A one-element source gives the four colour components of its single value; otherwise each entry i is an array of the
// four components of value i, or (component flag +0x10 negative) a one-element array holding value i as a string.

// 0x08AF3300 (a0 = object, a1 = transform object with a vtable, a2 = point count, a3 = points (3 floats each),
// t0 = extra): builds the object's projection from the transform's two virtual slots, then runs four passes. Each pass
// transforms every point, tracks the x/y span in two min/max pairs and interpolates the texture coordinates of the two
// extreme corners; the last pass leaves the result through 0x08B509EC into object + 0x60. The two short spin loops at
// 0x342C only leave v0 = -1.

// 0x08850C74 (a0 = out holder, a1 = argument object, a2 = level, a3 = providers): builds an Adhoc array of eight
// entries for a graph. Level >= 2..5 pull four float parameters from virtual slot +0x54 of the provider objects at
// a3 + 0, +4, +8, +0xC, +0x10 (defaults 1000, 100, 1, 1; the last two are inverted when non-zero); the first
// provider's slot +0x3C says whether the entry count is stored. 0x088547C4/0x08854678 give the sample set and
// 0x088A5AF4 fills it at sp + 0x28; two 0x0804-byte buffers (0x08B2B5E0) are filled with a ratio and a scaled value
// per sample and wrapped by 0x08A44D9C into array entries 0 and 1; entries 2..7 are float objects (0x08A87EEC).

// 0x088F7D54 (a0 = particle, a1 = emitter, f12 = step): advances a particle. The life at +0x30 grows by the step, the
// decay at 0x34 (a0 + 0x38) is scaled by 1.027 and the growth rate at 0x38 is integrated through the VFPU's exp2
// (1.4426950 = log2 e). The spawn ring at +0x74 (20-byte entries, the signed halfword at +0x10 a 1/4096 position)
// advances its index at +0xFC by one per entry up to the count at +0xFD; the flag word at +0x100 selects the paths
// (bit 0x800 one update, 0x400 the surface normal, 0x200 a bounce, bit 8 cleared when the life is above the position).

// Copies the four floats of one frame slot block to another (the original's lwc1/swc1 runs).
void copy_quad(Runtime &rt, u32 from, u32 to) {
    for (u32 i = 0u; i < 4u; ++i) put_float(rt, to + 4u * i, float_at(rt, from + 4u * i));
}

// 0x088CAC4C (a0 = curve, a1 = row, a2 = column, f12 = start): writes 21 samples of a spline into the mesh at
// curve + 0xAB0. The provider at a0 + 0xC picks one of three modes for each of two parameter ranges (virtual slot
// +0x18 asked for 9/2/6 and 8/1/6); 0x088CA2BC turns a mode and the current 0x30/0x34 pair into the next pair and
// writes two 4-vectors (0x70/0x90, 0x80, 0x60). Each of the two stages then walks the direction with 0x08B4A6A0,
// adds the start vector (0x08B4A890) and consumes the pair (0x088C969C), writing one 3-float vector per sample.

// 0x08870A38 (a0 = settings object, a2 = text line; a1 is unused): dispatches on the four-character key 0x08AC2690
// reads from the line. Every case splits the line into tokens (0x08AC2730(out, line, index)) and reads a float
// (0x08AC28E8), a string (0x08AC2900) or a presence flag (0x08AC2894); 0x08AC26DC after each token is a no-op.
//   POSX/POSY/POSZ: float into +0x9C/+0xA8/+0xB4, flag into +0x98/+0xA4/+0xB0, the name through 0x08B35F60 into
//                   0x08B945C4(object + 0xA0/+0xAC/+0xB8); without a name the object's fallback runs.
//   DIRE / DIRY:    three floats to 0x0887051C or, when the direction token is present/non-empty, one float to +0x84.
//   PLCK:           a presence flag, two vec4 strings (0x0886C92C, the second scaled by pi/180) and a final flag, all to
//                   0x088708E8. Returns 1 for a known key, 0 otherwise.
void func_08870A38(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xC0u);
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[6];

    const u32 key = call(rt, ctx, 0x08AC2690u, {text});
    if (key == 0x504C434Bu) {
        // PLCK
        call(rt, ctx, 0x08AC2730u, {frame.at(0x10u), text, 0u});
        const u32 present = call(rt, ctx, 0x08AC2894u, {frame.at(0x10u)});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x10u)});
        if (present == 0u) {
            call(rt, ctx, 0x088708E8u, {self, 0u, 0u, 0u, 0u});
        } else {
            call(rt, ctx, 0x08AC2730u, {frame.at(0xCu), text, 1u});
            const u32 first = call(rt, ctx, 0x08AC2900u, {frame.at(0xCu)});
            call(rt, ctx, 0x08AC26DCu, {frame.at(0xCu)});
            if (first == 0u || rt.memory().load8(first) == 0u) {
                call(rt, ctx, 0x088708E8u, {self, first, 0u, 0u, 0u});
            } else {
                u32 points = 0u;
                call(rt, ctx, 0x08AC2730u, {frame.at(0x8u), text, 2u});
                const u32 second = call(rt, ctx, 0x08AC2900u, {frame.at(0x8u)});
                call(rt, ctx, 0x08AC26DCu, {frame.at(0x8u)});
                if (second != 0u && rt.memory().load8(second) != 0u) {
                    call(rt, ctx, 0x0886C92Cu, {frame.at(0x60u), second});
                    copy_quad(rt, frame.at(0x60u), frame.at(0x70u));
                    points = frame.at(0x70u);
                }
                u32 angle = 0u;
                call(rt, ctx, 0x08AC2730u, {frame.at(0x4u), text, 3u});
                const u32 third = call(rt, ctx, 0x08AC2900u, {frame.at(0x4u)});
                call(rt, ctx, 0x08AC26DCu, {frame.at(0x4u)});
                if (third != 0u && rt.memory().load8(third) != 0u) {
                    call(rt, ctx, 0x0886C92Cu, {frame.at(0x40u), third});
                    copy_quad(rt, frame.at(0x40u), frame.at(0x50u));
                    call_f(rt, ctx, 0x08B4A6A0u, {frame.at(0x50u)}, {std::bit_cast<float>(0x3C8EFA35u)});
                    copy_quad(rt, frame.at(0x50u), frame.at(0x80u));
                    angle = frame.at(0x80u);
                }
                call(rt, ctx, 0x08AC2730u, {frame.at(0x0u), text, 4u});
                const u32 fourth = call(rt, ctx, 0x08AC2894u, {frame.at(0x0u)});
                call(rt, ctx, 0x08AC26DCu, {frame.at(0x0u)});
                call(rt, ctx, 0x088708E8u, {self, first, fourth, points, angle});
            }
        }
    } else if (key == 0x44495245u) {
        // DIRE
        call(rt, ctx, 0x08AC2730u, {frame.at(0x24u), text, 0u});
        const float first = call_f(rt, ctx, 0x08AC28E8u, {frame.at(0x24u)}, {}).f0;
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x24u)});
        call(rt, ctx, 0x08AC2730u, {frame.at(0x20u), text, 1u});
        const float second = call_f(rt, ctx, 0x08AC28E8u, {frame.at(0x20u)}, {}).f0;
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x20u)});
        call(rt, ctx, 0x08AC2730u, {frame.at(0x1Cu), text, 2u});
        const float third = call_f(rt, ctx, 0x08AC28E8u, {frame.at(0x1Cu)}, {}).f0;
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x1Cu)});
        call_f(rt, ctx, 0x0887051Cu, {self}, {first, second, third});
    } else if (key == 0x44495259u) {
        // DIRY
        call(rt, ctx, 0x08AC2730u, {frame.at(0x3Cu), text, 0u});
        const u32 present = call(rt, ctx, 0x08AC2894u, {frame.at(0x3Cu)});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x3Cu)});
        call(rt, ctx, 0x08AC2730u, {frame.at(0x14u), text, 1u});
        const float value = call_f(rt, ctx, 0x08AC28E8u, {frame.at(0x14u)}, {}).f0;
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x14u)});
        if (present != 0u) put_float(rt, word(rt, self + 0xCu) + 0x84u, value);
        else call_f(rt, ctx, 0x0887051Cu, {self}, {0.0f, value, 0.0f});
    } else if (key == 0x504F5359u) {
        // POSY
        call(rt, ctx, 0x08AC2730u, {frame.at(0x34u), text, 0u});
        const float value = call_f(rt, ctx, 0x08AC28E8u, {frame.at(0x34u)}, {}).f0;
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x34u)});
        call(rt, ctx, 0x08AC2730u, {frame.at(0x30u), text, 1u});
        const u32 name = call(rt, ctx, 0x08AC2900u, {frame.at(0x30u)});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x30u)});
        if (name != 0u && rt.memory().load8(name) != 0u) {
            const u32 target = word(rt, self + 0xCu);
            rt.memory().store8(target + 0xA4u, 1u);
            put_float(rt, target + 0xA8u, value);
            const u32 built = call(rt, ctx, 0x08B35F60u, {name});
            call(rt, ctx, 0x08B945C4u, {target + 0xACu, name, built});
        } else {
            ctx.fpr[12] = value;  // the setter stores f12 (delay slot mov.s f12, f20)
            call(rt, ctx, 0x08870470u, {self});
        }
    } else if (key == 0x504F535Au) {
        // POSZ
        call(rt, ctx, 0x08AC2730u, {frame.at(0x2Cu), text, 0u});
        const float value = call_f(rt, ctx, 0x08AC28E8u, {frame.at(0x2Cu)}, {}).f0;
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x2Cu)});
        call(rt, ctx, 0x08AC2730u, {frame.at(0x28u), text, 1u});
        const u32 name = call(rt, ctx, 0x08AC2900u, {frame.at(0x28u)});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x28u)});
        if (name != 0u && rt.memory().load8(name) != 0u) {
            const u32 target = word(rt, self + 0xCu);
            rt.memory().store8(target + 0xB0u, 1u);
            put_float(rt, target + 0xB4u, value);
            const u32 built = call(rt, ctx, 0x08B35F60u, {name});
            call(rt, ctx, 0x08B945C4u, {target + 0xB8u, name, built});
        } else {
            ctx.fpr[12] = value;  // the setter stores f12 (delay slot mov.s f12, f20)
            call(rt, ctx, 0x0887047Cu, {self});
        }
    } else if (key == 0x504F5358u) {
        // POSX
        call(rt, ctx, 0x08AC2730u, {frame.at(0x3Cu), text, 0u});
        const float value = call_f(rt, ctx, 0x08AC28E8u, {frame.at(0x3Cu)}, {}).f0;
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x3Cu)});
        call(rt, ctx, 0x08AC2730u, {frame.at(0x38u), text, 1u});
        const u32 name = call(rt, ctx, 0x08AC2900u, {frame.at(0x38u)});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x38u)});
        if (name != 0u && rt.memory().load8(name) != 0u) {
            const u32 target = word(rt, self + 0xCu);
            rt.memory().store8(target + 0x98u, 1u);
            put_float(rt, target + 0x9Cu, value);
            const u32 built = call(rt, ctx, 0x08B35F60u, {name});
            call(rt, ctx, 0x08B945C4u, {target + 0xA0u, name, built});
        } else {
            ctx.fpr[12] = value;  // the setter stores f12 (delay slot mov.s f12, f20)
            call(rt, ctx, 0x08870464u, {self});
        }
    } else {
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace new_batch_main_52
} // namespace gt::game

#define MAIN52(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_52::name, gt::ReturnKind::kind)
MAIN52(0x08870A38u, func_08870A38, Word);

// ===== merged from draft batch 53 (mergedrafts.sh) =====
// New batch, main session 53. Structured C written from tools.disasm.
// Drafts only: nothing here has been through the differential gate yet. The four audits
// (frame_audit, literal_check, sp_loads, arg_reads) are clean as of the commit.
//
// Two of them are script-class registration routines (a guard on (a0, a1) and a table of entries, each
// registered with the engine's registrar), two are object constructors (a run of constant stores and
// member constructions).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_53 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The original's prologue saves s0-s7 and $fp and every exit path restores them; this keeps them for as long as
// the C++ runs and puts them back when it ends. A tail call sets ctx.pc first and the guest target runs after, so
// the restore happens before the tail target — as the original's epilogue does.
struct CalleeSaved {
    AllegrexContext &ctx;
    std::array<u32, 8> s{};
    u32 fp{};
    explicit CalleeSaved(AllegrexContext &c) : ctx(c), fp(c.gpr[30]) {
        for (unsigned i = 0; i < s.size(); ++i) s[i] = c.gpr[16u + i];
    }
    ~CalleeSaved() {
        for (unsigned i = 0; i < s.size(); ++i) ctx.gpr[16u + i] = s[i];
        ctx.gpr[30] = fp;
    }
};

// --- script-class registration -------------------------------------------------------------------
//
// Both routines below register a table of script natives with the engine: each entry copies 8 bytes of .data
// (the descriptor) to the stack, then calls the registrar with (name, label, &descriptor, class tag). The stack
// slots go downwards from the frame top, one 8-byte descriptor each, as the original lays them out.

struct ScriptEntry {
    u32 name;    // a0
    u32 data;    // .data descriptor: the two words at `data` and `data + 4`
    u32 label;   // a1
};

void register_scripts(Runtime &rt, AllegrexContext &ctx, u32 registrar, u32 class_tag, u32 first_slot,
                      const ScriptEntry *entries, unsigned count) {
    for (unsigned i = 0; i < count; ++i) {
        const u32 descriptor = ctx.gpr[29] + first_slot - 8u * i;
        const u32 low = word(rt, entries[i].data);
        const u32 high = word(rt, entries[i].data + 4u);
        put(rt, descriptor, low);
        put(rt, descriptor + 4u, high);
        call(rt, ctx, registrar, {entries[i].name, entries[i].label, descriptor, class_tag});
    }
}

// The (a0, a1) guard both routines start with: a0 == 1 with a1 == 0xFFFF runs the registration, a0 == 0 with
// a1 == 0xFFFF runs the unregistration; every other pair answers 0xFFFF (v0).
bool registration_mode(AllegrexContext &ctx, bool &unregistering) {
    const u32 mode = ctx.gpr[4];
    const u32 tag = ctx.gpr[5];
    unregistering = false;
    if (mode == 1u) {
        if (tag == 0xFFFFu) return true;
    } else if (mode == 0u) {
        if (tag == 0xFFFFu) {
            unregistering = true;
            return true;
        }
    }
    ctx.gpr[2] = 0xFFFFu;
    return false;
}

constexpr ScriptEntry kScriptEntries1[] = {
    {0x08CF50F4u, 0x08C8CD90u, 0x08CA67CCu},  // 0xB0
    {0x08CF50E4u, 0x08C8CD88u, 0x08CA67D8u},  // 0xA8
    {0x08CF50D4u, 0x08C8CD80u, 0x08CA67E4u},  // 0xA0
    {0x08CF50C4u, 0x08C8CD78u, 0x08CA67F8u},  // 0x98
    {0x08CF50B4u, 0x08C8CD70u, 0x08CA6804u},  // 0x90
    {0x08CF50A4u, 0x08C8CD68u, 0x08CA6810u},  // 0x88
    {0x08CF5094u, 0x08C8CD60u, 0x08CA6820u},  // 0x80
    {0x08CF5084u, 0x08C8CD58u, 0x08CA682Cu},  // 0x78
    {0x08CF5074u, 0x08C8CD50u, 0x08CA6838u},  // 0x70
    {0x08CF5064u, 0x08C8CD48u, 0x08CA6848u},  // 0x68
    {0x08CF5054u, 0x08C8CD40u, 0x08CA6850u},  // 0x60
    {0x08CF5044u, 0x08C8CD38u, 0x08CA6858u},  // 0x58
    {0x08CF5034u, 0x08C8CD30u, 0x08CA686Cu},  // 0x50
    {0x08CF5024u, 0x08C8CD28u, 0x08CA687Cu},  // 0x48
    {0x08CF5014u, 0x08C8CD20u, 0x08CA6890u},  // 0x40
    {0x08CF5004u, 0x08C8CD18u, 0x08CA68A4u},  // 0x38
    {0x08CF4FF4u, 0x08C8CD10u, 0x08CA68B4u},  // 0x30
    {0x08CF4FE4u, 0x08C8CD08u, 0x08CA68C4u},  // 0x28
    {0x08CF4FD4u, 0x08C8CD00u, 0x08CA68D0u},  // 0x20
    {0x08CF4FC4u, 0x08C8CCF8u, 0x08CA68DCu},  // 0x18
    {0x08CF4FB4u, 0x08C8CCF0u, 0x08CA68ECu},  // 0x10
    {0x08CF4FA4u, 0x08C8CCE8u, 0x08CA68FCu},  // 0x08
    {0x08CF4F94u, 0x08C8CCE0u, 0x08CA690Cu},  // 0x00
};

constexpr ScriptEntry kScriptEntries2[] = {
    {0x08CF55DCu, 0x08C8D4F8u, 0x08CA761Cu},  // 0xB0
    {0x08CF55CCu, 0x08C8D4F0u, 0x08CA7628u},  // 0xA8
    {0x08CF55BCu, 0x08C8D4E8u, 0x08CA7644u},  // 0xA0
    {0x08CF55ACu, 0x08C8D4E0u, 0x08CA765Cu},  // 0x98
    {0x08CF559Cu, 0x08C8D4D8u, 0x08CA7664u},  // 0x90
    {0x08CF558Cu, 0x08C8D4D0u, 0x08CA766Cu},  // 0x88
    {0x08CF557Cu, 0x08C8D4C8u, 0x08CA7678u},  // 0x80
    {0x08CF556Cu, 0x08C8D4C0u, 0x08CA7688u},  // 0x78
    {0x08CF555Cu, 0x08C8D4B8u, 0x08CA7694u},  // 0x70
    {0x08CF554Cu, 0x08C8D4B0u, 0x08CA76A8u},  // 0x68
    {0x08CF553Cu, 0x08C8D4A8u, 0x08CA76BCu},  // 0x60
    {0x08CF552Cu, 0x08C8D4A0u, 0x08CA76CCu},  // 0x58
    {0x08CF551Cu, 0x08C8D498u, 0x08CA76DCu},  // 0x50
    {0x08CF550Cu, 0x08C8D490u, 0x08CA76ECu},  // 0x48
    {0x08CF54FCu, 0x08C8D488u, 0x08CA76FCu},  // 0x40
    {0x08CF54ECu, 0x08C8D480u, 0x08CA7708u},  // 0x38
    {0x08CF54DCu, 0x08C8D478u, 0x08CA7714u},  // 0x30
    {0x08CF54CCu, 0x08C8D470u, 0x08CA771Cu},  // 0x28
    {0x08CF54BCu, 0x08C8D468u, 0x08CA7724u},  // 0x20
    {0x08CF54ACu, 0x08C8D460u, 0x08CA7734u},  // 0x18
    {0x08CF549Cu, 0x08C8D458u, 0x08CA7744u},  // 0x10
    {0x08CF548Cu, 0x08C8D450u, 0x08CA7750u},  // 0x08
    {0x08CF547Cu, 0x08C8D448u, 0x08CA7760u},  // 0x00
};

// 0x089CCAA4: (1, 0xFFFF) registers the class: lock 0x08CF5134, lock 0x08CF510C, the class table
// 0x08A92114(0x08CF4F78, 0x08CA67C0, 0x1D0, 0x089CC8A4, 0x089D3CB0, 0x089CC8C8), one 0x08B2095C entry,
// 0x0897D534(0x08CF4F68, ...), then 23 natives through 0x08C02424 with tag 0x08CF4F68. (0, 0xFFFF) unlocks
// 0x08CF510C and tail-calls 0x08B28DC4(0x08CF5134); every other pair answers 0xFFFF.
void func_089CCAA4(Runtime &rt, AllegrexContext &ctx) {
    bool unregistering = false;
    if (!registration_mode(ctx, unregistering)) return;
    CalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0xD0u);
    if (unregistering) {
        call(rt, ctx, 0x08B28DC4u, {0x08CF510Cu});
        tail_call(ctx, 0x08B28DC4u, {0x08CF5134u});
        return;
    }
    call(rt, ctx, 0x08B28DCCu, {0x08CF5134u});
    call(rt, ctx, 0x08B28DCCu, {0x08CF510Cu});
    call(rt, ctx, 0x08A92114u, {0x08CF4F78u, 0x08CA67C0u, 0x1D0u, 0x089CC8A4u, 0x089D3CB0u, 0x089CC8C8u});
    call(rt, ctx, 0x08B2095Cu, {0x08CF5104u, 0x08C8CCC4u, 2u});
    call(rt, ctx, 0x0897D534u, {0x08CF4F68u, 0x08CA67C0u, 0x089D0B80u, 0x089D0398u});
    register_scripts(rt, ctx, 0x08C02424u, 0x08CF4F68u, 0xB0u, kScriptEntries1,
                     sizeof(kScriptEntries1) / sizeof(kScriptEntries1[0]));
}

// 0x089DFAD4: the same shape for another class: lock 0x08CF55FC, the class table
// 0x08A92114(0x08CF5460, 0x08CA7610, 0x230, 0x089DF9F8, 0x089E2DA4, 0x089DFA1C), two 0x08B2095C entries,
// 0x0897D534(0x08CF5450, ...), then 23 natives through 0x08C0800C with tag 0x08CF5450. (0, 0xFFFF)
// tail-calls 0x08B28DC4(0x08CF55FC) (one unlock only, where 0x089CCAA4 has two).
void func_089DFAD4(Runtime &rt, AllegrexContext &ctx) {
    bool unregistering = false;
    if (!registration_mode(ctx, unregistering)) return;
    CalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0xD0u);
    if (unregistering) {
        tail_call(ctx, 0x08B28DC4u, {0x08CF55FCu});
        return;
    }
    call(rt, ctx, 0x08B28DCCu, {0x08CF55FCu});
    call(rt, ctx, 0x08A92114u, {0x08CF5460u, 0x08CA7610u, 0x230u, 0x089DF9F8u, 0x089E2DA4u, 0x089DFA1Cu});
    call(rt, ctx, 0x08B2095Cu, {0x08CF55F4u, 0x08C8D42Cu, 2u});
    call(rt, ctx, 0x08B2095Cu, {0x08CF55ECu, 0x08C8D41Cu, 2u});
    call(rt, ctx, 0x0897D534u, {0x08CF5450u, 0x08CA7610u, 0x089E2F68u, 0x089E2F24u});
    register_scripts(rt, ctx, 0x08C0800Cu, 0x08CF5450u, 0xB0u, kScriptEntries2,
                     sizeof(kScriptEntries2) / sizeof(kScriptEntries2[0]));
}

// --- constructors --------------------------------------------------------------------------------

// 0x088E29DC (a0 = object, a1 = a word stored at +0): builds a large object: two member constructors at +4
// and +0xC, the constant fields, three member constructions at +0xC8/+0xF0/+0x158, a lazily built class
// descriptor (the byte guard 0x08D75FE8, the descriptor at 0x08D75FF0), then the heap members (+0x610 is a
// 0x314-byte block, +0xC0 a 0xBE8-byte block whose four 0x2F8-byte children are constructed at +8, ...). The
// last call 0x088E537C(0x088E3FB8(), a1) is the function's result.

// 0x08B907F8 (a0 = object): a second large constructor. 0x08AD023C builds the base, then the two vtables
// (+0 and +0x64), the fixed geometry words, and one member construction per sub-object: +0xA0, +0xD8, +0x340,
// +0x5BC, +0x5CC, +0x600, the two 0x1C38-byte units at +0x608, +0x3F58, +0x3F80, +0x3F88, +0x3F90, the
// 0x3FDC block, +0x3FE4, +0x401C, the four 0x08B8ED84 members at +0x4490/+0x44AC/+0x44BC/+0x44CC, +0x44DC,
// +0x4508, +0x4518, +0x4528, +0x4538, +0x455C, +0x4584 and the string table entries. Result: the last call.

} // namespace
} // namespace new_batch_main_53
} // namespace gt::game

#define MAIN53(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_53::name, gt::ReturnKind::kind)
MAIN53(0x089CCAA4u, func_089CCAA4, Word);
MAIN53(0x089DFAD4u, func_089DFAD4, Word);
