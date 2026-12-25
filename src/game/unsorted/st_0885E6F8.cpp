// Structured rewrites of functions from 0885E6F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885E6F8 {

using namespace gt::game::structured;

// Forwards three byte arguments to 0x08918298 on the member at +0x5CC of the object the holder (argument 0) points to.
void func_0885E6F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0)) + 0x5CCu;
    tail_call(ctx, 0x08918298u, {member, argument(ctx, 1) & 0xFFu, argument(ctx, 2) & 0xFFu, argument(ctx, 3) & 0xFFu});
}

// Passes the flag 1 to the child at +0x3F98 of the held object (argument 0 is the holder), if there is one.
void func_0885E794(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, word(rt, argument(ctx, 0)) + 0x3F98u);
    give(ctx, child);
    if (child != 0u) tail_call(ctx, 0x08AB8858u, {child, 1u});
}

// Passes the flag 0 to the child at +0x3F98 of the held object (argument 0 is the holder), if there is one.
void func_0885E7B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, word(rt, argument(ctx, 0)) + 0x3F98u);
    give(ctx, child);
    if (child != 0u) tail_call(ctx, 0x08AB8858u, {child, 0u});
}

// Returns the 64-bit value at +0x6C0 of the member at +0x5AC of the held object (argument 0 is the holder).
void func_0885E9D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, word(rt, argument(ctx, 0)) + 0x5ACu);
    const u32 low = word(rt, member + 0x6C0u);
    give_pair(ctx, low, word(rt, member + 0x6C4u));
}

// Sets the halfword entry `index` (argument 1) of the table at +0x3E84 to argument 2, only if the entry is still -1.
void func_0885EA04(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = word(rt, argument(ctx, 0)) + argument(ctx, 1) * 2u + 0x3E84u;
    if (s16_at(rt, entry) == -1) put16(rt, entry, argument(ctx, 2));
    give(ctx, 0xFFFFFFFFu);
}

// Calls 0x088DA2F4 on the member at +0x5AC of the held object, with argument 1 and two -1 values.
void func_0885EA48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    give(ctx, object);
    tail_call(ctx, 0x088DA2F4u, {word(rt, object + 0x5ACu), argument(ctx, 1), 0xFFFFFFFFu, 0xFFFFFFFFu});
}

// Sets the flag byte at +0x5BD of the member at +0x5AC of the held object (argument 0 is the holder).
void func_0885EBB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    put8(rt, word(rt, object + 0x5ACu) + 0x5BDu, 1u);
    give(ctx, object);
}

// Calls 0x0885DFF4 on the held object with arguments 1 and 2 and a fourth argument of 1.
void func_0885EC8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    tail_call(ctx, 0x0885DFF4u, {object, argument(ctx, 1), argument(ctx, 2), 1u});
}

// Passes the byte argument 1 to 0x088D6918 on the member at +0x5AC of the held object, if there is one.
void func_0885F004(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 member = word(rt, object + 0x5ACu);
    give(ctx, object);
    if (member != 0u) tail_call(ctx, 0x088D6918u, {member, argument(ctx, 1) & 0xFFu});
}

// Calls 0x088D6984 on the member at +0x5AC of the held object, if there is one.
void func_0885F028(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 member = word(rt, object + 0x5ACu);
    give(ctx, object);
    if (member != 0u) tail_call(ctx, 0x088D6984u, {member});
}

// Calls 0x088D6994 on the member at +0x5AC of the held object, if there is one.
void func_0885F048(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 member = word(rt, object + 0x5ACu);
    give(ctx, object);
    if (member != 0u) tail_call(ctx, 0x088D6994u, {member});
}

// Calls 0x08B7C830 on the block at +0x45FB of the held object, with argument 1 and a size-like value of 0x10.
void func_0885F0E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = word(rt, argument(ctx, 0)) + 0x45FBu;
    tail_call(ctx, 0x08B7C830u, {block, argument(ctx, 1), 0x10u});
}

} // namespace st_0885E6F8
} // namespace gt::game

GT_DECOMP(0x0885E6F8u, gt::game::st_0885E6F8::func_0885E6F8, gt::ReturnKind::Word);
GT_DECOMP(0x0885E794u, gt::game::st_0885E6F8::func_0885E794, gt::ReturnKind::Word);
GT_DECOMP(0x0885E7B8u, gt::game::st_0885E6F8::func_0885E7B8, gt::ReturnKind::Word);
GT_DECOMP(0x0885E9D8u, gt::game::st_0885E6F8::func_0885E9D8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x0885EA04u, gt::game::st_0885E6F8::func_0885EA04, gt::ReturnKind::Word);
GT_DECOMP(0x0885EA48u, gt::game::st_0885E6F8::func_0885EA48, gt::ReturnKind::Word);
GT_DECOMP(0x0885EBB0u, gt::game::st_0885E6F8::func_0885EBB0, gt::ReturnKind::Word);
GT_DECOMP(0x0885EC8Cu, gt::game::st_0885E6F8::func_0885EC8C, gt::ReturnKind::Word);
GT_DECOMP(0x0885F004u, gt::game::st_0885E6F8::func_0885F004, gt::ReturnKind::Word);
GT_DECOMP(0x0885F028u, gt::game::st_0885E6F8::func_0885F028, gt::ReturnKind::Word);
GT_DECOMP(0x0885F048u, gt::game::st_0885E6F8::func_0885F048, gt::ReturnKind::Word);
GT_DECOMP(0x0885F0E4u, gt::game::st_0885E6F8::func_0885F0E4, gt::ReturnKind::Word);
