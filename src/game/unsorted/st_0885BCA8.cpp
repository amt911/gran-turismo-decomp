// Structured rewrites of functions from 0885BCA8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885BCA8 {

using namespace gt::game::structured;

// Returns guest::target(self + 0x50) when the byte at +0x16 is set and the one at +0x17 is clear, else 0.
void func_0885D4CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    if (u8_at(rt, self + 0x16u) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (u8_at(rt, self + 0x17u) != 0u) {
        give(ctx, 0u);
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::target, {self + 0x50u});
}

} // namespace st_0885BCA8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885BCA8;

// Reads the 8-byte entry `index` (a1) of the table whose base word is at *table (a0), starting at +0x38: v0:v1.
GT_FUNCTION(0x0885BCA8u, RaceOperator_get_series_course_code, DoubleWord, (Game &game, u32 table, u32 a1)) {
    const u32 entry = word(game, table) + a1 * 8u;
    return pair(word(game, entry + 0x38u), word(game, entry + 0x3Cu));
}

// Clears the +0x78 word of *object (a0) and writes the byte flag (a1 & 0xFF) to +0x16; a nonzero flag clears +0x15 and
// sets +0x17 to 1, a zero flag clears +0x17. Returns the object pointer.
GT_FUNCTION(0x0885BE34u, RaceOperator_set_replay_mode, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    const u32 object = word(game, a0);
    put(game, object + 0x78u, 0u);
    put8(game, object + 0x16u, flag);
    if (flag != 0u) {
        put8(game, object + 0x17u, 1u);
        put8(game, object + 0x15u, 0u);
    } else {
        put8(game, object + 0x17u, 0u);
    }
}

// Initializes the operator at self (a0): calls 0x088627F4(self->4), 0x08B2E2B8(300000), sets the vtable +0x10 word to -1,
// then scans indices below the limit from 0x0885EC1C(self->4) with 0x0885E4DC(self->4, index) until one answers nonzero, and
// stores that index at vtable +0x10. Returns 1.
GT_FUNCTION(0x0885BF5Cu, func_0885BF5C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088627F4(game, word(game, self + 4u));
    func_08B2E2B8(game, 0x000493E0u);
    put(game, word(game, self) + 0x10u, 0xFFFFFFFFu);
    u32 index = 0u;
    while (static_cast<s32>(index) < static_cast<s32>(func_0885EC1C(game, word(game, self + 4u)))) {
        const u32 found = func_0885E4DC(game, word(game, self + 4u), index);
        if (found != 0u) {
            put(game, word(game, self) + 0x10u, index);
            return 1u;
        }
        index += 1u;
    }
    return 1u;
}

// Walks the records (0x188 bytes each) of the table at *(*owner (a0)); for each with a nonzero byte at +0x16 and a word at
// +0x1C other than -1, calls 0x0885EC98(owner->4, field). Returns 0 when there were records, the count otherwise.
GT_FUNCTION(0x0885C2C8u, func_0885C2C8, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x20u);
    const u32 table = word(game, owner);
    const s32 count = static_cast<s32>(word(game, table + 4u));
    if (count <= 0) {
        return static_cast<u32>(count);
    }
    u32 offset = 0u;
    for (s32 index = 0; index < static_cast<s32>(word(game, word(game, owner) + 4u)); ++index, offset += 0x188u) {
        const u32 record = word(game, word(game, owner)) + offset;
        if (u8_at(game, record + 0x16u) == 0u) continue;
        const u32 field = word(game, record + 0x1Cu);
        if (field == 0xFFFFFFFFu) continue;
        func_0885EC98(game, word(game, owner + 4u), field);
    }
    return 0u;
}

// Decrements the +0x30 word of *object (a0) when it is positive; returns the old value.
GT_FUNCTION(0x0885C88Cu, func_0885C88C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const u32 value = word(game, object + 0x30u);
    if (static_cast<s32>(value) > 0) put(game, object + 0x30u, value - 1u);
    return value;
}

// When the byte at +0x16 of self (a0) is set, tail-calls guest::deep_copy(self + 0x120, self + 0x50); returns the byte
// (+0x16, a1 = self + 0x50) when it is clear.
GT_FUNCTION(0x0885D52Cu, func_0885D52C, Void, (Game &game, u32 self)) {
    const u32 flag = u8_at(game, self + 0x16u);
    if (flag == 0u) {
        return;
    }
    CarParameter_deep_copy(game, self + 0x120u, self + 0x50u);
}

} // namespace gt::game

GT_DECOMP_NESTED(0x0885D4CCu, gt::game::st_0885BCA8::func_0885D4CC, gt::ReturnKind::Word);
