// Structured rewrites of functions from 088B82DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088C.hpp"
#include "gt/types/088B.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = self (s = self[0x24]): fills the frame word at sp+0 with 088C50B8(&frame, self[0x1C], s[0x10]), then calls
// 088C50C4(&frame, 088C5324(&frame, frame.word == s[0x11] ? 0 : s[0x11])).
GT_FUNCTION(0x088BBDB8u, find_next_unmarked_record, Word, (Game &game, Ptr<Object_088BBC40> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088BBC70_inner> s = self->inner;
    GT_LOCAL(Object_088C50B8, frame_word, 0u);
    func_088C50B8(game, &frame_word, self->f1C, s->f10);
    const u32 value = frame_word.count == s->f11 ? 0u : u32(s->f11);
    const u32 result = skip_marked_records_forward(game, &frame_word.count, value);
    return func_088C50C4(game, pointer_cast<Object_088C50C4>(&frame_word), result);
}

// (s8 at a0+1 * 0.01 + 1.0, at least 0.1) * f12, returned in f0.
GT_FUNCTION(0x088BD23Cu, scale_by_percent_adjustment, Float, (Game &game, Ptr<Object_088BD23C> self, float scale)) {
    const s32 raw = self->percent_adjustment;
    float value = static_cast<float>(raw) * float_of(0x3C23D70Au) + 1.0f;
    if (value < float_of(0x3DCCCCCDu)) value = float_of(0x3DCCCCCDu);
    return value * scale;
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Tail call to 088BA30C with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x088BA418u, func_088BA418, Word, (Game &game)) {
    return initialize_static_objects_2(game, 1u, 0xFFFFu);
}

// a + (u16 at self+0x68 / 32768) * (b - a), floats a = f12, b = f13; returns f0.
GT_FUNCTION(0x088BB5C4u, lerp_by_random_value, Float, (Game &game, Ptr<Object_088BB57C> self, float a, float b)) {
    const u32 raw = self->random_seed;
    const float factor = static_cast<float>(raw) * float_of(0x38000000u);
    return a + factor * (b - a);
}

// a + (u16 at self+0x6A / 32768) * (b - a), floats a = f12, b = f13; returns f0.
GT_FUNCTION(0x088BB63Cu, lerp_by_second_random_value, Float, (Game &game, Ptr<Object_088BB57C> self, float a, float b)) {
    const u32 raw = self->second_random_seed;
    const float factor = static_cast<float>(raw) * float_of(0x38000000u);
    return a + factor * (b - a);
}

} // namespace gt::game
