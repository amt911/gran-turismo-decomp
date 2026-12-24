// Structured rewrites of functions from 08905000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08905000 {

using namespace gt::game::structured;

// Same body as 0x08902C00 (a0 = output pair, a1 = object, a2/a3/t0 = three geometry structs): measures the gap through
// 0x08905594 and the 0x08B4xxxx vector helpers, writes (length, wrapped distance or -1) to the output and returns it.
void func_08905000(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const u32 record = frame.at(0x48u);

    const u32 first_hit = call(rt, ctx, 0x08905594u, {record, first, second, third, second + 0xCu, third + 0xCu});
    if (first_hit == 0u) {
        if (call(rt, ctx, 0x08905594u, {record, first, second + 0xCu, third + 0xCu, second + 0x18u, third + 0x18u}) == 0u) {
            put_float(rt, output, 0.0f);
            put_float(rt, output + 4u, -1.0f);
            give(ctx, output);
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(float_at(rt, record + 8u)) < float_of(0x7F7FFFFFu)) {
        const float limit = float_at(rt, second + 0x24u);
        const float span = float_at(rt, object + 0x14u);
        float end = float_at(rt, third + 0x24u);
        if (end < limit) end += span;
        const float fraction = float_at(rt, record);
        wrapped = limit + (end - limit) * fraction;
        if (span < wrapped) wrapped -= span;
    }
    float length;
    if (first_hit != 0u) {
        const u32 scratch = frame.at(0x24u);
        const u32 tail = frame.at(0x54u);
        const u32 mid = frame.at(0x30u);
        const u32 second_end = frame.at(0x3Cu);
        const u32 measure = frame.at(0x60u);
        put_float(rt, scratch + 8u, float_at(rt, third + 0x14u) - float_at(rt, third + 8u));
        put_float(rt, tail + 8u, float_at(rt, second + 0x14u) - float_at(rt, second + 8u));
        put_float(rt, tail, float_at(rt, second + 0xCu) - float_at(rt, second));
        put_float(rt, scratch, float_at(rt, third + 0xCu) - float_at(rt, third));
        put(rt, tail + 4u, 0u);
        put(rt, scratch + 4u, 0u);
        call(rt, ctx, 0x08B4AA68u, {scratch, scratch, tail});
        put_float(rt, mid, float_at(rt, scratch));
        put_float(rt, mid + 4u, float_at(rt, scratch + 4u));
        put_float(rt, mid + 8u, float_at(rt, scratch + 8u));
        call(rt, ctx, 0x08B4A5E8u, {mid}, {float_at(rt, record)});
        put_float(rt, second_end, float_at(rt, tail));
        put_float(rt, second_end + 4u, float_at(rt, tail + 4u));
        put_float(rt, second_end + 8u, float_at(rt, tail + 8u));
        call(rt, ctx, 0x08B4AA34u, {second_end, second_end, mid});
        put_float(rt, measure, float_at(rt, second_end));
        put_float(rt, measure + 4u, float_at(rt, second_end + 4u));
        put_float(rt, measure + 8u, float_at(rt, second_end + 8u));
        const float squared = call_float(rt, ctx, 0x08B4A720u, {measure});
        length = std::sqrt(squared) * (float_at(rt, record + 4u) - 1.0f);
    } else {
        const u32 scratch = frame.at(0u);
        const u32 tail = frame.at(0x54u);
        const u32 mid = frame.at(0xCu);
        const u32 second_end = frame.at(0x18u);
        const u32 measure = frame.at(0x60u);
        put_float(rt, tail + 8u, float_at(rt, second + 0x20u) - float_at(rt, second + 0x14u));
        put_float(rt, scratch + 8u, float_at(rt, third + 0x20u) - float_at(rt, third + 0x14u));
        put_float(rt, tail, float_at(rt, second + 0x18u) - float_at(rt, second + 0xCu));
        put_float(rt, scratch, float_at(rt, third + 0x18u) - float_at(rt, third + 0xCu));
        put(rt, tail + 4u, 0u);
        put(rt, scratch + 4u, 0u);
        call(rt, ctx, 0x08B4AA68u, {scratch, scratch, tail});
        put_float(rt, mid, float_at(rt, scratch));
        put_float(rt, mid + 4u, float_at(rt, scratch + 4u));
        put_float(rt, mid + 8u, float_at(rt, scratch + 8u));
        call(rt, ctx, 0x08B4A5E8u, {mid}, {float_at(rt, record)});
        put_float(rt, second_end, float_at(rt, tail));
        put_float(rt, second_end + 4u, float_at(rt, tail + 4u));
        put_float(rt, second_end + 8u, float_at(rt, tail + 8u));
        call(rt, ctx, 0x08B4AA34u, {second_end, second_end, mid});
        put_float(rt, measure, float_at(rt, second_end));
        put_float(rt, measure + 4u, float_at(rt, second_end + 4u));
        put_float(rt, measure + 8u, float_at(rt, second_end + 8u));
        const float squared = call_float(rt, ctx, 0x08B4A720u, {measure});
        length = std::sqrt(squared) * float_at(rt, record + 4u);
    }
    put_float(rt, output, length);
    put_float(rt, output + 4u, wrapped);
    give(ctx, output);
}

// First entry (among the halfword count at +2) of the box object a0 whose 0x08909184 value for point a1 is >= 0, else -1.0f.
void func_08909348(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}});
    const u32 bounds = argument(ctx, 0);
    const u32 point = argument(ctx, 1);
    const float px = float_at(rt, point);
    if (px < float_at(rt, bounds + 0x28u)) {
        give_float(ctx, -1.0f);
        return;
    }
    const float py = float_at(rt, point + 4u);
    if (py < float_at(rt, bounds + 0x2Cu)) {
        give_float(ctx, -1.0f);
        return;
    }
    const float pz = float_at(rt, point + 8u);
    if (pz < float_at(rt, bounds + 0x30u)) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x34u) < px) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x38u) < py) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x3Cu) < pz) {
        give_float(ctx, -1.0f);
        return;
    }
    const u32 count = u16_at(rt, bounds + 2u);
    if (count == 0u) {
        give(ctx, count);
        give_float(ctx, -1.0f);
        return;
    }
    s32 index = 0;
    do {
        const u32 list = word(rt, bounds + 0x1Cu);
        const u32 item = word(rt, word(rt, bounds + 0x20u) + static_cast<u32>(index) * 4u);
        const float distance = call_float(rt, ctx, 0x08909184u, {item, point, list});
        ++index;
        if (0.0f <= distance) return;
    } while (index < signed_of(u16_at(rt, bounds + 2u)));
    give(ctx, 0u);  // the failed `index < count` test
    give_float(ctx, -1.0f);
}

} // namespace st_08905000
} // namespace gt::game

GT_DECOMP(0x08905000u, gt::game::st_08905000::func_08905000, gt::ReturnKind::Word);
GT_DECOMP(0x08909348u, gt::game::st_08905000::func_08909348, gt::ReturnKind::Float);
