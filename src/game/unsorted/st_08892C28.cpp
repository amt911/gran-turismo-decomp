// Structured rewrites of functions from 08892C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08892C28 {

using namespace gt::game::structured;

namespace {


// Puts values into the saved registers (and the frame pointer) that the callees store on their stacks; restores them at the end.
struct HeldRegisters_r2007 {
    AllegrexContext &context;
    u32 saved[8];
    u32 frame_pointer;
    explicit HeldRegisters_r2007(AllegrexContext &ctx) : context(ctx), saved{}, frame_pointer(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = ctx.gpr[16u + i];
    }
    ~HeldRegisters_r2007() {
        for (unsigned i = 0u; i < 8u; ++i) context.gpr[16u + i] = saved[i];
        context.gpr[30] = frame_pointer;
    }
    void s(unsigned n, u32 value) { context.gpr[16u + n] = value; }
    void fp(u32 value) { context.gpr[30] = value; }
};

} // namespace

} // namespace st_08892C28
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08892C28;

// Writes the signed halfword signed_value to the bit writer at self+0x28 through 0x08B1CA60: a 3-bit size class, a 1-bit sign,
// then the magnitude in `width` bits. Returns what the final call returns.
GT_FUNCTION(0x08894CC8u, write_packed_halfword, Void, (Game &game, Ptr<Object_08894B70> self, u32 signed_value)) {
    const Ptr<Object_08B1C920> writer = address_of(self->bit_stream);
    s32 magnitude = static_cast<s16>(signed_value);
    u32 unused_argument = signed_value;  // what the first call receives in the register the value skips
    u32 width = 1u;
    {
        GT_FRAME(0x20u);
        u32 negative = 0u;
        if (magnitude < 0) {
            magnitude = static_cast<s16>(0u - static_cast<u32>(magnitude));
            negative = 1u;
        }
        u32 size_class = 0u;
        if (magnitude >= 2) {
            s32 step = 2;
            for (;;) {
                magnitude = static_cast<s16>(static_cast<u32>(magnitude) - static_cast<u32>(step));
                width += 2u;
                step = static_cast<s32>(1u << width);
                if (magnitude < step) break;
            }
            unused_argument = static_cast<u32>(step);
            size_class = width >> 1;
        }
        write_bits(game, writer, unused_argument, size_class, 0u, 3u);
        write_bits(game, writer, 0u, negative, 0u, 1u);
    }
    write_bits(game, writer, 0u, static_cast<u32>(magnitude), static_cast<u32>(magnitude >> 31), width);
}

// Under the lock at this + 4, calls 0x088A1004 on each 0x7C-byte record of the table at *(this + 0x3C) (count at this + 0x38),
// then unlocks; v0 is the unlock's answer.
GT_FUNCTION(0x088A117Cu, Class_08CC27D0_apply_pending_records, Word, (Game &game, Ptr<Object_088A1128> self)) {
    const u32 lock = self + 4u;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (signed_of(self->count) > 0) {
            s32 index = 0;
            u32 offset = 0u;
            do {
                apply_pending_record(game, self->owner + offset);
                ++index;
                offset += 0x7Cu;
            } while (index < signed_of(self->count));
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

} // namespace gt::game

