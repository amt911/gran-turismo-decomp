// Structured rewrites of functions from 08C59DE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C59DE0 {

using namespace gt::game::structured;

namespace {

// Calls the virtual +0x24 method of the object (a0) with a copy of the record (word + tag byte) at a1; a2, the
// sign-extended byte a3, a4, a5 and a6 go on. Returns the method's v0 and, in v1, the byte it left in v1.
static void call_record_method_r314(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + slot);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4),
                                          argument(ctx, 5), argument(ctx, 6)});
    put(rt, frame.at(0x14u), result.v1);
    const u32 low_byte = u8_at(rt, frame.at(0x14u));
    put8(rt, frame.at(4u), low_byte);
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

// Builds the facet's code table (identity table at `identity`, converted table at facet+0x1D) and flags facet+0x1C
// with 1, or 2 when the converted table differs from the identity one.
static void build_code_table_r314(Runtime &rt, AllegrexContext &ctx, u32 facet, u32 identity, u32 end_out) {
    for (u32 code = 0u; code != 0x100u; ++code) put8(rt, identity + code, code);
    const u32 table = facet + 0x1Du;
    call_virtual(rt, ctx, facet, 0x1Cu, {facet, identity, end_out, table});
    put8(rt, facet + 0x1Cu, 1u);
    if (call(rt, ctx, guest::memcmp, {identity, table, 0x100u}) != 0u) put8(rt, facet + 0x1Cu, 2u);
}

} // namespace

// Calls virtual +0x24 of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4, a5 and a6 go on.
void func_08C59DE0(Runtime &rt, AllegrexContext &ctx) {
    call_record_method_r314(rt, ctx, 0x24u);
}

} // namespace st_08C59DE0
} // namespace gt::game

GT_DECOMP(0x08C59DE0u, gt::game::st_08C59DE0::func_08C59DE0, gt::ReturnKind::DoubleWord);
