// Functions that share the helpers of this file.
#include "gt/globals/08CD2.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/dialogs.hpp"
#include "gt/platform/modules.hpp"


namespace gt::game {

using namespace structured;

// Under the lock of `self`: finds an object (key, subkey) in the table at self+0x1B0 and sets `angle` on the part reached through it.
GT_FUNCTION(0x08869B28u, set_part_angle, Void, (Game &game, Ptr<Object_08869B28> self, Ptr<u8> key, Ptr<u8> subkey, float angle)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 object = func_0886A020(game, address_of(self->f1B0), key, subkey);
    if (object != 0u) {
        const u32 found = get_child(game, object, 4u);
        const Ptr<Object_08870870> part = cast_to_static_type_2(game, found);
        if (part != 0u) set_angle_and_store_euler_degrees(game, part, angle);
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, self);
}

// Releases the shared pointer at this->+4: drops the strong count, disposes on zero, drops the weak count, destroys on zero.
GT_FUNCTION(0x0889A4F0u, release_shared_pointer, Void, (Game &game, Ptr<Object_08899E34> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BACAE8> shared = self->shared_pointer;
    if (shared == 0u) return;
    if (!count_down(game, shared + 4u)) return;
    call_virtual(game, shared, 8u, {shared});
    if (!count_down(game, shared + 8u)) return;
    const u32 target = shared->method_table->fC;
    frame.close();
    call_address(game, target, {shared});
}

void init_word_value(Game &game, u32 object, u32 tag, u32 value, u32 vtable) {
    put8(game, object + 4u, tag);
    const u32 header = word(game, object + 4u) & 0xFFu;
    put(game, object + 8u, value);
    put(game, object + 4u, header);
    put(game, object, vtable);
}

// Constructs the value object in a0: tag 0, the word a1 at +8, vtable 0x08CD2890.
GT_FUNCTION(0x08A64C80u, Class_08CD2890_construct, Word, (Game &game, Ptr<Object_08A63714> object, u32 value)) {
    init_word_value(game, object, 0u, value, methods_08CD2890);
    return methods_08CD2890;
}

// Constructs the value object in a0: tag 0, the word a1 at +8, vtable 0x08CD2890.
GT_FUNCTION(0x08A64CA4u, Class_08CD2890_construct_2, Void, (Game &game, Ptr<Object_08A63714> object, u32 value)) {
    init_word_value(game, object, 0u, value, methods_08CD2890);
}

// Constructs the value object in a0: tag 9, the float f12 at +8, vtable 0x08CD29F8.
GT_FUNCTION(0x08A65630u, Class_08CD29F8_construct, Word, (Game &game, Ptr<Object_08A63714> object, float value)) {
    init_word_value(game, object, 9u, bits_of(value), methods_08CD29F8);
    return methods_08CD29F8;
}

// Constructs the value object in a0: tag 9, the float f12 at +8, vtable 0x08CD29F8.
GT_FUNCTION(0x08A65658u, Class_08CD29F8_construct_2, Void, (Game &game, Ptr<Object_08A63714> object, float value)) {
    init_word_value(game, object, 9u, bits_of(value), methods_08CD29F8);
}

// Shuts down the object by the state at +0. 1: platform::stop_module then platform::unload_module on the handle at +0x10, if any.
// 2: platform::utility_unload_module on the word at +0xC when the byte at +4 is set, and that byte is cleared. Other states do nothing.
GT_FUNCTION(0x08B2EE2Cu, unload_module_2, Word, (Game &game, Ptr<Object_08B2EDD4> object)) {
    GT_FRAME(0x10u);
    const u32 state = object->state;
    if (state == 1u) {
        const u32 current = object->handle;
        if (current == 0u) return current;
        platform::stop_module(game, current, 0u, 0u, 0u, 0u);
        const u32 handle = object->handle;
        frame.close();
        return platform::unload_module(game, handle);
    }
    if (state == 2u) {
        const u32 active = object->active;
        if (active != 0u) {
            const u32 result = platform::utility_unload_module(game, object->module_id);
            object->active = 0u;
            return result;
        }
        object->active = 0u;
        return 0u;
    }
    return 2u;
}

} // namespace gt::game
