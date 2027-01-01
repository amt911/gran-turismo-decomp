// Functions that share the helpers of this file.
#include "gt/types/088E.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// Looks up the entry of the table at +0x454 whose flag byte is set and whose id (+0x200) matches the sign-extended a1. A hit
// with a non-null slot and object runs the object's vtable slot 0x90 and, when it agrees, 08B43554 with the object's halfword
// cleared. 08B3457C closes it; the result is 1 for a hit, else 0.
GT_FUNCTION(0x08B435E0u, Class_08CDA9A0_release_record_ownership, Word, (Game &game, Ptr<Object_08B08450> self, u32 key)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    const u32 id = sext(key, 16);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B41560_table> table = self + 0x454u;
    const u32 count = table->capacity;
    Ptr<Object_08B435E0_object> object = 0u;
    if (count != 0u) {
        u32 index = 0u;
        do {
            if (table->used_flags[index] != 0u && table->keys[index] == id) {
                const Ptr<Object_08B435E0_slot> slot = static_cast<s32>(index) >= 0 ? u32(table->entries[index]) : 0u;
                if (slot != 0u) object = slot->f0;
                break;
            }
            ++index;
        } while (count != index);
    }
    if (object != 0u) {
        const Ptr<Object_088EAB7C_vtable> vtable = self->method_table;
        const u32 wanted = sext(object->wanted, 16);
        const u32 method = vtable->ownership_check;
        if (wanted == call_pointer(game, method, {self}).v0) {
            const u32 value = sext(object->f0, 16);
            object->wanted = 0u;
            send_id_pair_command(game, self, value, 0u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return object != 0u ? 1u : 0u;
}

} // namespace gt::game
