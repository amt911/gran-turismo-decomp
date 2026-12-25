// Structured rewrites of functions from 089F9234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F9234 {

using namespace gt::game::structured;

// Builds a temporary from `source` (virtual +8 writes it through a stack record holding an empty string), releases the string,
// hands the temporary to 0x089F7C44 for `object` and then to 0x089F9B74. Arguments: object, source.
void func_089F9234(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const Saved callers(rt, ctx, frame, {{18u, 0x38u}, {16u, 0x30u}, {19u, 0x3Cu}, {31u, 0x40u}, {17u, 0x34u}});
    const u32 temporary = frame.at(4u);
    const u32 record = frame.at(0x14u);
    const u32 empty_header = 0x08D74FD0u;
    call(rt, ctx, 0x089FA09Cu, {temporary, source});

    const u32 table = word(rt, source);
    put(rt, frame.at(0x18u), empty_header + 0xCu);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, record, 0x08CCFCB0u);
    put(rt, frame.at(0x20u), temporary);
    call_pointer(rt, ctx, word(rt, table + 8u), {source, record, table});

    const u32 text = word(rt, frame.at(0x18u));
    const u32 header = text - 0xCu;
    put(rt, record, 0x08CCD990u);
    give(ctx, 0x08CCD990u);  // still in v0 for the callees when the string is the empty one
    if (header != empty_header) {
        const s32 remaining = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, 0x089F7C44u, {object, temporary});
    call(rt, ctx, 0x089F9B74u, {temporary});
}

} // namespace st_089F9234
} // namespace gt::game

GT_DECOMP(0x089F9234u, gt::game::st_089F9234::func_089F9234, gt::ReturnKind::Word);
