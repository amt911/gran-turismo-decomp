// Structured rewrites of functions from 08A6BBE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6BBE8 {

using namespace gt::game::structured;

// Builds a string from name, converts it, hands the result to 0x08A8220C on the object held at holder[0], then destroys both
// temporaries. Returns what 0x08A8220C returned.
void func_08A6BBE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x4u);
    const u32 converted = frame.at(0x8u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB05D8u});
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(0x1u)});
    call(rt, ctx, 0x08A6D2D4u, {converted, text});
    const u32 result = call(rt, ctx, 0x08A8220Cu, {object, converted});
    call(rt, ctx, guest::holder_destroy, {converted});

    const u32 characters = word(rt, text);
    const u32 body = characters - 0xCu;
    if (body != 0x08D74FD0u) {  // not the shared empty string
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
    give(ctx, result);
}

} // namespace st_08A6BBE8
} // namespace gt::game

GT_DECOMP(0x08A6BBE8u, gt::game::st_08A6BBE8::func_08A6BBE8, gt::ReturnKind::Word);
