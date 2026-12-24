// Structured rewrites of functions from 08A242EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A242EC {

using namespace gt::game::structured;

// Tail call to 0x08A24038 with a0 = the word at 0x08CF64E8; takes no arguments.
void func_08A242EC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A24038u, {word(rt, 0x08CF64E8u)});
}

// Tail call to 0x08A24A2C with a0 = the word at a0+0x14, a1 = the incoming a1.
void func_08A24A4C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A24A2Cu, {word(rt, argument(ctx, 0) + 0x14u), argument(ctx, 1)});
}

// Tail call to 0x08A24AE4 with a0 = the word at a0+0x14, a1 = the incoming a1.
void func_08A24B04(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A24AE4u, {word(rt, argument(ctx, 0) + 0x14u), argument(ctx, 1)});
}

// Registers the 28 methods of the script module `self` (a0): builds a name string at frame+0 and a 0x38-byte
// descriptor at frame+4, passes them to 0x08A76AB4(self, frame+4), releases the string, then registers each
// (name, handler) pair through 0x08B86FB0(self->vtable, name, handler); returns self.
void func_08A25498(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CAAFCCu});
    const u32 descriptor = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {descriptor, frame.at(0u)});
    put(rt, frame.at(4u), descriptor);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(4u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    struct Method {
        u32 name, handler;
    };
    static constexpr Method methods[] = {
        {0x08CAAFDCu, 0x08A26940u}, {0x08CAAFF4u, 0x08A26744u}, {0x08CAB00Cu, 0x08A265F8u}, {0x08CAB020u, 0x08A25428u},
        {0x08CAB038u, 0x08A25A48u}, {0x08CAB050u, 0x08A25A9Cu}, {0x08CAB068u, 0x08A26548u}, {0x08CAB07Cu, 0x08A25B54u},
        {0x08CAB098u, 0x08A252E8u}, {0x08CAB0ACu, 0x08A25B9Cu}, {0x08CAB0C0u, 0x08A26498u}, {0x08CAB0D0u, 0x08A25C34u},
        {0x08CAB0E8u, 0x08A25338u}, {0x08CAB0F8u, 0x08A25C7Cu}, {0x08CAB10Cu, 0x08A25D14u}, {0x08CAB124u, 0x08A25DA4u},
        {0x08CAB13Cu, 0x08A25388u}, {0x08CAB14Cu, 0x08A263E8u}, {0x08CAB15Cu, 0x08A26340u}, {0x08CAB16Cu, 0x08A26290u},
        {0x08CAB17Cu, 0x08A261E0u}, {0x08CAB194u, 0x08A25DECu}, {0x08CAB1B0u, 0x08A253D8u}, {0x08CAB1C8u, 0x08A26124u},
        {0x08CAB1E4u, 0x08A26068u}, {0x08CAB1FCu, 0x08A25FACu}, {0x08CAB214u, 0x08A25EF0u}, {0x08CAB234u, 0x08A25E34u},
    };
    for (const Method &method : methods) {
        const u32 table = word(rt, self);
        if (table == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAAFD4u});
        call(rt, ctx, 0x08B86FB0u, {table, method.name, method.handler});
    }
    give(ctx, self);
}

// Tail call to 0x08A26E3C with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A26E80(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A26E3Cu, {1u, 0xFFFFu});
}

// Tail call to 0x08A26E3C with a0 = 0, a1 = 0xFFFF; takes no arguments.
void func_08A26E8C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A26E3Cu, {0u, 0xFFFFu});
}

// Builds a 64-bit value object into the holder `target` (a0): a value chosen by the name 0x08ABD974() compared with
// 0x08B35FD8 against three names, else 0x08B702B4(0x08ABD724(), 0x3B); the object comes from 0x08A5DEE8 and the
// temporary is assigned into target and released.
void func_08A2811C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 temporary = frame.at(0u);
    constexpr u32 kNames[3] = {0x08CAB898u, 0x08CAB89Cu, 0x08CAB8A0u};
    constexpr u32 kValues[3] = {0x004694A0u, 0x004694B7u, 0x004694A5u};
    u32 low = 0u;
    u32 high = 0u;
    bool found = false;
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 name = call(rt, ctx, 0x08ABD974u);
        if (call(rt, ctx, 0x08B35FD8u, {name, kNames[index]}) == 0u) {
            low = kValues[index];
            high = 0u;
            found = true;
            break;
        }
    }
    if (!found) {
        const u32 seconds = call(rt, ctx, 0x08ABD724u);
        const u64 value = call_wide(rt, ctx, 0x08B702B4u, {seconds, given_high(ctx), 0x3Bu, 0u});
        low = static_cast<u32>(value);
        high = static_cast<u32>(value >> 32);
    }
    call(rt, ctx, 0x08A5DEE8u, {temporary, 0u, low, high});
    if (target != temporary) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// Tail call to 0x08A29688 with a0 = 1, a1 = 0xFFFF; takes no arguments.
void func_08A29718(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A29688u, {1u, 0xFFFFu});
}

} // namespace st_08A242EC
} // namespace gt::game

GT_DECOMP(0x08A242ECu, gt::game::st_08A242EC::func_08A242EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A24A4Cu, gt::game::st_08A242EC::func_08A24A4C, gt::ReturnKind::Word);
GT_DECOMP(0x08A24B04u, gt::game::st_08A242EC::func_08A24B04, gt::ReturnKind::Word);
GT_DECOMP(0x08A25498u, gt::game::st_08A242EC::func_08A25498, gt::ReturnKind::Word);
GT_DECOMP(0x08A26E80u, gt::game::st_08A242EC::func_08A26E80, gt::ReturnKind::Word);
GT_DECOMP(0x08A26E8Cu, gt::game::st_08A242EC::func_08A26E8C, gt::ReturnKind::Word);
GT_DECOMP(0x08A2811Cu, gt::game::st_08A242EC::func_08A2811C, gt::ReturnKind::Word);
GT_DECOMP(0x08A29718u, gt::game::st_08A242EC::func_08A29718, gt::ReturnKind::Word);
