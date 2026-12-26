// Structured rewrites of functions from 08860500 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Sets the busy byte +0x3FDB of *a0, rebuilds the list (0x08860080, flags a3), hands it to 0x088D7DFC with a1 and a2,
// then clears the byte.
void func_08860500(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2) & 0xFFu;
    const u32 flags = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, self);
    put8(rt, data + 0x3FDBu, 1u);
    const u32 rebuilt = word(rt, self);
    const u32 handle = word(rt, data + 0x5ACu);
    KeptRegisters_r2002 kept(ctx);
    kept.saved(0, handle);
    kept.saved(1, self);
    kept.saved(2, second);
    kept.saved(3, first);
    give(ctx, 1u);
    call(rt, ctx, 0x08860080u, {rebuilt, flags, argument(ctx, 2), argument(ctx, 3)});
    call(rt, ctx, 0x088D7DFCu, {handle, first, second, word(rt, self) + 0x3E7Cu});
    put8(rt, word(rt, self) + 0x3FDBu, 0u);
}

} // namespace st_08860500
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08860500;

// (self, count, x, y, z, w): replaces the counted pairs at self+0x4490 by those 0x08963418 builds from (x+y, z+w), fills a local
// vector with `count` elements of two counted pairs, sets its two extra pairs and moves it into self+0x44A0.
GT_FUNCTION(0x08863D8Cu, func_08863D8C, Void, (Game &game, u32 self, u32 count, u32 block_x, u32 block_y, u32 block_z, u32 block_w)) {
    Frame frame(game, 0xC0u);
    const u32 pair = self + 0x4490u;
    if (func_089624FC(game, pair) != 0u) return;

    const u32 sum_x = block_x + block_y;
    const u32 sum_z = block_z + block_w;
    put(game, frame.at(0x14u), sum_x);
    put(game, frame.at(0x18u), sum_z);
    func_08963418(game, frame.at(0x48u), frame.at(0x14u));
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        const u32 data = word(game, frame.at(0x48u + offset));
        const u32 counted = word(game, frame.at(0x4Cu + offset));
        counted_assign_r2002(game.rt, game.ctx, pair + offset, data, counted);
    }
    release_block(game, word(game, frame.at(0x54u)));
    release_block(game, word(game, frame.at(0x4Cu)));

    const u32 elements = frame.at(0x58u);
    for (u32 offset = 0x58u; offset <= 0x70u; offset += 4u) put(game, frame.at(offset), 0u);
    put(game, frame.at(0x10u), static_cast<u32>(quotient(signed_of(block_z), signed_of(count))));
    const u32 step_x = static_cast<u32>(quotient(signed_of(block_x), signed_of(count)));
    put(game, frame.at(0xCu), step_x);
    func_08B904D8(game, elements, count);

    if (signed_of(count) > 0) {
        for (u32 i = 0u; i != count; ++i) {
            const u32 element = frame.at(0x38u);
            func_08962AC0(game, element, pair, frame.at(0xCu));
            const u32 end = word(game, frame.at(0x5Cu));
            const u32 capacity_end = word(game, frame.at(0x60u));
            if (end == capacity_end) {
                func_08B8F81C(game, elements, end, element);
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

    const u64 key = func_089626C8(game, pair);
    put(game, frame.at(4u), static_cast<u32>(key));
    put(game, frame.at(8u), static_cast<u32>(key >> 32));
    put(game, frame.at(0x80u), static_cast<u32>(key));
    put(game, frame.at(0x84u), static_cast<u32>(key >> 32));
    func_08962AC0(game, frame.at(0x28u), pair, frame.at(4u));
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        const u32 data = word(game, frame.at(0x28u + offset));
        const u32 counted = word(game, frame.at(0x2Cu + offset));
        counted_assign_r2002(game.rt, game.ctx, frame.at(0x64u + offset), data, counted);
    }
    release_block(game, word(game, frame.at(0x34u)));
    release_block(game, word(game, frame.at(0x2Cu)));

    const u32 target = self + 0x44A0u;
    if (target != elements) {
        const u32 old_begin = word(game, target);
        const u32 old_end = word(game, target + 4u);
        const u32 old_capacity_end = word(game, target + 8u);
        put(game, target, 0u);
        put(game, target + 4u, 0u);
        put(game, target + 8u, 0u);
        put(game, frame.at(0x1Cu), old_begin);
        put(game, frame.at(0x20u), old_end);
        put(game, frame.at(0x24u), old_capacity_end);
        func_08B8FE44(game, old_begin, old_end, frame.at(1u));
        const u32 freed = word(game, frame.at(0x1Cu));  // read back from the stack after the call
        if (freed != 0u) gt_libc_free(game, freed);
        func_08B90024(game, target, elements);
        for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
            const u32 data = word(game, frame.at(0x64u + offset));
            const u32 counted = word(game, frame.at(0x68u + offset));
            counted_assign_r2002(game.rt, game.ctx, target + 0xCu + offset, data, counted);
        }
    }
    release_block(game, word(game, frame.at(0x70u)));
    release_block(game, word(game, frame.at(0x68u)));
    func_08B8FE44(game, word(game, elements), word(game, frame.at(0x5Cu)), frame.at(0u));
    if (word(game, elements) != 0u) gt_libc_free(game, word(game, elements));
}

} // namespace gt::game

GT_DECOMP(0x08860500u, gt::game::st_08860500::func_08860500, gt::ReturnKind::Word);
