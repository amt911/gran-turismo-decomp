// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x0888D5E4u, func_0888D5E4, Void, (Game &game, u32 manager, u32 holder, u32 ids, s32 total)) {
    Frame frame(game, 0x60u);
    if (total <= 0) return;

    for (s32 index = 0; index != total; ++index, ids += 2u) {
        const u32 id = u16_at(game, ids);
        const u32 record = func_088DA788(game, word(game, manager + 4u), id);
        const float measured = float_at(game, record);
        const u32 block = func_0889414C(game, word(game, manager + 0xCu));
        if (word(game, block) != 1u) continue;

        const float low = static_cast<float>(static_cast<s32>(func_088D6218(game, holder, 0u)));
        const float high = static_cast<float>(static_cast<s32>(func_088D6218(game, holder, 1u)));
        const u32 entry = func_088DCD28(game, word(game, manager + 4u), id);
        const s32 samples = static_cast<s32>(call_virtual(game, entry, 0x8Cu, {entry}).v0);
        if (samples > 0) {
            put(game, frame.at(0x10u), 1u);
            for (s32 sample = 0; sample != samples; ++sample) {
                const u32 object = func_088DCD28(game, word(game, manager + 4u), id);
                call_virtual(game, object, 0xA0u, {object, frame.at(0u), static_cast<u32>(sample)});
                const float value =
                    func_088D2C8C(game, word(game, word(game, manager + 4u) + 0x61Cu), frame.at(0u), measured);
                if (value < low) put(game, frame.at(0x10u), 0u);
                if (high < value) put(game, frame.at(0x10u), 0u);
            }
            if (word(game, frame.at(0x10u)) == 0u) continue;
        }

        const u32 object = func_088DCD28(game, word(game, manager + 4u), id);
        call_virtual(game, object, 0x24u, {frame.at(0u), object});
        const float x = float_at(game, frame.at(0u));
        const float y = float_at(game, frame.at(4u));
        const float z = float_at(game, frame.at(8u));
        const float length = std::sqrt(x * x + y * y + z * z);
        const s32 scaled = trunc_w_s(length / std::bit_cast<float>(0x3E8E38E4u) * std::bit_cast<float>(0x42480000u));
        u32 sum = word(game, record + 0x74u);
        const u32 second = func_088DB2C8(game, word(game, manager + 4u), id);
        sum += static_cast<u32>(scaled);
        func_0888C228(game, manager, record, sum, second);
        put8(game, word(game, word(game, manager + 4u) + 0x618u), 0u);
        func_0888D088(game, manager, holder, id, sum, 0u);
    }
}

} // namespace gt::game
