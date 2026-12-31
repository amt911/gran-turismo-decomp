// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 virtual_call(Game &game, u32 object, u32 slot) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object}).v0;
}

u32 virtual_call(Game &game, u32 object, u32 slot, u32 second) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object, second}).v0;
}

u32 virtual_call(Game &game, u32 object, u32 slot, u32 second, u32 third) {
    const u32 vtable = word(game, object);
    const u32 function = word(game, vtable + slot);
    return call_pointer(game, function, {object, second, third}).v0;
}

} // namespace

// 0x088A322C (value = object): teardown. The word +0x1C is cleared; the objects at +0x54 (after 0x0894CE2C), +0x3C and +0x44 (with byte
// +0x40) are released through their virtual +4 and cleared; the one at +0x58's second word (+0x5C) through its virtual +0, then +0x58
// is cleared and +0x5C gets the shared object 0x08D75F20 (built on first use behind the guard byte 0x08D75F18: vtable 0x08CC28B0,
// 0x08B6441C / 0x08B64494); +0x50 gets its virtual +0xC then +4 (and +0x24 .. +0x30 cleared); the blocks at +0x10, +0xC, +0x20 are
// freed (0x08B61FC0), the array of 0x430-byte objects at +8 destroyed from the end (virtual +0) and freed, then +0x4C, and the array of
// 0x14-byte records at +0x60 (0x0892C0B8 each) freed, with +0x14 cleared.
GT_FUNCTION(0x088A322Cu, release_resources, Void, (Game &game, Ptr<Object_088A322C> value)) {
    const Ptr<Object_088A322C> self = value;  // s2
    GT_FRAME(0x20u);
    u32 current = self->f54;  // value
    self->f1C = 0u;
    if (current != 0u) {
        destroy_element_array_2(game, current);
        current = self->f54;
        if (current != 0u) virtual_call(game, current, 4u);
        self->f54 = 0u;
    }
    current = self->f3C;
    if (current != 0u) {
        virtual_call(game, current, 4u);
        self->f3C = 0u;
    }
    current = self->f44;
    if (current != 0u) {
        virtual_call(game, current, 4u);
        self->f44 = 0u;
        self->f40 = 0u;
    }
    u32 other = self->f58;  // a1
    if (other != 0u) {
        const Ptr<u32> shared = table_release_resources_object;  // s3
        const Ptr<s8> guard = table_release_resources_is_ready;   // s1
        current = self->f5C;
        if (current != 0u) {
            virtual_call(game, current, 0u);
            self->f5C = 0u;
            self->f58 = 0u;
        }
        self->f58 = 0u;
        const u32 answer = static_cast<u32>(*guard);
        if (answer != 0u) {
        } else if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            *shared = methods_08CC28B0;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
        self->f5C = shared;
    }
    current = self->f50;
    if (current != 0u) {
        virtual_call(game, current, 0xCu);
        current = self->f50;
        if (current != 0u) virtual_call(game, current, 4u);
        self->f50 = 0u;
        self->f24 = 0u;
        self->f28 = 0u;
        self->f2C = 0u;
        self->f30 = 0u;
    }
    for (const u32 offset : {0x10u, 0xCu, 0x20u}) {
        current = word(game, self + offset);
        if (current != 0u) {
            operator_delete_array(game, current);
            put(game, self + offset, 0u);
        }
    }
    u32 array = self->f8;  // a1
    if (array != 0u) {
        const u32 count = word(game, array - 4u);
        u32 end = array + count * 0x430u;  // s0
        Ptr<Object_088A322C_array> last = end - 0x430u;           // v1
        if (array != end) {
            u32 cursor = last;  // s1
            for (;;) {
                const Ptr<Object_088A322C_vtable> vtable = Ptr<Object_088A322C_array>(cursor)->f0;
                end = last;
                const u32 function = vtable->function;
                cursor -= 0x430u;
                call_address(game, function, {last});
                const Ptr<Object_088A322C_array> start = self->f8;
                last = end - 0x430u;
                if (end == start) break;
            }
        }
        operator_delete_array(game, end - 0x10u);
        self->f8 = 0u;
    }
    current = self->f4C;
    if (current != 0u) {
        operator_delete_array(game, current);
        self->f4C = 0u;
    }
    array = self->f60;  // a1
    if (array != 0u) {
        const u32 count = word(game, array - 4u);
        u32 end = array + count * 0x14u;  // s0
        if (array != end) {
            do {
                end -= 0x14u;
                func_0892C0B8(game, address_of(Ptr<Object_088A322C_array_v2>(end)->f0));
            } while (end != self->f60);
        }
        operator_delete_array(game, end - 4u);
        self->f60 = 0u;
    }
    self->f14 = 0u;
}

} // namespace gt::game
