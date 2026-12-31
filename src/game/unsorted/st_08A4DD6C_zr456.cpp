// Structured rewrites of functions from 08A4DD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4DD6C_zr456 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` (count at data-4, header at data-0xC) and frees it
// after the last one; the shared empty string is left alone. `scratch` is a stack byte the free routine takes.
static void release_string_zr456(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A4DD6C_zr456
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4DD6C_zr456;

// Turns the offsets at self+8 and self+0xC into pointers, then gives the record at self+8 to 0x08AF771C (record, 0)
// and tail-calls 0x08AF7B0C (record, -1).
GT_FUNCTION(0x08A4DD6Cu, relocate_and_place_textures, Void, (Game &game, Ptr<Object_08A4DD6C> self)) {
    Ptr<Object_0890153C> record = 0u;
    {
        GT_FRAME(0x10u);
        const u32 end = self + self->end_offset;
        record = self + self->record_offset;
        self->end_offset = end;
        self->record_offset = record;
        relocate_track_block(game, record, 0u);
    }
    place_all_textures(game, record, 0xFFFFFFFFu);
}

// Subtracts 1.0 from the float at self+0x14 and gives the old value to 0x08A87EEC, which fills a stack slot; releases arg1
// with what the slot holds if arg1 is not the slot itself (0x08A5BAD8), then destroys the slot (0x08A5B9EC).
GT_FUNCTION(0x08A88948u, decrement_float_member_postfix, Word, (Game &game, Ptr<Object_08A88948> self, u32 arg1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const float value = self->f14;
    self->f14 = value - 1.0f;
    adhoc_new_float_object(game, address_of(local_0), value);
    if (arg1 != address_of(local_0)) gt_core_holder_reset(game, arg1, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Object at `self`, key `key`, code `code`. Code 7 hands the tree at +0x50 to 0x08C2BE98. Otherwise, for codes 0,1,2,4,5,6
// when the flag byte at +8 of the +0x70 object is set, syncs the entry of `key` in the tree at +0x20. Then looks `key` up
// in the tree at +0x50: when absent, inserts a change record; when present, acts on its kind (jump table 0x08C8F73C).
GT_FUNCTION(0x08A8FA4Cu, record_key_change, Void, (Game &game, Ptr<Object_08A192D4_1> self, Ptr<u32> key, u32 code)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u8, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u8, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32[2], local_2C, 0x2Cu);
    if (code == 7u) {
        erase_change_record_range_by_key(game, self->list, key);
        return;
    }
    const Ptr<Object_08A8EF38_control> holder = self->control;
    if (holder->enabled != 0u && code < 7u && ((1u << code) & 0x77u) != 0u) {
        Ptr<Object_08A8FA4C_entry_tree> entry_tree = pointer_cast<Object_08A8FA4C_entry_tree>(self->path.f0);
        if (entry_tree == 0u) {
            gt_core_null_object_check(game);
        }
        const Ptr<Object_08A8FA4C_found> found = func_08C2B010(game, address_of(entry_tree->f24), pointer_cast<Object_08C2B010_1>(key));
        entry_tree = pointer_cast<Object_08A8FA4C_entry_tree>(self->path.f0);
        if (entry_tree == 0u) gt_core_null_object_check(game);
        if (found != entry_tree + 0x28u) {
            GT_LOCAL(u32, iterator, 0xCu);
            func_08AAE214(game, &iterator, address_of(found->f14));
            Ptr<Object_08AAE224_1> entry = iterator;
            Ptr<Object_08AAE224_1> current = entry;
            if (entry == 0u) {
                gt_core_null_object_check(game);
                entry = iterator;
            }
            if (u8_at(game, current + 0x20u) == 0u) {
                current = entry;
                if (entry == 0u) {
                    gt_core_null_object_check(game);
                    entry = iterator;
                }
                if (code != current->key_code) {
                    if (entry == 0u) gt_core_null_object_check(game);
                    build_qualified_identifier(game, &local_24, entry);
                    entry = iterator;
                    if (entry == 0u) {
                        gt_core_null_object_check(game);
                        entry = iterator;
                        if (entry == 0u) gt_core_null_object_check(game);
                    }
                    String_copy(game, pointer_cast<Object_08B88F44>(&local_10), address_of(entry->key_string));
                    if (iterator == 0u) gt_core_null_object_check(game);
                    release_string_zr456(game.rt, game.ctx, local_10, frame.at(8u));
                    release_string_zr456(game.rt, game.ctx, local_24, frame.at(7u));
                    entry = iterator;
                }
                if (entry == 0u) {
                    gt_core_null_object_check(game);
                }
                put8(game, entry + 0x20u, 1u);
                const Ptr<Object_08A8FA4C_changed> changed = iterator;
                if (changed == 0u) gt_core_null_object_check(game);
                const u32 label = self->label;
                String_assign(game, address_of(changed->text), address_of(self->f74));
                changed->label = label;
            } else {
                if (entry == 0u) gt_core_null_object_check(game);
                build_qualified_identifier(game, &local_10, entry);
                entry = iterator;
                if (entry == 0u) {
                    gt_core_null_object_check(game);
                    entry = iterator;
                    if (entry == 0u) gt_core_null_object_check(game);
                }
                String_copy(game, pointer_cast<Object_08B88F44>(&local_24), address_of(entry->key_string));
                const u32 checked = iterator;
                if (checked == 0u) gt_core_null_object_check(game);
                release_string_zr456(game.rt, game.ctx, local_24, frame.at(6u));
                release_string_zr456(game.rt, game.ctx, local_10, frame.at(5u));
            }
            gt_core_holder_destroy(game, &iterator);
        }
    }
    const Ptr<Object_08A8FA4C_node> node = func_08C2AFBC(game, pointer_cast<Object_08C2AFBC>(self->list), key);
    if (self->list + 4u == node) {
        const u32 made = code == 3u ? take_next_stamp(game, self) : take_next_counter_value(game, self);
        const u32 label = self->label;
        put(game, frame.at(0x24u), made);
        put(game, frame.at(0x28u), code);
        String_copy(game, pointer_cast<Object_08B88F44>(&local_2C[0]), address_of(self->f74));
        if (code == 3u) {
            local_2C[1] = label;
            const Ptr<Object_08C2B064> owner = self->list;
            Symbol_copy(game, frame.at(0x48u), key);
            const u32 record = word(game, frame.at(0x24u));
            const u32 record_code = word(game, frame.at(0x28u));
            put(game, frame.at(0x4Cu), record);
            put(game, frame.at(0x50u), record_code);
            String_copy(game, frame.at(0x54u), &local_2C[0]);
            put(game, frame.at(0x58u), local_2C[1]);
            const u64 inserted = insert_unique_unsigned_key(game, owner, frame.at(0x48u));
            put(game, frame.at(0x64u), static_cast<u32>(inserted >> 32));
            const u32 data = word(game, frame.at(0x54u));
            local_1C = static_cast<u32>(inserted);
            local_20 = u8_at(game, frame.at(0x64u));
            put(game, frame.at(0x60u), static_cast<u32>(inserted));
            release_string_zr456(game.rt, game.ctx, data, frame.at(4u));
            Symbol_release(game, frame.at(0x48u));
            release_string_zr456(game.rt, game.ctx, local_2C[0], frame.at(3u));
        } else {
            local_2C[1] = label;
            const Ptr<Object_08C2B064> owner = self->f58->f8;
            Symbol_copy(game, frame.at(0x34u), key);
            const u32 record = word(game, frame.at(0x24u));
            const u32 record_code = word(game, frame.at(0x28u));
            put(game, frame.at(0x38u), record);
            put(game, frame.at(0x3Cu), record_code);
            String_copy(game, frame.at(0x40u), &local_2C[0]);
            put(game, frame.at(0x44u), local_2C[1]);
            const u64 inserted = insert_unique_unsigned_key(game, owner, frame.at(0x34u));
            put(game, frame.at(0x64u), static_cast<u32>(inserted >> 32));
            const u32 data = word(game, frame.at(0x40u));
            local_14 = static_cast<u32>(inserted);
            local_18 = u8_at(game, frame.at(0x64u));
            put(game, frame.at(0x60u), static_cast<u32>(inserted));
            release_string_zr456(game.rt, game.ctx, data, frame.at(2u));
            Symbol_release(game, frame.at(0x34u));
            release_string_zr456(game.rt, game.ctx, local_2C[0], frame.at(1u));
        }
        return;
    }
    const u32 kind = node->kind;
    if (kind >= 9u) {
        return;
    }
    switch (kind) {
    case 7u:
    case 8u:
        return;
    case 1u:
    case 5u:
        if (code == 5u || (kind == 1u && code == 1u)) {
            return;
        }
        break;
    default:
        break;
    }
    String_copy(game, frame.at(0x24u), address_of(node->text));
    const u32 data = word(game, frame.at(0x24u));
    release_string_zr456(game.rt, game.ctx, data, frame.at(0u));
}

} // namespace gt::game
