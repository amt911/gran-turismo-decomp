// Structured rewrites of functions from 088C98E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088C98E4 {

using namespace gt::game::structured;

namespace {

// Runs 0x088CA2BC three times (mode A at `start`, mode B at `start`, mode A at `start + 1`), each from the curve's current
// pair at +0x30/+0x34 and storing the next one there; the vectors land at frame 0x70/0x90, 0x80 and 0x60.
static void load_control_vectors_732(Runtime &rt, AllegrexContext &ctx, u32 curve, const GuestFrame &frame, float start) {
    const u32 low = word(rt, curve + 0x30u), high = word(rt, curve + 0x34u);
    const auto first = call_full(rt, ctx, 0x088CA2BCu,
                                 {curve, word(rt, frame.at(0xC4u)), low, high, frame.at(0x70u), frame.at(0x90u)},
                                 {0.0f, start});
    put(rt, curve + 0x30u, first.v0);
    put(rt, curve + 0x34u, first.v1);
    const auto second = call_full(rt, ctx, 0x088CA2BCu,
                                  {curve, word(rt, frame.at(0xC0u)), first.v0, first.v1, frame.at(0x80u), 0u},
                                  {0.0f, start});
    put(rt, curve + 0x30u, second.v0);
    put(rt, curve + 0x34u, second.v1);
    const float next_start = start + 1.0f;
    const auto third = call_full(rt, ctx, 0x088CA2BCu,
                                 {curve, word(rt, frame.at(0xC4u)), second.v0, second.v1, frame.at(0x60u), 0u},
                                 {0.0f, next_start});
    put(rt, curve + 0x30u, third.v0);
    put(rt, curve + 0x34u, third.v1);
}
static void copy_quad_732(Runtime &rt, u32 from, u32 to) {
    for (u32 offset = 0u; offset < 16u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}
// Writes 21 vec3 samples, 0x18 bytes apart from `samples`, walking from the vector at frame 0x70 along the direction
// (frame 0x80 combined with 0x70). `difference`, `step` and `offset` are the frame offsets of this stage's work vectors.
static void write_samples_732(Runtime &rt, AllegrexContext &ctx, u32 curve, const GuestFrame &frame, u32 difference,
                              u32 step, u32 offset, u32 samples) {
    copy_quad_732(rt, frame.at(0x80u), frame.at(difference));
    call(rt, ctx, 0x08B4A8D4u, {frame.at(difference), frame.at(difference), frame.at(0x70u)});
    const u32 direction = frame.at(0xA0u);
    copy_quad_732(rt, frame.at(difference), direction);
    const float length = call_float(rt, ctx, 0x08B4A744u, {direction});
    const float spacing = std::sqrt(length) / 20.0f;
    const float length_again = call_float(rt, ctx, 0x08B4A744u, {direction});
    call(rt, ctx, 0x08B4A6A0u, {direction}, {1.0f / std::sqrt(length_again)});
    const u32 point = frame.at(0xB0u);
    for (s32 index = 0; index < 21; ++index) {
        copy_quad_732(rt, direction, frame.at(step));
        call(rt, ctx, 0x08B4A6A0u, {frame.at(step)}, {spacing});
        copy_quad_732(rt, frame.at(step), frame.at(offset));
        call(rt, ctx, 0x08B4A6A0u, {frame.at(offset)}, {static_cast<float>(index)});
        copy_quad_732(rt, frame.at(0x70u), point);
        call(rt, ctx, 0x08B4A890u, {point, point, frame.at(offset)});
        // a1 is not set for this call: it is what 0x08B4A890 left there.
        const auto next = call_full(rt, ctx, 0x088C969Cu,
                                    {curve, argument(ctx, 1), word(rt, curve + 0x30u), word(rt, curve + 0x34u), point});
        const u32 entry = samples + static_cast<u32>(index) * 0x18u;
        const u32 x = word(rt, point);
        const float y = float_at(rt, point + 4u) + float_of(0x3D4CCCCDu);
        const u32 z = word(rt, point + 8u);
        put(rt, curve + 0x30u, next.v0);
        put(rt, curve + 0x34u, next.v1);
        put(rt, entry, x);
        put_float(rt, entry + 4u, y);
        put(rt, entry + 8u, z);
    }
}
// Sets one bit of the flag word at `address` to the low bit of `value`.
static void set_flag_732(Runtime &rt, u32 address, unsigned position, u32 value) {
    put(rt, address, with_bit_field(word(rt, address), value, position, 1u));
}

} // namespace

// Passes on to 0x088C97DC with the arguments (1, 0xFFFF).
void func_088C98E4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088C97DCu, {1u, 0xFFFFu});
}

