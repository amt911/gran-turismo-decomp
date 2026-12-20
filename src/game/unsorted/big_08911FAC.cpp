// 0x08911FAC (a0 = state object, a1 = owner/context, a2 = source object with a vtable): the (re)initializer of a large
// render/particle state object; written by hand from `tools/disasm` as structured C. Verified by the synthetic gate with the
// hand-built corpus config/synth_corpus/08911FAC.txt (a source object whose vtable slots are real getters, sub-object slots
// preset so 0x08911D88 does not load resources). Fixed against the asm: the draft missed the call 0x08911D88(context,
// self + 0x10C) at 0x089126A4. Not reached by any case: the paths where a sub-object slot is null (0x08911D88 then loads a
// resource through the context: the original faults on generated contexts), `level != 1` (0x30 was just set to 1), and the
// max compare of the element table's last two floats (stale stack words).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08911FAC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12- and a float answer; v0, v1 and f0 land in the context as
// after the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A `lw v0, slot(vtable of object); jalr v0` call: v1 = the vtable and v0 = the slot before the call.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + offset), arguments);
}
GuestResult call_virtual_f(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments,
                           std::initializer_list<float> floats) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + offset), arguments, floats);
}

// The empty-object check 0x08A5BB7C the game calls with the class-name table 0x08CA230C before
// dereferencing a smart-pointer holder; it is called only when the holder is null (release build).
void require_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA230Cu});
}

// 0x08A5B9EC(holder): destroys the smart pointer (the object at a0, not the pointed-to object).
void release(Runtime &rt, AllegrexContext &ctx, u32 holder) { call(rt, ctx, 0x08A5B9ECu, {holder}); }

// The reference-counted release of a std::string's representation (same idiom as new_batch_main_52).
void string_release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 representation = chars - 0xCu;
    if (representation == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {representation, allocator});
}


// ---- 0x08911FAC's shapes ----

// 0x08911F48(context = a0, field = a1, name = a2) creates/configures the sub-object at `field`.
void make_tuned(Runtime &rt, AllegrexContext &ctx, u32 context, u32 field, u32 name) {
    call(rt, ctx, 0x08911F48u, {context, field, name});
}

// The state's slot tuning: while the sub-object exists, slots 0x18 / 0x1C / 0x20 get one angle each.
void tune(Runtime &rt, AllegrexContext &ctx, u32 field, float first, float second, float third) {
    if (word(rt, field) == 0u) return;
    call_virtual_f(rt, ctx, word(rt, field), 0x18u, {word(rt, field)}, {first});
    call_virtual_f(rt, ctx, word(rt, field), 0x1Cu, {word(rt, field)}, {second});
    call_virtual_f(rt, ctx, word(rt, field), 0x20u, {word(rt, field)}, {third});
}

