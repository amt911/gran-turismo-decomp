// Structured rewrites of functions from 08905000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Same body as 0x08902C00 (a0 = output pair, a1 = object, a2/a3/t0 = three geometry structs): measures the gap through
// 0x08905594 and the 0x08B4xxxx vector helpers, writes (length, wrapped distance or -1) to the output and returns it.
GT_FUNCTION(0x08905000u, func_08905000, Void, (Game &game, Ptr<Object_08905000> output, Ptr<Object_08903350> object, Ptr<Object_08905000_2> first, Ptr<Object_08905000_3> second, Ptr<Object_08905000_4> third)) {
    Frame frame(game, 0xB0u);
    const u32 record = frame.at(0x48u);

    const u32 first_hit = func_08905594(game, record, first, address_of(second->f0), address_of(third->f0), second + 0xCu, third + 0xCu);
    if (first_hit == 0u) {
        if (func_08905594(game, record, first, address_of(second->fC), address_of(third->fC), address_of(second->f18), address_of(third->f18)) == 0u) {
            output->f0 = 0.0f;
            output->f4 = -1.0f;
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(float_at(game, record + 8u)) < float_of(0x7F7FFFFFu)) {
        const float limit = second->f24;
        const float span = object->f14;
        float end = third->f24;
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
        put_float(game, scratch + 8u, third->fC.f8 - third->f0.f8);
        put_float(game, tail + 8u, second->fC.f8 - second->f0.f8);
        put_float(game, tail, second->fC.f0 - second->f0.f0);
        put_float(game, scratch, third->fC.f0 - third->f0.f0);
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
        put_float(game, tail + 8u, second->f18.z - second->fC.f8);
        put_float(game, scratch + 8u, third->f18.z - third->fC.f8);
        put_float(game, tail, second->f18.x - second->fC.f0);
        put_float(game, scratch, third->f18.x - third->fC.f0);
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
    output->f0 = length;
    output->f4 = wrapped;
}

} // namespace gt::game
