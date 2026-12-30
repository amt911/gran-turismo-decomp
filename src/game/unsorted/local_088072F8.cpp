// Functions that share the helpers of this file.
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 target_object(Game &game, const Frame &frame) {
    const u32 object = word(game, word(game, frame.at(0x180u)));
    if (object == 0u) {
        gt_core_null_object_check(game);
    }
    return object;
}

u32 manager_at(Game &game, const Frame &frame, u32 slot) {
    const u32 manager = word(game, frame.at(slot));
    if (manager == 0u) {
        gt_core_null_object_check(game);
    }
    return manager;
}

void register_entry(Game &game, const Frame &frame, u32 manager_slot, u32 name_slot, u32 name, u32 value_slot, u32 value, u32 wrapper_slot, u32 vtable, u32 priority) {
    const u32 manager = manager_at(game, frame, manager_slot);
    const u32 pointer_slot = value_slot + 4u;
    Symbol_from_text(game, frame.at(name_slot), name);
    const u32 entry = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, frame.at(value_slot), value);
    stType_construct_5(game, entry, frame.at(value_slot));
    Symbol_release(game, frame.at(value_slot));
    put(game, entry, vtable);
    put(game, frame.at(pointer_slot), entry);
    Holder_copy_6(game, frame.at(wrapper_slot), frame.at(pointer_slot));
    define_member(game, manager, frame.at(name_slot), frame.at(wrapper_slot), 0xFFFFFFFFu, priority);
    gt_core_holder_destroy(game, frame.at(wrapper_slot));
    Symbol_release(game, frame.at(name_slot));
}

} // namespace

