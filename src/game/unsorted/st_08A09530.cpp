// Structured rewrites of functions from 08A09530 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A09530 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the reference-counted text whose characters start at `text`; the shared empty text is left alone.
static void release_text_083(Runtime &rt, AllegrexContext &ctx, u32 text, u32 spare) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, spare});
}

// Builds a {tag, empty text, -1, target} record at `record`, hands it to virtual +8 of `stream`, then releases the record's text.
static void read_record_083(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 record, u32 spare, u32 tag, u32 target, u32 third,
                            u32 fourth) {
    put(rt, record + 4u, 0x08D74FD0u + 0xCu);
    put(rt, record + 8u, 0xFFFFFFFFu);
    put(rt, record, tag);
    put(rt, record + 0xCu, target);
    call_virtual(rt, ctx, stream, 8u, {stream, record, third, fourth});
    const u32 text = word(rt, record + 4u);
    put(rt, record, 0x08CCD990u);
    release_text_083(rt, ctx, text, spare);
}

// Under the lock at 0x08CF61B0: tells the member at `member_offset` about (key, object), then, if the field at `field_offset` is set,
// stores a handle to the object in the entry 0x08A98C1C gives and passes that entry on with the key.
static void publish_object_083(Runtime &rt, AllegrexContext &ctx, u32 member_offset, u32 field_offset) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 lock = 0x08CF61B0u;
    call(rt, ctx, guest::heap_lock, {lock});
    if (word(rt, object + member_offset) != 0u) {
        const u32 pair = frame.at(0x20u), pair_end = frame.at(0x28u);
        for (u32 slot = pair; slot != pair_end; slot += 4u) call(rt, ctx, 0x08A76AA0u, {slot});

        const u32 key_handle = frame.at(0x18u);
        put(rt, frame.at(0x14u), key);
        call(rt, ctx, 0x08A76AACu, {key_handle, frame.at(0x14u)});
        if (pair != key_handle) call(rt, ctx, guest::holder_reset, {pair, word(rt, key_handle)});
        call(rt, ctx, guest::holder_destroy, {key_handle});

        const u32 object_handle = frame.at(0x10u);
        put(rt, frame.at(0xCu), object);
        call(rt, ctx, 0x08A76AACu, {object_handle, frame.at(0xCu)});
        if (frame.at(0x24u) != object_handle) {
            call(rt, ctx, guest::holder_reset, {frame.at(0x24u), word(rt, object_handle)});
        }
        call(rt, ctx, guest::holder_destroy, {object_handle});

        const u32 result = frame.at(0x1Cu);
        call(rt, ctx, 0x08A76AA0u, {result});
        const u32 member = word(rt, object + member_offset);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9714u});
        call_virtual(rt, ctx, member, 0xCCu, {member, result, 2u, pair});
        call(rt, ctx, guest::holder_destroy, {result});
        for (u32 slot = pair_end; slot != pair;) {
            slot -= 4u;
            call(rt, ctx, guest::holder_destroy, {slot});
        }
    }
    if (word(rt, object + field_offset) != 0u) {
        const u32 entry_handle = frame.at(0x1Cu), object_handle = frame.at(8u);
        call(rt, ctx, 0x08A98C1Cu, {entry_handle, 1u});
        const u32 destination = word(rt, word(rt, entry_handle) + 0x14u);
        put(rt, frame.at(4u), object);
        call(rt, ctx, 0x08A76AACu, {object_handle, frame.at(4u)});
        if (destination != object_handle) call(rt, ctx, guest::holder_reset, {destination, word(rt, object_handle)});
        call(rt, ctx, guest::holder_destroy, {object_handle});
        call(rt, ctx, 0x0899C97Cu, {frame.at(0u), key, object, object + field_offset, entry_handle});
        call(rt, ctx, 0x089A9324u, {key, frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {entry_handle});
    }
    call(rt, ctx, guest::heap_unlock, {lock});
}

} // namespace

