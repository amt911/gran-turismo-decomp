// Structured rewrites of functions from 08A31244 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A31244 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` (header 12 bytes before) and frees it on the last one.
static void release_text_583(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}
// Constructs the object: base constructor, vtable 0x08CD1B20, the member at +0x18 built and +0x14, +0x1C, +0x20 cleared.
static void construct_583(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    constexpr u32 vtable = 0x08CD1B20u;
    put(rt, object, vtable);
    put(rt, object + 0x14u, 0u);
    give(ctx, vtable);
    call(rt, ctx, 0x08A76AACu, {object + 0x18u, 0x08CF6ED8u});
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x1Cu, 0u);
}

} // namespace

// Assigns to the string holder `out` a text made of the 6 bytes 0x08B31C14 reads and/or the object the holder at a2 answers
// (only when flag a1 > 0). Without the bytes: an object made from 0, or the fixed text at 0x08C8E67C.
void func_08A31244(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 flag = signed_of(argument(ctx, 1));
    const u32 source_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    u32 object = 0u;
    if (flag > 0) {
        const u32 source = word(rt, source_slot);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC844u});
        object = call_virtual(rt, ctx, source, 0x30u, {source});
    }
    const u32 bytes = frame.at(0x2Cu);
    for (u32 i = 0u; i < 6u; ++i) put8(rt, bytes + i, 0u);
    if (call(rt, ctx, 0x08B31C14u, {0x08D69170u, bytes, 6u}) != 0u) {
        if (object != 0u) {
            u64 value = 0u;
            for (u32 i = 0u; i < 6u; ++i) value = (value | u8_at(rt, bytes + i)) << 8;
            const u32 made = frame.at(0x28u);
            call(rt, ctx, guest::new_long_object, {made, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32)});
            if (out != made) call(rt, ctx, guest::holder_reset, {out, word(rt, made)});
            call(rt, ctx, guest::holder_destroy, {made});
            return;
        }
        const u32 buffer = frame.at(0x32u);
        call(rt, ctx, guest::memset, {buffer, 0u, 0x12u});
        const u32 byte0 = u8_at(rt, bytes), byte1 = u8_at(rt, bytes + 1u), byte2 = u8_at(rt, bytes + 2u);
        const u32 byte3 = u8_at(rt, bytes + 3u), byte4 = u8_at(rt, bytes + 4u), byte5 = u8_at(rt, bytes + 5u);
        put(rt, frame.at(0u), byte5);  // ninth argument
        call(rt, ctx, guest::snprintf, {buffer, 0x12u, 0x08CAC968u, byte0, byte1, byte2, byte3, byte4});
        const u32 text = frame.at(0x20u);
        call(rt, ctx, 0x08B85EB8u, {text, buffer, frame.at(0x13u)});
        const u32 made = frame.at(0x24u);
        call(rt, ctx, 0x08A6D2D4u, {made, text});
        if (out != made) call(rt, ctx, guest::holder_reset, {out, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        release_text_583(rt, ctx, word(rt, text), frame.at(0x11u));
        return;
    }
    if (object != 0u) {
        const u32 made = frame.at(0x1Cu);
        call(rt, ctx, guest::new_long_object, {made, 0u, 0u, 0u});
        if (out != made) call(rt, ctx, guest::holder_reset, {out, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        return;
    }
    const u32 text = frame.at(0x14u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08C8E67Cu, frame.at(0x12u)});
    const u32 made = frame.at(0x18u);
    call(rt, ctx, 0x08A6D2D4u, {made, text});
    if (out != made) call(rt, ctx, guest::holder_reset, {out, word(rt, made)});
    call(rt, ctx, guest::holder_destroy, {made});
    release_text_583(rt, ctx, word(rt, text), frame.at(0x10u));
}

// Constructor of the object in a0: base constructor, vtable 0x08CB8AC8, the member at +0x14, the one at +0x18 built from it.
void func_08A32B74(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    constexpr u32 vtable = 0x08CB8AC8u;
    put(rt, object, vtable);
    give(ctx, vtable);
    call(rt, ctx, 0x08A431F8u, {object + 0x14u});
    call(rt, ctx, 0x08A32A14u, {object + 0x18u, object + 0x14u});
    put(rt, object + 0x42Cu, 0u);
}

// Pops the stack whose end pointer is at object+0x40C: if 0x08A3233C answers a text, the top element's object gets it at +0x44.
// Then clears the object's state (+0, +4, +8) and destroys the removed holder.
void func_08A32F9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 end_slot = object + 0x408u + 4u;
    const u32 answer = call(rt, ctx, 0x08A3233Cu, {object});
    if (answer != 0u) {
        const u32 holder = frame.at(0x8u);
        call(rt, ctx, 0x08A40C24u, {holder, word(rt, end_slot) - 4u});
        const u32 element = word(rt, holder);
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CACC60u});
        const u32 text = frame.at(0x4u);
        call(rt, ctx, 0x08B85EB8u, {text, answer, frame.at(0x1u)});
        call(rt, ctx, 0x08B855E0u, {element + 0x44u, text});
        release_text_583(rt, ctx, word(rt, text), frame.at(0x0u));
        call(rt, ctx, guest::holder_destroy, {holder});
    }
    put8(rt, object, 0u);
    put8(rt, object + 8u, 0u);
    put(rt, object + 4u, 0u);
    const u32 end = word(rt, end_slot) - 4u;
    put(rt, end_slot, end);
    call(rt, ctx, guest::holder_destroy, {end});
}

