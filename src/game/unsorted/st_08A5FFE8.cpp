// Structured rewrites of functions from 08A5FFE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5FFE8 {

using namespace gt::game::structured;

namespace {

// Shared by 0x08A6B160 and 0x08A6B2BC. In mode 1, when the holder's object answers virtual +0xD4, builds a string from
// its virtual +0xDC and +0xD8, hands it to the object made from `source`, and releases both temporaries.
static void attach_described_string_096(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0504u});
    if (call_virtual(rt, ctx, object, 0xD4u, {object}) == 0u) return;
    object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0504u});
    const u32 first_part = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0504u});
    const u32 text_slot = frame.at(8u);
    const u32 made_slot = frame.at(4u);
    const u32 second_part = call_virtual(rt, ctx, object, 0xD8u, {object});
    call(rt, ctx, 0x08C00AD4u, {text_slot, first_part, second_part, frame.at(1u)});
    call(rt, ctx, 0x08A6AF48u, {made_slot, source});
    const u32 made = word(rt, made_slot);
    if (made == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0584u});
    call(rt, ctx, 0x08A6AD7Cu, {made, text_slot});
    call(rt, ctx, guest::holder_destroy, {made_slot});
    const u32 text = word(rt, text_slot);
    const u32 block = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (block != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
        }
    }
}

// Shared by the property readers 0x08A6C6B0..0x08A6CC50: stores into the holder `out` a wrapped property. Mode 0 reads it
// from virtual `slot` of the object at `object_word`; mode 1 reads virtual +0x3C of the holder's object and converts it.
static void read_property_096(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 wrap, u32 convert) {
    const u32 out = argument(ctx, 0);
    const u32 object_word = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 object = word(rt, object_word);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
        const u32 result_slot = frame.at(8u);
        const u32 value = call_virtual(rt, ctx, object, slot, {object});
        call(rt, ctx, wrap, {result_slot, value});
        const u32 made = word(rt, result_slot);
        if (out != result_slot) call(rt, ctx, guest::holder_reset, {out, made});
        call(rt, ctx, guest::holder_destroy, {result_slot});
    } else if (mode == 1u) {
        const u32 context_slot = frame.at(0u);
        call(rt, ctx, 0x08A6C410u, {context_slot});
        const u32 context = word(rt, context_slot);
        if (context == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0754u});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
        const u32 result_slot = frame.at(4u);
        const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
        const u32 converted = call(rt, ctx, convert, {context, value});
        call(rt, ctx, wrap, {result_slot, converted});
        const u32 made = word(rt, result_slot);
        if (out != result_slot) call(rt, ctx, guest::holder_reset, {out, made});
        call(rt, ctx, guest::holder_destroy, {result_slot});
        call(rt, ctx, guest::holder_destroy, {context_slot});
    } else {
        give(ctx, 1u);
    }
}

} // namespace

// Stores into the holder `out` (a1) the wrapped 0x08B67720 of the count at self+0x14 and the virtual +0x4C answer of the
// object held by a3, both as floats. a0 is self.
void func_08A5FFE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float total = static_cast<float>(word(rt, self + 0x14u));
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB00F8u});
    const float part = static_cast<float>(call_virtual(rt, ctx, object, 0x4Cu, {object}));
    const float ratio = call_float(rt, ctx, 0x08B67720u, {}, {total, part});
    const float limit = float_of(0x4F000000u);
    u32 number = static_cast<u32>(gt::trunc_word(ratio));
    if (limit <= ratio) number = static_cast<u32>(gt::trunc_word(ratio - limit)) | 0x80000000u;
    const u32 result_slot = frame.at(0u);
    call(rt, ctx, 0x08A5FA8Cu, {result_slot, number});
    const u32 made = word(rt, result_slot);
    if (out != result_slot) call(rt, ctx, guest::holder_reset, {out, made});
    call(rt, ctx, guest::holder_destroy, {result_slot});
}

// Builds a temporary string from `value` (a1), passes its 0x08AAB540 result to 0x08B88F44 on `self` (a0), releases the
// temporary's block and returns self.
void func_08A6222C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {temporary, value});
    const u32 field_8 = word(rt, value + 8u);
    call(rt, ctx, 0x08AABA8Cu, {temporary, word(rt, field_8 + 4u)});
    const u32 converted = call(rt, ctx, 0x08AAB540u, {temporary});
    call(rt, ctx, 0x08B88F44u, {self, converted});
    const u32 text = word(rt, temporary);
    const u32 block = text - 0xCu;
    if (block != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
        }
    }
    give(ctx, self);
}

// Allocates a 0x18-byte object, copies the part at +0x14 of `source` (a1) into it, and stores it in the holder `out` (a0).
void func_08A6AC10(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {object + 0x14u, source + 0x14u});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {temporary, frame.at(0u)});
    call(rt, ctx, 0x08A76ABCu, {out, temporary});
    call(rt, ctx, guest::holder_destroy, {temporary});
    give(ctx, out);
}

