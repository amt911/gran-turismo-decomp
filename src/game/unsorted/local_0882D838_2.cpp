// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Constructor of `self`: base constructor, vtable 0x08CBBBC0, a 16-byte member at +0x18, the one-time static record at +0x1C
// and the member's handle at +0x14.
GT_FUNCTION(0x0882D838u, mOrganizer_construct, Void, (Game &game, Ptr<mOrganizer> self)) {
    constexpr u32 kGuard = &g_organizer_is_ready;
    constexpr u32 kRecord = &g_organizer_methods;
    constexpr u32 kEmptyName = &g_empty_holder;
    GT_FRAME(0x20u);
    VisibleRegisters visible(game);
    visible.set(2u, self);
    visible.set(1u, 0x08CF0000u);
    mGameObjectManager_construct_2(game, pointer_cast<mGameObjectManager>(self));
    self->method_table = methods_of_mOrganizer;
    const Ptr<Object_08860050> member = operator_new(game, 0x10u);
    visible.set(0u, member);
    create_object_with_static_3(game, member);
    func_08A21F8C(game, address_of(member->f8), kEmptyName);
    func_08835AA8(game, member + 0xCu, kEmptyName);
    self->holder_slot.f0 = member;
    visible.set(1u, kGuard);
    visible.set(3u, kRecord);
    visible.set(0u, self + 0x18u);
    if (u8_at(game, kGuard) == 0u && static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
        put(game, kRecord, methods_08CBE908);
        cxa_guard_release(game, kGuard);
    }
    const Ptr<Object_08860050> owner = self->holder_slot.f0;
    self->holder_slot.holder = kRecord;
    self->f14 = func_08860050(game, owner);
}

// Lazily builds the 0x1CB0-byte data block of the holder's owner (kept at owner+0x4C8) unless the owner's byte +0x4CC is set.
GT_FUNCTION(0x088A61A4u, CarParameter_begin_info, Void, (Game &game, Ptr<Object_088A61A4> holder)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088A61A4_base> owner = holder->f0;
    if (owner->is_initialized != 0u) return;
    VisibleRegisters visible(game);
    visible.set(1u, owner);
    visible.set(3u, holder);
    const Ptr<Object_0893C2C0> created = operator_new(game, 0x1CB0u);
    visible.set(0u, created);
    gt_libc_memset(game, address_of(created->f0), 0u, 0x1CB0u);
    owner->f4C8 = created;
    const Ptr<Object_088A61A4_base> base = holder->f0;
    const s32 selected = base->selected_index;
    const Ptr<Object_0893C2C0> block = base->f4C8;  // read again: the clear may have reached the holder
    visible.set(0u, block);
    build_parameters_from_spec(game, address_of(base->parameters[selected]), pointer_cast<Object_088A6068_1>(block));
    const Ptr<CarRecord> middle = address_of(block->middle_record);
    visible.set(2u, middle);
    build_physics_with_engine_data(game, middle, block, holder->f0 + 0xCu, 0xFFFFFFFFu);
    const Ptr<Object_08948D04_1> last = address_of(block->last_item);
    visible.set(1u, last);
    build_power_and_gear_info(game, block, address_of(block->power_gear_info), last, holder->f0 + 0xCu);
    block->performance_score = compute_performance_score(game, middle, last);
}

// Behind a virtual guard (slot 0x10C) and a non-null object at self+0x24: builds a scratch word vector holding self+0x1C followed by the
// elements of the container at self+0x28, hands it to slot 0xCC of that object, then frees it. Always returns 1.
GT_FUNCTION(0x0899CB44u, mScriptEvent_invoke_event_callback, Word, (Game &game, Ptr<mScriptEvent> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    VisibleRegisters visible(game);
    visible.set(5u, self);
    if (call_virtual(game, self, 0x10Cu, {self}).v0 == 0u || self->holder == 0u) return 1u;
    const Ptr<u32> source = self + 0x28u;
    const Ptr<Object_0881B068> container = *source;
    visible.set(7u, source);
    visible.set(0u, container);
    if (container == 0u) gt_core_null_object_check(game);
    const s32 elements = signed_of(container->interface_objects[1u].end - container->interface_objects[1u].begin) >> 2;
    const u32 count = static_cast<u32>(elements) + 1u;
    const u32 bytes = count << 2;
    visible.set(1u, address_of(local_4));
    visible.set(2u, bytes);
    visible.set(3u, count);
    visible.set(4u, static_cast<u32>(elements));
    visible.set(6u, address_of(local_C));
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    const u32 block = allocate_memory(game, bytes, 4u);
    visible.set(0u, block);
    put(game, frame.at(0x1Cu), block + bytes);
    put(game, frame.at(0x14u), block);
    put(game, frame.at(0x18u), block);
    Holder_make_empty(game, address_of(local_4));
    fill_with_holder_copies(game, block, count, &local_4);
    gt_core_holder_destroy(game, &local_4);

    const u32 begin = word(game, frame.at(0x14u));
    visible.set(0u, begin);
    visible.set(2u, begin + bytes);
    put(game, frame.at(0x18u), begin + bytes);
    local_8 = self->f1C;
    Holder_copy_2(game, address_of(local_C), address_of(local_8));
    if (begin != address_of(local_C)) gt_core_holder_reset(game, begin, local_C);
    gt_core_holder_destroy(game, &local_C);

    for (u32 index = 0u; index < static_cast<u32>(elements); ++index) {
        const u32 to = word(game, frame.at(0x14u)) + (index + 1u) * 4u;
        const Ptr<Object_0899CB44_from> from = word(game, *source + 0x14u) + index * 4u;
        visible.set(1u, index + 1u);
        visible.set(0u, (index + 2u) * 4u);
        if (to != from) gt_core_holder_reset(game, to, from->f0);
    }

    const u32 holder = frame.at(0x10u);
    visible.set(1u, holder);
    Holder_make_empty(game, holder);
    const Ptr<Object_0899CB44_object> object = self->holder;
    visible.set(0u, object);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0899CB44_table> table = object->method_table;
    const u32 first = word(game, frame.at(0x14u));
    const u32 size = static_cast<u32>(signed_of(word(game, frame.at(0x18u)) - first) >> 2);
    low_word_before(game, table);
    high_word_before(game, first);
    call_address(game, table->fCC, {object, holder, size, first});
    gt_core_holder_destroy(game, holder);
    destroy_holder_range(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)), frame.at(0u));

    const u32 storage = word(game, frame.at(0x14u));
    if (storage != 0u) free_memory(game, storage);
    return 1u;
}

