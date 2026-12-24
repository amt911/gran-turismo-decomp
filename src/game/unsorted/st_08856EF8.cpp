// Structured rewrites of functions from 08856EF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08856EF8 {

using namespace gt::game::structured;

namespace {

// The script accessor of one tuning value of a car: with `writing` clear it boxes what `getter` gives into `result`,
// else it passes the number held by `holder` to `setter`.
static void quicktune_attribute_019(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 setter) {
    const u32 result = argument(ctx, 0);
    const u32 writing = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (writing == 0u) {
        const u32 handle = frame.at(4u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E188u});
        const u32 parameter = call(rt, ctx, 0x08854678u, {owner});
        const u32 value = call(rt, ctx, getter, {parameter});
        const u32 boxed = frame.at(8u);
        call(rt, ctx, guest::new_integer_object, {boxed, value});
        const u32 body = word(rt, boxed);
        if (result != boxed) call(rt, ctx, guest::holder_reset, {result, body});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {handle});
        return;
    }
    const u32 handle = frame.at(0u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E188u});
    const u32 parameter = call(rt, ctx, 0x08854678u, {owner});
    const u32 number = word(rt, holder);
    if (number == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E14Cu});
    const u32 value = call_virtual(rt, ctx, number, 0x3Cu, {number});
    call(rt, ctx, setter, {parameter, value});
    call(rt, ctx, guest::holder_destroy, {handle});
}

// Allocates a part of `size` bytes, constructs it with `constructor` and stores it at `offset` of the object `self` points to.
static void attach_part_019(Runtime &rt, AllegrexContext &ctx, u32 self, u32 size, u32 constructor, u32 offset) {
    const u32 object = word(rt, self);
    const u32 part = call(rt, ctx, 0x08B62344u, {size});
    call(rt, ctx, constructor, {part});
    put(rt, object + offset, part);
}

} // namespace

// Script attribute quicktune_power: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
void func_08856EF8(Runtime &rt, AllegrexContext &ctx) {
    quicktune_attribute_019(rt, ctx, guest::quicktune_power, guest::set_quicktune_power);
}

// Script attribute quicktune_weight: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
void func_08856FF8(Runtime &rt, AllegrexContext &ctx) {
    quicktune_attribute_019(rt, ctx, guest::quicktune_weight, guest::set_quicktune_weight);
}

// Script attribute quicktune_maxspeed: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
void func_088570F8(Runtime &rt, AllegrexContext &ctx) {
    quicktune_attribute_019(rt, ctx, guest::quicktune_maxspeed, guest::set_quicktune_maxspeed);
}

// Sets up the object a0: passes it a temporary string through its virtual +0x108, takes a weak reference to the object
// 0x08A76A94 gives (kept at +0x38) and registers three handlers.
void func_08858AC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08C9E5D0u, frame.at(1u)});
    call(rt, ctx, method, {self, text});
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 shared = call(rt, ctx, 0x08A76A94u);
    if (shared != 0u) call(rt, ctx, guest::object_retain_weak, {shared});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, shared);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08858D90u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C9E5DCu, 0x08858958u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C9E5E8u, 0x08858870u});
}

