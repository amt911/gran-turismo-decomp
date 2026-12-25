// Structured rewrites of functions from 08A32D08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A32D08 {

using namespace gt::game::structured;

// Forwards the word at 0x08CF66A0 to 0x08A32BF4.
void func_08A32D08(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A32BF4u, {word(rt, 0x08CF66A0u)});
}

// The entry of the word table at 0x08CDECFC for the object's byte at +0x16, counted from 1 and taken mod 12 (entry 0 when below 1).
void func_08A331D4(Runtime &rt, AllegrexContext &ctx) {
    const s32 slot = static_cast<s32>(u8_at(rt, argument(ctx, 0) + 0x16u)) - 1;
    const u32 index = slot < 0 ? 0u : static_cast<u32>(slot % 12);
    give(ctx, word(rt, 0x08CDECFCu + index * 4u));
}

// Runs 0x08A33274 with the arguments 1 and 0xFFFF.
void func_08A332C4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A33274u, {1u, 0xFFFFu});
}

// For the target holder (a0): 0x08A33604 builds a temporary from a1; the 64-bit answer of 0x08B1B668 for its object becomes, through
// 0x08A83160, a new value that the target takes.
void func_08A33BD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(0x0u);
    const u32 temporary = frame.at(0x4u);
    call(rt, ctx, 0x08A33604u, {temporary, source});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CACCECu});
    const u64 answer = call_wide(rt, ctx, 0x08B1B668u, {object + 0x14u});
    // a1 is passed on as the destructor left it.
    const u32 leftover = call_full(rt, ctx, guest::holder_destroy, {temporary}).a1;
    call(rt, ctx, 0x08A83160u, {value, leftover, static_cast<u32>(answer), static_cast<u32>(answer >> 32)});
    if (target != value) call(rt, ctx, guest::holder_reset, {target, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
}

// Forwards the word at 0x08CF66BC to 0x08A33D28.
void func_08A33FA0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A33D28u, {word(rt, 0x08CF66BCu)});
}

// Passes the member at +0x14 of the object to 0x08B2E224, if there is one.
void func_08A3412C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0x14u);
    give(ctx, member);
    if (member != 0u) tail_call(ctx, 0x08B2E224u, {member});
}

// Runs 0x08A34148 with the arguments 1 and 0xFFFF.
void func_08A34198(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A34148u, {1u, 0xFFFFu});
}

// Passes the member at +0x14 of the object to 0x08B2E214; 0x08A341A4 runs on the object first when the member is null.
void func_08A3420C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 member = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        member = word(rt, object + 0x14u);
        if (member == 0u) {
            call(rt, ctx, 0x08A341A4u, {object});
            member = word(rt, object + 0x14u);
        }
    }
    give(ctx, member);
    tail_call(ctx, 0x08B2E214u, {member});
}

// Forwards the word at 0x08CF66D8 to 0x08A34BAC.
void func_08A34D28(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A34BACu, {word(rt, 0x08CF66D8u)});
}

// Runs 0x08ABC4C4 on a1 with 0x7FFFFFFF, the three floats rotated: the first one goes last.
void func_08A34D78(Runtime &rt, AllegrexContext &ctx) {
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    const float third = float_argument(ctx, 2);
    call(rt, ctx, 0x08ABC4C4u, {argument(ctx, 1), 0x7FFFFFFFu}, {second, third, first});
}

// Runs 0x08A34D78 with f12 as given, followed by 0 and 1.
void func_08A34D98(Runtime &rt, AllegrexContext &ctx) {
    call(rt, ctx, 0x08A34D78u, {argument(ctx, 0), argument(ctx, 1)}, {float_argument(ctx, 0), 0.0f, 1.0f});
}

// Runs 0x08A34DBC with the float at +0x24 of the object (a0), followed by 0 and 1.
void func_08A34E98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08A34DBCu, {object, argument(ctx, 1)}, {float_at(rt, object + 0x24u), 0.0f, 1.0f});
}

} // namespace st_08A32D08
} // namespace gt::game

GT_DECOMP(0x08A32D08u, gt::game::st_08A32D08::func_08A32D08, gt::ReturnKind::Word);
GT_DECOMP(0x08A331D4u, gt::game::st_08A32D08::func_08A331D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A332C4u, gt::game::st_08A32D08::func_08A332C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A33BD4u, gt::game::st_08A32D08::func_08A33BD4, gt::ReturnKind::Word);
GT_DECOMP(0x08A33FA0u, gt::game::st_08A32D08::func_08A33FA0, gt::ReturnKind::Word);
GT_DECOMP(0x08A3412Cu, gt::game::st_08A32D08::func_08A3412C, gt::ReturnKind::Word);
GT_DECOMP(0x08A34198u, gt::game::st_08A32D08::func_08A34198, gt::ReturnKind::Word);
GT_DECOMP(0x08A3420Cu, gt::game::st_08A32D08::func_08A3420C, gt::ReturnKind::Word);
GT_DECOMP(0x08A34D28u, gt::game::st_08A32D08::func_08A34D28, gt::ReturnKind::Word);
GT_DECOMP(0x08A34D78u, gt::game::st_08A32D08::func_08A34D78, gt::ReturnKind::Word);
GT_DECOMP(0x08A34D98u, gt::game::st_08A32D08::func_08A34D98, gt::ReturnKind::Word);
GT_DECOMP(0x08A34E98u, gt::game::st_08A32D08::func_08A34E98, gt::ReturnKind::Word);
