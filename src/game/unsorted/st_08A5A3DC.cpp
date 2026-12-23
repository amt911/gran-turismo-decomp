// Structured rewrites of functions from 08A5A3DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5A3DC {

using namespace gt::game::structured;

// Calls 0x08A5A2FC on the object held in the global at 0x08CF6EB4.
void func_08A5A3DC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);  // left in v0 for the callee
    tail_call(ctx, 0x08A5A2FCu, {word(rt, 0x08CF6EB4u)});
}

// Calls 0x08A5A4E8 with the fixed arguments (1, 0xFFFF).
void func_08A5A538(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5A4E8u, {1u, 0xFFFFu});
}

// Calls 0x08A5B8C0 with the fixed arguments (1, 0xFFFF).
void func_08A5B8E0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5B8C0u, {1u, 0xFFFFu});
}

// Drops a strong reference of the control block that the pointer at argument 0 holds, if there is one.
void func_08A5B9D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = word(rt, argument(ctx, 0));
    give(ctx, block);
    if (block == 0u) return;
    tail_call(ctx, guest::object_release, {block});
}

// Calls 0x08A5BE8C with the fixed arguments (0, 0xFFFF).
void func_08A5CB10(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5BE8Cu, {0u, 0xFFFFu});
}

// Calls 0x08A5BE8C with the fixed arguments (1, 0xFFFF).
void func_08A5CB1C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5BE8Cu, {1u, 0xFFFFu});
}

// Calls 0x08A5D060 with the fixed arguments (1, 0xFFFF).
void func_08A5D0B0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5D060u, {1u, 0xFFFFu});
}

// Calls 0x08A5D0BC on the object held in the global at 0x08CFF17C.
void func_08A5D184(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);  // left in v0 for the callee
    tail_call(ctx, 0x08A5D0BCu, {word(rt, 0x08CFF17Cu)});
}

// Tells whether the field at +0xC of the object (argument 0) differs from the global at 0x08CF6FDC.
void func_08A5D4F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, word(rt, object + 0xCu) != word(rt, 0x08CF6FDCu) ? 1u : 0u);
}

// Destructor of the object (argument 0): sets its vtable, drops the weak reference at +0x10, clears +0xC and runs 0x08A5BB5C.
void func_08A5D684(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = word(rt, object + 0x10u);
        put(rt, object, 0x08CD2578u);
        give(ctx, 0x08CD2578u);
        if (block != 0u) call(rt, ctx, guest::object_release_weak, {block});
        call(rt, ctx, 0x08A69D68u, {object + 0xCu});
    }
    tail_call(ctx, 0x08A5BB5Cu, {object});
}

// Calls 0x08A5DB74 with the fixed arguments (1, 0xFFFF).
void func_08A5DBC4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5DB74u, {1u, 0xFFFFu});
}

// Calls 0x08A5F0A4 on the object held in the global at 0x08CFF19C.
void func_08A5F244(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);  // left in v0 for the callee
    tail_call(ctx, 0x08A5F0A4u, {word(rt, 0x08CFF19Cu)});
}

} // namespace st_08A5A3DC
} // namespace gt::game

GT_DECOMP(0x08A5A3DCu, gt::game::st_08A5A3DC::func_08A5A3DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A5A538u, gt::game::st_08A5A3DC::func_08A5A538, gt::ReturnKind::Word);
GT_DECOMP(0x08A5B8E0u, gt::game::st_08A5A3DC::func_08A5B8E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A5B9D0u, gt::game::st_08A5A3DC::func_08A5B9D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A5CB10u, gt::game::st_08A5A3DC::func_08A5CB10, gt::ReturnKind::Word);
GT_DECOMP(0x08A5CB1Cu, gt::game::st_08A5A3DC::func_08A5CB1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A5D0B0u, gt::game::st_08A5A3DC::func_08A5D0B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A5D184u, gt::game::st_08A5A3DC::func_08A5D184, gt::ReturnKind::Word);
GT_DECOMP(0x08A5D4F4u, gt::game::st_08A5A3DC::func_08A5D4F4, gt::ReturnKind::Word);
GT_DECOMP(0x08A5D684u, gt::game::st_08A5A3DC::func_08A5D684, gt::ReturnKind::Word);
GT_DECOMP(0x08A5DBC4u, gt::game::st_08A5A3DC::func_08A5DBC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A5F244u, gt::game::st_08A5A3DC::func_08A5F244, gt::ReturnKind::Word);
