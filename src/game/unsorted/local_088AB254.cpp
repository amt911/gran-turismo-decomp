// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

// A function-local static singleton: allocates `size` bytes (0x08B62344), constructs the object with `construct`, stores it at *a0 and
// stores at +4 the address of the static slot at `guard` + 8, filled once with `vtable` between the guard's acquire (0x08B6441C)
// and release (0x08B64494); the guard byte at `guard` says whether that already happened.
void new_with_static(Game &game, u32 out, u32 size, u32 construct, u32 guard, u32 vtable) {
    const u32 slot = guard + 8u;
    GT_FRAME(0x10u);
    const u32 object = static_cast<u32>(operator_new(game, size));
    call_address(game, construct, {object});
    put(game, out, object);
    const u32 initialised = sext(u8_at(game, guard), 8);
    if (initialised == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            put(game, slot, vtable);
            cxa_guard_release(game, guard);
        }
    }
    put(game, out + 4u, slot);
}

// Builds a heap over the 8-byte elements [a0, end): from the last parent down to the root, `sift` is called with
// (first, index, count, &element) where the element's two words were copied to the frame (it is not called for fewer than two).
void make_heap_8(Game &game, u32 first, u32 end, u32 sift) {
    const u32 bytes = end - first;
    GT_FRAME(0x30u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(bytes) >> 3));
    if (count < 2) return;
    const u32 less_two = static_cast<u32>(count) - 2u;
    const s32 parent = static_cast<s32>(static_cast<u32>(static_cast<s32>((less_two + (less_two >> 31))) >> 1));
    for (s32 index = parent; index >= 0; --index) {
        const u32 element = first + static_cast<u32>(index) * 8u;
        put(game, frame.at(0u), word(game, element));
        put(game, frame.at(4u), word(game, element + 4u));
        call_address(game, sift, {first, static_cast<u32>(index), static_cast<u32>(count), frame.at(0u)});
    }
}

} // namespace

GT_FUNCTION(0x088AB254u, create_shared_instance, Void, (Game &game, Ptr<Object_088AA698> out)) {
    new_with_static(game, out, 0x2E0u, 0x088AB1F0u, table_shared_instance_is_ready, methods_08CC2EA8);
}

GT_FUNCTION(0x08AC42FCu, create_static_instance, Void, (Game &game, Ptr<Object_08AC3308> out)) {
    new_with_static(game, out, 0xDACu, 0x08AC41F4u, &g_static_instance_is_ready, methods_08CD6660);
}

GT_FUNCTION(0x08ACC220u, make_object_static_pair_3, Void, (Game &game, u32 out)) {
    new_with_static(game, out, 0xD4u, 0x08ACB73Cu, data_static_pair_storage, methods_08CD6A70);
}

GT_FUNCTION(0x08ACCAB4u, create_dialog_state, Void, (Game &game, u32 out)) {
    new_with_static(game, out, 0x35Cu, 0x08ACC2BCu, data_dialog_state_storage, methods_08CD6AF8);
}

GT_FUNCTION(0x08B929A0u, make_heap, Void, (Game &game, Ptr<Object_08B929A0> first, Ptr<Object_08B929A0_1> end)) {
    make_heap_8(game, first, end, 0x08B92850u);
}

GT_FUNCTION(0x08C3E840u, make_float_key_heap, Void, (Game &game, Ptr<Object_08C3E840> first, Ptr<Object_08C3E840_1> end)) {
    make_heap_8(game, first, end, 0x08C3E6F0u);
}

} // namespace gt::game
