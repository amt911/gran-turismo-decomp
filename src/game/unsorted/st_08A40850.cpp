// Structured rewrites of functions from 08A40850 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A40850 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `data` (header 0xC bytes before) and frees it on the last one; the shared empty string is left alone.
static void release_string_802(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Forwards the object held in the global at 0x08CF6828 to 0x08A4076C.
void func_08A40850(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A4076Cu, {word(rt, 0x08CF6828u)});
}

// Forwards the object held in the global at 0x08CF6840 to 0x08A4085C.
void func_08A40940(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A4085Cu, {word(rt, 0x08CF6840u)});
}

// Calls 0x08A40B58 with the fixed arguments (1, 0xFFFF).
void func_08A40BEC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A40B58u, {1u, 0xFFFFu});
}

// Forwards the object held in the global at 0x08CF6878 to 0x08A42028.
void func_08A42210(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A42028u, {word(rt, 0x08CF6878u)});
}

// Forwards the object held in the global at 0x08CF6860 to 0x08A4221C.
void func_08A42364(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A4221Cu, {word(rt, 0x08CF6860u)});
}

// For a positive count (argument 2): builds a text from the object in *object_slot (argument 3) through its virtual +0xC,
// and stores the holder that 0x08A6D2D4 makes from it in the owner (argument 0). The temporaries are released.
void func_08A424A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 holder = frame.at(0x8u);
    call(rt, ctx, 0x08A40CF8u, {holder});
    const u32 entry = word(rt, holder);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CADBCCu});
    const u32 object = word(rt, object_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADB98u});
    const u32 text = frame.at(0x4u);
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    const u32 built = frame.at(0xCu);
    call(rt, ctx, 0x08A42370u, {built, entry, text, 0u});
    const u32 target = frame.at(0x10u);
    call(rt, ctx, 0x08A6D2D4u, {target, built});
    const u32 value = word(rt, target);
    if (owner != target) call(rt, ctx, guest::holder_reset, {owner, value});
    call(rt, ctx, guest::holder_destroy, {target});
    give(ctx, 0x08D70000u);  // the upper half of the empty string's address
    release_string_802(rt, ctx, word(rt, built), frame.at(0x1u));
    release_string_802(rt, ctx, word(rt, text), frame.at(0x0u));
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Looks up in the list at self + 0x2C (self is argument 0): with *source (argument 2) zero through 0x08C1C5E0, otherwise
// through 0x08C1C1A8 with a temporary string, after building a holder from source.
void func_08A430A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 list = self + 0x2Cu;
    const u32 first = word(rt, source);
    give(ctx, first);
    if (first == 0u) {
        call(rt, ctx, 0x08C1C5E0u, {list});
        return;
    }
    const u32 text = frame.at(0xCu);
    call(rt, ctx, 0x08B88F44u, {text});
    const u32 holder = frame.at(0x10u);
    call(rt, ctx, 0x08A40C24u, {holder, source});
    call(rt, ctx, 0x08C1C1A8u, {list, text});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 data = word(rt, text);
    give(ctx, 0x08D74FD0u);  // the shared empty string
    release_string_802(rt, ctx, data, frame.at(0x0u));
}

// Calls 0x08A43D34 with the fixed arguments (1, 0xFFFF).
void func_08A43D84(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A43D34u, {1u, 0xFFFFu});
}

// Forwards the object held in the global at 0x08CF6894 to 0x08A442DC.
void func_08A443D4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A442DCu, {word(rt, 0x08CF6894u)});
}

// Writes `length` bytes from `source` at `offset` of the growable buffer (data +0x14, capacity +0x18). When they do not
// fit, a block of the needed size takes the old bytes and 0x08A44598 adopts it.
void func_08A44614(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 needed = offset + length;
        const bool grow = word(rt, buffer + 0x18u) < needed;
        give(ctx, grow ? 1u : 0u);
        if (grow) {
            const u32 new_data = call(rt, ctx, 0x08B2B5E0u, {needed});
            call(rt, ctx, guest::memcpy, {new_data, word(rt, buffer + 0x14u), word(rt, buffer + 0x18u)});
            call(rt, ctx, 0x08A44598u, {buffer, new_data, length, 1u});
        }
    }
    tail_call(ctx, guest::memcpy, {word(rt, buffer + 0x14u) + offset, source, length});
}

// Calls 0x08A446B4 with the fixed arguments (1, 0xFFFF).
void func_08A44704(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A446B4u, {1u, 0xFFFFu});
}

// For a buffer (argument 0) with data at +0x14, hands the data, argument 1 and the size at +0x18 less one to 0x08B7C830.
// Without data it returns 0.
void func_08A44710(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 data = word(rt, buffer + 0x14u);
    give(ctx, data);
    if (data == 0u) return;
    tail_call(ctx, 0x08B7C830u, {data, argument(ctx, 1), word(rt, buffer + 0x18u) - 1u});
}

} // namespace st_08A40850
} // namespace gt::game

GT_DECOMP(0x08A40850u, gt::game::st_08A40850::func_08A40850, gt::ReturnKind::Word);
GT_DECOMP(0x08A40940u, gt::game::st_08A40850::func_08A40940, gt::ReturnKind::Word);
GT_DECOMP(0x08A40BECu, gt::game::st_08A40850::func_08A40BEC, gt::ReturnKind::Word);
GT_DECOMP(0x08A42210u, gt::game::st_08A40850::func_08A42210, gt::ReturnKind::Word);
GT_DECOMP(0x08A42364u, gt::game::st_08A40850::func_08A42364, gt::ReturnKind::Word);
GT_DECOMP(0x08A424A0u, gt::game::st_08A40850::func_08A424A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A430A8u, gt::game::st_08A40850::func_08A430A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A43D84u, gt::game::st_08A40850::func_08A43D84, gt::ReturnKind::Word);
GT_DECOMP(0x08A443D4u, gt::game::st_08A40850::func_08A443D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A44614u, gt::game::st_08A40850::func_08A44614, gt::ReturnKind::Word);
GT_DECOMP(0x08A44704u, gt::game::st_08A40850::func_08A44704, gt::ReturnKind::Word);
GT_DECOMP(0x08A44710u, gt::game::st_08A40850::func_08A44710, gt::ReturnKind::Word);