// 0x08911FAC (a0 = state object, a1 = owner/context, a2 = source object with a vtable).
// v0 is 0x08B3457C's answer on both exits.
void func_08911FAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    const u32 self = ctx.gpr[4];
    const u32 context = ctx.gpr[5];
    const u32 source = ctx.gpr[6];

    call(rt, ctx, 0x08B344E0u, {self});
    if (rt.memory().load8(self + 0x28u) != 0u) {
        // 0x08912894: already initialized.
        call(rt, ctx, 0x08B3457Cu, {self});
        return;
    }

    // The source's kind and its transform block.
    call_virtual(rt, ctx, source, 0x38u, {source});
    rt.memory().store8(self + 0x2Bu, static_cast<std::uint8_t>(ctx.gpr[2]));
    call_virtual(rt, ctx, source, 0x110u, {source, frame.at(0x24u)});
    put_float(rt, self + 0x198u, float_at(rt, frame.at(0x28u)));
    put_float(rt, self + 0x19Cu, float_at(rt, frame.at(0x2Cu)));
    put_float(rt, self + 0x1A0u, static_cast<float>(rt.memory().load16(frame.at(0x30u))));
    put_float(rt, self + 0x1A4u, static_cast<float>(rt.memory().load16(frame.at(0x32u))));
    put_float(rt, self + 0x1A8u, 1.0f);

    // 0x08912074: kind 2 or 3 takes the second table and +1.25, anything else the first and -1.25.
    const u32 kind = call_virtual(rt, ctx, source, 0x88u, {source});
    u32 table = 0x08CF1BF0u;
    float first = -1.25f;
    if (kind - 2u < 2u) {
        table = 0x08CF1BFCu;
        first = 1.25f;
    }
    put(rt, self + 0x7B4u, 0u);
    put_float(rt, self + 0x7B8u, 0.5f);
    put_float(rt, self + 0x7BCu, first);
    put_float(rt, self + 0x7C0u, float_at(rt, table));
    put_float(rt, self + 0x7C4u, float_at(rt, table + 4u));
    put_float(rt, self + 0x7C8u, float_at(rt, table + 8u));
    rt.memory().store8(self + 0x30u, 1u);
    put(rt, self + 0x7CCu, 0u);
    put_float(rt, self + 0x7D0u, 0.25f);
    put_float(rt, self + 0x7D4u, 2.25f);
    put(rt, self + 0x7D8u, 0u);
    put(rt, self + 0x7DCu, 0u);
    put_float(rt, self + 0x7E0u, 1.0f);

    // 0x08912128: the source's element table (six floats each) gives two centres and four maxima.
    const s32 elements = static_cast<s32>(call_virtual(rt, ctx, source, 0xACu, {source}));
    if (elements > 0) {
        float min0 = 0.0f, max0 = 0.0f;
        float max1 = 0.0f, max2 = 0.0f;
        float min3 = 0.0f, max3 = 0.0f;
        float max4 = 0.0f, max5 = 0.0f;
        for (u32 i = 0u; i < static_cast<u32>(elements); ++i) {
            call_virtual(rt, ctx, source, 0xB0u, {source, frame.at(0x0Cu), i});
            const float value0 = float_at(rt, frame.at(0x0Cu));
            if (!(min0 < value0)) min0 = value0;  // bc1fl: min
            if (max0 < value0) max0 = value0;     // bc1tl: max
            const float value1 = float_at(rt, frame.at(0x10u));
            if (max1 < value1) max1 = value1;
            const float value2 = float_at(rt, frame.at(0x14u));
            if (max2 < value2) max2 = value2;
            const float value3 = float_at(rt, frame.at(0x18u));
            if (!(min3 < value3)) min3 = value3;
            if (max3 < value3) max3 = value3;
            const float value4 = float_at(rt, frame.at(0x1Cu));
            if (max4 < value4) max4 = value4;
            const float value5 = float_at(rt, frame.at(0x20u));
            if (max5 < value5) max5 = value5;
        }
        put_float(rt, self + 0x7CCu, (min0 + max0) * 0.5f);
        put_float(rt, self + 0x7D0u, max1);
        put_float(rt, self + 0x7D4u, max2);
        put_float(rt, frame.at(0x00u), (min3 + max3) * 0.5f);
        put_float(rt, frame.at(0x04u), max4);
        put_float(rt, frame.at(0x08u), max5);
        rt.memory().store8(self + 0x30u, 1u);  // 0x08912240: sb v0 (1) at +0x30
        const GuestResult dot = call_f(rt, ctx, 0x08B4A720u, {frame.at(0x00u)}, {});
        const float inverse_length = 1.0f / std::sqrt(dot.f0);
        call_f(rt, ctx, 0x08B4A5E8u, {frame.at(0x00u)}, {inverse_length});
        put_float(rt, self + 0x7D8u, float_at(rt, frame.at(0x00u)));
        put_float(rt, self + 0x7DCu, float_at(rt, frame.at(0x04u)));
        put_float(rt, self + 0x7E0u, float_at(rt, frame.at(0x08u)));
    }

    // 0x08912294: the level-dependent pair, the five 0.7 factors and the state's main sub-object.
    {
        const s32 level = static_cast<s8>(rt.memory().load8(self + 0x30u));
        float low_factor = 1.0f;   // f2
        float high_factor = 0.0f;  // f1
        if (level != 1) {
            high_factor = std::bit_cast<float>(0x3F3504F3u);  // 0.70710677f
            low_factor = high_factor;
        }
        put_float(rt, self + 0x11Cu, low_factor);
        put_float(rt, self + 0x120u, high_factor);
    }
    put_float(rt, self + 0x190u, 0.7f);
    put_float(rt, self + 0x130u, 0.7f);
    put_float(rt, self + 0x148u, 0.7f);
    put_float(rt, self + 0x160u, 0.7f);
    put_float(rt, self + 0x178u, 0.7f);
    call(rt, ctx, 0x08911ED8u, {context, self + 0xD4u, self + 0x44u});
    tune(rt, ctx, self + 0xD4u, 0.5f, 180.0f, 270.0f);
    if (word(rt, self + 0xD4u) != 0u) call_virtual_f(rt, ctx, word(rt, self + 0xD4u), 0x2Cu, {word(rt, self + 0xD4u)}, {2.0f});

    // 0x08912370: per-level sub-objects at self + 0xD0 + 8i, tuned with 0.31/135/225 and 2.0.
    const s32 levels = static_cast<s8>(rt.memory().load8(self + 0x30u));
    if (levels > 0) {
        u32 slot = self + 0xD0u;
        for (u32 i = 0u; i < static_cast<u32>(levels); ++i, slot += 8u) {
            call(rt, ctx, 0x08911ED8u, {context, slot + 0xCu, self + 0x68u});
            const u32 object = word(rt, slot + 0xCu);
            if (object != 0u) {
                call_virtual_f(rt, ctx, object, 0x18u, {object}, {0.31f});
                call_virtual_f(rt, ctx, word(rt, slot + 0xCu), 0x1Cu, {word(rt, slot + 0xCu)}, {135.0f});
                call_virtual_f(rt, ctx, word(rt, slot + 0xCu), 0x20u, {word(rt, slot + 0xCu)}, {225.0f});
                call_virtual_f(rt, ctx, word(rt, slot + 0xCu), 0x2Cu, {word(rt, slot + 0xCu)}, {2.0f});
            }
        }
    }

    // 0x08912428: the state's scale from the source's second byte and its 0x08CF1B10 table entry.
    const s32 scale_index = static_cast<s8>(rt.memory().load8(self + 0x31u));
    const u32 scale_entry = 0x08CF1B10u + 8u * static_cast<u32>(scale_index);
    put_float(rt, self + 0x114u, float_at(rt, scale_entry));
    put_float(rt, self + 0x118u, float_at(rt, scale_entry + 4u));
    call(rt, ctx, 0x08911ED8u, {context, self + 0xE4u, self + 0x8Cu});
    if (word(rt, self + 0xE4u) != 0u)
        call_virtual_f(rt, ctx, word(rt, self + 0xE4u), 0x2Cu, {word(rt, self + 0xE4u)}, {0.5f});

    // 0x08912480: a curve factor from the source's 0xF0 answer.
    const GuestResult curve_source = call_virtual_f(rt, ctx, source, 0xF0u, {source}, {});
    const float scaled = curve_source.f0 * 0.02f;
    const GuestResult curve = call_f(rt, ctx, 0x08B847A8u, {}, {scaled});
    const float squared = scaled * scaled;  // the jal's delay slot
    const GuestResult shaped = call_f(rt, ctx, 0x08B84954u, {}, {(curve.f0 * 0.3f) * 2.3025851f});
    put_float(rt, self + 0x7B0u, shaped.f0 / psp_mul(squared, float_at(rt, frame.at(0x34u))));  // mul.s: inf * 0 is the PSP's 0x7FC00000

    // 0x089124F0 / 0x08912550 / 0x089125C0 / 0x08912630: four sub-objects and their slot tuning.
    make_tuned(rt, ctx, context, self + 0xECu, 0x08CA19E8u);
    tune(rt, ctx, self + 0xECu, 0.5f, 90.0f, 270.0f);
    make_tuned(rt, ctx, context, self + 0xF4u, 0x08CA19F0u);
    tune(rt, ctx, self + 0xF4u, 0.5f, 90.0f, 270.0f);
    make_tuned(rt, ctx, context, self + 0xFCu, 0x08CA19FCu);
    tune(rt, ctx, self + 0xFCu, 0.5f, 90.0f, 270.0f);
    make_tuned(rt, ctx, context, self + 0x104u, 0x08CA1A04u);
    tune(rt, ctx, self + 0x104u, 0.31f, 135.0f, 225.0f);
    // 0x089126A4: one more sub-object (self + 0x10C), created and not tuned (the draft missed this call).
    call(rt, ctx, 0x08911D88u, {context, self + 0x10Cu});

    // 0x089126AC: four passes over the 0x40-byte groups at self + 0x800, each with three sub-objects
    // created by 0x08911D88 and tuned (the middle one without a null check, as in the asm).
    {
        u32 owner = self;
        u32 pass = 0u;
        u32 group = self + 0x820u;
        u32 middle = self + 0x810u;
        u32 low = self + 0x800u;
        u32 high = self + 0x830u;
        do {
            put(rt, owner + 0x838u, 0u);
            call(rt, ctx, 0x08911D88u, {context, high});
            call(rt, ctx, 0x08911D88u, {context, low + 8u});
            const u32 first = word(rt, group - 0x18u);
            ++pass;
            high += 0x40u;
            low += 0x40u;
            owner += 0x40u;
            if (first != 0u) {
                call_virtual_f(rt, ctx, first, 0x18u, {first}, {0.31f});
                call_virtual_f(rt, ctx, word(rt, group - 0x18u), 0x1Cu, {word(rt, group - 0x18u)}, {45.0f});
                call_virtual_f(rt, ctx, word(rt, group - 0x18u), 0x20u, {word(rt, group - 0x18u)}, {180.0f});
                call_virtual_f(rt, ctx, word(rt, group - 0x18u), 0x2Cu, {word(rt, group - 0x18u)}, {0.25f});
            }
            call(rt, ctx, 0x08911D88u, {context, middle + 8u});
            call_virtual_f(rt, ctx, word(rt, group - 8u), 0x18u, {word(rt, group - 8u)}, {0.31f});
            call_virtual_f(rt, ctx, word(rt, group - 8u), 0x1Cu, {word(rt, group - 8u)}, {45.0f});
            call_virtual_f(rt, ctx, word(rt, group - 8u), 0x20u, {word(rt, group - 8u)}, {180.0f});
            call_virtual_f(rt, ctx, word(rt, group - 8u), 0x2Cu, {word(rt, group - 8u)}, {1.0f});
            middle += 0x40u;
            call(rt, ctx, 0x08911D88u, {context, group + 8u});
            call_virtual_f(rt, ctx, word(rt, group + 8u), 0x18u, {word(rt, group + 8u)}, {0.31f});
            call_virtual_f(rt, ctx, word(rt, group + 8u), 0x1Cu, {word(rt, group + 8u)}, {90.0f});
            call_virtual_f(rt, ctx, word(rt, group + 8u), 0x20u, {word(rt, group + 8u)}, {180.0f});
            call_virtual_f(rt, ctx, word(rt, group + 8u), 0x2Cu, {word(rt, group + 8u)}, {2.0f});
            group += 0x40u;
        } while (pass != 4u);
    }

    rt.memory().store8(self + 0x28u, 1u);
    rt.memory().store8(self + 0x1ACu, 0u);
    call(rt, ctx, 0x08B3457Cu, {self});
}

} // namespace
} // namespace big_08911FAC
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_08911FAC::name, gt::ReturnKind::kind)
BIG11(0x08911FACu, func_08911FAC, Word);
