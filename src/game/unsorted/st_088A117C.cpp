// Structured rewrites of functions from 088A117C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A117C {

using namespace gt::game::structured;

} // namespace st_088A117C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088A117C;

// Under the lock at *(this + 4) + 4, clears the two 0x34-byte arrays at this + 0x10 and this + 0x44 and the byte at +0x78,
// copies the 13 words at +0x10 to the buffer at *(this + 8) when there is one, then unlocks.
GT_FUNCTION(0x088A2274u, clear_both_blocks_locked, Word, (Game &game, Ptr<Object_088A0EB4> self)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self->heap + 4u);
        const u32 destination = self->f8;
        for (u32 offset = 0u; offset < 0x34u; offset += 4u) {
            put(game, self + 0x10u + offset, 0u);
            put(game, self + 0x44u + offset, 0u);
        }
        self->alternate_block_active = 0u;
        if (destination != 0u) {
            for (u32 offset = 0u; offset < 0x34u; offset += 4u)
                put(game, destination + offset, word(game, self + 0x10u + offset));
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self->heap + 4u));
}

// Resets the body at this + 0x270 (0x088AB024) and configures it with a, b, c, d (0x088AAC74, 0x088AAAE8, 0x088AAE08);
// returns 1.
GT_FUNCTION(0x088A37B0u, Class_08CC29A8_configure_and_queue_model_load, Word, (Game &game, Ptr<Object_088A3654> self, u32 first, Ptr<Object_088A37B0_2> second, u32 third, Ptr<Object_088A37B0_4> fourth)) {
    const Ptr<Object_088AA698> body = self + 0x270u;
    GT_FRAME(0x20u);
    func_088AB024(game, body);
    assign_shared_pairs_and_value(game, body, second, third);
    assign_values_and_counted_pointers(game, body, fourth);
    queue_model_load_job(game, body, first, address_of(self->car_parameter));
    return 1u;
}

// Sets the vtable at this + 0 to 0x08CC2BD0, then calls 0x08932448 on the three 0x180-byte records below this + 0x4B8
// (this + 0x338, +0x1B8, +0x38) unless the end record is this + 0x4B8 (or 0, impossible for a real address).
GT_FUNCTION(0x088A532Cu, destroy_three_record_blocks, Void, (Game &game, Ptr<Object_088A532C> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC2BD0;
    const u32 end_record = self + 0x38u;
    if (end_record != 0u && end_record != self + 0x4B8u) {
        for (u32 record = self + 0x338u, remaining = 3u; remaining != 0u; --remaining, record -= 0x180u)
            func_08932448(game);
    }
}

// Same as 0x088A532C: sets the vtable at this + 0 to 0x08CC2BD0 and calls 0x08932448 on the three 0x180-byte records below
// this + 0x4B8 unless the end record is this + 0x4B8.
GT_FUNCTION(0x088A5388u, Class_08CC2BD0_destroy, Void, (Game &game, Ptr<Object_088A532C> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC2BD0;
    const u32 end_record = self + 0x38u;
    if (end_record != 0u && end_record != self + 0x4B8u) {
        for (u32 record = self + 0x338u, remaining = 3u; remaining != 0u; --remaining, record -= 0x180u)
            func_08932448(game);
    }
}

} // namespace gt::game