// Stores `enabled` in bit 5 of the flags at self+0x1A0; when set and the vector at self+0x100 is empty, resizes it to one
// 16-byte element per cell of the grid (bounds at +0xE8..+0xF8, step 4) and initialises each element from self+0x10C.
void func_08A09530(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 enabled = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 flags = with_bit_field(word(rt, self + 0x1A0u), enabled, 5u, 1u);
    put(rt, self + 0x1A0u, flags);
    if ((flags & 0x20u) == 0u) {
        give(ctx, flags);
        return;
    }
    const u32 elements = self + 0x100u;
    const u32 old_begin = word(rt, elements);
    const u32 old_end = word(rt, elements + 4u);
    if (old_begin != old_end) {
        give(ctx, old_end);
        return;
    }
    const u32 max_x = word(rt, self + 0xECu), max_y = word(rt, self + 0xF8u);
    const u32 min_x = word(rt, self + 0xE8u), min_y = word(rt, self + 0xF4u);
    const s32 columns = (signed_of(max_x - min_x) >> 2) + 1;
    const s32 rows = (signed_of(max_y - min_y) >> 2) + 1;
    const s32 count = signed_of(static_cast<u32>(columns) * static_cast<u32>(rows));
    const u32 element = frame.at(0u);
    call(rt, ctx, 0x089FA09Cu, {element, min_y});
    const u32 end = word(rt, elements + 4u);
    const u32 begin = word(rt, elements);
    const s32 size = signed_of(end - begin) >> 4;
    if (static_cast<u32>(count) < static_cast<u32>(size)) {
        call(rt, ctx, 0x08C122C8u, {elements, begin + static_cast<u32>(count) * 16u, end});
    } else {
        call(rt, ctx, 0x08C12BDCu, {elements, end, static_cast<u32>(count - size), element});
    }
    call(rt, ctx, 0x089F9B74u, {element});
    for (s32 i = 0; i < count; ++i) {
        call(rt, ctx, 0x089FB570u, {word(rt, elements) + static_cast<u32>(i) * 16u, self + 0x10Cu});
    }
}

// Has `stream` (a1) fill the member at self+0x130, then calls 0x08A075E4 on self (a0).
void func_08A0A4EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    read_record_083(rt, ctx, stream, frame.at(4u), frame.at(0u), 0x08CCE190u, self + 0x130u, self + 0x130u, word(rt, stream));
    call(rt, ctx, 0x08A075E4u, {self});
}

// Has `stream` (a1) fill the member at self+0x180, then calls 0x08A0761C on self (a0).
void func_08A0A5A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    read_record_083(rt, ctx, stream, frame.at(4u), frame.at(0u), 0x08CCE190u, self + 0x180u, self + 0x180u, word(rt, stream));
    call(rt, ctx, 0x08A0761Cu, {self});
}

// Passes the result of 0x0896422C to 0x08B2A034 together with the original a1, a2 and a3.
void func_08A0AD9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1), second = argument(ctx, 2), third = argument(ctx, 3);
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        found = call(rt, ctx, 0x0896422Cu, {argument(ctx, 0), first, second, third});
    }
    tail_call(ctx, 0x08B2A034u, {found, first, second, third});
}

// When mode (a2) is 2, reads a target object from args (a3), stores a value in its +0x1C and replaces the weak
// reference in its +0x20.
void func_08A0BC44(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode != 2u) {
        give(ctx, 2u);
        return;
    }
    const u32 target_handle = frame.at(0u), value_handle = frame.at(4u), object_handle = frame.at(8u);
    call(rt, ctx, 0x08A0BC04u, {target_handle, argument(ctx, 1), mode, args});
    call(rt, ctx, 0x089AB370u, {value_handle, args});
    call(rt, ctx, 0x08969244u, {object_handle, args + 4u});
    u32 target = word(rt, target_handle);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA92DCu});
    put(rt, target + 0x1Cu, word(rt, value_handle));
    target = word(rt, target_handle);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA92DCu});
    const u32 object = word(rt, object_handle);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 previous = word(rt, target + 0x20u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, target + 0x20u, object);
    call(rt, ctx, guest::holder_destroy, {object_handle});
    call(rt, ctx, guest::holder_destroy, {value_handle});
    call(rt, ctx, guest::holder_destroy, {target_handle});
}