// Builds `out` (a0) with 0x08A76AB4 and hands it with the source (a1) to 0x08A33558.
void func_08A33604(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A33558u, {out, source});
}

// When the count a2 is positive: converts the 64-bit value the object at *a3 answers (virtual +0x40) with 0x08B1B740, builds an
// object from the value a1 and stores the two words at its +0x14 and +0x18.
void func_08A33644(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 source = word(rt, source_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CACC6Cu});
    const u32 raw_low = call_virtual(rt, ctx, source, 0x40u, {source});
    const u32 raw_high = given_high(ctx);
    const u64 converted = call_wide(rt, ctx, 0x08B1B740u, {raw_low, raw_high});
    const u32 low = static_cast<u32>(converted), high = static_cast<u32>(converted >> 32);
    put(rt, frame.at(0x4u), low);
    put(rt, frame.at(0x8u), high);
    put(rt, frame.at(0x10u), low);
    put(rt, frame.at(0x14u), high);
    const u32 holder = frame.at(0x0u);
    call(rt, ctx, 0x08A33604u, {holder, value, low, high});
    const u32 made = word(rt, holder);
    if (made == 0u) call(rt, ctx, guest::null_object_check, {0x08CACCECu});
    const u32 second = word(rt, frame.at(0x8u));
    const u32 first = word(rt, frame.at(0x4u));
    put(rt, made + 0x18u, second);
    put(rt, made + 0x14u, first);
    give(ctx, first);
    call(rt, ctx, guest::holder_destroy, {holder});
}

// After 0x08B2E924, passes a temporary holder to the object's virtual +0xCC (with two zeroes) and destroys it.
void func_08A340DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B2E924u, {object});
    const u32 holder = frame.at(0x0u);
    call(rt, ctx, 0x08A76AA0u, {holder});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xCCu);
    give(ctx, table);
    call(rt, ctx, method, {object, holder, 0u, 0u});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Constructor of the object in a0 (vtable 0x08CD1B20); same code as 0x08A342CC.
void func_08A34280(Runtime &rt, AllegrexContext &ctx) {
    construct_583(rt, ctx);
}

// Constructor of the object in a0: vtable 0x08CD1B20, the member at +0x18 built, +0x14, +0x1C and +0x20 cleared.
void func_08A342CC(Runtime &rt, AllegrexContext &ctx) {
    construct_583(rt, ctx);
}

