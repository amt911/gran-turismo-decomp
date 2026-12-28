// Functions that share the helpers of this file.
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
    func_08A69B3C(game, frame.at(name_slot), name);
    const u32 entry = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, frame.at(value_slot), value);
    func_08A52660(game, entry, frame.at(value_slot));
    func_08A69D68(game, frame.at(value_slot));
    put(game, entry, vtable);
    put(game, frame.at(pointer_slot), entry);
    func_08A52AB0(game, frame.at(wrapper_slot), frame.at(pointer_slot));
    func_08A535A4(game, manager, frame.at(name_slot), frame.at(wrapper_slot), 0xFFFFFFFFu, priority);
    gt_core_holder_destroy(game, frame.at(wrapper_slot));
    func_08A69D68(game, frame.at(name_slot));
}

} // namespace

GT_FUNCTION(0x088072F8u, func_088072F8, Void, (Game &game, Ptr<Object_08805D60> a0)) {
    Frame frame(game, 0x1C0u);
    put(game, frame.at(0x180u), a0);

    // descriptor 0x168: built from (0x08C97E60, 0x488) and handed to the target's setup call
    func_08B86F3C(game, frame.at(0x168u), 0x08C97E60u, 0x10488u);
    const Ptr<Object_08808D54> object = target_object(game, frame);
    func_08A7CE50(game, object, frame.at(0x168u));
    // descriptors 0x16C and 0x17C hold the managers used by the entry blocks below
    func_08B86F3C(game, frame.at(0x16Cu), 0x08C97E70u, 0xF0u);
    func_08B86F3C(game, frame.at(0x17Cu), 0x08C97E7Cu, 0x18u);

    register_entry(game, frame, 0x17Cu, 0x164u, 0x08C97E88u, 0xACu, 0x08C97E8Cu, 0x160u, 0x08CB7E20u, 0u);
    register_entry(game, frame, 0x17Cu, 0x15Cu, 0x08C97E94u, 0xA4u, 0x08C97E9Cu, 0x158u, 0x08CB79B8u, 8u);
    register_entry(game, frame, 0x17Cu, 0x154u, 0x08C97EA4u, 0x9Cu, 0x08C97EACu, 0x150u, 0x08CB7840u, 0xCu);
    register_entry(game, frame, 0x17Cu, 0x14Cu, 0x08C97EB4u, 0x94u, 0x08C97EACu, 0x148u, 0x08CB7840u, 0xDu);
    register_entry(game, frame, 0x17Cu, 0x144u, 0x08C97EBCu, 0x8Cu, 0x08C97EACu, 0x140u, 0x08CB7840u, 0xEu);
    register_entry(game, frame, 0x17Cu, 0x13Cu, 0x08C97EC8u, 0x84u, 0x08C97EACu, 0x138u, 0x08CB7840u, 0xFu);
    register_entry(game, frame, 0x17Cu, 0x134u, 0x08C97ED0u, 0x7Cu, 0x08C97ED8u, 0x130u, 0x08CB7CA8u, 0x10u);

    // a copied entry into the 0x16C manager, then its method binding
    {
        u32 source = frame.at(0x17Cu);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x16Cu);
        const u32 pointer_slot = 0x12Cu - 0xB4u;
        const Ptr<Object_08A56884> entry = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, entry, source, 0xAu);
        put(game, frame.at(pointer_slot), entry);
        func_08A52AB0(game, frame.at(0x12Cu), frame.at(pointer_slot));
        func_08B86BE8(game, manager, 0x08C97EE0u, frame.at(0x12Cu), 0xFFFFFFFFu, 0u);
        gt_core_holder_destroy(game, frame.at(0x12Cu));
    }
    func_08B87108(game, manager_at(game, frame, 0x16Cu), 0x08C97EE8u, 0x08806C44u);
    gt_core_holder_destroy(game, frame.at(0x17Cu));

    // rebuild 0x170 (0x1E0) and 0x17C (0x18), then hand 0x17C to the new manager
    func_08B86F3C(game, frame.at(0x170u), 0x08C97EF0u, 0x1E0u);
    func_08B86F3C(game, frame.at(0x17Cu), 0x08C97E7Cu, 0x18u);
    func_08A7CE50(game, manager_at(game, frame, 0x170u), frame.at(0x17Cu));

    register_entry(game, frame, 0x17Cu, 0x128u, 0x08C97E88u, 0x70u, 0x08C97E8Cu, 0x124u, 0x08CB7E20u, 0u);
    register_entry(game, frame, 0x17Cu, 0x120u, 0x08C97EFCu, 0x68u, 0x08C97E9Cu, 0x11Cu, 0x08CB79B8u, 8u);
    register_entry(game, frame, 0x17Cu, 0x118u, 0x08C97EA4u, 0x60u, 0x08C97EACu, 0x114u, 0x08CB7840u, 0xCu);
    register_entry(game, frame, 0x17Cu, 0x110u, 0x08C97EB4u, 0x58u, 0x08C97EACu, 0x10Cu, 0x08CB7840u, 0xDu);
    register_entry(game, frame, 0x17Cu, 0x108u, 0x08C97EBCu, 0x50u, 0x08C97EACu, 0x104u, 0x08CB7840u, 0xEu);
    register_entry(game, frame, 0x17Cu, 0x100u, 0x08C97EC8u, 0x48u, 0x08C97EACu, 0xFCu, 0x08CB7840u, 0xFu);
    register_entry(game, frame, 0x17Cu, 0xF8u, 0x08C97ED0u, 0x40u, 0x08C97ED8u, 0xF4u, 0x08CB7CA8u, 0x10u);

    // copied entries into the 0x170 manager (priorities 0 and 0xF0), then its method binding
    {
        u32 source = frame.at(0x17Cu);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x170u);
        const u32 pointer_slot = 0xF0u - 0xB4u;
        const Ptr<Object_08A56884> entry = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, entry, source, 0xAu);
        put(game, frame.at(pointer_slot), entry);
        func_08A52AB0(game, frame.at(0xF0u), frame.at(pointer_slot));
        func_08B86BE8(game, manager, 0x08C97EE0u, frame.at(0xF0u), 0xFFFFFFFFu, 0u);
        gt_core_holder_destroy(game, frame.at(0xF0u));
    }
    {
        u32 source = frame.at(0x17Cu);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x170u);
        const u32 pointer_slot = 0xECu - 0xB4u;
        const Ptr<Object_08A56884> entry = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, entry, source, 0xAu);
        put(game, frame.at(pointer_slot), entry);
        func_08A52AB0(game, frame.at(0xECu), frame.at(pointer_slot));
        func_08B86BE8(game, manager, 0x08C97F04u, frame.at(0xECu), 0xFFFFFFFFu, 0xF0u);
        gt_core_holder_destroy(game, frame.at(0xECu));
    }
    func_08B87108(game, manager_at(game, frame, 0x170u), 0x08C97EE8u, 0x088068B0u);
    gt_core_holder_destroy(game, frame.at(0x17Cu));

    // descriptor 0x174 (8 bytes) and the entries registered through it
    func_08B86F3C(game, frame.at(0x174u), 0x08C97F14u, 8u);
    register_entry(game, frame, 0x174u, 0xE8u, 0x08C97F20u, 0x30u, 0x08C97E9Cu, 0xE4u, 0x08CB79B8u, 0u);
    register_entry(game, frame, 0x174u, 0xE0u, 0x08C97F28u, 0x28u, 0x08C97E9Cu, 0xDCu, 0x08CB79B8u, 4u);
    func_08B87108(game, manager_at(game, frame, 0x174u), 0x08C97F34u, 0x08806730u);

    // descriptor 0x178 (0xC bytes) and the entries registered through it
    func_08B86F3C(game, frame.at(0x178u), 0x08C97F40u, 0xCu);
    register_entry(game, frame, 0x178u, 0xD8u, 0x08C97F4Cu, 0x20u, 0x08C97E9Cu, 0xD4u, 0x08CB79B8u, 0u);
    register_entry(game, frame, 0x178u, 0xD0u, 0x08C97EFCu, 0x18u, 0x08C97E9Cu, 0xCCu, 0x08CB79B8u, 0u);
    register_entry(game, frame, 0x178u, 0xC8u, 0x08C97F54u, 0x10u, 0x08C97E9Cu, 0xC4u, 0x08CB79B8u, 0u);
    func_088061D8(game, frame.at(0x178u));

    // the last group goes through the manager in 0x168, copying from the other descriptors
    {
        u32 source = frame.at(0x16Cu);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x168u);
        const u32 pointer_slot = 0xC0u - 0xB4u;
        const Ptr<Object_08A56884> entry = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, entry, source, 0x5Au);
        put(game, frame.at(pointer_slot), entry);
        func_08A52AB0(game, frame.at(0xC0u), frame.at(pointer_slot));
        func_08B86BE8(game, manager, 0x08C97E48u, frame.at(0xC0u), 0xFFFFFFFFu, 0u);
        gt_core_holder_destroy(game, frame.at(0xC0u));
    }
    {
        u32 source = frame.at(0x170u);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x168u);
        const u32 pointer_slot = 0xBCu - 0xB4u;
        const Ptr<Object_08A56884> entry = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, entry, source, 0x5Au);
        put(game, frame.at(pointer_slot), entry);
        func_08A52AB0(game, frame.at(0xBCu), frame.at(pointer_slot));
        func_08B86BE8(game, manager, 0x08C97E54u, frame.at(0xBCu), 0xFFFFFFFFu, 0x5460u);
        gt_core_holder_destroy(game, frame.at(0xBCu));
    }
    {
        u32 source = frame.at(0x174u);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x168u);
        const u32 pointer_slot = 0xB8u - 0xB4u;
        const Ptr<Object_08A56884> entry = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, entry, source, 0x66u);
        put(game, frame.at(pointer_slot), entry);
        func_08A52AB0(game, frame.at(0xB8u), frame.at(pointer_slot));
        func_08B86BE8(game, manager, 0x08C97F68u, frame.at(0xB8u), 0xFFFFFFFFu, 0xFD20u);
        gt_core_holder_destroy(game, frame.at(0xB8u));
    }
    {
        u32 source = frame.at(0x178u);
        const Ptr<Object_0881B068> manager = manager_at(game, frame, 0x168u);
        const u32 pointer_slot = 0xB4u - 0xB4u;
        const Ptr<Object_08A56884> entry = func_08A5BC20(game, 0x44u, 4u);
        func_08A5B70C(game, entry, source, 0x5Au);
        put(game, frame.at(pointer_slot), entry);
        func_08A52AB0(game, frame.at(0xB4u), frame.at(pointer_slot));
        func_08B86BE8(game, manager, 0x08C97DE4u, frame.at(0xB4u), 0xFFFFFFFFu, 0x10050u);
        gt_core_holder_destroy(game, frame.at(0xB4u));
    }

    // publish the built handle, then bind the three methods on the target object
    func_088062D0(game, frame.at(0x168u));
    put(game, 0x08CE28E4u, word(game, frame.at(0x168u)));
    func_08B86FB0(game, target_object(game, frame), 0x08C97F74u, 0x08805EFCu);
    func_08B86FB0(game, target_object(game, frame), 0x08C97F8Cu, 0x08805FD0u);
    func_08B86FB0(game, target_object(game, frame), 0x08C97FA8u, 0x08806384u);

    // tear the five descriptors down in reverse order; the last callee's v0 is this function's result
    gt_core_holder_destroy(game, frame.at(0x178u));
    gt_core_holder_destroy(game, frame.at(0x174u));
    gt_core_holder_destroy(game, frame.at(0x170u));
    gt_core_holder_destroy(game, frame.at(0x16Cu));
    gt_core_holder_destroy(game, frame.at(0x168u));
}

} // namespace gt::game