// Graphics pass of the object (a0) with a1: sets up the render state, draws each of its stages with two images and, if
// the index at +0x24 is not negative, an extra layer. Does nothing while the object is not ready.
void func_088C9F48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    s32 extra_index = 0;
    {
        GuestFrame frame(ctx, 0x30u);
        if (word(rt, self + 0xCu) == 0u || word(rt, self + 0x10u) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 ready = word(rt, self + 0x14u);
        if (ready == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 resources = word(rt, self + 0x18u);
        if (resources == 0u) {
            give(ctx, ready);
            return;
        }
        const s32 first_image = s32_at(rt, self + 0x1Cu);
        if (first_image < 0) {
            give(ctx, static_cast<u32>(first_image));
            return;
        }
        const s32 second_image = s32_at(rt, self + 0x20u);
        if (second_image < 0) {
            give(ctx, static_cast<u32>(second_image));
            return;
        }
        if (call(rt, ctx, 0x08AF6D14u, {resources, context}) == 0u) return;

        call(rt, ctx, 0x08B5711Cu, {0x481u});
        call(rt, ctx, 0x08B58874u, {0x6Fu});
        call(rt, ctx, 0x08B5877Cu, {6u}, {float_of(0x3D4CCCCDu)});
        call(rt, ctx, 0x08B54FB8u, {0x6Au});
        call(rt, ctx, 0x08B54FB8u, {0x64u});
        call(rt, ctx, 0x08B54FB8u, {0x78u});
        call(rt, ctx, 0x08B58874u, {0x8002u});
        call(rt, ctx, 0x08B58874u, {0x70u});
        call(rt, ctx, 0x08B54FB8u, {0x6Cu});
        call(rt, ctx, 0x08B58A74u, {0u});
        call(rt, ctx, 0x08B58AD0u, {1u, 1u, 1u, 1u});
        call(rt, ctx, 0x08B55AACu, {0u, 1u});
        call(rt, ctx, 0x08B55AACu, {2u, 0x8000u});
        call(rt, ctx, 0x08B55AACu, {1u, 0u});
        call(rt, ctx, 0x08B55AACu, {5u, 1u});
        call(rt, ctx, 0x08B55AACu, {6u, 1u});
        call(rt, ctx, 0x08B55AACu, {4u, 1u});
        call(rt, ctx, 0x08B55AACu, {3u, 1u});
        call(rt, ctx, 0x08B55B90u);
        call(rt, ctx, 0x08B584D0u, {0x400u, 0x302u, 0x303u});
        call(rt, ctx, 0x08B58874u, {2u});

        for (s32 index = 0; index < s32_at(rt, self + 0x28u); ++index) {
            const u32 stage = self + static_cast<u32>(index) * 0x108u;
            const u32 first = word(rt, self + 0x1Cu);
            const u32 first_owner = word(rt, self + 0x18u);
            const u32 first_array = word(rt, first_owner + 0x18u);
            call(rt, ctx, 0x08AF6CE0u, {first_array + first * 152u, 0u, first_array, first_owner});
            call(rt, ctx, 0x088C9918u, {self, stage + 0x60u, 0u}, {float_at(rt, stage + 0x160u)});
            call(rt, ctx, 0x088C9918u, {self, stage + 0xA0u, 1u}, {float_at(rt, stage + 0x160u)});
            const u32 second = word(rt, self + 0x20u);
            const u32 second_owner = word(rt, self + 0x18u);
            const u32 second_array = word(rt, second_owner + 0x18u);
            call(rt, ctx, 0x08AF6CE0u, {second_array + second * 152u, 0u, second_array, second_owner});
            call(rt, ctx, 0x088C9918u, {self, stage + 0xE0u, 0u}, {float_at(rt, stage + 0x164u)});
            call(rt, ctx, 0x088C9918u, {self, stage + 0x120u, 1u}, {float_at(rt, stage + 0x164u)});
        }

        extra_index = s32_at(rt, self + 0x24u);
        if (extra_index >= 0) {
            const u32 array = word(rt, word(rt, self + 0x18u) + 0x18u);
            call(rt, ctx, 0x08AF6CE0u,
                 {array + static_cast<u32>(extra_index) * 152u, 0u, static_cast<u32>(extra_index)});
            call(rt, ctx, 0x08B584D0u, {0x400u, 0x302u, 1u});
            call(rt, ctx, 0x088C9C08u, {self, context});
            call(rt, ctx, 0x08B54FB8u, {0x8002u});
            call(rt, ctx, 0x08B58A74u, {1u});
            call(rt, ctx, 0x08B58874u, {0x6Du});
        }
    }
    if (extra_index >= 0) {
        tail_call(ctx, 0x08B58874u, {0x6Au});
    } else {
        // Only a2 is set here; a0 and a1 are what the last callee left.
        tail_call(ctx, 0x08AFBEF4u, {argument(ctx, 0), argument(ctx, 1), static_cast<u32>(extra_index)});
    }
}

// Fills two interleaved runs of 21 points of a spline mesh in the curve (a0) at +0xAB0, for row a1 and column a2, from
// parameter f12 and from f12 + 0.3. The object at curve+0xC says which interpolation modes it supports.
void func_088CAC4C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x110u);
    const u32 curve = argument(ctx, 0);
    const u32 row = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    const float start = float_argument(ctx, 0);

    const auto supports = [&](u32 mode) {
        const u32 provider = word(rt, curve + 0xCu);
        return call_virtual(rt, ctx, provider, 0x18u, {provider, mode}) != 0u;
    };
    put(rt, frame.at(0xC4u), 9u);
    if (!supports(9u)) {
        put(rt, frame.at(0xC4u), 2u);
        const bool supported = supports(2u);
        put(rt, frame.at(0xC4u), supported ? word(rt, frame.at(0xC4u)) : 6u);
    }
    put(rt, frame.at(0xC0u), 8u);
    if (!supports(8u)) {
        put(rt, frame.at(0xC0u), 1u);
        const bool supported = supports(1u);
        put(rt, frame.at(0xC0u), supported ? word(rt, frame.at(0xC0u)) : 6u);
    }

    const u32 samples = curve + 0xAB0u + column * 504u + row * 1008u;
    load_control_vectors_732(rt, ctx, curve, frame, start);
    write_samples_732(rt, ctx, curve, frame, 0x50u, 0x30u, 0x40u, samples);
    load_control_vectors_732(rt, ctx, curve, frame, start + float_of(0x3E99999Au));
    write_samples_732(rt, ctx, curve, frame, 0x20u, 0x0u, 0x10u, samples + 0xCu);
    give(ctx, 21u);  // the loop bound
}

