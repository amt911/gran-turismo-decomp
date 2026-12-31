// Functions that share the helpers of this file.
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Releases the object held in the global `slot` when it is set: frees what `slot + field` points to, then clears `size` bytes of the global.
void release_global(Game &game, u32 slot, u32 field, u32 size) {
    if (word(game, slot) == 0u) return;
    call_hook_if_non_null(game, word(game, slot + field));
    gt_libc_memset(game, slot, 0u, size);
}

} // namespace

// Releases the record mapped at `index` (16-bit table at self+0x10, -1 = none); if the byte self+0x18 is set, goes on to
// 0x088A2364(self[0x3C], index).
GT_FUNCTION(0x088A23ECu, release_mapped_record, Void, (Game &game, Ptr<Object_08891080_2> self, u32 index)) {
    GT_FRAME(0x20u);
    const s32 slot = self->slot_map[index];
    if (slot < 0) return;
    func_088A3978(game, self->entries + static_cast<u32>(slot) * 0x430u);
    self->slot_map[index] = 0xFFFFu;
    self->slot_flags[slot] = 0u;
    const u32 used = self->used_count - 1u;
    const Ptr<Object_088A3710_1> area = self->slot_entries + static_cast<u32>(slot) * 20u;
    self->used_count = used;
    free_buffers(game, pointer_cast<u8>(area));
    if (self->is_initialized == 0u) return;
    const Ptr<Object_088A11F8> listener = self->record_map;
    frame.close();
    free_node_and_linked(game, listener, index);
}

// Constructor of the object with vtable 0x08CD0A28 (same code as 0x08A1EA50).
GT_FUNCTION(0x08A1E99Cu, mSaveDataUtilPSP_construct_2, Word, (Game &game, Ptr<mSaveDataUtilPSP> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = methods_of_mSaveDataUtilPSP;
    const Ptr<Object_08ACB6A0> member = static_cast<u32>(operator_new(game, 0x60Cu));
    create_object_with_static_2(game, member);
    member->f608 = 0u;
    object->member = member;
    const Ptr<s8> guard = table_save_data_is_ready;
    const Ptr<Object_08C1926C> descriptor = &g_save_data_psp_instance;
    u32 result = static_cast<u32>(*guard);
    if (result == 0u) {
        result = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (result != 0u) {
            descriptor->method_table = pointer_cast<Object_08C1926C_0>(methods_08CD0DB8);
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
        }
    }
    object->descriptor = descriptor;
    return result;
}

// Releases the object held in the global 0x08D40628 when it is set.
GT_FUNCTION(0x08ADB4BCu, release_global_object, Void, (Game &game)) {
    GT_FRAME(0x10u);
    release_global(game, &g_pending_match_table, 4u, 0x4Cu);
}

// Releases the object held in the global 0x08D40674 when it is set.
GT_FUNCTION(0x08ADDF3Cu, release_global_object_2, Void, (Game &game)) {
    GT_FRAME(0x10u);
    release_global(game, &g_settings_pool, 0x24u, 0x2BCu);
}

// Releases the object held in the global 0x08D40A38 when it is set.
GT_FUNCTION(0x08AE94DCu, release_sound_system_global, Void, (Game &game)) {
    GT_FRAME(0x10u);
    release_global(game, &g_numbered_entry_table, 4u, 0x108Cu);
}

} // namespace gt::game
