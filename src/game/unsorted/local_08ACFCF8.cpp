// Functions that share the helpers of this file.
#include "gt/globals/08CD6.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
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

u32 call_method(Game &game, u32 vtable, u32 target, std::initializer_list<u32> arguments) {
    return call_pointer(game, target, arguments).v0;
}

u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

void release_element(Game &game, u32 element) {
    const u32 vtable = word(game, element);
    if (decrement(game, element + 4u) != 1u) return;
    call_method(game, vtable, word(game, vtable + 8u), {element});
    const u32 second_vtable = word(game, element);
    if (decrement(game, element + 8u) != 1u) return;
    call_method(game, second_vtable, word(game, second_vtable + 0xCu), {element});
}

void destroy_container(Game &game, u32 container) {
    const u32 end = word(game, container - 4u);
    if (word(game, container + 4u) != end) {
        do {
            u32 cursor = word(game, container + 4u);
            if (cursor == word(game, container)) {
                const u32 block = word(game, cursor + 0x80u);
                put(game, container + 4u, block + 0x78u);
                put(game, container, block);
            } else {
                put(game, container + 4u, cursor - 8u);
            }
            const u32 element = word(game, word(game, container + 4u) + 4u);
            if (element != 0u) release_element(game, element);
        } while (word(game, container + 4u) != end);
    }
    u32 block = word(game, container - 8u);
    put(game, container + 8u, 0u);
    if (block == 0u) return;
    u32 link = word(game, block + 0x80u);
    if (link != 0u) {
        do {
            const u32 next = word(game, link + 0x80u);
            gt_libc_free(game, link);
            link = next;
        } while (link != 0u);
        block = word(game, container - 8u);
    }
    while (block != 0u) {
        const u32 next = word(game, block + 0x84u);
        gt_libc_free(game, block);
        block = next;
    }
}

} // namespace

GT_FUNCTION(0x08ACFCF8u, func_08ACFCF8, Word, (Game &game, Ptr<Object_08ACEFD4> self)) {
    GT_FRAME(0x20u);
    self->f0 = methods_08CD6B38;
    func_08B1BFAC(game, self + 0x5F8u);
    func_08B1BFAC(game, self + 0x528u);
    func_08AFB0F8(game, self + 0x44Cu);
    const Ptr<Object_08AFA5C0> high = self + 0x2A4u;
    if (high != 0u && high != self + 0x44Cu) {
                                                 Ptr<Object_08AFA5C0> end = self + 0x44Cu;
                                                 u32 element = end;
                                                 bool more = true;
                                                 while (more) {
                                                     element -= 0xD4u;
                                                     const Ptr<Object_08ACFCF8_vtable> vtable = Ptr<Object_08AFA5C0>(element)->f0[0u].f0;
                                                     call_method(game, vtable, vtable->f0, {element});
                                                     more = element != high;
                                                 }
                                             }
    const Ptr<Object_08AF4E9C> low = self + 0xFCu;
    if (low != 0u && self + 0x2A4u != low) {
                                               Ptr<Object_08AFA5C0> end = self + 0x2A4u;
                                               u32 element = end;
                                               bool more = true;
                                               while (more) {
                                                   element -= 0xD4u;
                                                   const Ptr<Object_08ACFCF8_vtable_v2> vtable = Ptr<Object_08AFA5C0>(element)->f0[0u].f0;
                                                   call_method(game, vtable, vtable->f0, {element});
                                                   more = element != low;
                                               }
                                           }
    const Ptr<Object_08ACD7F4_1> containers_begin = address_of(self->fB8);
    const u32 containers_end = self + 0x88u;
    func_08B28DC4(game, containers_begin);
    if (containers_end != 0u && containers_end != containers_begin) {
        u32 marker = containers_begin;
        u32 container = self + 0xACu;
        do {
            marker -= 0x18u;
            destroy_container(game, container);
            container -= 0x18u;
        } while (marker != containers_end);
    }
    return func_08ABCF2C(game, pointer_cast<Object_08ABCEB4>(self));
}

} // namespace gt::game
