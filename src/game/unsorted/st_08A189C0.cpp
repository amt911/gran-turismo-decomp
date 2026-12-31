// Structured rewrites of functions from 08A189C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A189C0 {

using namespace gt::game::structured;

namespace {

// Drops one reference of a copy-on-write string (its header sits 0xC below the text); the shared empty one is left alone.
static void release_string_793(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A189C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A189C0;

// Compares the string at self+4 with two literals: the first ends it at once; the second builds a value on the stream `other`
// and flags the object of self->+0xC; any other name looks up a new object for self->+0xC and offers it the stream's items.
GT_FUNCTION(0x08A189C0u, Class_08CCED90_parse_named_item_from_stream, Void, (Game &game, Ptr<Object_08A189C0> self, Ptr<Object_08970758_1> other)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    const Ptr<u32> source = address_of(self->text);
    const u32 empty_text = &g_empty_string_table;

    String_copy(game, frame.at(0x24u), source);
    String_from_text(game, frame.at(0x10u), text_08CA9C48, frame.at(9u));
    s32 difference;
    {
        const Ptr<Object_08838DA8_1> name = word(game, frame.at(0x24u));
        const Ptr<Object_08838DA8_1> literal = word(game, frame.at(0x10u));
        const u32 name_length = word(game, name - 0xCu);
        put(game, frame.at(0x2Cu), name_length);
        const u32 literal_length = word(game, literal - 0xCu);
        put(game, frame.at(0x28u), literal_length);
        const Ptr<Object_08A189C0_shorter> shorter = literal_length < name_length ? frame.at(0x28u) : frame.at(0x2Cu);
        difference = signed_of(gt_libc_memcmp(game, name, literal, shorter->f0));
        if (difference == 0) difference = signed_of(name_length - literal_length);
        release_string_793(game.rt, game.ctx, literal, frame.at(8u));
    }
    release_string_793(game.rt, game.ctx, word(game, frame.at(0x24u)), frame.at(7u));
    if (difference == 0) return;

    String_copy(game, frame.at(0x20u), source);
    String_from_text(game, frame.at(0xCu), text_08CA9C4C, frame.at(6u));
    {
        const Ptr<Object_08838DA8_1> name = word(game, frame.at(0x20u));
        const Ptr<Object_08838DA8_1> literal = word(game, frame.at(0xCu));
        const u32 name_length = word(game, name - 0xCu);
        put(game, frame.at(0x28u), name_length);
        const u32 literal_length = word(game, literal - 0xCu);
        const Ptr<Object_08A189C0_shorter_v2> shorter = literal_length < name_length ? frame.at(0x2Cu) : frame.at(0x28u);
        put(game, frame.at(0x2Cu), literal_length);
        difference = signed_of(gt_libc_memcmp(game, name, literal, shorter->f0));
        if (difference == 0) difference = signed_of(name_length - literal_length);
        release_string_793(game.rt, game.ctx, literal, frame.at(5u));
    }
    release_string_793(game.rt, game.ctx, word(game, frame.at(0x20u)), frame.at(4u));

    GT_LOCAL(u32, item, 0x34u);
    if (difference == 0) {
        const u32 text = frame.at(0x30u);
        put(game, text, empty_text);
        read_and_store_token(game, other, text);
        if (read_and_store_token(game, other, text) == 0x102u) {
            get_directory_part(game, address_of(item), address_of(other->directory));
            String_append_text(game, pointer_cast<Object_08BEED1C>(&item), table_named_item_text, 1u);
            append_byte_string_in_place(game, pointer_cast<Object_08B89054>(&item), text);
            String_append_text(game, pointer_cast<Object_08BEED1C>(&item), text_08CA9C5C, 8u);
            if (load_object_from_file(game, &item, self->object_id) != 0u) {
                const Ptr<Object_08A189C0_current> object = word(game, self->object_id);
                if (object == 0u) gt_core_null_object_check(game);
                object->flags |= 0x10u;
            }
            skip_brace_block(game, other, 1u);
            release_string_793(game.rt, game.ctx, item, frame.at(3u));
        }
        release_string_793(game.rt, game.ctx, word(game, text), frame.at(2u));
        return;
    }

    item = empty_text;
    read_and_store_token(game, other, pointer_cast<Object_089868A8_1>(&item));
    const Ptr<Object_08A189C0_holder> target = self->object_id;
    get_shared_manager_singleton(game, address_of(local_18));
    const Ptr<Object_089C7128> key = local_18;
    if (key == 0u) gt_core_null_object_check(game);
    String_copy(game, pointer_cast<Object_08B88F44>(&local_14), source);
    get_value_clone_by_key(game, &local_1C, key, address_of(local_14));
    if (target != address_of(local_1C)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), local_1C);
    gt_core_holder_destroy(game, &local_1C);
    release_string_793(game.rt, game.ctx, local_14, frame.at(1u));
    gt_core_holder_destroy(game, &local_18);

    const Ptr<Object_08A189C0_holder> holder = self->object_id;
    const Ptr<Object_08A189C0_current> object = holder->current_object;
    if (object != 0u) {
        call_virtual(game, object, 0x128u, {object});
        for (;;) {
            const u32 code = read_and_store_token(game, other, pointer_cast<Object_089868A8_1>(&item));
            if (code == 0xFFFFFFFFu || code == 0x7Du) break;
            const Ptr<Object_08A189C0_current> current = word(game, self->object_id);
            if (current == 0u) gt_core_null_object_check(game);
            const u32 listener = current + 0x38u;
            if (call_virtual(game, listener, 8u, {listener, other, address_of(item)}).v0 == 0u) skip_brace_block(game, other, 0u);
        }
    }
    release_string_793(game.rt, game.ctx, item, frame.at(0u));
}

// Hands the value at self+0x14 to the smart pointer `destination`, unless that is the member itself.
GT_FUNCTION(0x08A18E28u, Class_08CD0618_copy_holder_to, Word, (Game &game, Ptr<Object_08A18E28> self, u32 destination)) {
    const Ptr<u32> member = address_of(self->core_holder);
    if (member != destination) return gt_core_holder_reset(game, destination, *member);
    return member;
}

// Calls 0x08A19834 with (1, 0xFFFF).
GT_FUNCTION(0x08A19A90u, func_08A19A90, Word, (Game &game)) {
    return init_named_entries(game, 1u, 0xFFFFu);
}

// Runs 0x0897D66C on the object when word +0x14 of what 0x08C18ECC returns is zero.
GT_FUNCTION(0x08A19EE4u, Class_08CD0658_fill_static_map_if_empty, Word, (Game &game, Ptr<Object_08A19688> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A19EE4_state> state = get_static_map_2(game);
        if (state->f14 != 0u) return state;
    }
    return func_0897D66C(game);
}

// Calls 0x08A4D300 on the object held by the global at 0x08CF68E8.
GT_FUNCTION(0x08A1AA18u, func_08A1AA18, Word, (Game &game)) {
    return func_08A4D300(game, g_game_global);
}

// Stores `value` at self+0x64 while holding the lock at self+0x68.
GT_FUNCTION(0x08A1AA24u, set_value_locked, Void, (Game &game, Ptr<Object_08A1AA24> self, u32 value)) {
    const u32 lock = self + 0x68u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        put(game, self + 0x64u, value);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Calls 0x08A1B3D4 with (1, 0xFFFF).
GT_FUNCTION(0x08A1B424u, mVoucher_enlist_at_start, Word, (Game &game)) {
    return mVoucher_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A1BCC4 on the object held by the global at 0x08CF6428.
GT_FUNCTION(0x08A1BE64u, mVoucher_fill_class, Word, (Game &game)) {
    return mVoucher_register_members(game, g_m_voucher_class);
}

// Classifies the state of 0x08B2D2B4: 0 gives 2, other than 1 gives -1; for 1 the state of 0x08B2D2C0 decides:
// 1 gives 0, 5 or 0 gives 1, anything else -2.
GT_FUNCTION(0x08A1C11Cu, get_usb_state_code, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 state = func_08B2D2B4(game);
    s32 result;
    if (state == 0u) {
        result = 2;
    } else if (state != 1u) {
        result = -1;
    } else {
        const u32 detail = func_08B2D2C0(game);
        if (detail == 1u) {
            result = 0;
        } else if (detail == 5u || detail == 0u) {
            result = 1;
        } else {
            result = -2;
        }
    }
    return static_cast<u32>(result);
}

// Calls 0x08A1C184 with (1, 0xFFFF).
GT_FUNCTION(0x08A1C1D4u, mUsbPspCommPSP_enlist_at_start, Word, (Game &game)) {
    return mUsbPspCommPSP_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A1C5CC on the object held by the global at 0x08CF6444.
GT_FUNCTION(0x08A1C6F8u, mUsbPspCommPSP_fill_class, Word, (Game &game)) {
    return mUsbPspCommPSP_register_members(game, g_m_usb_psp_comm_psp_class);
}

// Calls 0x08A1CD60 with (1, 0xFFFF).
GT_FUNCTION(0x08A1CDB0u, mSaveDataUtilPSP_enlist_at_start, Word, (Game &game)) {
    return mSaveDataUtilPSP_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
