// Structured rewrites of functions from 0889F3A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889F3A8_r476 {

using namespace gt::game::structured;

namespace {

// The original keeps values in s0-s6 while it calls; its callees save them on their frames. hold(n, value) puts `value` in s<n>
// until the end of the scope.
struct HeldRegisters_r476 {
    AllegrexContext &context;
    u32 before[7];
    explicit HeldRegisters_r476(AllegrexContext &ctx) : context(ctx) {
        for (unsigned n = 0u; n < 7u; ++n) before[n] = context.gpr[16u + n];
    }
    ~HeldRegisters_r476() {
        for (unsigned n = 0u; n < 7u; ++n) context.gpr[16u + n] = before[n];
    }
    void hold(unsigned n, u32 value) { context.gpr[16u + n] = value; }
};

} // namespace

// Tells the object 0x088A2364 of `first` and `second`, then, for each that is not -1, stores the other's low byte in the
// byte table at *(this + 0xC).
void func_088A24D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088A2364u, {self, first});
    call(rt, ctx, 0x088A2364u, {self, second});
    // v0 is the second call's result unless a store below leaves its address there.
    if (first != 0xFFFFFFFFu) {
        const u32 address = word(rt, self + 0xCu) + first;
        give(ctx, address);
        put8(rt, address, second);
    }
    if (second != 0xFFFFFFFFu) {
        const u32 address = word(rt, self + 0xCu) + second;
        give(ctx, address);
        put8(rt, address, first);
    }
}

// Initializes the object at a0 for a1 items: vtable 0x08CC27E8, a block holding the count at +0 and a1 0x7C-byte items
// each set up by 0x088A0F44 (stored at +4), a 0x40-byte table from 0x08B62344 filled by 0x088A10B4 (stored at +8), and
// an a1-byte array at +0xC set to 0xFF. v0 ends as the address of the last filled byte.
void func_088A2B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    put(rt, object, 0x08CC27E8u);
    const u32 block = call(rt, ctx, 0x08B6461Cu, {count * 0x7Cu + 4u});
    put(rt, block, count);
    const u32 items = block + 4u;
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) call(rt, ctx, 0x088A0F44u, {items + i * 0x7Cu});
    }
    put(rt, object + 4u, items);
    const u32 table = call(rt, ctx, 0x08B62344u, {0x40u});
    call(rt, ctx, 0x088A10B4u, {table, count, word(rt, object + 4u)});
    put(rt, object + 8u, table);
    const u32 bytes = call(rt, ctx, 0x08B6461Cu, {count});
    put(rt, object + 0xCu, bytes);
    if (signed_of(count) > 0) {
        u32 end = bytes;
        for (u32 i = 0u; i != count; ++i) {
            end = word(rt, object + 0xCu) + i;
            put8(rt, end, 0xFFu);
        }
        give(ctx, end);
    }
}

} // namespace st_0889F3A8_r476
} // namespace gt::game

GT_DECOMP(0x088A24D0u, gt::game::st_0889F3A8_r476::func_088A24D0, gt::ReturnKind::Word);
GT_DECOMP(0x088A2B1Cu, gt::game::st_0889F3A8_r476::func_088A2B1C, gt::ReturnKind::Word);
