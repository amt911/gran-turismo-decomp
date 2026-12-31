// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the tagged text resource at `data`: the empty text sentinel is left alone, otherwise the count at data-4 is
// queried and when not positive the header at data-0xC is passed to free_memory_3.
static void release_text_514(Game &game, u32 data) {
    constexpr u32 kEmptyText = data_shared_empty_cell;
    const u32 header = data - 0xCu;
    low_word_before(game, kEmptyText);
    if (header == kEmptyText) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, header);
}

} // namespace

// Reads the resource tagged 0x52455346 ("FSER") named by `key` through the handle slots in the frame of `object`:
// when the tagged text 0x08C9F7B0 is missing, builds a record from the object's field at +0x1C, binds it and releases it
// through 0x08B60804 / 0x08B93554. The slot at frame+0x10 is destroyed on every path.
GT_FUNCTION(0x0886F2DCu, Class_08CBF7D8_load_fser_text_for_object, Void, (Game &game, Ptr<Object_0886E980> object, u32 key)) {
    GT_FRAME(0x40u);
    const SavedAndReloaded saved(game, frame, {{31u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu},
         {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    GT_LOCAL(Object_08AC28B8, slot4, 4u);
    GT_LOCAL(u32, slot8, 8u);
    GT_LOCAL(Object_08AC2900, slot12, 0xCu);
    GT_LOCAL(Object_08AC26D4, slot16, 0x10u);
    GT_LOCAL(Object_0886C798, slot20, 0x14u);
    func_08AC26D4(game, &slot16, 0u);
    const u32 tag = func_08AC2690(game, key);
    if (tag == 0x52455346u) {
        lookup_variable_stride_entry(game, address_of(slot12), key, 0u);
        const Ptr<u8> path = func_08AC2900(game, &slot12);
        func_08AC26DC(game);
        const u32 other = static_cast<u32>(libc_strcasecmp(game, path, text_08C9F7B0));
        if (other == 0u) {
            lookup_variable_stride_entry(game, address_of(slot8), key, 2u);
            slot16.f0 = slot8;
            func_08AC26DC(game);
            const Ptr<Object_0886AF24> field = object->message_handler;
            const u32 size = func_08AC2900(game, pointer_cast<Object_08AC2900>(&slot16));
            build_source_text_string(game, &slot20, field, size);
            const u32 record = slot20.text;
            lookup_variable_stride_entry(game, address_of(slot4), key, 1u);
            const u32 value = func_08AC28B8(game, &slot4);
            set_child_five_pair(game, object, record, value);
            func_08AC26DC(game);
            release_text_514(game, slot20.text);
        }
    }
    func_08AC26DC(game);
}

// self (a0). If word(self) is set: builds a stream at self+8 from the two words at self, reads `count` entries of the
// object at self+0x94 into a stack array and for each calls 0x08890C5C and 0x08890B20 with its index and hands the
// entry with both answers to 0x08896040; then virtual +0x1C on that object, sets byte self+0xA0 and calls 0x088910B8.
// Returns 1 (0 when word(self) is clear).
GT_FUNCTION(0x08891F04u, start_replay_recording, Void, (Game &game, Ptr<Object_088910E4> self)) {
    GT_FRAME(0x40u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
         {21u, 0x24u}, {22u, 0x28u}, {30u, 0x2Cu}, {31u, 0x30u}});
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    if (self->f0 == 0u) return;
    visible.set(2u, self);
    const u32 count = collect_answered_slot_objects(game, self->f94, 0u, 0u);
    visible.set(5u, self + 8u);
    visible.set(6u, count);
    func_0888F53C(game, address_of(self->replay_buffer), self->f0, self->f4);
    const Ptr<Object_0888F53C> stream = address_of(self->replay_buffer);
    const u32 last = self->f10 != 0u ? 0u : 0xFFFFFFFFu;
    write_replay_data_without_flag(game, stream, self->f8C, self->f90, self->f94, self->f98, self->f9C, count, last);
    {
        VariableFrame array(game, 0u);
        const Ptr<u32> entries = array.alloca_bytes(count * 4u, 0x1Eu, 4u);
        collect_answered_slot_objects(game, self->f94, entries, count);
        if (signed_of(count) > 0) {
            visible.set(3u, entries);
            visible.set(4u, 0u);
            for (u32 index = 0u; index != count; ++index) {
                const Ptr<Object_08896040> entry = entries[index];
                visible.set(1u, entry);
                const Ptr<Object_08894B60> first = get_secondary_entry_data(game, pointer_cast<u32>(stream), index);
                visible.set(0u, first);
                const u32 second = get_secondary_entry_word(game, pointer_cast<u32>(stream), index);
                visible.set(4u, index + 1u);
                func_08896040(game, entry, first, second);
            }
        }
        const Ptr<Object_08865F04_2> object = self->f94;
        call_virtual(game, object, 0x1Cu, {object});
        self->is_recording = 1u;
        func_088910B8(game, address_of(self->replay_stream));
    }
}

} // namespace gt::game