// Under the mutex at object+0x38, when the object is ready and marked dirty (+8) and the code of its +0x10 object is
// below 10: stores the code at +0x28, refreshes and clears the mark.
void func_088CB26C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mutex = self + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0xCu) == 0u || word(rt, self + 0x10u) == 0u || word(rt, self + 0x14u) == 0u ||
            u8_at(rt, self + 8u) == 0u) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, guest::heap_lock, {mutex});
        const u32 source = word(rt, self + 0x10u);
        give(ctx, source);
        if (source != 0u) {
            if (signed_of(call(rt, ctx, 0x088FDA60u, {source})) < 10) {
                give(ctx, 1u);
                put(rt, self + 0x28u, call(rt, ctx, 0x088FDA60u, {word(rt, self + 0x10u)}));
                call(rt, ctx, 0x088CAB30u, {self});
                call(rt, ctx, 0x088CB1CCu, {self});
                put8(rt, self + 8u, 0u);
            } else {
                give(ctx, 0u);
            }
        }
    }
    tail_call(ctx, guest::heap_unlock, {mutex});
}

// Passes on to 0x088CBC70 with the arguments (0, 0xFFFF).
void func_088CBE54(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088CBC70u, {0u, 0xFFFFu});
}

// Passes on to 0x088CBC70 with the arguments (1, 0xFFFF).
void func_088CBE60(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088CBC70u, {1u, 0xFFFFu});
}

// Passes on to 0x088CD208 with the third argument as the second.
void func_088CD2F4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088CD208u, {argument(ctx, 0), argument(ctx, 2)});
}

