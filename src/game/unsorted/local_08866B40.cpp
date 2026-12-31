// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Sets up the screen of `self` from the two words at `words`: restarts the object at self+0x98, builds a record on the
// stack for 0x0888A0F4 (and 0x08917060), then tells the listener at self+0x94 through its virtuals +0x30 and +0x14.
GT_FUNCTION(0x08866B40u, set_up_screen_2, Void, (Game &game, Ptr<Object_0885DD70> self, Ptr<Object_08866B40_1> words)) {
    GT_FRAME(0x70u);
    const Ptr<Object_08AF1274_1> name = address_of(self->name);
    const Ptr<Object_08867D0C_1> slot = address_of(self->area);
    const u32 record = frame.at(0x14u);
    const Ptr<Object_08916AC0_1> first = words->f0;
    const u32 second = words->f4;
    func_0890B3D8(game, self->current_view);
    reset_all_channels(game, self->current_view);
    append_entry_if_room(game, self->current_view, second, 0u, 1.0f);
    func_08AF2640(game, pointer_cast<Object_08AF2640>(name));
    const Ptr<Object_08916AC0> answer = find_or_refill_cache_node(game, self + 0x45DCu, first);
    const Ptr<Object_0890B014> count = answer == 0u ? nullptr : address_of(answer->state);
    self->current_view->count = count;
    const Ptr<Object_08869D04_1> object = self->current_view;
    const Ptr<Object_08AF11A0> field_28 = object->secondary_channels;
    const u32 field_e0 = object->fE0;
    const Ptr<Object_08AF11A0> field_20 = object->target_slot.f0;
    const u32 field_8 = object->f8;
    const Ptr<Object_08AF11A0> field_10 = object->channels;
    const u32 field_18 = object->f18;
    put(game, frame.at(0x18u), field_20);
    put(game, frame.at(0x1Cu), field_8);
    put(game, frame.at(0x20u), field_10);
    put(game, frame.at(0x24u), field_18);
    put(game, frame.at(0x28u), field_28);
    put(game, frame.at(0x2Cu), count);
    put(game, frame.at(0x38u), field_e0);
    put(game, frame.at(0x14u), name);
    put(game, frame.at(0x30u), 0u);
    put(game, frame.at(0x34u), 0u);
    put8(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x40u), 0u);
    dispatch_object_to_handler(game, address_of(self->node_list), record, slot, first);
    if (answer != 0u) apply_screen_record_to_answer(game, answer, record, slot, first);
    self->current_view->shared = name;
    const Ptr<Object_0890F664_1> head = self->request;
    const Ptr<Object_08869D04_1> current = self->current_view;
    const Ptr<Object_08866B40_listener> listener = self->listener;
    put(game, frame.at(0u), head);
    put(game, frame.at(8u), current);
    put(game, frame.at(4u), 0u);
    const u32 notify = listener->method_table->f30;
    // The fourth argument register still reaches the first virtual: `first`, or what 0x08917060 left there.
    const GuestResult notified = answer == 0u ? call_pointer(game, notify, {listener, frame.at(0u), listener, first})
                                              : call_pointer(game, notify, {listener, frame.at(0u), listener});
    const Ptr<Object_08866B40_listener> other = self->listener;
    call_virtual(game, other, 0x14u, {other, notified.a1});
}

// (object, key): when the key's tag is 0x52455346 and 0x08B7B8C4 gives zero for its cell, copies the record named by the
// key and passes it to 0x0886DF08 with `object`, then frees it if its header is not 0x08D75298 and its count went to zero.
GT_FUNCTION(0x0886E4D8u, Class_08CBF770_load_fser_record_for_object, Void, (Game &game, Ptr<Object_0886DE00> object, u32 key)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AC28B8, local_4, 4u);
    GT_LOCAL(Object_08AC2900, local_C, 0xCu);
    GT_LOCAL(Object_08AC26D4, local_10, 0x10u);
    GT_LOCAL(Object_08AC2A8C_1, local_14, 0x14u);
    GT_LOCAL(Object_0886C798, local_18, 0x18u);
    func_08AC26D4(game, &local_10, 0u);
    const u32 tag = func_08AC2690(game, key);
    if (tag == 0x52455346u) {
        lookup_variable_stride_entry(game, address_of(local_C), key, 0u);
        const Ptr<u8> cell = func_08AC2900(game, &local_C);
        func_08AC26DC(game);
        if (static_cast<u32>(libc_strcasecmp(game, cell, text_08C9F788)) == 0u) {
            lookup_variable_stride_entry(game, frame.at(8u), key, 2u);
            read_kind_four_or_default(game, frame.at(8u), &local_14, 0u);
            func_08AC26DC(game);
            const u32 length = local_14.f0;
            if (length != 0u) {
                build_source_text_string(game, &local_18, object->handler, length);
                const u32 record = local_18.text;
                lookup_variable_stride_entry(game, address_of(local_4), key, 1u);
                const u32 value = func_08AC28B8(game, &local_4);
                forward_text_to_active_part(game, object, record, value);
                func_08AC26DC(game);
                const u32 held = local_18.text;
                const u32 header = held - 0xCu;
                if (header != data_shared_empty_cell) {
                    const u32 count = exchange_and_add(game, held - 4u, 0xFFFFFFFFu);
                    if (signed_of(count) <= 0) free_memory_3(game, header);
                }
            }
        }
    }
    func_08AC26DC(game);
}

} // namespace gt::game
