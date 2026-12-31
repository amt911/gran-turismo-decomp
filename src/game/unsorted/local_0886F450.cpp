// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 singleton_once(Game &game, u32 guard, u32 storage, u32 vtable) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = ((storage + 0x8000u) & 0xFFFF0000u);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) != 0u) return answer;
    if ((answer_2 = static_cast<u32>(cxa_guard_acquire(game, guard))) != 0u) {
        put(game, storage, vtable);
        answer_2 = static_cast<u32>(cxa_guard_release(game, guard));
    }
    return answer_2;
}

void release_shared_string(Game &game, u32 text, u32 frame_base) {
    const u32 rep = text - 0xCu;
    if (rep == data_shared_empty_cell) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    free_memory_3(game, rep);
}

} // namespace

// 0x088662A8 (a0 = object, a1 = argument, a2 = argument): gt_libc_memset(object, 0, argument), then under the lock
// 0x08CE2DCC (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock) serialize_record_2(argument, object, func_088666E8()) is built into a value object
// at sp (create_car_parameter) by func_088A6AB4, and copy_record_out(Class_08CC1FF0_construct(sp+8) after CarDriverParameter_set_type) is called twice on it;
// the temporaries are destroyed (release_held_object_2, release_info_and_object) and v0 is the last call's.
// 0x0886F450 (a0 = object): two shared strings (the +0x130 and +0x134 members of the object at +0x70) are released:
// swap_string_data fills a slot with each rep, then the copy-on-write release runs (rep compared with the empty rep
// 0x08D75298, exchange_and_add steps the count, free_memory_3 frees).
GT_FUNCTION(0x0886F450u, clear_two_strings, Void, (Game &game, Ptr<Object_0886F450> self)) {
    GT_FRAME(0x30u);
    put(game, frame.at(8u), table_shared_text);
    swap_string_data(game, frame.at(8u), address_of(self->owner->f130));
    release_shared_string(game, word(game, frame.at(8u)), frame.at(1u));
    put(game, frame.at(4u), table_shared_text);
    swap_string_data(game, frame.at(4u), self->owner + 0x134u);
    release_shared_string(game, word(game, frame.at(4u)), frame.at(0u));
}

// 0x0889D984 (a0 = out pair, a1 = count): allocates a 0x34-byte object, LightMutex_create(object), count at +0x2C and zero at
// +0x28 and +0x30, then under the object's own lock (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock) the count * 8 bytes are allocated by
// operator_new_array into +0x28; the object goes to *out and the +0x4 slot gets the function-local static (guard 0x08D75EF8,
// storage 0x08D75F00, vtable 0x08CC23F0).
GT_FUNCTION(0x0889D984u, create_locked_list, Word, (Game &game, Ptr<Object_0889D984> out, u32 count)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_0889D984_object> object = static_cast<u32>(operator_new(game, 0x34u));
    LightMutex_create(game, address_of(object->mutex));
    object->mutex.channel.f4 = count;
    object->mutex.channel.waiters = 0u;
    object->mutex.channel.head = 0u;  // the lock call's delay slot: before the lock
    gt_libc_page_heap_heap_lock(game, object);
    const u32 entries = object->mutex.channel.f4;
    if (entries != 0u) {
        const u32 allocated = static_cast<u32>(operator_new_array(game, entries << 3u));
        object->mutex.channel.waiters = allocated;
    }
    gt_libc_page_heap_heap_unlock(game, object);
    out->f0 = object;
    (void)(result = singleton_once(game, &g_locked_callback_list_is_ready, &g_locked_callback_list, methods_08CC23F0));
    out->locked_callback_list = &g_locked_callback_list;
    return result;
}

} // namespace gt::game