// Reads a word from `stream` (a1) and passes it to 0x08A0D024 with self (a0).
void func_08A0E284(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(4u);
    read_record_083(rt, ctx, stream, frame.at(8u), frame.at(0u), 0x08CCD978u, value, word(rt, stream), argument(ctx, 3));
    call(rt, ctx, 0x08A0D024u, {self, word(rt, value)});
}

// Reads a word from `stream` (a1) and passes it to 0x08A0D4F8 with self (a0).
void func_08A0E33C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(4u);
    read_record_083(rt, ctx, stream, frame.at(8u), frame.at(0u), 0x08CCD978u, value, word(rt, stream), argument(ctx, 3));
    call(rt, ctx, 0x08A0D4F8u, {self, word(rt, value)});
}

// Destructor of the object in a0: releases the weak owner (+0x74) and the holders at +0x70..+0x64, runs the base
// destructor 0x089BBAC8 and frees the 0x78-byte block.
void func_08A102D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 0x74u);
        put(rt, self, 0x08CB9110u);
        put(rt, self + 0x38u, 0x08CB92DCu);
        if (owner != 0u) call(rt, ctx, guest::object_release_weak, {owner});
        call(rt, ctx, guest::holder_destroy, {self + 0x70u});
        call(rt, ctx, guest::holder_destroy, {self + 0x6Cu});
        call(rt, ctx, guest::holder_destroy, {self + 0x68u});
        call(rt, ctx, guest::holder_destroy, {self + 0x64u});
        call(rt, ctx, 0x089BBAC8u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x78u, 4u});
}

// (out, source, mode, args). Mode 0: puts a bool object made from bit 19 of the source object's +0x60 into the holder `out`.
// Mode 1: asks args[0] (virtual +0x30) and calls virtual +0x1B4 (yes) or +0x1B0 (no) of the source object.
void func_08A10468(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 holder = frame.at(8u);
        call(rt, ctx, 0x08A0FD80u, {holder, source});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA97A4u});
        const u32 result = frame.at(0xCu);
        call(rt, ctx, guest::new_bool_object, {result, bit_field(word(rt, object + 0x60u), 19u, 1u)});
        if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 asked = word(rt, args);
    if (asked == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9714u});
    const bool yes = call_virtual(rt, ctx, asked, 0x30u, {asked}) != 0u;
    const u32 holder = frame.at(yes ? 4u : 0u);
    call(rt, ctx, 0x08A0FD80u, {holder, source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA97A4u});
    call_virtual(rt, ctx, object, yes ? 0x1B4u : 0x1B0u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// (object, key): under the lock, notifies the member at +0x6C and, when +0x64 is set, records the object for the key.
void func_08A10820(Runtime &rt, AllegrexContext &ctx) {
    publish_object_083(rt, ctx, 0x6Cu, 0x64u);
}

// (object, key): under the lock, notifies the member at +0x70 and, when +0x68 is set, records the object for the key.
void func_08A10A88(Runtime &rt, AllegrexContext &ctx) {
    publish_object_083(rt, ctx, 0x70u, 0x68u);
}

} // namespace st_08A09530
} // namespace gt::game

GT_DECOMP(0x08A09530u, gt::game::st_08A09530::func_08A09530, gt::ReturnKind::Word);
GT_DECOMP(0x08A0A4ECu, gt::game::st_08A09530::func_08A0A4EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A0A5A0u, gt::game::st_08A09530::func_08A0A5A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A0AD9Cu, gt::game::st_08A09530::func_08A0AD9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0BC44u, gt::game::st_08A09530::func_08A0BC44, gt::ReturnKind::Word);
GT_DECOMP(0x08A0E284u, gt::game::st_08A09530::func_08A0E284, gt::ReturnKind::Word);
GT_DECOMP(0x08A0E33Cu, gt::game::st_08A09530::func_08A0E33C, gt::ReturnKind::Word);
GT_DECOMP(0x08A102D8u, gt::game::st_08A09530::func_08A102D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A10468u, gt::game::st_08A09530::func_08A10468, gt::ReturnKind::Word);
GT_DECOMP(0x08A10820u, gt::game::st_08A09530::func_08A10820, gt::ReturnKind::Word);
GT_DECOMP(0x08A10A88u, gt::game::st_08A09530::func_08A10A88, gt::ReturnKind::Word);
