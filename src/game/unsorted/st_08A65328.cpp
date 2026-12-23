// Structured rewrites of functions from 08A65328 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A65328 {

using namespace gt::game::structured;

// Constructor: writes the class byte 7 at +4, the vtable 0x08CD29A8 at +0, sets up +8 and +0xC (with a2), then tail-calls 0x08A5D438(self + 0x18).
void func_08A65328(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 extra = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, self + 4u, 7u);
        put(rt, self, 0x08CD29A8u);
        put(rt, self + 4u, word(rt, self + 4u) & 0xFFu);
        call(rt, ctx, 0x08A6972Cu, {self + 8u});
        call(rt, ctx, 0x08A75D04u, {self + 0xCu, extra});
    }
    tail_call(ctx, 0x08A5D438u, {self + 0x18u});
}

// Constructor: writes the class byte 7 at +4, the vtable 0x08CD29A8 at +0, sets up +8 and +0xC (with a2), then tail-calls 0x08A5D438(self + 0x18).
void func_08A6538C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 extra = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, self + 4u, 7u);
        put(rt, self, 0x08CD29A8u);
        put(rt, self + 4u, word(rt, self + 4u) & 0xFFu);
        call(rt, ctx, 0x08A6972Cu, {self + 8u});
        call(rt, ctx, 0x08A75D04u, {self + 0xCu, extra});
    }
    tail_call(ctx, 0x08A5D438u, {self + 0x18u});
}

// Constructor: class byte 0xB at +4, vtable 0x08CD2A48 at +0, sets +8 (with a1) and +0x14 (with a2), tail-calls 0x08A6972C(self + 0x18, a3).
void func_08A656F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second_argument = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, self + 4u, 0xBu);
        put(rt, self, 0x08CD2A48u);
        put(rt, self + 4u, word(rt, self + 4u) & 0xFFu);
        call(rt, ctx, 0x08A75D04u, {self + 8u, second_argument});
        call(rt, ctx, 0x08A6972Cu, {self + 0x14u, first});
    }
    tail_call(ctx, 0x08A6972Cu, {self + 0x18u, second});
}

// Constructor: class byte 0xB at +4, vtable 0x08CD2A48 at +0, sets +8 (with a1) and +0x14 (with a2), tail-calls 0x08A6972C(self + 0x18, a3).
void func_08A6576C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second_argument = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, self + 4u, 0xBu);
        put(rt, self, 0x08CD2A48u);
        put(rt, self + 4u, word(rt, self + 4u) & 0xFFu);
        call(rt, ctx, 0x08A75D04u, {self + 8u, second_argument});
        call(rt, ctx, 0x08A6972Cu, {self + 0x14u, first});
    }
    tail_call(ctx, 0x08A6972Cu, {self + 0x18u, second});
}

// Once-initialised object: if flag 0x08CFF260 is clear and 0x08B6441C succeeds, builds 0x08CFF298 via 0x08A660EC,
// takes the flag and registers destructor 0x08A6619C. Returns 0x08CFF298.
void func_08A66110(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 once_flag = 0x08CFF260u;
    const u32 object = 0x08CFF298u;
    if (s8_at(rt, once_flag) == 0 && call(rt, ctx, 0x08B6441Cu, {once_flag}) != 0u) {
        call(rt, ctx, 0x08A660ECu, {object});
        call(rt, ctx, 0x08B64494u, {once_flag});
        call(rt, ctx, 0x08B77B1Cu, {0x08A6619Cu});
    }
    give(ctx, object);
}

// Once-initialised object: if flag 0x08CFF258 is clear and 0x08B6441C succeeds, builds 0x08CFF2A0 via 0x08A661E0,
// takes the flag and registers destructor 0x08A66290. Returns 0x08CFF2A0.
void func_08A66204(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 once_flag = 0x08CFF258u;
    const u32 object = 0x08CFF2A0u;
    if (s8_at(rt, once_flag) == 0 && call(rt, ctx, 0x08B6441Cu, {once_flag}) != 0u) {
        call(rt, ctx, 0x08A661E0u, {object});
        call(rt, ctx, 0x08B64494u, {once_flag});
        call(rt, ctx, 0x08B77B1Cu, {0x08A66290u});
    }
    give(ctx, object);
}