GT_FUNCTION(0x088072F8u, register_script_structures, Void, (Game &game, Ptr<Object_08805D60> self)) {
    Frame frame(game, 0x1C0u);
    put(game, frame.at(0x180u), self);

    // descriptor 0x168: built from (0x08C97E60, 0x488) and handed to the target's setup call
    create_named_structure_2(game, frame.at(0x168u), text_08C97E60, 0x10488u);
    const Ptr<Object_08808D54> object = target_object(game, frame);
    define_holder_by_name(game, object, frame.at(0x168u));
    // descriptors 0x16C and 0x17C hold the managers used by the entry blocks below
    create_named_structure_2(game, frame.at(0x16Cu), text_08C97E70, 0xF0u);
    create_named_structure_2(game, frame.at(0x17Cu), text_08C97E7C, 0x18u);

    register_entry(game, frame, 0x17Cu, 0x164u, text_08C97E88, 0xACu, text_08C97E8C, 0x160u, methods_of_stULong, 0u);
    register_entry(game, frame, 0x17Cu, 0x15Cu, text_08C97E94, 0xA4u, text_08C97E9C, 0x158u, methods_of_stInt, 8u);
    register_entry(game, frame, 0x17Cu, 0x154u, text_08C97EA4, 0x9Cu, text_08C97EAC, 0x150u, methods_of_stByte, 0xCu);
    register_entry(game, frame, 0x17Cu, 0x14Cu, text_08C97EB4, 0x94u, text_08C97EAC, 0x148u, methods_of_stByte, 0xDu);
    register_entry(game, frame, 0x17Cu, 0x144u, text_08C97EBC, 0x8Cu, text_08C97EAC, 0x140u, methods_of_stByte, 0xEu);
    register_entry(game, frame, 0x17Cu, 0x13Cu, text_08C97EC8, 0x84u, text_08C97EAC, 0x138u, methods_of_stByte, 0xFu);
    register_entry(game, frame, 0x17Cu, 0x134u, text_08C97ED0, 0x7Cu, text_08C97ED8, 0x130u, methods_of_stLong, 0x10u);

    // a copied entry into the 0x16C manager, then its method binding
    {
        u32 source = frame.at(0x17Cu);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x16Cu);
        const u32 pointer_slot = 0x12Cu - 0xB4u;
        const Ptr<stArray> entry = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, entry, source, 0xAu);
        put(game, frame.at(pointer_slot), entry);
        Holder_copy_6(game, frame.at(0x12Cu), frame.at(pointer_slot));
        define_member_by_name(game, manager, text_08C97EE0, frame.at(0x12Cu), 0xFFFFFFFFu, 0u);
        gt_core_holder_destroy(game, frame.at(0x12Cu));
    }
    register_native_method(game, manager_at(game, frame, 0x16Cu), text_08C97EE8, 0x08806C44u);
    gt_core_holder_destroy(game, frame.at(0x17Cu));

    // rebuild 0x170 (0x1E0) and 0x17C (0x18), then hand 0x17C to the new manager
    create_named_structure_2(game, frame.at(0x170u), text_08C97EF0, 0x1E0u);
    create_named_structure_2(game, frame.at(0x17Cu), text_08C97E7C, 0x18u);
    define_holder_by_name(game, manager_at(game, frame, 0x170u), frame.at(0x17Cu));

    register_entry(game, frame, 0x17Cu, 0x128u, text_08C97E88, 0x70u, text_08C97E8C, 0x124u, methods_of_stULong, 0u);
    register_entry(game, frame, 0x17Cu, 0x120u, text_08C97EFC, 0x68u, text_08C97E9C, 0x11Cu, methods_of_stInt, 8u);
    register_entry(game, frame, 0x17Cu, 0x118u, text_08C97EA4, 0x60u, text_08C97EAC, 0x114u, methods_of_stByte, 0xCu);
    register_entry(game, frame, 0x17Cu, 0x110u, text_08C97EB4, 0x58u, text_08C97EAC, 0x10Cu, methods_of_stByte, 0xDu);
    register_entry(game, frame, 0x17Cu, 0x108u, text_08C97EBC, 0x50u, text_08C97EAC, 0x104u, methods_of_stByte, 0xEu);
    register_entry(game, frame, 0x17Cu, 0x100u, text_08C97EC8, 0x48u, text_08C97EAC, 0xFCu, methods_of_stByte, 0xFu);
    register_entry(game, frame, 0x17Cu, 0xF8u, text_08C97ED0, 0x40u, text_08C97ED8, 0xF4u, methods_of_stLong, 0x10u);

    // copied entries into the 0x170 manager (priorities 0 and 0xF0), then its method binding
    {
        u32 source = frame.at(0x17Cu);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x170u);
        const u32 pointer_slot = 0xF0u - 0xB4u;
        const Ptr<stArray> entry = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, entry, source, 0xAu);
        put(game, frame.at(pointer_slot), entry);
        Holder_copy_6(game, frame.at(0xF0u), frame.at(pointer_slot));
        define_member_by_name(game, manager, text_08C97EE0, frame.at(0xF0u), 0xFFFFFFFFu, 0u);
        gt_core_holder_destroy(game, frame.at(0xF0u));
    }
    {
        u32 source = frame.at(0x17Cu);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x170u);
        const u32 pointer_slot = 0xECu - 0xB4u;
        const Ptr<stArray> entry = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, entry, source, 0xAu);
        put(game, frame.at(pointer_slot), entry);
        Holder_copy_6(game, frame.at(0xECu), frame.at(pointer_slot));
        define_member_by_name(game, manager, text_08C97F04, frame.at(0xECu), 0xFFFFFFFFu, 0xF0u);
        gt_core_holder_destroy(game, frame.at(0xECu));
    }
    register_native_method(game, manager_at(game, frame, 0x170u), text_08C97EE8, 0x088068B0u);
    gt_core_holder_destroy(game, frame.at(0x17Cu));

    // descriptor 0x174 (8 bytes) and the entries registered through it
    create_named_structure_2(game, frame.at(0x174u), text_08C97F14, 8u);
    register_entry(game, frame, 0x174u, 0xE8u, text_08C97F20, 0x30u, text_08C97E9C, 0xE4u, methods_of_stInt, 0u);
    register_entry(game, frame, 0x174u, 0xE0u, text_08C97F28, 0x28u, text_08C97E9C, 0xDCu, methods_of_stInt, 4u);
    register_native_method(game, manager_at(game, frame, 0x174u), text_08C97F34, 0x08806730u);

    // descriptor 0x178 (0xC bytes) and the entries registered through it
    create_named_structure_2(game, frame.at(0x178u), text_08C97F40, 0xCu);
    register_entry(game, frame, 0x178u, 0xD8u, text_08C97F4C, 0x20u, text_08C97E9C, 0xD4u, methods_of_stInt, 0u);
    register_entry(game, frame, 0x178u, 0xD0u, text_08C97EFC, 0x18u, text_08C97E9C, 0xCCu, methods_of_stInt, 0u);
    register_entry(game, frame, 0x178u, 0xC8u, text_08C97F54, 0x10u, text_08C97E9C, 0xC4u, methods_of_stInt, 0u);
    register_object_handlers(game, frame.at(0x178u));

    // the last group goes through the manager in 0x168, copying from the other descriptors
    {
        u32 source = frame.at(0x16Cu);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x168u);
        const u32 pointer_slot = 0xC0u - 0xB4u;
        const Ptr<stArray> entry = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, entry, source, 0x5Au);
        put(game, frame.at(pointer_slot), entry);
        Holder_copy_6(game, frame.at(0xC0u), frame.at(pointer_slot));
        define_member_by_name(game, manager, text_08C97E48, frame.at(0xC0u), 0xFFFFFFFFu, 0u);
        gt_core_holder_destroy(game, frame.at(0xC0u));
    }
    {
        u32 source = frame.at(0x170u);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x168u);
        const u32 pointer_slot = 0xBCu - 0xB4u;
        const Ptr<stArray> entry = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, entry, source, 0x5Au);
        put(game, frame.at(pointer_slot), entry);
        Holder_copy_6(game, frame.at(0xBCu), frame.at(pointer_slot));
        define_member_by_name(game, manager, text_08C97E54, frame.at(0xBCu), 0xFFFFFFFFu, 0x5460u);
        gt_core_holder_destroy(game, frame.at(0xBCu));
    }
    {
        u32 source = frame.at(0x174u);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x168u);
        const u32 pointer_slot = 0xB8u - 0xB4u;
        const Ptr<stArray> entry = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, entry, source, 0x66u);
        put(game, frame.at(pointer_slot), entry);
        Holder_copy_6(game, frame.at(0xB8u), frame.at(pointer_slot));
        define_member_by_name(game, manager, text_08C97F68, frame.at(0xB8u), 0xFFFFFFFFu, 0xFD20u);
        gt_core_holder_destroy(game, frame.at(0xB8u));
    }
    {
        u32 source = frame.at(0x178u);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x168u);
        const u32 pointer_slot = 0xB4u - 0xB4u;
        const Ptr<stArray> entry = allocate_memory(game, 0x44u, 4u);
        stArray_construct(game, entry, source, 0x5Au);
        put(game, frame.at(pointer_slot), entry);
        Holder_copy_6(game, frame.at(0xB4u), frame.at(pointer_slot));
        define_member_by_name(game, manager, text_08C97DE4, frame.at(0xB4u), 0xFFFFFFFFu, 0x10050u);
        gt_core_holder_destroy(game, frame.at(0xB4u));
    }

    // publish the built handle, then bind the three methods on the target object
    register_three_methods(game, frame.at(0x168u));
    g_game_record_value = word(game, frame.at(0x168u));
    register_named_method(game, target_object(game, frame), text_08C97F74, 0x08805EFCu);
    register_named_method(game, target_object(game, frame), text_08C97F8C, 0x08805FD0u);
    register_named_method(game, target_object(game, frame), text_08C97FA8, 0x08806384u);

    // tear the five descriptors down in reverse order; the last callee's v0 is this function's result
    gt_core_holder_destroy(game, frame.at(0x178u));
    gt_core_holder_destroy(game, frame.at(0x174u));
    gt_core_holder_destroy(game, frame.at(0x170u));
    gt_core_holder_destroy(game, frame.at(0x16Cu));
    gt_core_holder_destroy(game, frame.at(0x168u));
}

} // namespace gt::game
