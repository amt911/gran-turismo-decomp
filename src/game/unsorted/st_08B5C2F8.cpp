// Structured rewrites of functions from 08B5C2F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reference-counted pointer assignment: retains *other through 0x08B6085C(*other, 1), drops the old *self with
// 0x08B60804(old, -1) and, when that answers 1 and old is non-null, releases it with 0x08B5CC1C/0x08B64654; then
// *self = *other and returns self.
GT_FUNCTION(0x08B5D1E0u, assign_retain_release_reference, Word, (Game &game, Ptr<Object_08B5C450> value, Ptr<Object_08B5D1E0_1> source)) {
    const Ptr<Object_08B5C450> self = value;
    const Ptr<Object_08B5D1E0_1> other = source;
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    func_08B6085C(game, pointer_cast<Object_08B60804>(other->f0), 1u);
    const Ptr<Object_08B5CC1C> old = self->shared_reference;
    if (exchange_and_add(game, pointer_cast<Object_08B60804>(old), 0xFFFFFFFFu) == 1u && old != 0u) {
        release_buffers_and_table(game, old);
        operator_delete(game, old);
    }
    self->shared_reference = other->f0;
    return self;
}

// Drops a reference on the word *self with 0x08B60804(*self, -1); when that answers 1 and the word is non-null, calls
// 0x08B5CC1C and tail-calls 0x08B64654 with it.
GT_FUNCTION(0x08B5D2BCu, release_reference_2, Void, (Game &game, Ptr<Object_08B5D2BC> self)) {
    const Ptr<Object_08B5CC1C> pointer = self->f0;
    {
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (exchange_and_add(game, pointer_cast<Object_08B60804>(pointer), 0xFFFFFFFFu) != 1u || pointer == 0u) return;
        release_buffers_and_table(game, pointer);
    }
    operator_delete(game, pointer);
}

// Calls 0x08B5D6B0(a0, a1, element) for every word of the zero-terminated list at element_list.
GT_FUNCTION(0x08B5D72Cu, install_listed_facets, Void, (Game &game, Ptr<Object_08B5D3DC> a0, Ptr<Object_08B5D6B0_1> a1, Ptr<Object_08B5D72C_2> element_list)) {
    const Ptr<Object_08B5D3DC> self = a0;
    const Ptr<Object_08B5D6B0_1> value = a1;
    const Ptr<Object_08B5D72C_2> list = element_list;
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    u32 element = list->element;
    if (element == 0u) return;
    Ptr<u32> cursor = address_of(list->f4);
    do {
        install_facet_by_id(game, self, value, element);
        element = *cursor;
        ++cursor;
    } while (element != 0u);
}

// Initialises self with 0x08B5DE48(self, pointer), stores platform::cpu_suspend_intr's answer at 0x08D6E134, retains *pointer and
// replaces the word at 0x08D6E120 with it; builds a smart pointer at sp+4 with 0x08B5C4B0, runs 0x08B79794(0) when
// 0x08C73E84 finds it unequal to 0x08CB57CC, releases the pointed block, then platform::cpu_resume_intr and 0x08B5C14C close and
// returns self.
GT_FUNCTION(0x08B5DF40u, set_global_locale, Word, (Game &game, Ptr<Object_08B5C14C> value, Ptr<Object_08B5DF40_1> source)) {
    const Ptr<Object_08B5C14C> self = value;
    const Ptr<Object_08B5DF40_1> pointer = source;
    GT_FRAME(0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    run_once_initialization(game);
    g_saved_interrupt_state = platform::cpu_suspend_intr(game);
    const u32 previous = g_global_locale;
    func_08B6085C(game, pointer->locale_object, 1u);
    g_global_locale = pointer->locale_object;
    build_name_value_string(game, frame.at(4u), pointer_cast<Object_08B5C4B0_1>(pointer));
    if (compare_with_c_string_2(game, frame.at(4u), &g_locale_name) != 0u) {
        set_name_if_known(game, 0u, word(game, frame.at(4u)));
    }
    const u32 object = word(game, frame.at(4u));
    if (object - 0xCu != &g_empty_string_rep) {
        if (static_cast<s32>(exchange_and_add(game, object - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08C74884(game, object - 0xCu);
        }
    }
    platform::cpu_resume_intr(game, g_saved_interrupt_state);
    func_08B5C14C(game, self, previous);
    return self;
}

// Clears self's first word, calls 0x08B5DE48(self), keeps platform::cpu_suspend_intr's answer at 0x08D6E134, retains *(0x08D6E120)
// with 0x08B6085C and stores *(0x08D6E120) to self, then calls platform::cpu_resume_intr with the kept answer.
GT_FUNCTION(0x08B5E0ECu, retain_global_object_reference, Void, (Game &game, Ptr<Object_08B5C450> self)) {
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    self->shared_reference = 0u;
    run_once_initialization(game);
    g_saved_interrupt_state = platform::cpu_suspend_intr(game);
    func_08B6085C(game, g_global_locale, 1u);
    const Ptr<Object_08B5CC1C> current = g_global_locale;
    self->shared_reference = current;
    platform::cpu_resume_intr(game, g_saved_interrupt_state);
}

// Clears self's first word, calls 0x08B5DE48(self), keeps platform::cpu_suspend_intr's answer at 0x08D6E134, retains *(0x08D6E120)
// with 0x08B6085C and stores *(0x08D6E120) to self, then calls platform::cpu_resume_intr with the kept answer.
GT_FUNCTION(0x08B5E1DCu, func_08B5E1DC, Void, (Game &game, Ptr<Object_08B5E1DC> self)) {
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    self->f0 = 0u;
    run_once_initialization(game);
    g_saved_interrupt_state = platform::cpu_suspend_intr(game);
    func_08B6085C(game, g_global_locale, 1u);
    const u32 current = g_global_locale;
    self->f0 = current;
    platform::cpu_resume_intr(game, g_saved_interrupt_state);
}

// Sets the vtable word of self to 0x08CDAEE0; unlinks the node behind self (link at +4, less 0xC) unless it is the
// list head 0x08D77498 with 0x08B60804(link - 4, -1) and, on an answer <= 0, 0x08C74884(node, sp); then 0x08B640F4 and
// 0x08B64654 on self.
GT_FUNCTION(0x08B5E950u, RuntimeError_destroy_and_free, Void, (Game &game, Ptr<Object_08B5E950> self)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 link = self->characters;
    const u32 node = link - 0xCu;
    self->method_table = methods_08CDAEE0;
    if (node != &g_empty_string_rep && static_cast<s32>(exchange_and_add(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08C74884(game, node);
    }
    func_08B640F4(game, address_of(self->method_table));
    operator_delete(game, self);
}

// Sets the vtable word of self to 0x08CDAEC8; unlinks the node behind self (link at +4, less 0xC) unless it is the
// list head 0x08D77498 with 0x08B60804(link - 4, -1) and, on an answer <= 0, 0x08C74884(node, sp); then 0x08B640F4 and
// 0x08B64654 on self.
GT_FUNCTION(0x08B5ED58u, LogicError_destroy_and_free, Void, (Game &game, Ptr<Object_08B5E9F8> self)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 link = self->characters;
    const u32 node = link - 0xCu;
    self->method_table = methods_08CDAEC8;
    if (node != &g_empty_string_rep && static_cast<s32>(exchange_and_add(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08C74884(game, node);
    }
    func_08B640F4(game, address_of(self->method_table));
    operator_delete(game, self);
}

} // namespace gt::game
