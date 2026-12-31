// Functions that share the helpers of this file.
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/visibility.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// 0x08B42D80 (a0 = the object, a1 = the key): 0x08B344E0 on the object's +0x12C, then the key is looked up in the table at +0x454 (flags at
// +0x400, keys at +0x200, entries at +0x000 of the table's word list, +0x480 the count); a found entry whose key matches a record gets 0x08B42D10
// after its slot 0x90 agrees, and 0x08B3457C releases the +0x12C. Returns 1 when the record was handled, else 0.
GT_FUNCTION(0x08B42D80u, Class_08CDA9A0_send_command_if_owned, Word, (Game &game, Ptr<Object_08B08450> self, u32 key)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B41560_table> table = self + 0x454u;
    const u32 count = table->capacity;
    u32 handled = 0u;
    if (count != 0u) {
        u32 index = 0u;
        bool found = false;
        while (!found) {
            if (table->used_flags[index] != 0u && key == table->keys[index]) {
                found = static_cast<s32>(index) >= 0;
                break;
            }
            ++index;
            if (count == index) break;
        }
        const Ptr<Object_08B42D80_entry> entry = found ? u32(table->entries[index]) : 0u;
        const Ptr<Object_08B42D80_record> record = entry != 0u ? Ptr<Object_08B42D80_record>(entry->record) : nullptr;
        if (record != 0u) {
            const Ptr<Object_088EAB7C_vtable> vtable = self->method_table;
            const u32 wanted = sext(record->f16, 16);
            const u32 method = vtable->ownership_check;
            if (wanted == call_pointer(game, method, {self}).v0) {
                send_halfword_command(game, self, sext(record->f0, 16));
                handled = 1u;
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return handled;
}

// 0x08BA637C (a0 = the object, a1 = the id): 0x08B569A0 and 0x08B566BC on the object's +8, then the +0x9A count: when it is positive
// 0x08B543B4 must answer nonzero (else the function ends). The slot 0x48 of the owner is called (or the word at +0x40's halfword +0x10 is
// taken); 0x08884B1C gives a value stored at +0xC of the owner's +4, and each of the count entries at +0 is released with 0x08884D6C,
// 0x08884BD8 and 0x08AFA170 when it reports nonzero. Ends with a tail call to 0x08B56940.
GT_FUNCTION(0x08BA637Cu, Class_08CC1710_apply_tracks_to_flagged_entries, Word, (Game &game, Ptr<Object_08BA61DC> owner, u32 id)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08BA637C_slot> slot = address_of(owner->slot);
        render::push_matrix(game);
        render::multiply_matrix(game, slot->matrix);
        Ptr<Object_088737EC> list = slot->matrix;
        const u32 pending = sext(u16_at(game, list + 0x9Au), 16);
        bool ready = true;
        if (static_cast<s32>(pending) > 0) {
            ready = render::any_point_visible(game, pending, list + 0x9Cu) != 0u;
            if (ready) list = slot->matrix;
        }
        if (ready) {
            const Ptr<Object_08884B98_object> source = bits(list->f48.f0);
            u32 count = 0u;
            if (source != 0u) {
                const Ptr<Object_08BA637C_vtable> vtable = source->method_table;
                const u32 method = vtable->method_address;
                count = call_pointer(game, method, {source}).v0;
            } else {
                const Ptr<Object_088853F0_1> info = list->container.f8[0u];
                if (info != 0u) count = info->entry_count;
            }
            const u32 value = get_valid_state_code(game, id);
            const Ptr<Object_08BA637C_context> context = address_of(slot->context);
            context->fC = value;
            if (count != 0u) {
                u32 index = 0u;
                do {
                    if (is_flag_set(game, slot->matrix, index) != 0u) {
                        update_held_object_value(game, context->held_object, index);
                        run_one_or_all_track_entries(game, context->f4, index, context->f8, context->fC);
                    }
                    ++index;
                } while (count != index);
            }
        }
    }
    return render::pop_matrix(game);
}

} // namespace gt::game
