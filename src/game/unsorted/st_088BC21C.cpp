// Structured rewrites of functions from 088BC21C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BC21C {

using namespace gt::game::structured;

namespace {

// A tail call with one float argument in f12.
static void float_call_tail_531(AllegrexContext &ctx, float value, u32 target, std::initializer_list<u32> arguments) {
    ctx.fpr[12] = value;
    tail_call(ctx, target, arguments);
}

} // namespace

// a0 = self (state = self[0x24], object = self[0x2C]): countdown at state+0xA3. When state bytes 0xF and 0x6D are zero and
// state[0x6E] < 60, an odd word at object raises the count up to 180 while the squared distance between object and
// self[8] reaches 10000, otherwise lowers it; reaching zero (or an early exit) zeroes it and tail-calls 088BB5A0(state).
void func_088BC21C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = word(rt, self + 0x24u);
    const u32 object = word(rt, self + 0x2Cu);
    if (u8_at(rt, state + 0xFu) != 0u) {
        put8(rt, state + 0xA3u, 0u);
        give(ctx, state);
        tail_call(ctx, 0x088BB5A0u, {state});
        return;
    }
    if (u8_at(rt, state + 0x6Du) != 0u) {
        put8(rt, state + 0xA3u, 0u);
        give(ctx, state);
        tail_call(ctx, 0x088BB5A0u, {state});
        return;
    }
    if (u8_at(rt, state + 0x6Eu) >= 0x3Cu) {
        put8(rt, state + 0xA3u, 0u);
        give(ctx, state);
        tail_call(ctx, 0x088BB5A0u, {state});
        return;
    }
    if ((word(rt, object) & 1u) != 0u) {
        const u32 other = word(rt, self + 8u);
        const float across = float_at(rt, object + 0x14u) - float_at(rt, other + 0x10u);
        const float along = float_at(rt, object + 0x1Cu) + float_at(rt, other + 0x14u);
        const float distance2 = across * across + along * along;
        if (10000.0f <= distance2) {
            const u32 count = u8_at(rt, state + 0xA3u);
            if (count < 180u) {
                put8(rt, state + 0xA3u, count + 1u);
                give(ctx, count + 1u);
                return;
            }
            give(ctx, count);
            return;
        }
    }
    const u32 count = u8_at(rt, state + 0xA3u);
    if (count != 0u) {
        put8(rt, state + 0xA3u, count - 1u);
        give(ctx, count - 1u);
        if (count != 1u) return;
    }
    give(ctx, state);
    tail_call(ctx, 0x088BB5A0u, {state});
}

