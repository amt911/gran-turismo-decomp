// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases a temporary string, whose refcounted header sits 12 bytes before the text; scratch is the address the deallocation is handed.
// leftover is updated to what the last call made leaves in the second argument register.
void drop_text(Game &game, u32 text, u32 scratch, u32 &leftover) {
    if (text - 0xCu == &g_empty_string_sentinel) return;
    const GuestResult left = call_address(game, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
    leftover = left.a1;
    if (static_cast<s32>(left.v0) <= 0) leftover = call_address(game, 0x08B8542Cu, {text - 0xCu, scratch}).a1;
}

// Shared-pointer assignment: takes a use of the new holder, drops the old one, stores the new one in the field.
void adopt_holder(Game &game, u32 field, u32 holder) {
    retain_block(game, holder);
    release_block(game, word(game, field));
    put(game, field, holder);
}

} // namespace

// Script binding: resolves the target object from source, reads a 64-bit argument (a number or a name) from arguments[0] and applies it,
// then lets up to two optional listeners, arguments[1] and arguments[2], contribute. count is the number of arguments.
GT_FUNCTION(0x0884ED44u, MCarDriverParameter_setGroveAIParameter, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0884ED44_3> arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const s32 total = static_cast<s32>(count);
    if (total <= 0) return;
    mCarDriverParameter_holder_from(game, &local_4, source);
    const u32 handle = local_4;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088970EC> target = func_0884D3D8(game, handle);
    gt_core_holder_destroy(game, &local_4);
    CarDriverParameter_set_type(game, target, 1u);

    Ptr<u32> value = arguments->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 kind = hString_the_class(game);
    const u32 matches = gt_game_isInstanceOf(game, value, kind);
    value = arguments->f0;

    const auto listener = [&](u32 slot, bool level) {
        const u32 object = word(game, arguments + slot);
        if (object == 0u) return;
        const u32 reported = call_virtual(game, object, 0x3Cu, {object}).v0;
        if (level) {
            CarDriverParameter_set_ai_level(game, target, reported);
        } else {
            set_grove_ai_parameter(game, target, static_cast<s32>(reported));
        }
    };

    u32 low;
    u32 high;
    u32 leftover;  // the original passes on whatever the last call left in this register
    if (value == 0u) gt_core_null_object_check(game);
    if (matches == 0u) {
        high_word_before(game, *value);
        const GuestResult number = call_virtual(game, value, 0x50u, {value});
        low = number.v0;
        high = number.v1;
        leftover = number.a1;
    } else {
        high_word_before(game, *value);
        call_virtual(game, value, 0xCu, {frame.at(0x8u), value});
        const GuestResult found = call_address(game, 0x08930308u, {word(game, frame.at(0x8u))});
        low = found.v0;
        high = found.v1;
        leftover = found.a1;
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            if (total != 1) listener(4u, true);
            if (total >= 3) listener(8u, false);
            drop_text(game, word(game, frame.at(0x8u)), frame.at(0x0u), leftover);
            return;
        }
        drop_text(game, word(game, frame.at(0x8u)), frame.at(0x0u), leftover);
    }
    load_driver_ai_values(game, target, leftover, low, high);
    if (total != 1) listener(4u, true);
}

// Refreshes the cached state at self+0x4508 from a lookup of key, keeping the two shared holders the lookup returns.
GT_FUNCTION(0x08863630u, refresh_cached_shared_objects, Void, (Game &game, Ptr<Object_08863348> self, u32 key)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08963418_1, local_0, 0u);
    const Ptr<Object_08863630_state> state = self + 0x4508u;
    if (has_first_or_third_word(game, pointer_cast<Object_088D8B20_1>(state)) != 0u) return;
    local_0.first_id = key;
    local_0.second_id = 0u;
    construct_shared_object_pair(game, frame.at(0x8u), &local_0);
    const u32 head = word(game, frame.at(0x8u));
    const u32 current = self->shared_members.entry_vector.f10;
    const u32 first = word(game, frame.at(0xCu));
    self->shared_members.entry_vector.fC = head;
    if (first != current) adopt_holder(game, self + 0x450Cu, first);
    const u32 middle = word(game, frame.at(0x10u));
    const u32 previous = state->previous;
    const u32 second = word(game, frame.at(0x14u));
    state->middle = middle;
    if (second != previous) adopt_holder(game, state + 0xCu, second);
    release_block(game, word(game, frame.at(0x14u)));
    release_block(game, word(game, frame.at(0xCu)));
}

// Static initialiser (priority 0xFFFF, initialise): constructs the unit's object and registers ten named entries.
GT_FUNCTION(0x08A19834u, init_named_entries, Word, (Game &game, u32 initialise, u32 priority)) {
    GT_FRAME(0x60u);
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_0897D534(game, &g_08CF6298, text_08CA9D1C, 0x08A1A08Cu, 0x08A19F24u);
    const auto add = [&](Ptr<Object_08BE8DE8> entry, u32 name, Ptr<Object_08A19834_source_add> source, u32 slot) {
        const u32 second = source->f4;
        const u32 first = source->f0;
        put(game, frame.at(slot), first);
        put(game, frame.at(slot + 4u), second);
        return init_and_push_named_entry_node(game, entry, name, frame.at(slot));
    };
    add(&g_08CF633C, text_08CA9D2C, pointer_cast<Object_08A19834_source_add>(method_08C8E418), 0x48u);
    add(&g_08CF632C, text_08CA9D38, pointer_cast<Object_08A19834_source_add>(method_08C8E410), 0x40u);
    add(&g_08CF631C, text_08CA9D44, pointer_cast<Object_08A19834_source_add>(method_08C8E408), 0x38u);
    add(&g_08CF630C, text_08CA9D54, pointer_cast<Object_08A19834_source_add>(method_08C8E400), 0x30u);
    add(&g_08CF62FC, text_08CA9D60, pointer_cast<Object_08A19834_source_add>(method_08C8E3F8), 0x28u);
    add(&g_08CF62EC, text_08CA9D68, pointer_cast<Object_08A19834_source_add>(method_08C8E3F0), 0x20u);
    add(&g_08CF62DC, text_08CA9D70, pointer_cast<Object_08A19834_source_add>(method_08C8E3E8), 0x18u);
    add(&g_08CF62CC, text_08CA9D78, pointer_cast<Object_08A19834_source_add>(method_08C8E3E0), 0x10u);
    add(&g_08CF62BC, text_08CA9D7C, pointer_cast<Object_08A19834_source_add>(method_08C8E3D8), 0x8u);
    return add(&g_08CF62AC, text_08CA9D88, pointer_cast<Object_08A19834_source_add>(method_08C8E3D0), 0x0u);
}

// Destructor of self: drops the helper object, destroys the eight embedded members and releases four shared holders.
GT_FUNCTION(0x08BD5394u, Class_08CC5488_destroy, Void, (Game &game, Ptr<Object_08BD2D60> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0890153C> helper = self->helper;
    self->method_table = methods_08CC5488;
    if (helper != 0u) reset_entries_if_held(game, helper);
    release_resources_2(game, address_of(self->resources));
    release_block(game, self->f140);
    for (const u32 member : {0x110u, 0xE4u, 0xC8u, 0x9Cu, 0x80u, 0x64u, 0x48u, 0x1Cu}) {
        put(game, self + member, methods_08CC1730);
        func_08AF20E8(game, self + member);
    }
    release_block(game, self->shared_c);
    release_block(game, self->shared_b);
    release_block(game, self->shared_a);
    self->method_table = methods_08CD7118;
}

} // namespace gt::game
