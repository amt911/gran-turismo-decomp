// Structured rewrites of functions from 08AEF9CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEF9CC {

using namespace gt::game::structured;

} // namespace st_08AEF9CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AEF9CC;

// (index, column of the table): asks 0x08AEF8E4 for a row/column pair; on success returns the signed halfword of the
// table at 0x08D41AD0 (rows of 32, entries of 4 columns) as a float scaled by the float at 0x08CB615C, else 0.0.
GT_FUNCTION(0x08AEF9CCu, get_record_table_value, Float, (Game &game, u32 index, u32 table)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AEF8E4_1, local_0, 0u);
    GT_LOCAL(Object_08AEF8E4_2, local_4, 4u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 found = get_record_word_pair(game, index, &local_0, &local_4);
    const u32 row = local_0.f0;
    if (found == 0u) {
        return 0.0f;
    }
    const u32 column = local_4.f0;
    const u32 offset = (((row << 5) + column) * 4u + table) * 2u;
    const float converted = static_cast<float>(s16_at(game, &g_08D41AD0 + offset + 0xA4u));
    return converted * g_record_table_scale;
}

// (this): stores the vtable 0x08CD7000 at +0, allocates and zeroes a 0x330-byte state block at 0x08B62344 (stored at +4),
// then stores the lazily initialised singleton 0x08D77278 (guard 0x08D77270, first use sets 0x08CD7018) at +8.
GT_FUNCTION(0x08AF1FC0u, construct_list_state_holder, Void, (Game &game, Ptr<Object_08AF11A0> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 0xCu}});
    self->method_table = methods_08CD7000;
    const Ptr<Object_08AF12D0_result> block = static_cast<u32>(operator_new(game, 0x330u));
    block->f4 = 0u;
    block->f8 = 0u;
    block->fC = 0u;
    block->f10 = 0u;
    block->f14 = 0u;
    for (u32 index = 0u; index < 0x20u; ++index) {
        block->layers[index].f0 = 0u;
        block->layers[index].slot.f0 = 0u;
        block->layers[index].mask = 0u;
    }
    block->shared_mask = 0xFFFFFFFFu;
    block->f313 = 1u;
    block->text = text_08CB4AA8;
    block->layer_count = 0u;
    block->f29C = 0u;
    block->f2A0 = 0u;
    block->f2A4 = 0u;
    block->f2A8 = 0u;
    block->f2B0 = 0u;
    block->shared_object = 0u;
    block->f2B8 = 0u;
    block->f2BC = 0u;
    block->f310 = 0u;
    block->f311 = 1u;
    block->f312 = 1u;
    block->colour[2u] = 0.0f;
    block->colour[1u] = 0.0f;
    block->colour[0u] = 0.0f;
    self->draw_data = block;
    constexpr u32 kGuard = &g_list_state_holder_is_ready;
    constexpr u32 kObject = &g_list_state_holder;
    if (s8_at(game, kGuard) == 0 && static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
        put(game, kObject, methods_08CD7018);
        cxa_guard_release(game, kGuard);
    }
    self->owner = kObject;
}

} // namespace gt::game

