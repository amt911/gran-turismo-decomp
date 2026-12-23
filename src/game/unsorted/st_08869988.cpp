// Structured rewrites of functions from 08869988 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08869988 {

using namespace gt::game::structured;

namespace {

// $s0-$s3 as the originals hold them during their calls (callees store them in live memory); restored on the way out.
struct HeldRegisters_r45 {
    AllegrexContext &ctx;
    u32 before[4];
    explicit HeldRegisters_r45(AllegrexContext &context)
        : ctx(context), before{context.gpr[16], context.gpr[17], context.gpr[18], context.gpr[19]} {}
    ~HeldRegisters_r45() {
        for (unsigned i = 0u; i < 4u; ++i) ctx.gpr[16u + i] = before[i];
    }
    void hold(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

} // namespace

// Constructor of (self): builds the members at +0, +0x28, +0x74, +0x80, +0x90 and +0x1B0, sets the vtable at +0x1A0, empties the
// block at +0x1A4 and raises the byte at +0x1C4. Returns 1.
void func_08869988(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    HeldRegisters_r45 held(ctx);
    held.hold(0u, self);
    call(rt, ctx, 0x08B28DCCu, {self});
    call(rt, ctx, 0x088B07B8u, {self + 0x28u});
    call(rt, ctx, 0x0887AF08u, {self + 0x74u});
    call(rt, ctx, 0x08B04D98u, {self + 0x80u, 0u, 0u, 0u});
    call(rt, ctx, 0x0890BD30u, {self + 0x90u});
    put(rt, self + 0x1A0u, 0x08CD70F8u);
    put(rt, self + 0x1A4u, 0u);
    put(rt, self + 0x1A8u, 0u);
    put(rt, self + 0x1ACu, 0u);
    call(rt, ctx, 0x08B8EA8Cu, {self + 0x1A4u, 8u});
    call(rt, ctx, 0x0886A658u, {self + 0x1B0u});
    put8(rt, self + 0x1C4u, 1u);
    give(ctx, 1u);
}

// Destructor of (self): resets its two vtables, releases the string at +0x134, destroys the two 0xC-byte elements of each of the
// member arrays at +0x11C, +0x104 and +0xEC (last first) and finishes with 0x0896BC0C. Returns that call's v0.
void func_089DBCE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    HeldRegisters_r45 held(ctx);
    held.hold(3u, self);
    put(rt, self, 0x08CBC738u);
    put(rt, self + 0x38u, 0x08CBC970u);
    call(rt, ctx, guest::holder_destroy, {self + 0x13Cu});
    call(rt, ctx, guest::holder_destroy, {self + 0x138u});
    const u32 text = word(rt, self + 0x134u);
    const u32 header = text - 0xCu;
    held.hold(0u, header);
    held.hold(1u, self + 0x11Cu);
    // The shared empty string is never released.
    if (header != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(3u)});
    }

    u32 cursor = self + 0x134u;
    held.hold(2u, frame.at(2u));
    do {
        cursor -= 0xCu;
        held.hold(0u, cursor);
        call(rt, ctx, 0x08C06684u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(2u)});
        const u32 block = word(rt, cursor);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    } while (cursor != self + 0x11Cu);

    held.hold(2u, self + 0x104u);
    held.hold(1u, frame.at(1u));
    do {
        cursor -= 0xCu;
        held.hold(0u, cursor);
        call(rt, ctx, 0x08BF0BF0u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(1u)});
        const u32 block = word(rt, cursor);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    } while (cursor != self + 0x104u);

    held.hold(1u, self + 0xECu);
    do {
        cursor -= 0xCu;
        held.hold(0u, cursor);
        call(rt, ctx, 0x08BF0BF0u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(0u)});
        const u32 block = word(rt, cursor);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    } while (cursor != self + 0xECu);

    held.hold(0u, cursor - 0xCu);  // the loop's last delay slot steps once more
    call(rt, ctx, 0x0896BC0Cu, {self});
}

} // namespace st_08869988
} // namespace gt::game

GT_DECOMP_NESTED(0x08869988u, gt::game::st_08869988::func_08869988, gt::ReturnKind::Word);
GT_DECOMP(0x089DBCE8u, gt::game::st_08869988::func_089DBCE8, gt::ReturnKind::Word);
