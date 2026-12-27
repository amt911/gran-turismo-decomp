// Functions that share the helpers of this file.
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// For the object `self` and `index`, goes through two 0x30-byte records from `records`: sets the model identity from 0x088D698C, and for each
// record whose type is not -1 sets its flags (negative count, first_flag) and passes it to 0x0885DF24. Ends in 0x088F8A84 with the count.
GT_FUNCTION(0x0885F938u, func_0885F938, Void, (Game &game, u32 self, u32 index, u32 records, u32 value, u32 count_input, u32 first, u32 second)) {
    const u32 first_flag = first & 0xFFu;
    const u32 second_flag = second & 0xFFu;
    const u32 negative = signed_of(count_input) < 0 ? 1u : 0u;
    const u32 count = negative != 0u ? 0u : count_input;
    u32 final_count = 0u;
    u32 target = 0u;
    Frame frame(game, 0x40u);
    {
        const SavedAndReloaded saved(game, frame,
                                     {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                      {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
        put(game, frame.at(4u), value);
        put(game, frame.at(0u), count);
        u32 entry = self + index * 0x50u + 0x4120u;
        u32 record = records;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = func_088D698C(game);
            if (signed_of(found) > 0) CarDriverParameter_set_special_driver_model_identity(game, record, signed_of(found));
            if (CarDriverParameter_type(game, record) != 0xFFFFFFFFu) {
                func_0889715C(game, record, first_flag);
                func_088975B4(game, record, negative);
                if (RaceParameter_with_ghost(game, word(game, self + 0x5ACu) + 4u) == 1u) {
                    if (index == 2u) func_088975B4(game, record, 1u);
                }
                const s32 selection = s8_at(game, entry + 4u);
                u32 flag = second_flag;
                if (selection != -1) flag = u8_at(game, self + static_cast<u32>(selection) * 0x50u + 0x4138u);
                func_0885DF24(game, self, index, word(game, frame.at(4u)), record, i, flag);
            }
            ++entry;
            record += 0x30u;
        }
        final_count = word(game, frame.at(0u));
        target = word(game, self + 0x5B4u);
    }
    frame.close();
    func_088F8A84(game, target, index, final_count);
}

// When self +0x58 is set: stops what runs, then for each of the two entries (self +0x10 and +0x34) whose byte +0xD is set creates a handle
// (kept at self +0x5C / +0x60) and starts it with the entry's word +4. Ends in 0x08A238A8(self).
GT_FUNCTION(0x08A23ABCu, func_08A23ABC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    {
        VisibleRegisters visible(game);
        const u32 first = self + 0x10u;
        const u32 second = self + 0x34u;
        visible.set(2u, second);
        visible.set(1u, first);
        const u32 holder = word(game, self + 0x58u);
        visible.set(0u, self);
        if (holder == 0u) return;
        func_08A23838(game, self);
        func_08AC0B5C(game);
        if (u8_at(game, first + 0xDu) != 0u) {
            const u32 handle = func_08ABB550(game, word(game, self + 0x58u));
            put(game, self + 0x5Cu, handle);
            func_08ABB61C(game, handle, word(game, first + 4u));
            func_08ABB7B8(game, word(game, self + 0x5Cu), 0u, 3u);
            func_08ABB64C(game, word(game, self + 0x5Cu));
        }
        if (u8_at(game, second + 0xDu) != 0u) {
            const u32 handle = func_08ABB550(game, word(game, self + 0x58u));
            put(game, self + 0x60u, handle);
            func_08ABB61C(game, handle, word(game, second + 4u));
            func_08ABB7B8(game, word(game, self + 0x60u), 0u, 3u);
            func_08ABB64C(game, word(game, self + 0x60u));
        }
    }
    frame.close();
    func_08A238A8(game, self);
}

} // namespace gt::game
