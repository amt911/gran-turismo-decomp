// Structured rewrites of functions from 08A4DD6C on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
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
GT_FUNCTION(0x08A4DD6Cu, func_08A4DD6C, Void, (Game &game, Ptr<Object_08A4DD6C> self)) {
    Ptr<Object_0890153C> record = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 end = self + self->fC;
        record = self + self->f8;
        self->fC = end;
        self->f8 = record;
        func_08AF771C(game, record, 0u);
    }
    func_08AF7B0C(game, record, 0xFFFFFFFFu);
}

// Subtracts 1.0 from the float at self+0x14 and gives the old value to 0x08A87EEC, which fills a stack slot; releases arg1
// with what the slot holds if arg1 is not the slot itself (0x08A5BAD8), then destroys the slot (0x08A5B9EC).
GT_FUNCTION(0x08A88948u, func_08A88948, Word, (Game &game, Ptr<Object_08A88948> self, u32 arg1)) {
    Frame frame(game, 0x20u);
    const float value = self->f14;
    self->f14 = value - 1.0f;
    adhoc_new_float_object(game, frame.at(0u), value);
    if (arg1 != frame.at(0u)) gt_core_holder_reset(game, arg1, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Object at `self`, key `key`, code `code`. Code 7 hands the tree at +0x50 to 0x08C2BE98. Otherwise, for codes 0,1,2,4,5,6
// when the flag byte at +8 of the +0x70 object is set, syncs the entry of `key` in the tree at +0x20. Then looks `key` up
// in the tree at +0x50: when absent, inserts a change record; when present, acts on its kind (jump table 0x08C8F73C).
GT_FUNCTION(0x08A8FA4Cu, func_08A8FA4C, Void, (Game &game, Ptr<Object_08A192D4_1> self, Ptr<Object_08808608> key, u32 code)) {
    Frame frame(game, 0x90u);
    if (code == 7u) {
        func_08C2BE98(game, self->f50, key);
        return;
    }
    const Ptr<Object_08A8EF38_control> holder = self->f70;
    if (holder->f8 != 0u && code < 7u && ((1u << code) & 0x77u) != 0u) {
        Ptr<Object_08A8FA4C_entry_tree> entry_tree = pointer_cast<Object_08A8FA4C_entry_tree>(self->f20.f0);
        if (entry_tree == 0u) {
            gt_core_null_object_check(game);
        }
        const Ptr<Object_08A8FA4C_found> found = func_08C2B010(game, address_of(entry_tree->f24), pointer_cast<Object_08C2B010_1>(key));
        entry_tree = pointer_cast<Object_08A8FA4C_entry_tree>(self->f20.f0);
        if (entry_tree == 0u) gt_core_null_object_check(game);
        if (found != entry_tree + 0x28u) {
            const u32 iterator = frame.at(0xCu);
            func_08AAE214(game, iterator, address_of(found->f14));
            Ptr<Object_08AAE224_1> entry = word(game, iterator);
            Ptr<Object_08AAE224_1> current = entry;
            if (entry == 0u) {
                gt_core_null_object_check(game);
                entry = word(game, iterator);
            }
            if (u8_at(game, current + 0x20u) == 0u) {
                current = entry;
                if (entry == 0u) {
                    gt_core_null_object_check(game);
                    entry = word(game, iterator);
                }
                if (code != current->f14) {
                    if (entry == 0u) gt_core_null_object_check(game);
                    func_08AAECB0(game, frame.at(0x24u), entry);
                    entry = word(game, iterator);
                    if (entry == 0u) {
                        gt_core_null_object_check(game);
                        entry = word(game, iterator);
                        if (entry == 0u) gt_core_null_object_check(game);
                    }
                    func_08B88F44(game, frame.at(0x10u), address_of(entry->f18));
                    if (word(game, iterator) == 0u) gt_core_null_object_check(game);
                    release_string_zr456(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(8u));
                    release_string_zr456(game.rt, game.ctx, word(game, frame.at(0x24u)), frame.at(7u));
                    entry = word(game, iterator);
                }
                if (entry == 0u) {
                    gt_core_null_object_check(game);
                }
                put8(game, entry + 0x20u, 1u);
                const Ptr<Object_08A8FA4C_changed> changed = word(game, iterator);
                if (changed == 0u) gt_core_null_object_check(game);
                const u32 label = self->f74.f0[1u];
                func_08B855E0(game, address_of(changed->f18), address_of(self->f74));
                changed->f18.f0[1u] = label;
            } else {
                if (entry == 0u) gt_core_null_object_check(game);
                func_08AAECB0(game, frame.at(0x10u), entry);
                entry = word(game, iterator);
                if (entry == 0u) {
                    gt_core_null_object_check(game);
                    entry = word(game, iterator);
                    if (entry == 0u) gt_core_null_object_check(game);
                }
                func_08B88F44(game, frame.at(0x24u), address_of(entry->f18));
                const u32 checked = word(game, iterator);
                if (checked == 0u) gt_core_null_object_check(game);
                release_string_zr456(game.rt, game.ctx, word(game, frame.at(0x24u)), frame.at(6u));
                release_string_zr456(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(5u));
            }
            gt_core_holder_destroy(game, iterator);
        }
    }
    const Ptr<Object_08A8FA4C_node> node = func_08C2AFBC(game, pointer_cast<Object_08C2AFBC>(self->f50), key);
    if (self->f50 + 4u == node) {
        const u32 made = code == 3u ? func_08A8C424(game, self) : func_08A8C384(game, self);
        const u32 label = self->f74.f0[1u];
        put(game, frame.at(0x24u), made);
        put(game, frame.at(0x28u), code);
        func_08B88F44(game, frame.at(0x2Cu), address_of(self->f74));
        if (code == 3u) {
            put(game, frame.at(0x30u), label);
            const Ptr<Object_08C2B064> owner = self->f50;
            func_08A6972C(game, frame.at(0x48u), key);
            const u32 record = word(game, frame.at(0x24u));
            const u32 record_code = word(game, frame.at(0x28u));
            put(game, frame.at(0x4Cu), record);
            put(game, frame.at(0x50u), record_code);
            func_08B88F44(game, frame.at(0x54u), frame.at(0x2Cu));
            put(game, frame.at(0x58u), word(game, frame.at(0x30u)));
            const u64 inserted = func_08C2BC8C(game, owner, frame.at(0x48u));
            put(game, frame.at(0x64u), static_cast<u32>(inserted >> 32));
            const u32 data = word(game, frame.at(0x54u));
            put(game, frame.at(0x1Cu), static_cast<u32>(inserted));
            put8(game, frame.at(0x20u), u8_at(game, frame.at(0x64u)));
            put(game, frame.at(0x60u), static_cast<u32>(inserted));
            release_string_zr456(game.rt, game.ctx, data, frame.at(4u));
            func_08A69D68(game, frame.at(0x48u));
            release_string_zr456(game.rt, game.ctx, word(game, frame.at(0x2Cu)), frame.at(3u));
        } else {
            put(game, frame.at(0x30u), label);
            const Ptr<Object_08C2B064> owner = self->f58->f8;
            func_08A6972C(game, frame.at(0x34u), key);
            const u32 record = word(game, frame.at(0x24u));
            const u32 record_code = word(game, frame.at(0x28u));
            put(game, frame.at(0x38u), record);
            put(game, frame.at(0x3Cu), record_code);
            func_08B88F44(game, frame.at(0x40u), frame.at(0x2Cu));
            put(game, frame.at(0x44u), word(game, frame.at(0x30u)));
            const u64 inserted = func_08C2BC8C(game, owner, frame.at(0x34u));
            put(game, frame.at(0x64u), static_cast<u32>(inserted >> 32));
            const u32 data = word(game, frame.at(0x40u));
            put(game, frame.at(0x14u), static_cast<u32>(inserted));
            put8(game, frame.at(0x18u), u8_at(game, frame.at(0x64u)));
            put(game, frame.at(0x60u), static_cast<u32>(inserted));
            release_string_zr456(game.rt, game.ctx, data, frame.at(2u));
            func_08A69D68(game, frame.at(0x34u));
            release_string_zr456(game.rt, game.ctx, word(game, frame.at(0x2Cu)), frame.at(1u));
        }
        return;
    }
    const u32 kind = node->f18;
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
    func_08B88F44(game, frame.at(0x24u), address_of(node->f1C));
    const u32 data = word(game, frame.at(0x24u));
    release_string_zr456(game.rt, game.ctx, data, frame.at(0u));
}

} // namespace gt::game
