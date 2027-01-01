// Structured rewrites of functions from 088A693C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A693C {

using namespace gt::game::structured;

namespace {

// Copies `bytes` (a multiple of 16) in 16-byte chunks: four words are read, then the four are written.
static void copy_chunks_r273(Game &game, u32 to, u32 from, u32 bytes) {
    const bool unaligned = ((to | from) & 3u) != 0u;
    for (u32 offset = 0u; offset < bytes; offset += 16u) {
        const u32 first = word(game, from + offset);
        const u32 second = word(game, from + offset + 4u);
        const u32 third = word(game, from + offset + 8u);
        const u32 fourth = word(game, from + offset + 12u);
        if (unaligned) {
            put_unaligned(game, to + offset, first);
            put_unaligned(game, to + offset + 4u, second);
            put_unaligned(game, to + offset + 8u, third);
            put_unaligned(game, to + offset + 12u, fourth);
        } else {
            put(game, to + offset, first);
            put(game, to + offset + 4u, second);
            put(game, to + offset + 8u, third);
            put(game, to + offset + 12u, fourth);
        }
    }
}

} // namespace

} // namespace st_088A693C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088A693C;

// `record` (a0), `buffer` (a1): clears `size` bytes of buffer (0x088A5740 gives the size, 0x08B36018 the memset), copies
// 0x30 bytes of record+4 and the 0x180-byte block record+0x38+384*(s8)(record+8) after it; returns buffer+size.
GT_FUNCTION(0x088A693Cu, serialize_selected_block, Word, (Game &game, Ptr<Object_088A693C> record, Ptr<u8> buffer)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    const u32 size = func_088A5740(game);
    gt_libc_memset(game, buffer, 0u, size);
    copy_chunks_r273(game, buffer, record + 4u, 0x30u);
    const s32 level = record->level;
    const u32 block = record + static_cast<u32>(level) * 384u + 0x30u;
    copy_chunks_r273(game, buffer + 0x30u, block + 8u, 0x180u);
    return buffer + size;
}

// Asks the object at +0xC (the other arguments passed on), or answers 0.0 without one.
GT_FUNCTION(0x088A8F70u, Class_08CC2CB8_get_first_car_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return 0.0f;
    return func_0895596C(game, object);
}

// Asks the object at +0xC (the other arguments passed on), or answers 0.0 without one.
GT_FUNCTION(0x088A8F90u, Class_08CC2CB8_get_second_car_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return 0.0f;
    return func_08955960(game, object);
}

// Asks the object at +0xC (the other arguments passed on), or answers 0.0 without one.
GT_FUNCTION(0x088A902Cu, Class_08CC2CB8_get_fourth_car_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return 0.0f;
    return func_08955334(game, object);
}

// Asks the object at +0xC (the other arguments passed on), or answers 0.0 without one.
GT_FUNCTION(0x088A93F0u, Class_08CC2CB8_query_car_or_zero, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return 0.0f;
    return func_08946688(game);
}

} // namespace gt::game