// A float from the state record at word(self+0x24): the record's +0xA5 state (3/9 give 5.0; 4 with +0x14 set compares the
// float at word(self+8)+0x6C4 with 5.0; otherwise the +0x0F/+0x6D mode picks a tail call of 0x088BB704 / 0x088BB780 with
// f12 = that float and (a0 = [self+0x18], a1 = self+4)), then the +0x08 countdown and the +0x0E kind give an addition,
// and a nonzero +0x52 byte accepted by 0x088B1A18 adds byte * 0.33333f.
void func_088BC31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 relative = self + 4u;
    const u32 object = word(rt, self + 0x18u);
    const u32 record = word(rt, self + 0x24u);
    const u32 state = u8_at(rt, record + 0xA5u);
    if (state == 3u || state == 9u) {
        give_float(ctx, float_of(0x40A00000u));
        return;
    }
    if (state == 4u && u8_at(rt, record + 0x14u) != 0u) {
        const float limit = float_at(rt, word(rt, relative + 4u) + 0x6C4u);
        give_float(ctx, limit < float_of(0x41055556u) ? float_of(0x40A00000u) : float_of(0x41200000u));
        return;
    }
    const u32 mode = u8_at(rt, record + 0x0Fu);
    if (mode != 0u) {
        if (mode == 1u) {
            give_float(ctx, float_of(0x41200000u));
            return;
        }
        const s32 flag = s8_at(rt, object + 0x95u);
        const u32 scale_object = word(rt, relative + 4u);
        if (flag != 0) {
            give_float(ctx, float_of(0x41200000u));
            float_call_tail_531(ctx, float_at(rt, scale_object + 0x6C4u), 0x088BB780u, {object, relative});
        } else {
            float_call_tail_531(ctx, float_at(rt, scale_object + 0x6C4u), 0x088BB704u, {object, relative});
        }
        return;
    }
    if (u8_at(rt, record + 0x6Du) != 0u) {
        const s32 flag = s8_at(rt, object + 0x95u);
        const u32 scale_object = word(rt, relative + 4u);
        if (flag != 0) {
            give_float(ctx, float_of(0x41200000u));
            float_call_tail_531(ctx, float_at(rt, scale_object + 0x6C4u), 0x088BB780u, {object, relative});
        } else {
            float_call_tail_531(ctx, float_at(rt, scale_object + 0x6C4u), 0x088BB704u, {object, relative});
        }
        return;
    }
    const s32 flag = s8_at(rt, object + 0x95u);
    const u32 scale_object = word(rt, relative + 4u);
    float result = flag != 0 ? call_float(rt, ctx, 0x088BB780u, {object, relative}, {float_at(rt, scale_object + 0x6C4u)})
                             : call_float(rt, ctx, 0x088BB704u, {object, relative}, {float_at(rt, scale_object + 0x6C4u)});
    const s32 gate = s32_at(rt, record + 8u);
    const s32 remaining = gate < 0x7531 ? (gate > 0 ? gate : 0) : 0x7530;
    if (u8_at(rt, record + 0x0Eu) == 0u) {
        if (remaining > 0) {
            const s32 value = 5000 - remaining / 3;
            if (value > 0) result = result + (static_cast<float>(value) * 200.0f) / float_of(0x459C4000u);
        }
    } else {
        if (remaining > 0) {
            const s32 value = 2000 - remaining / 3;
            if (value > 0) result = result + (static_cast<float>(value) * 40.0f) / float_of(0x44FA0000u);
        }
    }
    const u32 amount = u8_at(rt, record + 0x52u);
    if (amount == 0u) {
        give_float(ctx, result);
        return;
    }
    const u32 accepted = call(rt, ctx, 0x088B1A18u, {word(rt, self), u8_at(rt, record + 0x0Eu)});
    if (accepted != 0u) {
        give_float(ctx, result);
        return;
    }
    give(ctx, amount);
    give_float(ctx, result + static_cast<float>(amount) * float_of(0x3EAAD65Cu));
}