// Destructor of the object in a0: passes the member at +0x14 (if set) to 0x08B2E28C, destroys +0x18, then the base destructor.
void func_08A34B04(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, object + 0x14u);
        constexpr u32 vtable = 0x08CD1B20u;
        put(rt, object, vtable);
        give(ctx, vtable);
        if (member != 0u) call(rt, ctx, 0x08B2E28Cu, {member});
        call(rt, ctx, guest::holder_destroy, {object + 0x18u});
    }
    tail_call(ctx, 0x08A780B0u, {object});
}

// Deleting destructor of the object in a0: as 0x08A34B04, then hands the 0x24-byte object to 0x08A5BC54 (kind 4).
void func_08A34B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, object + 0x14u);
        constexpr u32 vtable = 0x08CD1B20u;
        put(rt, object, vtable);
        give(ctx, vtable);
        if (member != 0u) call(rt, ctx, 0x08B2E28Cu, {member});
        call(rt, ctx, guest::holder_destroy, {object + 0x18u});
        call(rt, ctx, 0x08A780B0u, {object});
    }
    tail_call(ctx, 0x08A5BC54u, {object, 0x24u, 4u});
}

// Replaces the object held at a0+0x20: releases the old one and, for an owner a1 that 0x08ABC430 accepts, creates a new one
// set up with the three floats f12, f13, f14.
void func_08A34DBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    const float third = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 old = word(rt, self + 0x20u);
    give(ctx, old);
    if (old != 0u) {
        call(rt, ctx, 0x08ABBEF8u, {old, 0u});
        put(rt, self + 0x20u, 0u);
    }
    if (owner == 0u) return;
    if (call(rt, ctx, 0x08ABC430u, {owner, frame.at(0x0u), frame.at(0x4u)}) == 0u) return;
    const u32 object = call(rt, ctx, 0x08ABBE00u, {word(rt, frame.at(0x0u)), word(rt, frame.at(0x4u))});
    if (object == 0u) return;
    call(rt, ctx, 0x08ABBFACu, {object}, {first});
    call(rt, ctx, 0x08ABBF54u, {object}, {second, 1.0f});
    call(rt, ctx, 0x08ABBF80u, {object}, {third});
    call(rt, ctx, 0x08ABC1A8u, {object});
    put(rt, self + 0x20u, object);
}

// Runs the member at a0+0x18 through 0x08A3A788, running the null-object check first when it is null.
void func_08A34F08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = word(rt, object + 0x18u);
    if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
    call(rt, ctx, 0x08A3A788u, {member});
}

} // namespace st_08A31244
} // namespace gt::game

GT_DECOMP(0x08A31244u, gt::game::st_08A31244::func_08A31244, gt::ReturnKind::Word);
GT_DECOMP(0x08A32B74u, gt::game::st_08A31244::func_08A32B74, gt::ReturnKind::Word);
GT_DECOMP(0x08A32F9Cu, gt::game::st_08A31244::func_08A32F9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A33604u, gt::game::st_08A31244::func_08A33604, gt::ReturnKind::Void);
GT_DECOMP(0x08A33644u, gt::game::st_08A31244::func_08A33644, gt::ReturnKind::Word);
GT_DECOMP(0x08A340DCu, gt::game::st_08A31244::func_08A340DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A34280u, gt::game::st_08A31244::func_08A34280, gt::ReturnKind::Word);
GT_DECOMP(0x08A342CCu, gt::game::st_08A31244::func_08A342CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A34B04u, gt::game::st_08A31244::func_08A34B04, gt::ReturnKind::Word);
GT_DECOMP(0x08A34B50u, gt::game::st_08A31244::func_08A34B50, gt::ReturnKind::Word);
GT_DECOMP(0x08A34DBCu, gt::game::st_08A31244::func_08A34DBC, gt::ReturnKind::Word);
GT_DECOMP(0x08A34F08u, gt::game::st_08A31244::func_08A34F08, gt::ReturnKind::Word);
