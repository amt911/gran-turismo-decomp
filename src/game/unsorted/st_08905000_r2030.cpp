// Structured rewrites of functions from 08905000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Same body as 0x08902C00 (a0 = output pair, a1 = object, a2/a3/t0 = three geometry structs): measures the gap through
// 0x08905594 and the 0x08B4xxxx vector helpers, writes (length, wrapped distance or -1) to the output and returns it.
GT_FUNCTION(0x08905000u, func_08905000, Void, (Game &game, u32 output, u32 object, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0xB0u);
    const u32 record = frame.at(0x48u);

    const u32 first_hit = func_08905594(game, record, first, second, third, second + 0xCu, third + 0xCu);
    if (first_hit == 0u) {
        if (func_08905594(game, record, first, second + 0xCu, third + 0xCu, second + 0x18u, third + 0x18u) == 0u) {
            put_float(game, output, 0.0f);
            put_float(game, output + 4u, -1.0f);
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(float_at(game, record + 8u)) < float_of(0x7F7FFFFFu)) {
        const float limit = float_at(game, second + 0x24u);
        const float span = float_at(game, object + 0x14u);
        float end = float_at(game, third + 0x24u);
        if (end < limit) end += span;
        const float fraction = float_at(game, record);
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
        put_float(game, scratch + 8u, float_at(game, third + 0x14u) - float_at(game, third + 8u));
        put_float(game, tail + 8u, float_at(game, second + 0x14u) - float_at(game, second + 8u));
        put_float(game, tail, float_at(game, second + 0xCu) - float_at(game, second));
        put_float(game, scratch, float_at(game, third + 0xCu) - float_at(game, third));
        put(game, tail + 4u, 0u);
        put(game, scratch + 4u, 0u);
        func_08B4AA68(game, scratch, scratch, tail);
        put_float(game, mid, float_at(game, scratch));
        put_float(game, mid + 4u, float_at(game, scratch + 4u));
        put_float(game, mid + 8u, float_at(game, scratch + 8u));
        func_08B4A5E8(game, mid, float_at(game, record));
        put_float(game, second_end, float_at(game, tail));
        put_float(game, second_end + 4u, float_at(game, tail + 4u));
        put_float(game, second_end + 8u, float_at(game, tail + 8u));
        func_08B4AA34(game, second_end, second_end, mid);
        put_float(game, measure, float_at(game, second_end));
        put_float(game, measure + 4u, float_at(game, second_end + 4u));
        put_float(game, measure + 8u, float_at(game, second_end + 8u));
        const float squared = func_08B4A720(game, measure);
        length = std::sqrt(squared) * (float_at(game, record + 4u) - 1.0f);
    } else {
        const u32 scratch = frame.at(0u);
        const u32 tail = frame.at(0x54u);
        const u32 mid = frame.at(0xCu);
        const u32 second_end = frame.at(0x18u);
        const u32 measure = frame.at(0x60u);
        put_float(game, tail + 8u, float_at(game, second + 0x20u) - float_at(game, second + 0x14u));
        put_float(game, scratch + 8u, float_at(game, third + 0x20u) - float_at(game, third + 0x14u));
        put_float(game, tail, float_at(game, second + 0x18u) - float_at(game, second + 0xCu));
        put_float(game, scratch, float_at(game, third + 0x18u) - float_at(game, third + 0xCu));
        put(game, tail + 4u, 0u);
        put(game, scratch + 4u, 0u);
        func_08B4AA68(game, scratch, scratch, tail);
        put_float(game, mid, float_at(game, scratch));
        put_float(game, mid + 4u, float_at(game, scratch + 4u));
        put_float(game, mid + 8u, float_at(game, scratch + 8u));
        func_08B4A5E8(game, mid, float_at(game, record));
        put_float(game, second_end, float_at(game, tail));
        put_float(game, second_end + 4u, float_at(game, tail + 4u));
        put_float(game, second_end + 8u, float_at(game, tail + 8u));
        func_08B4AA34(game, second_end, second_end, mid);
        put_float(game, measure, float_at(game, second_end));
        put_float(game, measure + 4u, float_at(game, second_end + 4u));
        put_float(game, measure + 8u, float_at(game, second_end + 8u));
        const float squared = func_08B4A720(game, measure);
        length = std::sqrt(squared) * float_at(game, record + 4u);
    }
    put_float(game, output, length);
    put_float(game, output + 4u, wrapped);
}

} // namespace gt::game