// A float from `object` (+0x12 direction, +0x18/+0x20 tilt, +0x20 bound), `record` (+0x2C blend), `holder` (table object and
// +4 inner), `scaling` (+0x1AC) and `term_argument`: blends the 0x0894268C(…, 0 or 2, direction) lookups with the record's
// blend (halved when the inner +0x578 or table +0x13E2 byte is set), tilts it with 0x08B498AC, and with a positive +0x1AC
// blends in 0x088BB4B8(direction, scaling, term_argument, f12 = sqrt).
void func_088BD6BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 scaling = argument(ctx, 3);
    const u32 term_argument = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 inner = word(rt, holder + 4u);
    float weight = float_at(rt, record + 0x2Cu);
    const bool halve = inner != 0u && s8_at(rt, inner + 0x578u) != 0;
    const u32 table_object = word(rt, holder);
    if (s8_at(rt, table_object + 0x13E2u) != 0 || halve) weight = psp_mul(weight + 0.5f, 0.5f);
    const u32 direction = static_cast<u32>(s8_at(rt, object + 0x12u));
    const u32 mode0 = call(rt, ctx, 0x0894268Cu, {table_object, 0u, direction});
    const float mode0_head = float_at(rt, mode0);
    const float mode0_element = float_at(rt, mode0 + 4u * direction + 8u);
    const u32 mode2 = call(rt, ctx, 0x0894268Cu, {table_object, 2u, direction});
    const float mode2_head = float_at(rt, mode2);
    const float mode2_element = float_at(rt, mode2 + 4u * direction + 8u);
    const float first = psp_mul(mode0_element, mode0_head);
    const float second = psp_mul(mode2_element, mode2_head);
    const float inverse = 1.0f - weight;
    const float blended = psp_mul(weight, first);
    const float other = psp_mul(inverse, second);
    const float scale = float_at(rt, word(rt, holder) + 0x1350u);
    float result = psp_mul(blended, scale) + psp_mul(other, scale);
    if (halve) result = psp_mul(result, float_of(0x3F666666u));
    const float tilt = float_at(rt, object + 0x18u);
    const float bound = float_at(rt, object + 0x20u);
    if (0.0f <= tilt) {
        if (bound < 0.0f) {
            call(rt, ctx, 0x08B498ACu, {frame.at(4u), frame.at(0u)}, {bound});
            const float low = float_at(rt, frame.at(0u));
            const float high = float_at(rt, frame.at(4u));
            result = psp_mul(result, low) + psp_mul(high, float_of(0xC11CCCCDu));
        }
        result = psp_mul(result, tilt);
    } else {
        if (0.0f < bound) {
            call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {bound});
            const float low = float_at(rt, frame.at(4u));
            const float high = float_at(rt, frame.at(0u));
            result = psp_mul(result, low) + psp_mul(high, float_of(0x411CCCCDu));
        }
        result = psp_mul(result, -tilt);
    }
    const float object_scale = float_at(rt, scaling + 0x1ACu);
    if (0.0f < object_scale) {
        const float root = result < 0.0f ? 0.0f : std::sqrt(result);
        const float term = call_float(rt, ctx, 0x088BB4B8u, {direction, scaling, term_argument}, {root});
        float factor = (1.0f - object_scale) + psp_mul(object_scale, term);
        if (factor < float_of(0x3DCCCCCDu)) factor = float_of(0x3DCCCCCDu);
        result = psp_mul(result, factor);
    }
    give_float(ctx, result);
}

