// Functions that share the helpers of this file.
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release(Game &game, u32 string, u32 allocator) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 chars = word(game, string);
    if (chars - 0xCu == kEmptyStringRep) return;
    const s32 old = static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu));
    if (old <= 0) (void)String_free_block(game, chars - 0xCu);
}

u32 registry(Game &game, u32 ref) {
    const u32 object = word(game, ref);
    if (object == 0u) (void)gt_core_null_object_check(game);
    return object;
}

} // namespace

GT_FUNCTION(0x08A14D94u, load_project_and_start_thread, Void, (Game &game, Ptr<Object_08A14D94> self)) {
    constexpr u32 kEmptyText = text_08CA9B30;
    constexpr u32 kFormatText = text_08CA9B40;
    constexpr u32 kWorkerEntry = 0x08A14D6Cu;
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, registry_ref, 0xCu);
    GT_LOCAL(Object_089C9F24_1, handle_ref, 0x10u);
    const Ptr<u8> name = address_of(self->f10D);
    get_shared_manager_singleton(game, address_of(registry_ref));
    func_089C4CC4(game, registry(game, address_of(registry_ref)), name);
    const Ptr<Object_089C5D04_1> found_in = registry(game, address_of(registry_ref));
    GT_LOCAL(Object_08B85EB8, text, 8u);
    String_from_text(game, &text, kEmptyText, frame.at(3u));
    get_project_value_by_name(game, &handle_ref.object_handle, found_in, address_of(text));
    release(game, address_of(text), frame.at(1u));
    if (handle_ref.object_handle == 0u) {
        GT_LOCAL(u8, buffer, 0x24u);
        gt_libc_snprintf(game, address_of(buffer), 0x80u, kFormatText, name);
        const Ptr<Object_089C4FD4> owner = registry(game, address_of(registry_ref));
        GT_LOCAL(Object_08B85EB8, label, 4u);
        String_from_text(game, &label, &buffer, frame.at(2u));
        load_project_from_file(game, owner, &handle_ref, address_of(label), 1u);
        release(game, address_of(label), frame.at(0u));
    }
    create_update_context(game, registry(game, address_of(registry_ref)));
    const Ptr<Object_08A14D94_entry> entry = func_089C4FD4(game, registry(game, address_of(registry_ref)));
    const Ptr<Object_08A1AA24> slot_object = address_of(self->slot_object);
    call_pointer(game, entry->method_table->f124, {entry});
    func_08AD0018(game, slot_object);
    set_value_locked(game, slot_object, entry);
    put(game, frame.at(0x18u), 0x10000u);
    put(game, frame.at(0x20u), self);
    put(game, frame.at(0x1Cu), kWorkerEntry);
    put(game, frame.at(0x14u), 0u);
    const u32 attributes = get_ranged_priority(game, 1u, 5u);
    const u32 state = func_08B2E134(game, attributes);
    const Ptr<Object_08B1BA0C> handle = create_thread_record(game, frame.at(0x1Cu), frame.at(0x14u), state);
    put(game, self + 0x104u, handle);
    func_08B2E214(game, address_of(handle->thread));
    gt_core_holder_destroy(game, &handle_ref.object_handle);
    gt_core_holder_destroy(game, &registry_ref);
}

} // namespace gt::game
