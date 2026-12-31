// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Body of Class_08CCEC00_call_adjusted_member alone: the same flow as adjusted_member_call, but the asm sets v0 to the constant 0x08D74FD0
// before its `string_header != 0x08D74FD0` test, so on the equal path v0 leaves the function as that constant (the calls
// overwrite v0 on the other path, as in the shared helper).
void adjusted_member_call_v0(Game &game, u32 self, u32 object_holder, u32 out) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const u32 tmp = sp + 4u;

    const u32 flags = word(game, self + 0x18u);
    const u32 this_base = word(game, object_holder);
    const u32 adjust = word(game, self + 0x14u);
    const u32 this_adj = this_base + static_cast<u32>(static_cast<s32>(flags) >> 1);
    const u32 fn = (flags & 1u) ? word(game, word(game, this_adj) + adjust) : adjust;
    const u32 result = call_address(game, fn, {this_adj}).v0;

    const u32 field28 = word(game, self + 0x28u);
    const u32 field24 = word(game, self + 0x24u);
    const u32 shifted28 = static_cast<u32>(static_cast<s32>(field28) >> 1);
    const u32 target_function = (field28 & 1u) ? word(game, word(game, result + shifted28) + field24) : field24;

    get_string_value(game, tmp, out);
    call_address(game, target_function, {result + shifted28, tmp});

    const u32 string_data = word(game, tmp);
    const u32 string_header = string_data - 0xCu;
    if (string_header != &g_empty_string_sentinel) {
        const u32 r = exchange_and_add(game, string_data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(r) <= 0) {
            String_free_block(game, string_header);
        }
    }
}

} // namespace

GT_FUNCTION(0x08BFC2B4u, Class_08CCEC00_call_adjusted_member, Void, (Game &game, Ptr<Object_08BFC2B4> self, Ptr<Object_08BFC2B4_1> object_holder, u32 out)) {
    adjusted_member_call_v0(game, self, object_holder, out);
}

} // namespace gt::game
