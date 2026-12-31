// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Shared body of Class_08CCDB70_call_adjusted_member, Class_08CCEC00_call_adjusted_member and Class_08CCE7F0_call_adjusted_member: their asm is the same; only the addresses of
// internal labels differ. A call through a pointer-to-member: bit 0 of the flags word selects a vtable slot.
void adjusted_member_call(Game &game, u32 self, u32 object_holder, u32 out) {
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
    } else {
        // asm: `lui/addiu v0, 0x08D74FD0` before `beq`, so v0 holds the constant on this exit.
    }
}

} // namespace

GT_FUNCTION(0x08BEB8D8u, Class_08CCDB70_call_adjusted_member, Void, (Game &game, Ptr<Object_08BEB8D8> self, u32 object_holder, u32 out)) {
    adjusted_member_call(game, self, object_holder, out);
}

// Class_08CCDB70_call_adjusted_member with other constants:
GT_FUNCTION(0x08BFF6ACu, Class_08CCEF20_call_adjusted_member, Void, (Game &game, Ptr<Object_08BEB8D8> self, u32 object_holder, u32 out)) {
    adjusted_member_call(game, self, object_holder, out);
}

GT_FUNCTION(0x08C0FB78u, Class_08CCFE20_call_adjusted_member, Void, (Game &game, Ptr<Object_08BEB8D8> self, u32 object_holder, u32 out)) {
    adjusted_member_call(game, self, object_holder, out);
}

} // namespace gt::game
