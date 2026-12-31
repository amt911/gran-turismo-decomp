// Structured rewrites of functions from 088D0B0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D0B0C {

using namespace gt::game::structured;

namespace {

// Copies `count` bytes (a multiple of 16) from `source` to `destination`, sixteen bytes at a time, as the original's
// unrolled word loop does for either alignment.
static void copy_bytes_535(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 offset = 0u; offset < count; offset += 16u) {
        const u32 w0 = word(rt, source + offset);
        const u32 w1 = word(rt, source + offset + 4u);
        const u32 w2 = word(rt, source + offset + 8u);
        const u32 w3 = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, w0);
        put(rt, destination + offset + 4u, w1);
        put(rt, destination + offset + 8u, w2);
        put(rt, destination + offset + 0xCu, w3);
    }
}

} // namespace

} // namespace st_088D0B0C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088D0B0C;

// (holder, f12 = scale): asks 0x088DB5C4(word(holder)); when that is zero returns f0 = scale, otherwise asks again and
// tail-calls 0x088FB0C8(answer, scale), with the answer still in v0.
GT_FUNCTION(0x088D2BC8u, wrap_by_selected_period, Float, (Game &game, Ptr<Object_088C9544_1> holder, float scale)) {
    GT_FRAME(0x20u);
    if (func_088DB5C4(game, holder->course) == 0u) {
        return scale;
    }
    const u32 answer = func_088DB5C4(game, holder->course);
    frame.close();
    return wrap_by_period_3(game, answer, scale);
}

// (self, value): lets the object at self->vtable[0x14C] answer virtual slot 0x2C(self, value); when that answer is
// non-null its virtual slot 0x18(answer, value) is the result, otherwise 0.
GT_FUNCTION(0x088D2C30u, query_through_helper, Word, (Game &game, Ptr<Object_088C9544_1> self, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> helper = word(game, self->course + 0x14Cu);
    const u32 answer = call_virtual(game, helper, 0x2Cu, {helper, value}).v0;
    u32 result = 0u;
    if (answer != 0u) result = call_virtual(game, answer, 0x18u, {answer, value}).v0;
    return result;
}

// (self, value, f12 = scale): f0 = 0 when 0x088DB5C4(word(self)) is zero; otherwise 0x088FAC80(&pair, second answer, value)
// with the scale, and f0 is the pair's word +4 clamped at zero from below.
GT_FUNCTION(0x088D2C8Cu, get_clamped_track_position, Float, (Game &game, Ptr<Object_088D2C8C> self, u32 value, float scale)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_088FAC80, local_0, 0u);
    if (func_088DB5C4(game, self->track) == 0u) {
        return 0.0f;
    }
    const Ptr<Object_08898918_1> second = func_088DB5C4(game, self->track);
    locate_point_on_track_pair(game, &local_0, second, value, scale);
    const float raw = local_0.track_position;
    return raw < 0.0f ? 0.0f : raw;
}

// (self): calls 0x08B09298(self + slot * 40) for slot = s8(self + 0x79) (wrapping to 0 and clearing it when it is 3 or
// more), then advances byte +0x79 and, while byte +0x78 is below 3, byte +0x78; v0 = the new +0x79.
GT_FUNCTION(0x088D45D8u, add_candidate_to_ring, Void, (Game &game, Ptr<Object_088D45D8> self, Ptr<Object_088D45D8_1> from)) {
    GT_FRAME(0x10u);
    const s32 pick = s8(self->f79);
    u32 index = static_cast<u32>(pick);
    if (pick >= 3) {
        self->f79 = 0u;
        index = 0u;
    }
    copy_ten_words(game, self + index * 40u, from);
    const s32 count = self->count;
    const u32 next = self->f79 + 1u;
    self->f79 = next;
    if (count < 3) self->count = static_cast<u32>(count + 1);
}

} // namespace gt::game
