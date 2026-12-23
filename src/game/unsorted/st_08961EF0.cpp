// Structured rewrites of functions from 08961EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961EF0 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the string whose characters are at `text` (header 0xC bytes before them, count at text-4); the
// shared empty string is left alone. `scratch` is the byte the deallocation is given.
static void release_string_340(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Takes one more reference on the owner (count at +0x2C) under its lock.
static void add_owner_reference_340(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});
}

// Drops one reference on the owner under its lock. With no reference left to drop it is torn down at once; when the
// last one goes, the object held at +0x34 is taken out, disposed of and handed to its deleter (+0x38).
static void drop_owner_reference_340(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {owner});
        const u32 slot = owner + 0x34u;
        const u32 deleter = word(rt, slot + 4u);
        if (deleter != 0u) {
            call_virtual(rt, ctx, deleter, 0u, {deleter, word(rt, owner + 0x34u)});
            put(rt, slot + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    u32 deleter = 0u;
    u32 object = 0u;
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 held = word(rt, owner + 0x34u);
        if (held != 0u) {
            deleter = word(rt, owner + 0x38u);
            object = held;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    if (object != 0u) call_virtual(rt, ctx, object, 8u, {object});
    if (deleter != 0u) call_virtual(rt, ctx, deleter, 0u, {deleter, object});
}

} // namespace

// Builds a 0x88-byte job from `source`, `name`, six settings words and the shared pointer at *stack argument, wraps it
// in a counted handle, passes it through the owner (*a3) under the owner's lock and drops the local references.
void func_08961EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 setting = argument(ctx, 2);
    const u32 owner_cell = argument(ctx, 3);
    const u32 field_58 = argument(ctx, 4);
    const u32 field_5C = argument(ctx, 5);
    const u32 field_60 = argument(ctx, 6);
    const u32 field_64 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    const u32 shared = word(rt, frame.at(0x50u));  // the ninth argument, on the caller's stack
    const u32 counted = word(rt, shared + 4u);
    const u32 first = word(rt, shared);
    retain_block(rt, ctx, counted);

    const u32 job = call(rt, ctx, 0x08B62344u, {0x88u});
    call(rt, ctx, 0x08AC0640u, {job});
    put(rt, job + 0x30u, 0x08BE2F7Cu);
    put(rt, job, 0x08CC6868u);
    put(rt, job + 0x38u, first);
    put(rt, job + 0x20u, 0u);
    put(rt, job + 0x24u, 0u);
    put(rt, job + 0x28u, 0u);
    put(rt, job + 0x2Cu, 0u);
    put(rt, job + 0x34u, 0u);
    put(rt, job + 0x3Cu, counted);
    retain_block(rt, ctx, counted);

    put(rt, job + 0x40u, word(rt, source));
    const u32 first_block = word(rt, source + 4u);
    put(rt, job + 0x44u, first_block);
    retain_block(rt, ctx, first_block);
    put(rt, job + 0x48u, word(rt, source + 8u));
    const u32 second_block = word(rt, source + 0xCu);
    put(rt, job + 0x4Cu, second_block);
    retain_block(rt, ctx, second_block);

    call(rt, ctx, 0x08B93CD8u, {job + 0x50u, name, frame.at(0u)});
    put(rt, job + 0x58u, field_58);
    put(rt, job + 0x54u, setting);
    put(rt, job + 0x5Cu, field_5C);
    put(rt, job + 0x60u, field_60);
    put(rt, job + 0x64u, field_64);
    put(rt, job + 0x70u, 0u);
    put(rt, job + 0x74u, 0u);
    put(rt, job + 0x78u, 0u);
    put(rt, job + 0x7Cu, 0u);
    put(rt, job + 0x80u, 0u);
    put(rt, job + 0x84u, 0u);

    const u32 owner = word(rt, owner_cell);
    add_owner_reference_340(rt, ctx, owner);
    put(rt, frame.at(4u), job);
    add_owner_reference_340(rt, ctx, owner);
    add_owner_reference_340(rt, ctx, owner);

    const u32 handle = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, handle + 4u, 1u);
    put(rt, handle + 8u, 1u);
    put(rt, handle, 0x08CC68A8u);
    put(rt, handle + 0xCu, job);
    put(rt, handle + 0x10u, owner);
    add_owner_reference_340(rt, ctx, owner);

    put(rt, frame.at(8u), handle);
    drop_owner_reference_340(rt, ctx, owner);
    if (word(rt, frame.at(8u)) == 0u) call_virtual(rt, ctx, job, 4u, {job});

    drop_owner_reference_340(rt, ctx, owner);
    call(rt, ctx, 0x08BE079Cu, {frame.at(8u), job + 0x20u, job});
    call(rt, ctx, 0x08BE2F7Cu, {word(rt, frame.at(4u))});
    release_block(rt, ctx, word(rt, frame.at(8u)));

    drop_owner_reference_340(rt, ctx, owner);
    release_block(rt, ctx, counted);
}

