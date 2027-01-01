// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x0885F938u, create_slot_drivers, Void, (Game &game, Ptr<Object_0885DDD8> self, u32 index, Ptr<Object_0885C1D0_3> records, u32 value, u32 count_input, u32 first, u32 second)) {
    const u32 first_flag = first & 0xFFu;
    const u32 second_flag = second & 0xFFu;
    const u32 negative = signed_of(count_input) < 0 ? 1u : 0u;
    const u32 count = negative != 0u ? 0u : count_input;
    u32 final_count = 0u;
    Ptr<Object_08865F04_2> target = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    {
        const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                      {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
        local_4 = value;
        local_0 = count;
        u32 entry = self + index * 0x50u + 0x4120u;
        Ptr<Object_0885C1D0_3> record = records;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = func_088D698C(game);
            if (signed_of(found) > 0) CarDriverParameter_set_special_driver_model_identity(game, record, signed_of(found));
            if (CarDriverParameter_type(game, record) != 0xFFFFFFFFu) {
                func_0889715C(game, record, first_flag);
                func_088975B4(game, record, negative);
                if (RaceParameter_with_ghost(game, self->race_parameters + 4u) == 1u) {
                    if (index == 2u) func_088975B4(game, record, 1u);
                }
                const s32 selection = s8_at(game, entry + 4u);
                u32 flag = second_flag;
                if (selection != -1) flag = self->entries[selection].f18;
                create_slot_driver(game, self, index, local_4, record, i, flag);
            }
            ++entry;
            ++record;
        }
        final_count = local_0;
        target = self->slot_objects;
    }
    frame.close();
    func_088F8A84(game, target, index, final_count);
}

// When self +0x58 is set: stops what runs, then for each of the two entries (self +0x10 and +0x34) whose byte +0xD is set creates a handle
// (kept at self +0x5C / +0x60) and starts it with the entry's word +4. Ends in 0x08A238A8(self).
GT_FUNCTION(0x08A23ABCu, restart_voices, Void, (Game &game, Ptr<Object_08A23838> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    {
        VisibleRegisters visible(game);
        const Ptr<Object_08A23ABC_first> first = address_of(self->first_voice);
        const Ptr<Object_08A23ABC_second> second = address_of(self->second_voice);
        visible.set(2u, second);
        visible.set(1u, first);
        const Ptr<Object_08ABBB60> holder = self->holder;
        visible.set(0u, self);
        if (holder == 0u) return;
        delete_held_objects(game, self);
        func_08AC0B5C(game);
        if (first->fD != 0u) {
            const u32 handle = query_held_object(game, pointer_cast<Object_08ABB550>(self->holder));
            self->first_voice_handle = handle;
            set_voice_buffer_size(game, handle, first->f4);
            func_08ABB7B8(game, self->first_voice_handle, 0u, 3u);
            start_held_voice(game, self->first_voice_handle);
        }
        if (second->fD != 0u) {
            const u32 handle = query_held_object(game, pointer_cast<Object_08ABB550>(self->holder));
            self->second_voice_handle = handle;
            set_voice_buffer_size(game, handle, second->voice_buffer_size);
            func_08ABB7B8(game, self->second_voice_handle, 0u, 3u);
            start_held_voice(game, self->second_voice_handle);
        }
    }
    frame.close();
    apply_voice_settings(game, self);
}

} // namespace gt::game