// Initialises the session object `self` from a parameter block: its three strings, two words and a 16-byte constant, then runs it
// until it is no longer busy. `slot` receives 0 or the word at self+0x84; `flag` demands the value 0x7530 or mode 1. Returns 0, a status or 14.
GT_FUNCTION(0x08A1CECCu, run_session_request, Word, (Game &game, Ptr<Object_08A1CB1C> self, u32 first, Ptr<Object_08A1CECC_2> block, Ptr<Object_08A1CECC_3> third, u32 slot, u32 flag)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08A1CDBC> inner = address_of(self->request);
    // The callees see the saved registers as the original sets them.
    VisibleRegisters visible(game);
    const Ptr<u8> text_a = block->text_a;
    const Ptr<u8> text_b = block->text_b;
    const Ptr<u8> text_c = block->text_c;
    // The slot and the masked flag are spilled to the frame and read back after the calls.
    local_0 = slot;
    local_4 = flag & 0xFFu;
    const u32 extra_b = block->extra_b;
    const u32 extra_a = block->extra_a;
    visible.set(0u, first);
    visible.set(1u, text_a);
    visible.set(2u, text_b);
    visible.set(3u, third);
    visible.set(4u, text_c);
    visible.set(5u, extra_a);
    visible.set(6u, extra_b);
    visible.set(7u, self);
    visible.set(8u, inner);
    fill_info_block(game, inner);
    inner->f30 = first;
    libc_strncpy(game, address_of(self->request.f3C), text_a, 0xDu);
    libc_strncpy(game, address_of(self->request.f4C), text_b, 0x14u);
    inner->f60 = third;
    libc_strncpy(game, address_of(self->request.third_name), text_c, 0xDu);
    // lwl/lwr and swl/swr of the 16-byte constant: the third and fourth words are completed after the first stores.
    constexpr u32 kConstant = table_request_defaults;
    const Ptr<u8> target = self + 0x5E4u;
    const u32 word_0 = word(game, kConstant);
    const u32 word_1 = word(game, kConstant + 4u);
    for (u32 index = 0u; index < 4u; ++index) target[index] = word_0 >> (index * 8u);
    const u32 word_2 = word(game, kConstant + 8u);
    // swl of the second word (its upper bytes), then the last load, then swr (the lower bytes).
    const u32 split = (target + 7u) & ~3u;
    for (u32 index = 0u; index < 4u; ++index) {
        if (target + 4u + index >= split) target[index + 4u] = word_1 >> (index * 8u);
    }
    const u32 word_3 = word(game, kConstant + 0xCu);
    for (u32 index = 0u; index < 4u; ++index) target[index + 4u] = word_1 >> (index * 8u);
    for (u32 index = 0u; index < 4u; ++index) target[index + 8u] = word_2 >> (index * 8u);
    inner->f74 = extra_a;
    inner->f78 = extra_b;
    inner->f5EC = 0u;
    for (u32 index = 0u; index < 4u; ++index) target[index + 12u] = word_3 >> (index * 8u);
    func_08ACB5B4(game, self, inner);
    while (func_08ACB1BC(game, self) != 0u) {
    }
    const u32 status = get_status_code(game, self);
    if (status != 0u) {
        put(game, local_0, 0u);
        return status;
    }
    const u32 demanded = local_4;
    const u32 answer = inner->answer;
    if (demanded != 0u && answer != 0x7530u && (inner->flags & 3u) != 1u) {
        put(game, local_0, 0u);
        return 0xEu;
    }
    put(game, local_0, answer);
    return 0u;
}

} // namespace gt::game