// MRaceOperator::clear: under the mutex at a0 + 8, resets the fields of the object a0 points to, its parts, its helper at
// +0x78 and its four 0x188-byte entries.
void func_0885C3C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock_argument = argument(ctx, 1);
    const u32 mutex = self + 8u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {mutex, lock_argument});
        // The object pointer is read again for every store: a store can alias it.
        put(rt, word(rt, self) + 4u, 0u);
        put(rt, word(rt, self) + 8u, 0u);
        put(rt, word(rt, self) + 0xCu, 1u);
        put8(rt, word(rt, self) + 0x14u, 0u);
        put8(rt, word(rt, self) + 0x16u, 0u);
        put8(rt, word(rt, self) + 0x15u, 0u);
        put8(rt, word(rt, self) + 0x17u, 0u);
        put8(rt, word(rt, self) + 0x18u, 0u);
        put(rt, word(rt, self) + 0x10u, 0xFFFFFFFFu);
        put8(rt, word(rt, self) + 0x19u, 0u);
        const u32 object = word(rt, self);
        put(rt, object + 0x2Cu, 0xFFFFFFFFu);
        put(rt, object + 0x28u, 0xFFFFFFFFu);
        const u32 first_owner = word(rt, self);
        call(rt, ctx, 0x088D5AFCu, {word(rt, first_owner + 0x7Cu), first_owner});
        call(rt, ctx, 0x0889406Cu, {word(rt, word(rt, self) + 0x80u)});
        call(rt, ctx, 0x08893D08u, {word(rt, word(rt, self) + 0x84u)});
        call(rt, ctx, 0x088D43E4u, {word(rt, word(rt, self) + 0x88u)});
        const u32 helper = word(rt, word(rt, self) + 0x78u);
        if (helper != 0u) {
            const u32 held = word(rt, helper + 4u);
            if (held != 0u) {
                call_virtual(rt, ctx, held, 0u, {held, word(rt, helper)});
                put(rt, helper + 4u, 0u);
                put(rt, helper, 0u);
            }
            call(rt, ctx, 0x08B64654u, {helper});
        }
        put(rt, word(rt, self) + 0x78u, 0u);
        for (u32 offset = 0u; offset != 0x620u; offset += 0x188u) {
            call(rt, ctx, 0x0885D5E0u, {word(rt, word(rt, self)) + offset});
        }
        u32 address = 0u;
        for (u32 index = 0u; index != 2u; ++index) {
            address = word(rt, self) + index * 4u;
            put(rt, address + 0x1Cu, 0xFFFFFFFFu);
        }
        give(ctx, address);
    }
    tail_call(ctx, guest::heap_unlock, {mutex, 2u, 0xFFFFFFFFu});
}

// Constructor of the race operator at a0: allocates its 0x138-byte object, four 0x188-byte entries and four parts, then
// clears it with MRaceOperator::clear.
void func_0885C5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 cleared = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self + 4u, 0u);
        call(rt, ctx, 0x08B28DCCu, {self + 8u});
        const u32 block = call(rt, ctx, 0x08B62344u, {0x138u});
        put(rt, self, block);
        call(rt, ctx, guest::memset, {block, 0u, 0x138u});
        const u32 root = word(rt, self);
        const u32 array = call(rt, ctx, 0x08B6461Cu, {0x628u});
        const u32 entries = array + 8u;
        put(rt, array + 4u, 4u);
        u32 entry = entries;
        for (s32 left = 4; left != 0; --left) {
            call(rt, ctx, 0x0885D720u, {entry});
            entry += 0x188u;
        }
        put(rt, root, entries);
        put(rt, word(rt, self) + 0x78u, 0u);
        const u32 object = word(rt, self);
        const u32 manager = call(rt, ctx, 0x08B0979Cu);
        const u32 value = call(rt, ctx, 0x08B0980Cu, {manager});
        put(rt, object + 0x8Cu, value);
        attach_part_019(rt, ctx, self, 8u, 0x088D65DCu, 0x7Cu);
        attach_part_019(rt, ctx, self, 8u, 0x08894444u, 0x80u);
        attach_part_019(rt, ctx, self, 8u, 0x08893F7Cu, 0x84u);
        attach_part_019(rt, ctx, self, 0x88u, 0x088D441Cu, 0x88u);
        cleared = word(rt, self);
        put(rt, cleared + 0x28u, 0xFFFFFFFFu);
        put(rt, cleared + 0x2Cu, 0u);
        give_pair(ctx, 0xFFFFFFFFu, 0u);
    }
    tail_call(ctx, guest::RaceOperator_clear, {self, cleared});
}

// Under the mutex at a0 + 8, adds a record to the table of up to four (a1, a2, the byte a3, t0 and t1 describe it) and
// stamps it with the personal id and its index. Returns the index, or -1 when the table is full.
void func_0885CBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 parameter = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 entries = argument(ctx, 4);
    const u32 extra = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const u32 mutex = self + 8u;
    call(rt, ctx, guest::heap_lock, {mutex});
    const u32 table = word(rt, self);
    s32 index = s32_at(rt, table + 4u);
    if (index >= 4) {
        index = -1;
    } else {
        const u32 used = static_cast<u32>(index);
        const u32 record = word(rt, table) + used * 392u;
        call(rt, ctx, 0x0885D480u, {record, source});
        call(rt, ctx, 0x0885DAB0u, {record, parameter});
        call(rt, ctx, 0x0885DBF4u, {record, flag, entries, extra});
        const u64 id = call_wide(rt, ctx, guest::personal_id, {self});
        put(rt, record + 0x38u, static_cast<u32>(id));
        put(rt, record + 0x3Cu, static_cast<u32>(id >> 32) | (used << 24));
        put(rt, word(rt, self) + 4u, used + 1u);
    }
    call(rt, ctx, guest::heap_unlock, {mutex});
    give(ctx, static_cast<u32>(index));
}