// Looks up two cells for `object`: returns how far the first content's size exceeds 0x80 (else 0) and what 0x08BE3B38
// answers for the second content with 0x80 (0 without content).
void func_089626C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 first_content = word(rt, call(rt, ctx, 0x089624ECu, {object}));
    u32 excess = 0u;
    if (first_content != 0u) {
        const s32 size = signed_of(call(rt, ctx, 0x08B2D1A8u, {first_content + 8u}));
        if (size >= 0x81) excess = static_cast<u32>(size) - 0x80u;
    }
    const u32 second_content = word(rt, call(rt, ctx, 0x089624F4u, {object}));
    u32 second = 0u;
    if (second_content != 0u) second = call(rt, ctx, 0x08BE3B38u, {second_content + 8u, 0x80u});
    give_pair(ctx, excess, second);
}

// Sets up `object`: feeds its first word and the third argument to the member at +8, caches that member's 0x80 query at
// +0x3C and calls 0x08B28D34 on the member at +0x40.
void func_08962918(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08BE43B0u, {object});
    const u32 member = object + 8u;
    call(rt, ctx, 0x08BE3FB4u, {member, word(rt, object), value, frame.at(0u)});
    put(rt, object + 0x3Cu, call(rt, ctx, 0x08BE3B38u, {member, 0x80u}));
    call(rt, ctx, 0x08B28D34u, {object + 0x40u});
}

// Property accessor of the integer global at 0x08CF38F4: mode 0 stores it as a new integer object into the holder `out`,
// mode 1 sets it from the object held by the holder in the third argument.
void func_0896429C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 in = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 holder = frame.at(0u);
        call(rt, ctx, guest::new_integer_object, {holder, word(rt, 0x08CF38F4u)});
        if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 object = word(rt, in);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA230Cu});
    put(rt, 0x08CF38F4u, call_virtual(rt, ctx, object, 0x3Cu, {object}));
}

// Walks the candidates of `object` (first from virtual +0x118, next from 0x08965CE0) and returns the first non-zero
// answer of virtual +0x11C(object, key, candidate), or 0.
void func_0896545C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 found = 0u;
    for (u32 candidate = call_virtual(rt, ctx, object, 0x118u, {object}); candidate != 0u;
         candidate = call(rt, ctx, 0x08965CE0u, {candidate})) {
        found = call_virtual(rt, ctx, object, 0x11Cu, {object, key, candidate});
        if (found != 0u) break;
    }
    give(ctx, found);
}

// Asks virtual +0x108 of `object` with a temporary string, swaps the weak reference at +0x38 for the current one of
// 0x089B9E60 and registers the handler 0x0896585C on the object.
void func_089655B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA2498u, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, frame.at(4u)});
    release_string_340(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    const u32 current = call(rt, ctx, 0x089B9E60u);
    if (current != 0u) call(rt, ctx, guest::object_retain_weak, {current});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, current);
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA24A8u, 0x0896585Cu, 0u});
}

