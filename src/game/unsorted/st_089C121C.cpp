// Structured rewrites of functions from 089C121C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C121C {

using namespace gt::game::structured;

// The 4th argument points to a source object. Its virtual +0xC fills a temporary string, which 0x08B855E0 applies to the
// field at +0x230 of the holder built by 0x089BEE4C; then the string is released and the holder destroyed.
void func_089C121C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089BEE4Cu, {frame.at(8u)});
    const u32 target = word(rt, frame.at(8u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
    call_virtual(rt, ctx, object, 0xCu, {frame.at(4u), object});
    call(rt, ctx, 0x08B855E0u, {target + 0x230u, frame.at(4u)});
    const u32 text = word(rt, frame.at(4u));
    const u32 head = text - 0xCu;
    const u32 empty_head = 0x08D74FD0u;
    give(ctx, empty_head);
    if (head != empty_head) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
}

} // namespace st_089C121C
} // namespace gt::game

GT_DECOMP(0x089C121Cu, gt::game::st_089C121C::func_089C121C, gt::ReturnKind::Word);