// The spare entry a1 (48 bytes each, from +0xB8) of the record a0, or null when its word at +0x118 + 4 * a1 is -1.
void func_0885DA7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 state = word(rt, record + index * 4u + 0x118u);
    u32 entry = 0u;
    if (state != 0xFFFFFFFFu) entry = record + 0xB8u + index * 48u;
    give(ctx, entry);
}

// Fills the record a0: copies the car parameter a2 (if any) with the target flag a1, and takes the two entries of the list
// a3 (if any), marking at +0x40 which were taken.
void func_0885DBF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 target = argument(ctx, 1) & 0xFFu;
    const u32 parameter = argument(ctx, 2);
    const u32 list = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    put8(rt, record + 0x16u, 1u);
    if (parameter != 0u) {
        const u32 own = record + 0x50u;
        call(rt, ctx, guest::deep_copy, {own, parameter});
        put8(rt, record + 0x15u, 0u);
        call(rt, ctx, guest::set_target, {own, target});
        call(rt, ctx, guest::deep_copy, {record + 0x120u, own});
    } else {
        put8(rt, record + 0x15u, 1u);
    }
    if (list != 0u) {
        for (u32 index = 0u; index != 2u; ++index) {
            const u32 item = word(rt, list + index * 4u);
            if (item != 0u && parameter != 0u) {
                call(rt, ctx, 0x08897470u, {record + 0x58u + index * 0x30u, item});
                put8(rt, record + 0x40u + index, 1u);
            } else {
                put8(rt, record + 0x40u + index, 0u);
            }
            put(rt, record + 0x44u + index * 4u, 0xFFFFFFFFu);
        }
    }
    put(rt, record + 0x24u, 0xFFFFFFFFu);
    put(rt, record + 0x1Cu, 0xFFFFFFFFu);
    put(rt, record + 0x20u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

// The signed byte at +4 of the data of entry a1 (80 bytes each, from +0x4120 of the block a0 points to); a1 itself when
// that byte is -1.
void func_0885E61C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 entry = word(rt, self) + index * 80u + 0x4120u;
    const u32 data = entry + word(rt, entry + 0x24u);
    const s32 value = s8_at(rt, data + 4u);
    give(ctx, value == -1 ? index : static_cast<u32>(value));
}

} // namespace st_08856EF8
} // namespace gt::game

GT_DECOMP(0x08856EF8u, gt::game::st_08856EF8::func_08856EF8, gt::ReturnKind::Word);
GT_DECOMP(0x08856FF8u, gt::game::st_08856EF8::func_08856FF8, gt::ReturnKind::Word);
GT_DECOMP(0x088570F8u, gt::game::st_08856EF8::func_088570F8, gt::ReturnKind::Word);
GT_DECOMP(0x08858AC4u, gt::game::st_08856EF8::func_08858AC4, gt::ReturnKind::Word);
GT_DECOMP(0x0885C3C8u, gt::game::st_08856EF8::func_0885C3C8, gt::ReturnKind::Word);
GT_DECOMP(0x0885C5C0u, gt::game::st_08856EF8::func_0885C5C0, gt::ReturnKind::Word);
GT_DECOMP(0x0885CBCCu, gt::game::st_08856EF8::func_0885CBCC, gt::ReturnKind::Word);
GT_DECOMP(0x0885DA7Cu, gt::game::st_08856EF8::func_0885DA7C, gt::ReturnKind::Word);
GT_DECOMP(0x0885DBF4u, gt::game::st_08856EF8::func_0885DBF4, gt::ReturnKind::Word);
GT_DECOMP(0x0885E61Cu, gt::game::st_08856EF8::func_0885E61C, gt::ReturnKind::Word);
