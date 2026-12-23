// Structured rewrites of functions from 08A85810 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A85810 {

using namespace gt::game::structured;

namespace {

// Moves the freshly built holder at `temporary` into `target` (unless they are the same) and destroys the temporary.
static void hand_over_817(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}
// Calls the virtual function at slot 0x120 of `self`, with the table in v0 and the target in v1 as the original has them.
static void call_slot_120_817(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x120u);
    give_pair(ctx, table, method);
    call(rt, ctx, method, {self});
}

} // namespace

// Tail-calls 0x08A857C0 with the constants (1, 0xFFFF).
void func_08A85810(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A857C0u, {1u, 0xFFFFu});
}

// 0x08A86078(holder, target, -, other): 0x08B67720 gets holder+0x14 and the result of other's virtual slot 0x3C, both as
// floats; its answer, truncated, becomes a new integer object that goes to target.
void func_08A86078(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float first = static_cast<float>(s32_at(rt, holder + 0x14u));
    const u32 object = word(rt, other);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB181Cu});
    const s32 second = signed_of(call_virtual(rt, ctx, object, 0x3Cu, {object}));
    const float answer = call_float(rt, ctx, 0x08B67720u, {}, {first, static_cast<float>(second)});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), static_cast<u32>(gt::trunc_word(answer))});
    hand_over_817(rt, ctx, target, frame.at(0u));
}

// Tail-calls 0x08A86910 with the global word at 0x08CFF51C.
void func_08A86AB0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A86910u, {word(rt, 0x08CFF51Cu)});
}

// Tail-calls 0x08A86DC4 with the constants (1, 0xFFFF).
void func_08A86E14(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A86DC4u, {1u, 0xFFFFu});
}

// Tail-calls 0x08A87558 with the global word at 0x08CFF53C.
void func_08A87678(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A87558u, {word(rt, 0x08CFF53Cu)});
}

// Tail-calls 0x08A87AF4 with the constants (1, 0xFFFF).
void func_08A87B44(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A87AF4u, {1u, 0xFFFFu});
}

// 0x08A885A8(self, target, -, other): makes a bool object telling whether other's virtual slot 0x54 (a float) is <= the
// float at self+0x14, and hands it to target.
void func_08A885A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, other);
    const float limit = float_at(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB195Cu});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {object});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), value <= limit ? 1u : 0u});
    hand_over_817(rt, ctx, target, frame.at(0u));
}

// Tail-calls 0x08A889E4 with the global word at 0x08CFF558.
void func_08A88B74(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A889E4u, {word(rt, 0x08CFF558u)});
}

// Calls self's virtual slot 0x120, then returns the result of 0x08B0C56C(self+0x20) minus (field_13C - field_140).
void func_08A88D0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call_slot_120_817(rt, ctx, self);
    const u32 total = call(rt, ctx, 0x08B0C56Cu, {self + 0x20u});
    const u32 used = word(rt, self + 0x13Cu) - word(rt, self + 0x140u);
    give(ctx, total - used);
}

// Calls self's virtual slot 0x120 and 0x08B0C778(self+0x20), then sets field_14 to 2 and clears field_13C and field_140.
void func_08A88DA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call_slot_120_817(rt, ctx, self);
    call(rt, ctx, 0x08B0C778u, {self + 0x20u});
    put(rt, self + 0x14u, 2u);
    put(rt, self + 0x140u, 0u);
    put(rt, self + 0x13Cu, 0u);
}

// Tail-calls 0x08A88DF0 with the constants (1, 0xFFFF).
void func_08A88E40(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A88DF0u, {1u, 0xFFFFu});
}

// Destructor of self: stops it (0x08A88DA4), frees the object at +0x138 when the byte at +0x144 says so, destroys the
// member at +0x20, releases the reference-counted block behind +0x1C and ends with 0x08A72308.
void func_08A893A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCF110u);
    give(ctx, 0x08CCF110u);
    call(rt, ctx, 0x08A88DA4u, {self});
    if (u8_at(rt, self + 0x144u) != 0u) {
        const u32 owned = word(rt, self + 0x138u);
        if (owned != 0u) call(rt, ctx, 0x08B61FC0u, {owned});
    }
    call(rt, ctx, 0x08B0C808u, {self + 0x20u});
    const u32 data = word(rt, self + 0x1Cu);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {  // not the shared empty one
        const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, 0x08A72308u, {self});
}

} // namespace st_08A85810
} // namespace gt::game

GT_DECOMP(0x08A85810u, gt::game::st_08A85810::func_08A85810, gt::ReturnKind::Word);
GT_DECOMP(0x08A86078u, gt::game::st_08A85810::func_08A86078, gt::ReturnKind::Word);
GT_DECOMP(0x08A86AB0u, gt::game::st_08A85810::func_08A86AB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A86E14u, gt::game::st_08A85810::func_08A86E14, gt::ReturnKind::Word);
GT_DECOMP(0x08A87678u, gt::game::st_08A85810::func_08A87678, gt::ReturnKind::Word);
GT_DECOMP(0x08A87B44u, gt::game::st_08A85810::func_08A87B44, gt::ReturnKind::Word);
GT_DECOMP(0x08A885A8u, gt::game::st_08A85810::func_08A885A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A88B74u, gt::game::st_08A85810::func_08A88B74, gt::ReturnKind::Word);
GT_DECOMP(0x08A88D0Cu, gt::game::st_08A85810::func_08A88D0C, gt::ReturnKind::Word);
GT_DECOMP(0x08A88DA4u, gt::game::st_08A85810::func_08A88DA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A88E40u, gt::game::st_08A85810::func_08A88E40, gt::ReturnKind::Word);
GT_DECOMP(0x08A893A8u, gt::game::st_08A85810::func_08A893A8, gt::ReturnKind::Word);
