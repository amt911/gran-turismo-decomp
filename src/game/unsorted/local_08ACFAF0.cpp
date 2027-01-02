// Functions that share the helpers of this file.
#include "gt/globals/08CD6.hpp"
#include "gt/types/08AC.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 decrement(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old;
}

void release_element(Game &game, u32 element) {
    if (decrement(game, element + 4u) != 1u) return;
    {
        const u32 vtable = word(game, element);
        const u32 target = word(game, vtable + 8u);
        call_pointer(game, target, {element});
    }
    if (decrement(game, element + 8u) == 1u) {
                                               const u32 vtable = word(game, element);
                                               const u32 target = word(game, vtable + 0xCu);
                                               call_pointer(game, target, {element});
                                           }
}

void destroy_container(Game &game, u32 address) {
    const u32 end = word(game, address - 4u);
    while (word(game, address + 4u) != end) {
        const u32 current = word(game, address + 4u);
        if (current == word(game, address)) {
            const u32 block = word(game, current + 0x80u);
            put(game, address + 4u, block + 0x78u);
            put(game, address, block);
        } else {
            put(game, address + 4u, current - 8u);
        }
        const u32 element = word(game, word(game, address + 4u) + 4u);
        if (element != 0u) release_element(game, element);
    }
    put(game, address + 8u, 0u);
    u32 node = word(game, address - 8u);
    if (node == 0u) return;
    for (u32 link = word(game, node + 0x80u); link != 0u;) {
        const u32 next = word(game, link + 0x80u);
        gt_libc_free(game, link);
        link = next;
    }
    for (node = word(game, address - 8u); node != 0u;) {
        const u32 next = word(game, node + 0x84u);
        gt_libc_free(game, node);
        node = next;
    }
}

} // namespace

GT_FUNCTION(0x08ACFAF0u, destroy_08acefd4_members_and_elements, Word, (Game &game, Ptr<Object_08ACEFD4> self)) {
    {
        GT_FRAME(0x20u);
        self->method_table = methods_08CD6B38;
        delete_both_mutexes_2(game, self + 0x5F8u);
        delete_both_mutexes_2(game, self + 0x528u);
        Class_08CD77F0_destroy(game, self + 0x44Cu);
        for (u32 element = self + 0x44Cu - 0xD4u;; element -= 0xD4u) {
            {
                const Ptr<Object_08ACFAF0_vtable> vtable = Ptr<Object_08ACFAF0_element>(element)->f0;
                const u32 target = vtable->f0;
                call_pointer(game, target, {element});
            }
            if (element == self + 0x2A4u) break;
        }
        for (u32 element = self + 0x2A4u - 0xD4u;; element -= 0xD4u) {
            {
                const Ptr<Object_08ACFAF0_vtable_v2> vtable = Ptr<Object_08ACFAF0_element_v2>(element)->f0;
                const u32 target = vtable->f0;
                call_pointer(game, target, {element});
            }
            if (element == self + 0xFCu) break;
        }
        LightMutex_delete_mutex(game, self + 0xB8u);
        destroy_container(game, self + 0xACu);
        destroy_container(game, self + 0x94u);
    }
    return func_08ABCF2C(game, pointer_cast<Object_08ABCEB4>(self));
}

} // namespace gt::game
