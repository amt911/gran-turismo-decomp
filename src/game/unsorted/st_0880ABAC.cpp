// Structured rewrites of functions from 0880ABAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C99.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the key of *arg for `self`, checks the held object with guest::isInstanceOf, then swaps the holder to the
// object's own pointer; returns 1 when done, 0 when the holder was empty or the type did not match.
GT_FUNCTION(0x0880ABACu, mSpectatorDisplayFace_take_if_class, Word, (Game &game, u32 self, Ptr<Object_0880ABAC_1> arg)) {
    GT_FRAME(0x10u);
    const u32 handle = arg->f0;
    if (handle == 0u) {
        return 0u;
    }
    const u32 key = mSpectatorDisplayFace_holder_class(game);
    const u32 found = gt_game_isInstanceOf(game, handle, key);
    if (found == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, self, arg->f0);
    return 1u;
}

// Registers five natives of a script class: 0x08B86FB0(this[0], name, function) for each of the five name/function pairs,
// re-reading this[0] each time and running the null check 0x08A5BB7C on it; the fifth registration is the tail call.
GT_FUNCTION(0x088213BCu, register_five_methods, Void, (Game &game, Ptr<Object_088175B8> self)) {
    static constexpr u32 kName[5] = {text_08C995FC, text_08C9960C, text_08C99620, text_08C99638, text_08C99650};
    static constexpr u32 kFunction[5] = {0x088214CCu, 0x08821514u, 0x088216C0u, 0x08821C4Cu, 0x0882160Cu};
    Ptr<Object_08808D54> object = 0u;
    {
        GT_FRAME(0x10u);
        for (unsigned i = 0u; i < 5u; ++i) {
            object = self->owner;
            if (object == 0u) gt_core_null_object_check(game);
            if (i == 4u) break;
            register_named_method(game, object, kName[i], kFunction[i]);
        }
    }
    register_named_method(game, object, kName[4], kFunction[4]);
}

// Walks the records (0x188 bytes each) of the list at *(*holder (a0)); for each with a nonzero byte at +0x16 and an id
// (+0x1C) other than -1: 0x0885EC80(holder->4, id, 0x0885D54C(record)) and for k = 0, 1 when 0x0885D56C(record, k) is nonzero,
// 0x0885ED58(holder->4, id, k, answer). Returns the count when it is <= 0, else the last loop test (0).
GT_FUNCTION(0x0885D110u, apply_entry_parameters, Word, (Game &game, Ptr<Object_0885D110> holder)) {
    GT_FRAME(0x30u);
    Ptr<Object_0885D110_list> list = holder->parameter_list;
    const s32 count = list->count;
    if (count <= 0) {
        return static_cast<u32>(count);
    }
    u32 offset = 0u;
    s32 index = 0;
    do {
        const Ptr<Object_0885D4CC> record = list->records + offset;
        if (record->is_enabled != 0u) {
            const u32 id = record->id;
            if (id != 0xFFFFFFFFu) {
                const Ptr<Object_0885E4D0> target = holder->target;
                const Ptr<Object_0881AFA0_1> value = func_0885D54C(game, record);
                func_0885EC80(game, target, id, value);
                for (u32 k = 0u; k != 2u; ++k) {
                    const Ptr<Object_0885ED58_3> answer = get_account_driver_parameter_2(game, record, k);
                    if (answer != 0u) set_entry_driver_parameter(game, holder->target, id, k, answer);
                }
                list = holder->parameter_list;
            }
        }
        ++index;
        offset += 0x188u;
    } while (index < list->count);
    return 0u;
}

// Copies the string at source (a1) into self+4 (a0) with 0x08B7C830(self+4, source, 0x10) and clears the byte self+0x13; a
// null source instead tail-calls guest::memset(self+4, 0, 0x11).
GT_FUNCTION(0x0885D480u, set_string_or_clear, Void, (Game &game, Ptr<Object_0885D480> self, Ptr<u8> source)) {
    if (source != 0u) {
        GT_FRAME(0x10u);
        libc_strncpy(game, address_of(self->text), source, 0x10u);
        self->f13 = 0u;
        return;
    }
    gt_libc_memset(game, address_of(self->text), 0u, 0x11u);
}

// (self): when 0x0886A9A0(self, 5) is non-zero, resets member(+0x70)+0x14 through 0x0886F884 and 0x0886AA0C(self, 5);
// then ends with 0x08871568(member(+0x70), 0.0, 0.0, 0.0).
GT_FUNCTION(0x0886E088u, remove_child_and_reset_transition, Void, (Game &game, Ptr<Object_0886E088> self)) {
    {
        GT_FRAME(0x10u);
        if (get_child(game, pointer_cast<Object_0886A9A0>(self), 5u) != 0u) {
            func_0886F884(game);
            remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        }
    }
    // A call, not tail_call: the three float arguments have to be set too.
    set_first_value_transition(game, self->child, 0.0f, 0.0f, 0.0f);
}

} // namespace gt::game
