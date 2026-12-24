// Structured rewrites of functions from 08A4DD6C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Turns the offsets at self+8 and self+0xC into pointers, then gives the record at self+8 to 0x08AF771C (record, 0)
// and tail-calls 0x08AF7B0C (record, -1).
void func_08A4DD6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 record = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 end = self + word(rt, self + 0xCu);
        record = self + word(rt, self + 8u);
        put(rt, self + 0xCu, end);
        put(rt, self + 8u, record);
        give(ctx, self);
        call(rt, ctx, 0x08AF771Cu, {record, 0u});
    }
    tail_call(ctx, 0x08AF7B0Cu, {record, 0xFFFFFFFFu});
}

// Subtracts 1.0 from the float at self+0x14 and gives the old value to 0x08A87EEC, which fills a stack slot; releases arg1
// with what the slot holds if arg1 is not the slot itself (0x08A5BAD8), then destroys the slot (0x08A5B9EC).
void func_08A88948(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const float value = float_at(rt, self + 0x14u);
    put_float(rt, self + 0x14u, value - 1.0f);
    give(ctx, self);
    call(rt, ctx, 0x08A87EECu, {frame.at(0u), arg1}, {value});
    if (arg1 != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {arg1, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Object at `self`, key `key`, code `code`. Code 7 hands the tree at +0x50 to 0x08C2BE98. Otherwise, for codes 0,1,2,4,5,6
// when the flag byte at +8 of the +0x70 object is set, syncs the entry of `key` in the tree at +0x20. Then looks `key` up
// in the tree at +0x50: when absent, inserts a change record; when present, acts on its kind (jump table 0x08C8F73C).
void func_08A8FA4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 code = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    if (code == 7u) {
        give(ctx, code);
        call(rt, ctx, 0x08C2BE98u, {word(rt, self + 0x50u), key, code});
        return;
    }
    const u32 holder = word(rt, self + 0x70u);
    if (u8_at(rt, holder + 8u) != 0u && code < 7u && ((1u << code) & 0x77u) != 0u) {
        u32 entry_tree = word(rt, self + 0x20u);
        if (entry_tree == 0u) {
            give(ctx, (1u << code) & 0x77u);
            call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
        }
        const u32 found = call(rt, ctx, 0x08C2B010u, {entry_tree + 0x24u, key});
        entry_tree = word(rt, self + 0x20u);
        if (entry_tree == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
        give(ctx, entry_tree + 0x28u);
        if (found != entry_tree + 0x28u) {
            const u32 iterator = frame.at(0xCu);
            call(rt, ctx, 0x08AAE214u, {iterator, found + 0x14u});
            u32 entry = word(rt, iterator);
            u32 current = entry;
            if (entry == 0u) {
                call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                entry = word(rt, iterator);
            }
            if (u8_at(rt, current + 0x20u) == 0u) {
                current = entry;
                if (entry == 0u) {
                    call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                    entry = word(rt, iterator);
                }
                if (code != word(rt, current + 0x14u)) {
                    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                    call(rt, ctx, 0x08AAECB0u, {frame.at(0x24u), entry});
                    entry = word(rt, iterator);
                    if (entry == 0u) {
                        call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                        entry = word(rt, iterator);
                        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                    }
                    call(rt, ctx, 0x08B88F44u, {frame.at(0x10u), entry + 0x18u});
                    if (word(rt, iterator) == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                    release_string_zr456(rt, ctx, word(rt, frame.at(0x10u)), frame.at(8u));
                    release_string_zr456(rt, ctx, word(rt, frame.at(0x24u)), frame.at(7u));
                    entry = word(rt, iterator);
                }
                if (entry == 0u) {
                    give(ctx, 1u);
                    call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                }
                put8(rt, entry + 0x20u, 1u);
                give(ctx, 1u);
                const u32 changed = word(rt, iterator);
                if (changed == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                const u32 label = word(rt, self + 0x78u);
                call(rt, ctx, 0x08B855E0u, {changed + 0x18u, self + 0x74u});
                put(rt, changed + 0x1Cu, label);
            } else {
                if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                call(rt, ctx, 0x08AAECB0u, {frame.at(0x10u), entry});
                entry = word(rt, iterator);
                if (entry == 0u) {
                    call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                    entry = word(rt, iterator);
                    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                }
                call(rt, ctx, 0x08B88F44u, {frame.at(0x24u), entry + 0x18u});
                const u32 checked = word(rt, iterator);
                give(ctx, checked);
                if (checked == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
                release_string_zr456(rt, ctx, word(rt, frame.at(0x24u)), frame.at(6u));
                release_string_zr456(rt, ctx, word(rt, frame.at(0x10u)), frame.at(5u));
            }
            call(rt, ctx, guest::holder_destroy, {iterator});
        }
    }
    const u32 node = call(rt, ctx, 0x08C2AFBCu, {word(rt, self + 0x50u), key});
    if (word(rt, self + 0x50u) + 4u == node) {
        give(ctx, 3u);
        const u32 made = code == 3u ? call(rt, ctx, 0x08A8C424u, {self, node}) : call(rt, ctx, 0x08A8C384u, {self, node});
        const u32 label = word(rt, self + 0x78u);
        put(rt, frame.at(0x24u), made);
        put(rt, frame.at(0x28u), code);
        call(rt, ctx, 0x08B88F44u, {frame.at(0x2Cu), self + 0x74u});
        if (code == 3u) {
            put(rt, frame.at(0x30u), label);
            const u32 owner = word(rt, self + 0x50u);
            call(rt, ctx, 0x08A6972Cu, {frame.at(0x48u), key});
            const u32 record = word(rt, frame.at(0x24u));
            const u32 record_code = word(rt, frame.at(0x28u));
            put(rt, frame.at(0x4Cu), record);
            put(rt, frame.at(0x50u), record_code);
            call(rt, ctx, 0x08B88F44u, {frame.at(0x54u), frame.at(0x2Cu)});
            put(rt, frame.at(0x58u), word(rt, frame.at(0x30u)));
            const GuestResult inserted = call_full(rt, ctx, 0x08C2BC8Cu, {owner, frame.at(0x48u)});
            put(rt, frame.at(0x64u), inserted.v1);
            const u32 data = word(rt, frame.at(0x54u));
            put(rt, frame.at(0x1Cu), inserted.v0);
            put8(rt, frame.at(0x20u), u8_at(rt, frame.at(0x64u)));
            put(rt, frame.at(0x60u), inserted.v0);
            release_string_zr456(rt, ctx, data, frame.at(4u));
            call(rt, ctx, 0x08A69D68u, {frame.at(0x48u)});
            release_string_zr456(rt, ctx, word(rt, frame.at(0x2Cu)), frame.at(3u));
        } else {
            put(rt, frame.at(0x30u), label);
            const u32 owner = word(rt, word(rt, self + 0x58u) + 8u);
            call(rt, ctx, 0x08A6972Cu, {frame.at(0x34u), key});
            const u32 record = word(rt, frame.at(0x24u));
            const u32 record_code = word(rt, frame.at(0x28u));
            put(rt, frame.at(0x38u), record);
            put(rt, frame.at(0x3Cu), record_code);
            call(rt, ctx, 0x08B88F44u, {frame.at(0x40u), frame.at(0x2Cu)});
            put(rt, frame.at(0x44u), word(rt, frame.at(0x30u)));
            const GuestResult inserted = call_full(rt, ctx, 0x08C2BC8Cu, {owner, frame.at(0x34u)});
            put(rt, frame.at(0x64u), inserted.v1);
            const u32 data = word(rt, frame.at(0x40u));
            put(rt, frame.at(0x14u), inserted.v0);
            put8(rt, frame.at(0x18u), u8_at(rt, frame.at(0x64u)));
            put(rt, frame.at(0x60u), inserted.v0);
            release_string_zr456(rt, ctx, data, frame.at(2u));
            call(rt, ctx, 0x08A69D68u, {frame.at(0x34u)});
            release_string_zr456(rt, ctx, word(rt, frame.at(0x2Cu)), frame.at(1u));
        }
        return;
    }
    const u32 kind = word(rt, node + 0x18u);
    if (kind >= 9u) {
        give(ctx, 0u);
        return;
    }
    const u32 jump_slot = 0x08C8F73Cu + kind * 4u;  // the table entry's address is what v0 holds at the jump
    give(ctx, jump_slot);
    switch (kind) {
    case 7u:
    case 8u:
        return;
    case 1u:
    case 5u:
        if (code == 5u || (kind == 1u && code == 1u)) {
            give(ctx, 0u);
            return;
        }
        give(ctx, 1u);
        break;
    default:
        break;
    }
    call(rt, ctx, 0x08B88F44u, {frame.at(0x24u), node + 0x1Cu});
    const u32 data = word(rt, frame.at(0x24u));
    give(ctx, 0x08D74FD0u);
    release_string_zr456(rt, ctx, data, frame.at(0u));
}

} // namespace st_08A4DD6C_zr456
} // namespace gt::game

GT_DECOMP(0x08A4DD6Cu, gt::game::st_08A4DD6C_zr456::func_08A4DD6C, gt::ReturnKind::Word);
GT_DECOMP(0x08A88948u, gt::game::st_08A4DD6C_zr456::func_08A88948, gt::ReturnKind::Word);
GT_DECOMP(0x08A8FA4Cu, gt::game::st_08A4DD6C_zr456::func_08A8FA4C, gt::ReturnKind::Word);