// Property accessor: mode 0 gets the object of 0x08969244 and runs 0x089B8BA0 on its member +0x84; mode 1 converts
// `value` with 0x089AB370 and passes it to the object's virtual +0x1D0. Other modes do nothing.
void func_08969438(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    if (mode == 0u) {
        call(rt, ctx, 0x08969244u, {holder, context, mode, value});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2880u});
        call(rt, ctx, 0x089B8BA0u, {object + 0x84u});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 converted = frame.at(4u);
    call(rt, ctx, 0x08969244u, {holder, context, mode, value});
    call(rt, ctx, 0x089AB370u, {converted, value});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2880u});
    call_virtual(rt, ctx, object, 0x1D0u, {object, word(rt, converted)});
    call(rt, ctx, guest::holder_destroy, {converted});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Calls virtual +0x1C4 of the object of 0x08969244: kind 2 passes two values converted from `source` and source+4,
// kind 1 passes 0 and one value converted from `source`; other kinds only release the object.
void func_08969770(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const u32 kind = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(0u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08969244u, {holder, context, kind, source});
    if (kind == 2u) {
        call(rt, ctx, 0x089AB370u, {first, source});
        call(rt, ctx, 0x08A0FD80u, {second, source + 4u});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2880u});
        call_virtual(rt, ctx, object, 0x1C4u, {object, word(rt, first), word(rt, second)});
        call(rt, ctx, guest::holder_destroy, {second});
        call(rt, ctx, guest::holder_destroy, {first});
    } else if (kind == 1u) {
        call(rt, ctx, 0x08A0FD80u, {second, source});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2880u});
        call_virtual(rt, ctx, object, 0x1C4u, {object, 0u, word(rt, second)});
        call(rt, ctx, guest::holder_destroy, {second});
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Has `reader` (virtual +8) fill a string through a stack record, applies it to `object` with 0x08965DF8 and sets flag
// 0x20 at +0xE4; the first time it also sets the nibble at bits 4-7 of +0xE0. Returns the new flags.
void func_08970A94(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 reader = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 empty_text = 0x08D74FD0u + 0xCu;
    if ((word(rt, object + 0xE4u) & 0x20u) == 0u) {
        put(rt, object + 0xE0u, with_bit_field(word(rt, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 table = word(rt, reader);
    const u32 text = frame.at(4u);
    const u32 record = frame.at(8u);
    put(rt, record + 8u, 0xFFFFFFFFu);
    put(rt, record + 0xCu, text);
    put(rt, record + 4u, empty_text);
    put(rt, record, 0x08CCD978u);
    call_pointer(rt, ctx, word(rt, table + 8u), {reader, record, table, empty_text});
    const u32 record_text = word(rt, record + 4u);
    put(rt, record, 0x08CCD990u);
    release_string_340(rt, ctx, record_text, frame.at(0u));
    call(rt, ctx, 0x08965DF8u, {object, 1u, word(rt, text)});
    const u32 flags = word(rt, object + 0xE4u) | 0x20u;
    put(rt, object + 0xE4u, flags);
    give(ctx, flags);
}

} // namespace st_08961EF0
} // namespace gt::game

GT_DECOMP(0x08961EF0u, gt::game::st_08961EF0::func_08961EF0, gt::ReturnKind::Word);
GT_DECOMP(0x089626C8u, gt::game::st_08961EF0::func_089626C8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08962918u, gt::game::st_08961EF0::func_08962918, gt::ReturnKind::Word);
GT_DECOMP(0x0896429Cu, gt::game::st_08961EF0::func_0896429C, gt::ReturnKind::Word);
GT_DECOMP(0x0896545Cu, gt::game::st_08961EF0::func_0896545C, gt::ReturnKind::Word);
GT_DECOMP(0x089655B4u, gt::game::st_08961EF0::func_089655B4, gt::ReturnKind::Word);
GT_DECOMP(0x08969438u, gt::game::st_08961EF0::func_08969438, gt::ReturnKind::Word);
GT_DECOMP(0x08969770u, gt::game::st_08961EF0::func_08969770, gt::ReturnKind::Word);
GT_DECOMP(0x08970A94u, gt::game::st_08961EF0::func_08970A94, gt::ReturnKind::Word);