// In mode (a2) 1, describes the object held by a3 as a string and attaches it to the object made from a1.
void func_08A6B160(Runtime &rt, AllegrexContext &ctx) {
    attach_described_string_096(rt, ctx);
}

// Same code as 0x08A6B160: in mode (a2) 1, attaches a description of the object held by a3 to the object made from a1.
void func_08A6B2BC(Runtime &rt, AllegrexContext &ctx) {
    attach_described_string_096(rt, ctx);
}

// Reads up to `count` (a2) bytes from the string stream `self` (a0) into `destination` (a1) and returns how many were read.
// Starting at or past the end sets the flag at +0x14.
void func_08A6B798(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = self + 0x1Cu;
    u32 text = word(rt, buffer);
    u32 position = word(rt, self + 0x20u);
    u32 copied = 0u;
    if (position >= word(rt, text - 0xCu)) {
        put(rt, self + 0x14u, 1u);
    } else if (count != 0u) {
        while (true) {
            put(rt, self + 0x20u, position + 1u);
            text = word(rt, buffer);
            if (s32_at(rt, text - 4u) >= 0) {
                call(rt, ctx, 0x08B88FF8u, {buffer});
                text = word(rt, buffer);
            }
            put8(rt, destination + copied, u8_at(rt, text + position));
            ++copied;
            if (count == copied) break;
            text = word(rt, buffer);
            position = word(rt, self + 0x20u);
            if (position >= word(rt, text - 0xCu)) break;
        }
    }
    give(ctx, copied);
}

// Copies `size` (a3) bytes from `source` (a2) to `offset` (a1) of the string at self+0x1C (a0), growing and unsharing it
// first; ends in memcpy.
void func_08A6B880(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    u32 text;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 end = offset + size;
        const u32 buffer = self + 0x1Cu;
        text = word(rt, buffer);
        if (word(rt, text - 0xCu) < end) {
            call(rt, ctx, 0x08B86674u, {buffer, end, 0u, size});
            text = word(rt, buffer);
        }
        const s32 references = s32_at(rt, text - 4u);
        give(ctx, static_cast<u32>(references));
        if (references >= 0) {
            call(rt, ctx, 0x08B88FF8u, {buffer});
            text = word(rt, buffer);
        }
    }
    tail_call(ctx, guest::memcpy, {text + offset, source, size});
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x34 of the object at [a1], mode 1 the holder a3.
void func_08A6C6B0(Runtime &rt, AllegrexContext &ctx) {
    read_property_096(rt, ctx, 0x34u, 0x08A960C0u, 0x08A6C188u);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x44 of the object at [a1], mode 1 the holder a3.
void func_08A6C7D0(Runtime &rt, AllegrexContext &ctx) {
    read_property_096(rt, ctx, 0x44u, 0x08AB19B0u, 0x08A6C1B0u);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x38 of the object at [a1], mode 1 the holder a3.
void func_08A6C8F0(Runtime &rt, AllegrexContext &ctx) {
    read_property_096(rt, ctx, 0x38u, 0x08A7334Cu, 0x08A6C1D8u);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x48 of the object at [a1], mode 1 the holder a3.
void func_08A6CA10(Runtime &rt, AllegrexContext &ctx) {
    read_property_096(rt, ctx, 0x48u, 0x08AB022Cu, 0x08A6C200u);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x4C of the object at [a1], mode 1 the holder a3.
void func_08A6CC50(Runtime &rt, AllegrexContext &ctx) {
    read_property_096(rt, ctx, 0x4Cu, 0x08A5FA8Cu, 0x08A6C238u);
}

} // namespace st_08A5FFE8
} // namespace gt::game

GT_DECOMP(0x08A5FFE8u, gt::game::st_08A5FFE8::func_08A5FFE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A6222Cu, gt::game::st_08A5FFE8::func_08A6222C, gt::ReturnKind::Word);
GT_DECOMP(0x08A6AC10u, gt::game::st_08A5FFE8::func_08A6AC10, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B160u, gt::game::st_08A5FFE8::func_08A6B160, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B2BCu, gt::game::st_08A5FFE8::func_08A6B2BC, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B798u, gt::game::st_08A5FFE8::func_08A6B798, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B880u, gt::game::st_08A5FFE8::func_08A6B880, gt::ReturnKind::Word);
GT_DECOMP(0x08A6C6B0u, gt::game::st_08A5FFE8::func_08A6C6B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A6C7D0u, gt::game::st_08A5FFE8::func_08A6C7D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A6C8F0u, gt::game::st_08A5FFE8::func_08A6C8F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A6CA10u, gt::game::st_08A5FFE8::func_08A6CA10, gt::ReturnKind::Word);
GT_DECOMP(0x08A6CC50u, gt::game::st_08A5FFE8::func_08A6CC50, gt::ReturnKind::Word);