// Constructor of self: class byte 0x24 at +4 (rest of word cleared), vtable 0x08CD2E30 at +0, member +8 constructed by 0x08A75D04, +0x14 cleared.
void func_08A66DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put8(rt, self + 4u, 0x24u);
    const u32 flags = word(rt, self + 4u) & 0xFFu;
    put(rt, self, 0x08CD2E30u);
    put(rt, self + 4u, flags);
    call(rt, ctx, 0x08A75D04u, {self + 8u});
    put(rt, self + 0x14u, 0u);
}

// Constructor of self: class byte 0x26 at +4 (rest of word cleared), vtable 0x08CD2E80 at +0, member +8 constructed by 0x08A75D04, +0x14 cleared.
void func_08A67074(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put8(rt, self + 4u, 0x26u);
    const u32 flags = word(rt, self + 4u) & 0xFFu;
    put(rt, self, 0x08CD2E80u);
    put(rt, self + 4u, flags);
    call(rt, ctx, 0x08A75D04u, {self + 8u});
    put(rt, self + 0x14u, 0u);
}

// Allocates a 0x10-byte block with 0x08A5BC14, initialises it with 0x08A68700(block, a1, a0, a1) and returns the block.
void func_08A6872C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08A5BC14u, {0x10u});
    call(rt, ctx, 0x08A68700u, {block, second, first, second});
    give(ctx, block);
}

// Once-initialised object: if flag 0x08CFF210 is clear and 0x08B6441C succeeds, builds 0x08CFF2E8 via 0x08A68C18,
// takes the flag and registers destructor 0x08A68CC8. Returns 0x08CFF2E8.
void func_08A68C3C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 once_flag = 0x08CFF210u;
    const u32 object = 0x08CFF2E8u;
    if (s8_at(rt, once_flag) == 0 && call(rt, ctx, 0x08B6441Cu, {once_flag}) != 0u) {
        call(rt, ctx, 0x08A68C18u, {object});
        call(rt, ctx, 0x08B64494u, {once_flag});
        call(rt, ctx, 0x08B77B1Cu, {0x08A68CC8u});
    }
    give(ctx, object);
}

// Calls the virtual at vtable+0x108(self, arg, word(arg - 0xC)) where arg = word(a1), then tail-calls 0x08A68D78(self, 0xA).
void func_08A68E00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 arg = word(rt, argument(ctx, 1));
        const u32 third = word(rt, arg - 0xCu);
        call_virtual(rt, ctx, self, 0x108u, {self, arg, third});
    }
    tail_call(ctx, 0x08A68D78u, {self, 0xAu});
}

// Copies source into out via 0x08A7026C(out, 0x08CF6ED8), then tail-calls 0x08A68EA8(out, source).
void func_08A68F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A7026Cu, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A68EA8u, {out, source});
}

} // namespace st_08A65328
} // namespace gt::game

GT_DECOMP(0x08A65328u, gt::game::st_08A65328::func_08A65328, gt::ReturnKind::Word);
GT_DECOMP(0x08A6538Cu, gt::game::st_08A65328::func_08A6538C, gt::ReturnKind::Word);
GT_DECOMP(0x08A656F8u, gt::game::st_08A65328::func_08A656F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A6576Cu, gt::game::st_08A65328::func_08A6576C, gt::ReturnKind::Word);
GT_DECOMP(0x08A66110u, gt::game::st_08A65328::func_08A66110, gt::ReturnKind::Word);
GT_DECOMP(0x08A66204u, gt::game::st_08A65328::func_08A66204, gt::ReturnKind::Word);
GT_DECOMP(0x08A66DB8u, gt::game::st_08A65328::func_08A66DB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A67074u, gt::game::st_08A65328::func_08A67074, gt::ReturnKind::Word);
GT_DECOMP(0x08A6872Cu, gt::game::st_08A65328::func_08A6872C, gt::ReturnKind::Word);
GT_DECOMP(0x08A68C3Cu, gt::game::st_08A65328::func_08A68C3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A68E00u, gt::game::st_08A65328::func_08A68E00, gt::ReturnKind::Word);
GT_DECOMP(0x08A68F54u, gt::game::st_08A65328::func_08A68F54, gt::ReturnKind::Void);
