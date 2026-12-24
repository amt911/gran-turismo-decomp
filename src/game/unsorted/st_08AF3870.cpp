// Structured rewrites of functions from 08AF3870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF3870 {

using namespace gt::game::structured;

namespace {

static void copy_vector_r301(Runtime &rt, u32 to, u32 from) {
    put(rt, to, word(rt, from));
    put(rt, to + 4u, word(rt, from + 4u));
    put(rt, to + 8u, word(rt, from + 8u));
}

static void copy_column_r301(Runtime &rt, u32 to, u32 from) {
    put_float(rt, to, float_at(rt, from));
    put_float(rt, to + 4u, float_at(rt, from + 0x10u));
    put_float(rt, to + 8u, float_at(rt, from + 0x20u));
}

static void look_at_r301(Runtime &rt, AllegrexContext &ctx, u32 view, u32 eye, u32 centre, u32 up, u32 stack) {
    const float up_z = float_at(rt, up + 8u);
    const float eye_x = float_at(rt, eye);
    const float eye_y = float_at(rt, eye + 4u);
    const float eye_z = float_at(rt, eye + 8u);
    const float centre_x = float_at(rt, centre);
    const float centre_y = float_at(rt, centre + 4u);
    const float centre_z = float_at(rt, centre + 8u);
    const float up_x = float_at(rt, up);
    const float up_y = float_at(rt, up + 4u);
    call(rt, ctx, 0x08B509ECu, {view}, {centre_x, centre_y, centre_z, eye_x, eye_y, eye_z, up_x, up_y, up_z});
    put_float(rt, stack, up_z);
}

} // namespace

// Fills the result (a0): 0x08AF56D8(sp, source + 0x40, offsets + 0xC, source[+0xC]) gives four floats copied to
// +0..+0xC; the three floats at offsets go to +0x10..+0x18 and the byte at +0x1C is cleared.
void func_08AF5CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 offsets = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AF56D8u, {frame.at(0u), source + 0x40u, offsets + 0xCu, u8_at(rt, source + 0xCu)});
    const float w = float_at(rt, frame.at(0u));
    const float x = float_at(rt, frame.at(4u));
    const float y = float_at(rt, frame.at(8u));
    const float z = float_at(rt, frame.at(0xCu));
    put_float(rt, result, w);
    put_float(rt, result + 4u, x);
    put_float(rt, result + 8u, y);
    put_float(rt, result + 0xCu, z);
    const float first = float_at(rt, offsets);
    put_float(rt, result + 0x10u, first);
    const float second = float_at(rt, offsets + 4u);
    put_float(rt, result + 0x14u, second);
    const float third = float_at(rt, offsets + 8u);
    put8(rt, result + 0x1Cu, 0u);
    put_float(rt, result + 0x18u, third);
}

// Forwards to 0x08B01D1C with eight register and four stack arguments; when group (a3) >= other group (t3) the two ends
// are passed swapped, with the side flipped (unless it is 2) and a vector built from the fourth stack word.
void func_08B01F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 side = argument(ctx, 2);
    const u32 group = argument(ctx, 3);
    const u32 first_word = argument(ctx, 4);
    const u32 second_word = argument(ctx, 5);
    const u32 position = argument(ctx, 6);
    const u32 other_group = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    const u32 other_first_word = word(rt, frame.at(0x50u));
    const u32 other_second_word = word(rt, frame.at(0x54u));
    const u32 other_position = word(rt, frame.at(0x58u));
    const u32 source = word(rt, frame.at(0x5Cu));
    if (signed_of(group) < signed_of(other_group)) {
        put(rt, frame.at(0u), other_first_word);
        put(rt, frame.at(4u), other_second_word);
        put(rt, frame.at(0xCu), source);
        put(rt, frame.at(8u), other_position);
        call(rt, ctx, 0x08B01D1Cu,
             {container, out, side, group, first_word, second_word, position, other_group});
    } else {
        const u32 converted = call(rt, ctx, 0x08C46D64u, {source});
        put(rt, frame.at(0x10u), converted);
        call(rt, ctx, 0x08BAE364u, {frame.at(0x14u), converted});
        const u32 swapped_side = side != 2u ? side ^ 1u : side;
        put(rt, frame.at(0u), first_word);
        put(rt, frame.at(4u), second_word);
        put(rt, frame.at(8u), position);
        put(rt, frame.at(0xCu), frame.at(0x14u));
        call(rt, ctx, 0x08B01D1Cu,
             {container, out, swapped_side, other_group, other_first_word, other_second_word, other_position, group});
    }
}

// Under the heap lock on 0x08D473C0, reads the record at [a0]->0xD4: when byte +0x29 is set, asks 0x08B09530(record) and
// 0x08B09530(a1); if both answer the same, clears byte +0x28, unlocks and answers 1, else unlocks and answers 0. When byte
// +0x29 is clear, runs 0x08B09298(record, a1), sets +0x29 = 1, clears +0x28, unlocks and answers 1.
void func_08B09C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {0x08D473C0u});
    const u32 record = word(rt, self) + 0xD4u;
    if (u8_at(rt, record + 0x29u) == 0u) {
        call(rt, ctx, 0x08B09298u, {record, key});
        put8(rt, record + 0x29u, 1u);
        call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
        put8(rt, record + 0x28u, 0u);
        give(ctx, 1u);
        return;
    }
    const u32 first = call(rt, ctx, 0x08B09530u, {record});
    const u32 second = call(rt, ctx, 0x08B09530u, {key});
    if (first == second) {
        call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
        put8(rt, record + 0x28u, 0u);
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
    give(ctx, 0u);
}

// (self, mode, a2, a3): object = 0x08B0A5F0(self, mode ^ 2); when non-null, answers its virtual +0xF0(object, mode == 2 ? a2 : -1, a3)
// (also left in v1), else 0.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 third = argument(ctx, 3);
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B0A5F0u, {argument(ctx, 0), mode});
        if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    }
    give_pair(ctx, answer, answer);
}

} // namespace st_08AF3870
} // namespace gt::game

GT_DECOMP(0x08AF5CE4u, gt::game::st_08AF3870::func_08AF5CE4, gt::ReturnKind::Word);
GT_DECOMP(0x08B01F0Cu, gt::game::st_08AF3870::func_08B01F0C, gt::ReturnKind::Word);
GT_DECOMP(0x08B09C78u, gt::game::st_08AF3870::func_08B09C78, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08AF3870::func_08B0A6E0, gt::ReturnKind::Word);
