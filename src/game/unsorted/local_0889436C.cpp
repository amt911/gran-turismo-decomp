// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 singleton_once(Game &game, u32 guard, u32 storage, u32 vtable) {
    u32 result = 0u;
    result = ((storage + 0x8000u) & 0xFFFF0000u);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) != 0u) return result;
    if ((result = static_cast<u32>(cxa_guard_acquire(game, guard))) != 0u) {
        put(game, storage, vtable);
        return static_cast<u32>(cxa_guard_release(game, guard));
    }
    return result;
}

} // namespace

// 0x0889436C (a0 = out object, a1 = pointer to the source pointer): allocates a 0x24-byte node into *a0, builds the
// function-local singleton, then copies the source's first 0x24 bytes into the node at *a0 (read again after the calls), four words
// at a time; v0 is the last word copied.
GT_FUNCTION(0x0889436Cu, copy_construct_with_local_singleton, Word, (Game &game, Ptr<Object_0889436C> self, Ptr<Object_0889436C_1> a1in)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0889436C_copy> node = static_cast<u32>(operator_new(game, 0x24u));
    node->f1C = 0u;
    self->node = node;
    singleton_once(game, data_singleton_guard, &g_condition_handle, methods_08CC1DD8);
    const Ptr<Object_0889436C_src> src = a1in->source;
    const Ptr<Object_0889436C_copy> copy = self->node;
    self->condition_handle = &g_condition_handle;
    for (u32 block = 0u; block < 0x20u; block += 0x10u) {
        const u32 first = word(game, src + block);
        const u32 second = word(game, src + block + 4u);
        const u32 third = word(game, src + block + 8u);
        const u32 fourth = word(game, src + block + 0xCu);
        put(game, copy + block, first);
        put(game, copy + block + 4u, second);
        put(game, copy + block + 8u, third);
        put(game, copy + block + 0xCu, fourth);
    }
    const u32 last = src->f20;
    copy->f20 = last;
    return last;
}

// 0x088A78D4 (a0 = out, a1 = pointer to a pointer, allocator_flag = flag byte): builds the object by one of two allocators, stores it
// and the singleton at *out, then tail-calls copy_from_3 with (*out, *a1).
GT_FUNCTION(0x088A78D4u, copy_allocated_object_from_pointer, Word, (Game &game, Ptr<Object_088A78D4> out, Ptr<Object_088A78D4_1> a1in, u32 allocator_flag)) {
    const u32 allocator_flag_byte = allocator_flag & 0xFFu;
    GT_FRAME(0x20u);
    u32 obj;
    if (allocator_flag_byte != 0u) {
        obj = func_08B2B3EC(game, 0x4D8u);
        func_088A73E4(game, obj);
        Ptr<Object_088A5450>(obj)->method_table = methods_08CC2BE8;
    } else {
        obj = static_cast<u32>(operator_new(game, 0x4D8u));
        construct_car_parameter(game, obj);
    }
    out->allocated_object = obj;
    singleton_once(game, &g_08D75F28, &g_car_parameter, methods_08CC2C00);
    const u32 object = out->allocated_object;
    const u32 given = a1in->f0;
    out->car_parameter = &g_car_parameter;
    frame.close();
    return copy_from_3(game, object, given);
}

} // namespace gt::game