// Copies what the virtual getters of the source (a1) answer into the record (a0): flags, numbers, a float and, for each
// of a2 entries, two words.
void func_088CD9C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    const auto get = [&](u32 slot) { return call_virtual(rt, ctx, source, slot, {source}); };
    // These calls also carry the source's table in a1.
    const auto get_with_table = [&](u32 slot) {
        return call_virtual(rt, ctx, source, slot, {source, word(rt, source)});
    };

    put8(rt, record + 1u, get(0x08u));
    set_flag_732(rt, record, 0u, get(0x0Cu));
    set_flag_732(rt, record, 1u, get_with_table(0x10u));
    set_flag_732(rt, record, 2u, get_with_table(0x14u));
    set_flag_732(rt, record, 3u, get_with_table(0x3Cu));
    set_flag_732(rt, record, 4u, get_with_table(0x40u));
    set_flag_732(rt, record, 5u, get_with_table(0x44u));
    set_flag_732(rt, record, 6u, get_with_table(0x48u));
    set_flag_732(rt, record, 7u, get_with_table(0x4Cu));
    put8(rt, record + 2u, get_with_table(0x18u));
    put16(rt, record + 4u, get(0x1Cu));
    put(rt, record + 8u, get(0x20u));
    put(rt, record + 0xCu, get(0x24u));
    put(rt, record + 0x10u, get(0x28u));
    put(rt, record + 0x14u, get(0x2Cu));
    put(rt, record + 0x18u, get(0x30u));
    const u32 float_getter = word(rt, word(rt, source) + 0x50u);
    put_float(rt, record + 0x9Cu, call_float(rt, ctx, float_getter, {source}));
    set_flag_732(rt, record + 0xA0u, 0u, get(0x54u));
    put8(rt, record + 0xA1u, get_with_table(0x58u));
    set_flag_732(rt, record + 0xA0u, 16u, get(0x5Cu));
    set_flag_732(rt, record + 0xA0u, 17u, get_with_table(0x60u));

    for (s32 index = 0; index < count; ++index) {
        const u32 entry = record + static_cast<u32>(index) * 4u;
        put(rt, entry + 0x1Cu, call_virtual(rt, ctx, source, 0x34u, {source, static_cast<u32>(index)}));
        put(rt, entry + 0x5Cu, call_virtual(rt, ctx, source, 0x38u, {source, static_cast<u32>(index)}));
    }
}

// The 64-bit field at +8 of the object at a0+4, 0 without one.
void func_088CE3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    if (object == 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    give_pair(ctx, word(rt, object + 8u), word(rt, object + 0xCu));
}

// The 64-bit field at +0x10 of the object at a0+4, 0 without one.
void func_088CE50C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    if (object == 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    give_pair(ctx, word(rt, object + 0x10u), word(rt, object + 0x14u));
}

// The 64-bit field at +0x6C0 of the object at a0+4.
void func_088CE810(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    give_pair(ctx, word(rt, object + 0x6C0u), word(rt, object + 0x6C4u));
}

} // namespace st_088C98E4
} // namespace gt::game

GT_DECOMP(0x088C98E4u, gt::game::st_088C98E4::func_088C98E4, gt::ReturnKind::Word);
GT_DECOMP(0x088C9F48u, gt::game::st_088C98E4::func_088C9F48, gt::ReturnKind::Word);
GT_DECOMP(0x088CAC4Cu, gt::game::st_088C98E4::func_088CAC4C, gt::ReturnKind::Word);
GT_DECOMP(0x088CB26Cu, gt::game::st_088C98E4::func_088CB26C, gt::ReturnKind::Word);
GT_DECOMP(0x088CBE54u, gt::game::st_088C98E4::func_088CBE54, gt::ReturnKind::Word);
GT_DECOMP(0x088CBE60u, gt::game::st_088C98E4::func_088CBE60, gt::ReturnKind::Word);
GT_DECOMP(0x088CD2F4u, gt::game::st_088C98E4::func_088CD2F4, gt::ReturnKind::Word);
GT_DECOMP(0x088CD9C8u, gt::game::st_088C98E4::func_088CD9C8, gt::ReturnKind::Word);
GT_DECOMP(0x088CE3CCu, gt::game::st_088C98E4::func_088CE3CC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088CE50Cu, gt::game::st_088C98E4::func_088CE50C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088CE810u, gt::game::st_088C98E4::func_088CE810, gt::ReturnKind::DoubleWord);
