// Functions that share the helpers of this file.
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Starts the request once: stores the 64-bit handle at +0x28 and, unless it is -1, marks the object busy and tells the owner.
GT_FUNCTION(0x08880760u, func_08880760, Void, (Game &game, Ptr<Object_088737EC> object, Ptr<Object_0886AF24> owner, Ptr<Object_08838DA8_1> request)) {
    GT_FRAME(0x10u);
    if (object->f0 != 0u) return;
    const u64 handle = func_08931014(game, request);
    bits(object->f28.f0) = static_cast<u32>(handle);
    object->f28.f4 = static_cast<u32>(handle >> 32);
    const u32 stored = bits(object->f28.f0);
    if (stored == 0xFFFFFFFFu && object->f28.f4 == stored) return;
    object->f0 = 6u;
    func_0886BC14(game, owner);
    bits(object->f38.f0) = bits(object->f38.f0) | 2u;
}

// Creates a 0x3C-byte object, wraps it in a holder and assigns that to the holder at `out`.
GT_FUNCTION(0x089D53BCu, func_089D53BC, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_089D503C> object = allocate_memory(game, 0x3Cu, 4u);
    func_089D6378(game, pointer_cast<Object_089D5B74>(object), 0u, 0u, 0u, 0u, 0u, 0.0f, 0.0f);
    object->f0 = methods_08CC9888;
    local_0 = object;
    func_089D5E8C(game, address_of(local_4), address_of(local_0));
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

// Destructor: sets the class table, runs the base teardown, releases the holders at +0x34 and +0x30, then ends in SlotObject_destroy.
GT_FUNCTION(0x08A3AE60u, func_08A3AE60, Word, (Game &game, Ptr<Object_08A3A480> object)) {
    {
        GT_FRAME(0x10u);
        object->f0 = methods_08CBB9A0;
        func_08A3A6FC(game, object);
        gt_core_holder_destroy(game, object + 0x34u);
        gt_core_holder_destroy(game, address_of(object->f30));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
}

// Destructor: sets the class table, runs the base teardown, releases the holders at +0x20 and +0x1C, then ends in func_08A72308.
GT_FUNCTION(0x08A9425Cu, func_08A9425C, Word, (Game &game, Ptr<Object_08A93698> object)) {
    {
        GT_FRAME(0x10u);
        object->f0 = pointer_cast<Object_08A93698_0>(methods_08CD3B28);
        func_08A93704(game, object);
        gt_core_holder_destroy(game, object + 0x20u);
        gt_core_holder_destroy(game, address_of(object->f1C));
    }
    return func_08A72308(game, pointer_cast<Object_08A71A2C>(object));
}

// Destructor: sets the class table, runs the base teardown and that of the member at +0x20, then ends in func_08B0C1D8.
GT_FUNCTION(0x08B0C844u, func_08B0C844, Word, (Game &game, Ptr<Object_08AC0290_1> object)) {
    {
        GT_FRAME(0x10u);
        object->f0 = methods_08CD7B80;
        func_08B0C778(game, object);
        func_08B0DDF0(game, address_of(object->f20));
    }
    return func_08B0C1D8(game, pointer_cast<Object_08B0C1D8>(object));
}

// Destructor: sets the class table, runs the base teardown and those of the members at +0x12C and +0xCC, then ends in func_08B08420.
GT_FUNCTION(0x08B447D4u, func_08B447D4, Word, (Game &game, Ptr<Object_08B08450> object)) {
    {
        GT_FRAME(0x10u);
        object->f0 = pointer_cast<Object_088EAB7C_vtable>(methods_08CDA9A0);
        func_08B404C8(game, object);
        LightMutex_delete_mutex(game, object + 0x12Cu);
        func_08B2C3BC(game, address_of(object->fCC));
    }
    return func_08B08420(game, pointer_cast<Object_08B08420>(object));
}

} // namespace gt::game
