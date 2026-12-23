// Structured rewrites of functions from 08A7BD98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7BD98 {

using namespace gt::game::structured;

namespace {

// True when the words at +0x14 and +0x18 of `self` match those of the object `*slot` points to; a null object is reported first.
static bool same_key_words_815(Runtime &rt, AllegrexContext &ctx, u32 self, u32 slot) {
    const u32 first = word(rt, slot);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1538u});
    if (word(rt, self + 0x14u) != word(rt, first + 0x14u)) return false;
    const u32 second = word(rt, slot);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1538u});
    return word(rt, self + 0x18u) == word(rt, second + 0x18u);
}

} // namespace

// Forwards to 0x08A7BD0C with the arguments (1, 0xFFFF).
void func_08A7BD98(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A7BD0Cu, {1u, 0xFFFFu});
}

// Forwards to 0x08A7BD0C with the arguments (0, 0xFFFF).
void func_08A7BDA4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A7BD0Cu, {0u, 0xFFFFu});
}

// Builds a temporary value from `first`, hands the object of a second temporary, `second` and that value to 0x08A9D890,
// destroys both temporaries and returns its result.
void func_08A7C194(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 outer = frame.at(4u);
    const u32 inner = frame.at(8u);
    call(rt, ctx, 0x08A9DD14u, {outer});
    put(rt, frame.at(0u), first);
    call(rt, ctx, 0x08A7C0E0u, {inner, frame.at(0u)});
    const u32 object = word(rt, outer);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1348u});
    const u32 result = call(rt, ctx, 0x08A9D890u, {object, second, inner});
    call(rt, ctx, guest::holder_destroy, {inner});
    call(rt, ctx, guest::holder_destroy, {outer});
    give(ctx, result);
}

// Forwards to 0x08A7EF54 with the global object at 0x08CFF448.
void func_08A7F134(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A7EF54u, {word(rt, 0x08CFF448u)});
}

// Builds a string from the object 0x08A7C3A4 answers and assigns it to the holder `destination`.
void func_08A7FBE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 source = frame.at(4u);
    const u32 text = frame.at(8u);
    const u32 copy = frame.at(0xCu);
    call(rt, ctx, 0x08A7C3A4u, {source});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1360u});
    call(rt, ctx, 0x08A7F8E8u, {text, object, 0u, 0x08CB14B4u});
    call(rt, ctx, 0x08A6D2D4u, {copy, text});
    if (destination != copy) call(rt, ctx, guest::holder_reset, {destination, word(rt, copy)});
    call(rt, ctx, guest::holder_destroy, {copy});

    // Release the string's representation unless it is the shared empty one.
    const u32 representation = word(rt, text) - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (representation != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {representation + 8u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
    call(rt, ctx, guest::holder_destroy, {source});
}

// Forwards to 0x08A8040C with the arguments (1, 0xFFFF).
void func_08A8045C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A8040Cu, {1u, 0xFFFFu});
}

// Returns 1 when `self` and the object `*slot` have equal words at +0x14 and +0x18, else 0.
void func_08A8091C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const bool same = same_key_words_815(rt, ctx, self, slot);
    give(ctx, same ? 1u : 0u);
}

// The inverse of 0x08A8091C: returns 1 when the words at +0x14 or +0x18 of `self` and `*slot` differ, else 0.
void func_08A809A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const bool same = same_key_words_815(rt, ctx, self, slot);
    give(ctx, same ? 0u : 1u);
}

// Forwards to 0x08A80D88 with the global object at 0x08CFF490.
void func_08A80EC4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A80D88u, {word(rt, 0x08CFF490u)});
}

// Forwards to 0x08A80F28 with the arguments (1, 0xFFFF).
void func_08A80F78(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A80F28u, {1u, 0xFFFFu});
}

// Only when `mode` (a2) is 1: gets a temporary object, passes it with `extra` (a3) to 0x08A816C4 and destroys it.
void func_08A81838(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08A810F4u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15FCu});
    call(rt, ctx, 0x08A816C4u, {object, extra});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Only when `mode` (a2) is 1: gets a temporary object, passes it with `extra` (a3) to 0x08A81C60 and destroys it.
void func_08A81E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08A810F4u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15FCu});
    call(rt, ctx, 0x08A81C60u, {object, extra});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A7BD98
} // namespace gt::game

GT_DECOMP(0x08A7BD98u, gt::game::st_08A7BD98::func_08A7BD98, gt::ReturnKind::Word);
GT_DECOMP(0x08A7BDA4u, gt::game::st_08A7BD98::func_08A7BDA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A7C194u, gt::game::st_08A7BD98::func_08A7C194, gt::ReturnKind::Word);
GT_DECOMP(0x08A7F134u, gt::game::st_08A7BD98::func_08A7F134, gt::ReturnKind::Word);
GT_DECOMP(0x08A7FBE8u, gt::game::st_08A7BD98::func_08A7FBE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A8045Cu, gt::game::st_08A7BD98::func_08A8045C, gt::ReturnKind::Word);
GT_DECOMP(0x08A8091Cu, gt::game::st_08A7BD98::func_08A8091C, gt::ReturnKind::Word);
GT_DECOMP(0x08A809A8u, gt::game::st_08A7BD98::func_08A809A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A80EC4u, gt::game::st_08A7BD98::func_08A80EC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A80F78u, gt::game::st_08A7BD98::func_08A80F78, gt::ReturnKind::Word);
GT_DECOMP(0x08A81838u, gt::game::st_08A7BD98::func_08A81838, gt::ReturnKind::Word);
GT_DECOMP(0x08A81E4Cu, gt::game::st_08A7BD98::func_08A81E4C, gt::ReturnKind::Word);
