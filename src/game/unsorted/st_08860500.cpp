// Structured rewrites of functions from 08860500 on, in address order (each was a register-style body before; same address, same behaviour).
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

// (self, count, x, y, z, w): replaces the counted pairs at self+0x4490 by those 0x08963418 builds from (x+y, z+w), fills a local
// vector with `count` elements of two counted pairs, sets its two extra pairs and moves it into self+0x44A0.
void func_08863D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 block_x = argument(ctx, 2);
    const u32 block_y = argument(ctx, 3);
    const u32 block_z = argument(ctx, 4);
    const u32 block_w = argument(ctx, 5);
    GuestFrame frame(ctx, 0xC0u);
    const u32 pair = self + 0x4490u;
    if (call(rt, ctx, 0x089624FCu, {pair}) != 0u) return;

    const u32 sum_x = block_x + block_y;
    const u32 sum_z = block_z + block_w;
    put(rt, frame.at(0x14u), sum_x);
    put(rt, frame.at(0x18u), sum_z);
    call(rt, ctx, 0x08963418u, {frame.at(0x48u), frame.at(0x14u)});
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        const u32 data = word(rt, frame.at(0x48u + offset));
        const u32 counted = word(rt, frame.at(0x4Cu + offset));
        give(ctx, data);
        counted_assign_r2002(rt, ctx, pair + offset, data, counted);
    }
    release_block(rt, ctx, word(rt, frame.at(0x54u)));
    release_block(rt, ctx, word(rt, frame.at(0x4Cu)));

    const u32 elements = frame.at(0x58u);
    for (u32 offset = 0x58u; offset <= 0x70u; offset += 4u) put(rt, frame.at(offset), 0u);
    put(rt, frame.at(0x10u), static_cast<u32>(quotient(signed_of(block_z), signed_of(count))));
    const u32 step_x = static_cast<u32>(quotient(signed_of(block_x), signed_of(count)));
    put(rt, frame.at(0xCu), step_x);
    give(ctx, step_x);
    call(rt, ctx, 0x08B904D8u, {elements, count});

    if (signed_of(count) > 0) {
        for (u32 i = 0u; i != count; ++i) {
            const u32 element = frame.at(0x38u);
            call(rt, ctx, 0x08962AC0u, {element, pair, frame.at(0xCu)});
            const u32 end = word(rt, frame.at(0x5Cu));
            const u32 capacity_end = word(rt, frame.at(0x60u));
            give(ctx, capacity_end);
            if (end == capacity_end) {
                call(rt, ctx, 0x08B8F81Cu, {elements, end, element});
            } else {
                give(ctx, word(rt, element));
                if (end != 0u) {
                    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
                        const u32 data = word(rt, element + offset);
                        const u32 counted = word(rt, element + offset + 4u);
                        give(ctx, data);
                        put(rt, end + offset, data);
                        put(rt, end + offset + 4u, counted);
                        retain_block(rt, ctx, counted);
                    }
                }
                put(rt, frame.at(0x5Cu), word(rt, frame.at(0x5Cu)) + 0x10u);
            }
            release_block(rt, ctx, word(rt, frame.at(0x44u)));
            release_block(rt, ctx, word(rt, frame.at(0x3Cu)));
        }
    }

    const GuestResult key = call_full(rt, ctx, 0x089626C8u, {pair});
    put(rt, frame.at(4u), key.v0);
    put(rt, frame.at(8u), key.v1);
    put(rt, frame.at(0x80u), key.v0);
    put(rt, frame.at(0x84u), key.v1);
    call(rt, ctx, 0x08962AC0u, {frame.at(0x28u), pair, frame.at(4u)});
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        const u32 data = word(rt, frame.at(0x28u + offset));
        const u32 counted = word(rt, frame.at(0x2Cu + offset));
        give(ctx, data);
        counted_assign_r2002(rt, ctx, frame.at(0x64u + offset), data, counted);
    }
    release_block(rt, ctx, word(rt, frame.at(0x34u)));
    release_block(rt, ctx, word(rt, frame.at(0x2Cu)));

    const u32 target = self + 0x44A0u;
    if (target != elements) {
        const u32 old_begin = word(rt, target);
        const u32 old_end = word(rt, target + 4u);
        const u32 old_capacity_end = word(rt, target + 8u);
        put(rt, target, 0u);
        put(rt, target + 4u, 0u);
        put(rt, target + 8u, 0u);
        put(rt, frame.at(0x1Cu), old_begin);
        put(rt, frame.at(0x20u), old_end);
        put(rt, frame.at(0x24u), old_capacity_end);
        give(ctx, old_begin);
        call(rt, ctx, 0x08B8FE44u, {old_begin, old_end, frame.at(1u), old_capacity_end});
        const u32 freed = word(rt, frame.at(0x1Cu));  // read back from the stack after the call
        if (freed != 0u) call(rt, ctx, 0x08B35254u, {freed, elements});
        call(rt, ctx, 0x08B90024u, {target, elements});
        for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
            const u32 data = word(rt, frame.at(0x64u + offset));
            const u32 counted = word(rt, frame.at(0x68u + offset));
            give(ctx, data);
            counted_assign_r2002(rt, ctx, target + 0xCu + offset, data, counted);
        }
    }
    release_block(rt, ctx, word(rt, frame.at(0x70u)));
    release_block(rt, ctx, word(rt, frame.at(0x68u)));
    call(rt, ctx, 0x08B8FE44u, {word(rt, elements), word(rt, frame.at(0x5Cu)), frame.at(0u)});
    if (word(rt, elements) != 0u) call(rt, ctx, 0x08B35254u, {word(rt, elements)});
}

} // namespace st_08860500
} // namespace gt::game

GT_DECOMP(0x08860500u, gt::game::st_08860500::func_08860500, gt::ReturnKind::Word);
GT_DECOMP(0x08863D8Cu, gt::game::st_08860500::func_08863D8C, gt::ReturnKind::Word);