// Sets up a probe record at frame + 0x18 from (x, y, z) (f12-f14) and the id words from the caller's stack (sp + 0xC0/+0xC4),
// calls method +8 of `object` (a0) with it; when the probe hits (byte +0x44) writes zeros to the outputs and answers 0, else
// writes height, flag, kind and type to a1, t2, t0, t1, the two slopes to a2 and t3, and answers 1.
void func_088C58F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 height_out = argument(ctx, 1);
    const u32 slope_out = argument(ctx, 2);
    const u32 third_out = argument(ctx, 3);
    const u32 kind_out = argument(ctx, 4);
    const u32 type_out = argument(ctx, 5);
    const u32 flag_out = argument(ctx, 6);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const float angle = float_argument(ctx, 3);
    GuestFrame frame(ctx, 0xC0u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0x84u}, {30u, 0x80u}, {23u, 0x7Cu}, {22u, 0x78u}, {21u, 0x74u}, {20u, 0x70u},
                       {19u, 0x6Cu}, {18u, 0x68u}, {17u, 0x64u}, {16u, 0x60u}});
    const u32 id_low = frame.at(0xC0u);  // the caller's stack words
    const u32 id_high = frame.at(0xC4u);
    const u32 record = frame.at(0x18u);
    const u32 pair = frame.at(0x10u);
    put(rt, frame.at(0x50u), third_out);
    call(rt, ctx, 0x089545BCu, {record});
    put(rt, frame.at(0x48u), id_low);
    put(rt, frame.at(0x4Cu), id_high);
    put_float(rt, frame.at(0x20u), -y);
    put(rt, pair, id_low);
    put(rt, frame.at(0x14u), id_high);
    put_float(rt, frame.at(0x18u), x);
    put_float(rt, frame.at(0x1Cu), z);
    call_virtual(rt, ctx, object, 8u, {object, record});
    const u32 probe_low = word(rt, frame.at(0x48u));
    const u32 probe_high = word(rt, frame.at(0x4Cu));
    const u32 hit_flag = u8_at(rt, frame.at(0x44u));
    put(rt, word(rt, frame.at(0x50u)), 0u);
    put(rt, pair, probe_low);
    put(rt, frame.at(0x14u), probe_high);
    put(rt, slope_out, 0u);
    if (hit_flag != 0u) {
        put(rt, height_out, 0u);
        put(rt, flag_out, 0u);
        put(rt, kind_out, 0u);
        put(rt, type_out, 0u);
        give(ctx, 0u);
        return;
    }
    const u32 low_bit = u8_at(rt, frame.at(0x47u)) & 1u;
    const float centre = float_at(rt, frame.at(0x24u));
    put_float(rt, height_out, centre);
    constexpr float kHalf = 0.5f;
    put(rt, flag_out, low_bit);
    const u32 kind = call(rt, ctx, 0x08954618u, {record});
    const u32 type_byte = u8_at(rt, frame.at(0x46u));
    put(rt, kind_out, kind);
    const float sine = call_float(rt, ctx, 0x08B49CC8u, {}, {angle});
    put(rt, type_out, type_byte);
    const float cosine = call_float(rt, ctx, 0x08B499B8u, {}, {angle});
    const float sin_half = psp_mul(sine, kHalf);
    const float cos_half = psp_mul(cosine, kHalf);
    const float corner1 = call_float(rt, ctx, 0x088C5834u, {object, pair, frame.at(0u)}, {x - sin_half, y + cos_half, z});
    const float corner2 = call_float(rt, ctx, 0x088C5834u, {object, pair, frame.at(4u)}, {x + sin_half, y - cos_half, z});
    const float corner3 = call_float(rt, ctx, 0x088C5834u, {object, pair, frame.at(8u)}, {x - cos_half, y - sin_half, z});
    const float corner4 = call_float(rt, ctx, 0x088C5834u, {object, pair, frame.at(0xCu)}, {x + cos_half, y + sin_half, z});
    const u32 flag1 = word(rt, frame.at(0u));
    const u32 flag2 = word(rt, frame.at(4u));
    const u32 flag3 = word(rt, frame.at(8u));
    const u32 flag4 = word(rt, frame.at(0xCu));
    if (flag1 != 0u && flag2 != 0u) {
        give(ctx, 0u);
        return;
    }
    if (flag3 != 0u && flag4 != 0u) {
        give(ctx, 0u);
        return;
    }
    float first;
    if (flag1 != 0u) first = call_float(rt, ctx, 0x08B4A430u, {}, {centre - corner2, kHalf});
    else if (flag2 != 0u) first = call_float(rt, ctx, 0x08B4A430u, {}, {corner1 - centre, kHalf});
    else first = call_float(rt, ctx, 0x08B4A430u, {}, {corner1 - corner2, 1.0f});
    put_float(rt, slope_out, first);
    float second;
    if (flag3 != 0u) second = call_float(rt, ctx, 0x08B4A430u, {}, {centre - corner4, kHalf});
    else if (flag4 != 0u) second = call_float(rt, ctx, 0x08B4A430u, {}, {corner3 - centre, kHalf});
    else second = call_float(rt, ctx, 0x08B4A430u, {}, {corner3 - corner4, 1.0f});
    put_float(rt, word(rt, frame.at(0x50u)), second);
    give(ctx, 1u);
}

} // namespace st_088BC21C
} // namespace gt::game

GT_DECOMP(0x088BC21Cu, gt::game::st_088BC21C::func_088BC21C, gt::ReturnKind::Word);
GT_DECOMP(0x088BC31Cu, gt::game::st_088BC21C::func_088BC31C, gt::ReturnKind::Float);
GT_DECOMP(0x088BD6BCu, gt::game::st_088BC21C::func_088BD6BC, gt::ReturnKind::Float);
GT_DECOMP(0x088C58F0u, gt::game::st_088BC21C::func_088C58F0, gt::ReturnKind::Word);
