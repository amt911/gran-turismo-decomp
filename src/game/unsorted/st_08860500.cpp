// Structured rewrites of functions from 08860500 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08860500 {

using namespace gt::game::structured;

namespace {

// $s0-$s7 as the original holds them across its calls: callees store the caller's saved registers into memory that outlives
// the call. The entry values come back on the way out.
class KeptRegisters_r2002 {
public:
    explicit KeptRegisters_r2002(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 8u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters_r2002() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r2002(const KeptRegisters_r2002 &) = delete;
    KeptRegisters_r2002 &operator=(const KeptRegisters_r2002 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n

private:
    AllegrexContext &ctx;
    u32 before[8];
};

// The counted pair at `slot` (data) / `slot + 4` (count): data stored, the new count retained, the replaced one released, count stored.
static void counted_assign_r2002(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 data, u32 counted) {
    put(rt, slot, data);
    if (counted == word(rt, slot + 4u)) return;
    retain_block(rt, ctx, counted);
    release_block(rt, ctx, word(rt, slot + 4u));
    put(rt, slot + 4u, counted);
}

} // namespace

} // namespace st_08860500
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08860500;

// (self, count, x, y, z, w): replaces the counted pairs at self+0x4490 by those 0x08963418 builds from (x+y, z+w), fills a local
// vector with `count` elements of two counted pairs, sets its two extra pairs and moves it into self+0x44A0.
GT_FUNCTION(0x08863D8Cu, split_into_request_buffers, Void, (Game &game, Ptr<Object_08863348> self, u32 count, u32 block_x, u32 block_y, u32 block_z, u32 block_w)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_08962AC0_2, local_4, 4u);
    GT_LOCAL(Object_08962AC0_2, local_C, 0xCu);
    const u32 pair = self + 0x4490u;
    if (has_first_or_third_word(game, pair) != 0u) return;

    const u32 sum_x = block_x + block_y;
    const u32 sum_z = block_z + block_w;
    put(game, frame.at(0x14u), sum_x);
    put(game, frame.at(0x18u), sum_z);
    construct_shared_object_pair(game, frame.at(0x48u), frame.at(0x14u));
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        const u32 data = word(game, frame.at(0x48u + offset));
        const u32 counted = word(game, frame.at(0x4Cu + offset));
        counted_assign_r2002(game.rt, game.ctx, pair + offset, data, counted);
    }
    release_block(game, word(game, frame.at(0x54u)));
    release_block(game, word(game, frame.at(0x4Cu)));

    const u32 elements = frame.at(0x58u);
    for (u32 offset = 0x58u; offset <= 0x70u; offset += 4u) put(game, frame.at(offset), 0u);
    local_C.name = static_cast<u32>(quotient(signed_of(block_z), signed_of(count)));
    const u32 step_x = static_cast<u32>(quotient(signed_of(block_x), signed_of(count)));
    local_C.size = step_x;
    func_08B904D8(game, elements, count);

    if (signed_of(count) > 0) {
        for (u32 i = 0u; i != count; ++i) {
            const u32 element = frame.at(0x38u);
            create_request_buffer_and_text(game, element, pair, &local_C);
            const Ptr<Object_08B8F81C_1> end = word(game, frame.at(0x5Cu));
            const u32 capacity_end = word(game, frame.at(0x60u));
            if (end == capacity_end) {
                insert_shared_record(game, elements, end, element);
            } else {
                if (end != 0u) {
                    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
                        const u32 data = word(game, element + offset);
                        const u32 counted = word(game, element + offset + 4u);
                        put(game, end + offset, data);
                        put(game, end + offset + 4u, counted);
                        retain_block(game, counted);
                    }
                }
                put(game, frame.at(0x5Cu), word(game, frame.at(0x5Cu)) + 0x10u);
            }
            release_block(game, word(game, frame.at(0x44u)));
            release_block(game, word(game, frame.at(0x3Cu)));
        }
    }

    const u64 key = get_free_block_sizes(game, pair);
    local_4.size = static_cast<u32>(key);
    local_4.name = static_cast<u32>(key >> 32);
    put(game, frame.at(0x80u), static_cast<u32>(key));
    put(game, frame.at(0x84u), static_cast<u32>(key >> 32));
    create_request_buffer_and_text(game, frame.at(0x28u), pair, &local_4);
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        const u32 data = word(game, frame.at(0x28u + offset));
        const u32 counted = word(game, frame.at(0x2Cu + offset));
        counted_assign_r2002(game.rt, game.ctx, frame.at(0x64u + offset), data, counted);
    }
    release_block(game, word(game, frame.at(0x34u)));
    release_block(game, word(game, frame.at(0x2Cu)));

    const Ptr<Object_088D8F8C_1> target = address_of(self->request_buffers);
    if (target != elements) {
        const Ptr<Object_088E884C_1> old_begin = target->begin;
        const Ptr<Object_08B8F680> old_end = target->end;
        const u32 old_capacity_end = target->capacity_end;
        target->begin = 0u;
        target->end = 0u;
        target->capacity_end = 0u;
        put(game, frame.at(0x1Cu), old_begin);
        put(game, frame.at(0x20u), old_end);
        put(game, frame.at(0x24u), old_capacity_end);
        destroy_shared_entry_range_2(game, old_begin, old_end, frame.at(1u));
        const u32 freed = word(game, frame.at(0x1Cu));  // read back from the stack after the call
        if (freed != 0u) gt_libc_free(game, freed);
        assign_shared_entry_vector(game, target, elements);
        for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
            const u32 data = word(game, frame.at(0x64u + offset));
            const u32 counted = word(game, frame.at(0x68u + offset));
            counted_assign_r2002(game.rt, game.ctx, target + 0xCu + offset, data, counted);
        }
    }
    release_block(game, word(game, frame.at(0x70u)));
    release_block(game, word(game, frame.at(0x68u)));
    destroy_shared_entry_range_2(game, word(game, elements), word(game, frame.at(0x5Cu)), frame.at(0u));
    if (word(game, elements) != 0u) gt_libc_free(game, word(game, elements));
}

} // namespace gt::game

