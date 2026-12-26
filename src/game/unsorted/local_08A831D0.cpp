// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Queries the object held at *cell through `slot` of its table, builds a temporary from the answer with `convert`,
// copies it into `out` and destroys the temporary. Returns `out`.
u32 query_cell_into(Game &game, u32 out, u32 second, u32 cell, u32 slot, u32 convert) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, cell);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult answer = call_virtual(game, object, slot, {object, second});
    if (convert == 0x08A5DEE8u) {
        adhoc_new_long_object(game, frame.at(0u), answer.a1, answer.v0, answer.v1);
    } else {
        func_08A83160(game, frame.at(0u), answer.a1, answer.v0, answer.v1);
    }
    func_08A76ABC(game, out, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return out;
}

} // namespace

// Query of the object at *cell (slot 0x40), its answer passed to 0x08A83160 and copied into `out`.
GT_FUNCTION(0x08A831D0u, func_08A831D0, Word, (Game &game, u32 out, u32 second, u32 cell)) {
    return query_cell_into(game, out, second, cell, 0x40u, 0x08A83160u);
}

// Query of the object at *cell (slot 0x50), its answer passed to 0x08A5DEE8 and copied into `out`.
GT_FUNCTION(0x08AA2330u, func_08AA2330, Void, (Game &game, u32 out, u32 cell)) {
    query_cell_into(game, out, cell, cell, 0x50u, 0x08A5DEE8u);
}

// Query of the object at *cell (slot 0x40), its answer passed to 0x08A83160 and copied into `out`.
GT_FUNCTION(0x08AA23A8u, func_08AA23A8, Void, (Game &game, u32 out, u32 cell)) {
    query_cell_into(game, out, cell, cell, 0x40u, 0x08A83160u);
}

// Frame loop of the object: while +0x25B3 is set, runs the pass at +0x30 and waits while +0x25B1 stays clear.
GT_FUNCTION(0x08AC50DCu, func_08AC50DC, Word, (Game &game, u32 self)) {
    const u32 stream = self + 0x30u;
    const u32 list = self + 0x25C0u;
    Frame frame(game, 0x20u);
    while (u8_at(game, self + 0x25B3u) != 0u) {
        if (u8_at(game, self + 0x25B1u) == 0u) {
            for (;;) {
                func_08B34888(game, stream);
                const u32 base = word(game, list + 0x10u);
                const u32 factor = word(game, list + 8u);
                const u32 other = word(game, list + 0x14u);
                const u32 count = word(game, list + 0xCu);
                const u32 amount = base + factor * other;
                func_08B34B24(game, stream);
                if (count == 0u) break;
                float value = psp_mul(float_at(game, self + 0x2598u), float_at(game, self + 0x259Cu));
                value = psp_mul(value, float_at(game, self + 0x25A0u));
                value = psp_mul(value, float_at(game, self + 0x25A4u));
                func_08AF0A74(game, word(game, self + 0x25E0u), value, value);
                func_08AF0B78(game, word(game, self + 0x25E0u), amount, 0x1000u, 1u);
                func_08B34888(game, stream);
                func_08B24A60(game, list, 1u);
                if (u8_at(game, self + 0x25DCu) != 0u) {
                    put8(game, self + 0x25DCu, 0u);
                    func_08B34C1C(game, stream);
                }
                func_08B34B24(game, stream);
                func_08AC4B78(game, self, float_of(0x3CBE37C6u));
                func_08AC508C(game, self, 0x400u);
                if (u8_at(game, self + 0x25B3u) == 0u) break;
                if (u8_at(game, self + 0x25B1u) != 0u) break;
            }
        }
        if (u8_at(game, self + 0x25B3u) == 0u) break;
        func_08B2EFDC(game, 0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    return 0u;
}

} // namespace gt::game
