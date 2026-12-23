// Structured rewrites of functions from 089C0360 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C0360 {

using namespace gt::game::structured;

namespace {

// Drops one use of a reference-counted string given by its text pointer (header 0xC bytes before it); the shared
// empty string at 0x08D74FD0 is never counted. v0 is left as the original leaves it.
static void release_string_070(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    const s32 before = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (before <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Accessor of a float member of the object that 0x089C2238 yields. mode (a2) > 0 sets the member from the value
// referenced by a3 (virtual +0x54); otherwise the member is boxed into a float object stored in the holder `out` (a0).
static void float_member_070(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 value_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(mode) > 0) {
        const u32 target_holder = frame.at(8u);
        call(rt, ctx, 0x089C2238u, {target_holder});
        const u32 target = word(rt, target_holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6164u});
        const u32 source = word(rt, value_ref);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6138u});
        const u32 getter = word(rt, word(rt, source) + 0x54u);
        give(ctx, getter);  // v0 at the call, for a getter that leaves it alone
        const float value = call_float(rt, ctx, getter, {source});
        put_float(rt, target + offset, value);
        call(rt, ctx, guest::holder_destroy, {target_holder});
    } else {
        const u32 source_holder = frame.at(0u);
        call(rt, ctx, 0x089C2238u, {source_holder});
        const u32 source = word(rt, source_holder);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6164u});
        const float value = float_at(rt, source + offset);
        const u32 boxed = frame.at(4u);
        call(rt, ctx, guest::new_float_object, {boxed}, {value});
        if (out != boxed) call(rt, ctx, guest::holder_reset, {out, word(rt, boxed)});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {source_holder});
    }
}

} // namespace

// Accessor of the float at +0x244 of the object that 0x089BEE4C yields. mode (a2) > 0 passes the value referenced by a3
// (virtual +0x54) to 0x089BF568; otherwise the member is boxed into a float object stored in the holder `out` (a0).
void func_089C0360(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 value_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(mode) > 0) {
        const u32 target_holder = frame.at(8u);
        call(rt, ctx, 0x089BEE4Cu, {target_holder});
        const u32 target = word(rt, target_holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
        const u32 source = word(rt, value_ref);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
        const u32 getter = word(rt, word(rt, source) + 0x54u);
        give(ctx, getter);  // v0 at the call, for a getter that leaves it alone
        const float value = call_float(rt, ctx, getter, {source});
        call(rt, ctx, 0x089BF568u, {target}, {value});
        call(rt, ctx, guest::holder_destroy, {target_holder});
    } else {
        const u32 source_holder = frame.at(0u);
        call(rt, ctx, 0x089BEE4Cu, {source_holder});
        const u32 source = word(rt, source_holder);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
        const float value = float_at(rt, source + 0x244u);
        const u32 boxed = frame.at(4u);
        call(rt, ctx, guest::new_float_object, {boxed}, {value});
        if (out != boxed) call(rt, ctx, guest::holder_reset, {out, word(rt, boxed)});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {source_holder});
    }
}

// Has the object referenced by a3 build a string (virtual +0xC), hands it to 0x08B855E0 for the member at +0x230 of the
// object that 0x089BEE4C yields, and releases the string.
void func_089C121C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 target_holder = frame.at(8u);
    const u32 text_slot = frame.at(4u);
    call(rt, ctx, 0x089BEE4Cu, {target_holder});
    const u32 target = word(rt, target_holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 source = word(rt, value_ref);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
    call_virtual(rt, ctx, source, 0xCu, {text_slot, source});
    call(rt, ctx, 0x08B855E0u, {target + 0x230u, text_slot});
    release_string_070(rt, ctx, word(rt, text_slot), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

// Compares two 4-float vectors (a0, a1); if any component differs, runs 0x089C1EAC (with the float argument) on each
// component pair.
void func_089C1F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = argument(ctx, 0);
    const u32 right = argument(ctx, 1);
    const float amount = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    bool differs = false;
    for (u32 offset = 0u; offset < 0x10u && !differs; offset += 4u) {
        differs = !(float_at(rt, left + offset) == float_at(rt, right + offset));
    }
    if (!differs) return;
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        call(rt, ctx, 0x089C1EACu, {left + offset, right + offset}, {amount});
    }
}

// Get / set of the float at +0x90: (out holder a0, mode a2, value reference a3).
void func_089C2AC8(Runtime &rt, AllegrexContext &ctx) {
    float_member_070(rt, ctx, 0x90u);
}

// Get / set of the float at +0x94: (out holder a0, mode a2, value reference a3).
void func_089C2BB0(Runtime &rt, AllegrexContext &ctx) {
    float_member_070(rt, ctx, 0x94u);
}

// Allocates a 0x2C-byte object, constructs it with 0x089C3684(object, a1, a2, f12, f13) and hands a pointer to it to
// 0x08965854 together with a0.
void func_089C3C04(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x089C3684u, {object, first, second}, {x, y});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08965854u, {owner, frame.at(0u)});
}

// Loads a data block (a1) into a new buffer and gives it to the object held by a0: if the signed bytes of its magic join
// to -0x8113B it is unpacked (size = minus the word at +4), otherwise a2 bytes are copied. Returns a0.
void func_089C4DE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1850u);
    u32 magic = 0u;
    for (u32 i = 0u; i < 4u; ++i) magic |= static_cast<u32>(s8_at(rt, data + i)) << (8u * i);
    const bool packed = magic + 0x0008113Bu == 0u;
    if (packed) size = 0u - unaligned_word(rt, data + 4u);
    const u32 buffer = call(rt, ctx, guest::malloc, {size});
    if (packed) {
        const u32 stream = frame.at(0u);
        call(rt, ctx, 0x08B26B74u, {stream, buffer, data, 1u});
        call(rt, ctx, 0x08B24DB4u, {stream});
    } else {
        call(rt, ctx, guest::memcpy, {buffer, data, size});
    }
    call(rt, ctx, 0x089E4C2Cu, {holder, 0u});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6340u});
    call_virtual(rt, ctx, object, 0x1Cu, {object, buffer, size, 1u});
    give(ctx, holder);
}

// Sets up `self` (a0): creates a 0x4D0-byte object stored in the holder at +0x38, then looks two entries up in a second
// object into the fields at +0x3C and +0x40.
void func_089C6370(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 source_holder = frame.at(0u);
    const u32 raw_slot = frame.at(4u);
    const u32 new_holder = frame.at(8u);
    const u32 table_holder = frame.at(0xCu);
    const u32 created = call(rt, ctx, 0x08A5BC20u, {0x4D0u, 4u});
    call(rt, ctx, 0x089C4180u, {created, self});
    put(rt, raw_slot, created);
    call(rt, ctx, 0x08977AE4u, {new_holder, raw_slot});
    if (self + 0x38u != new_holder) call(rt, ctx, guest::holder_reset, {self + 0x38u, word(rt, new_holder)});
    call(rt, ctx, guest::holder_destroy, {new_holder});

    call(rt, ctx, 0x08A9DD14u, {source_holder});
    const u32 source = word(rt, source_holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6398u});
    const u32 data = call(rt, ctx, 0x08A9BC30u, {source});
    call(rt, ctx, 0x08A7C0F0u, {table_holder, data});
    call(rt, ctx, guest::holder_destroy, {source_holder});

    u32 table = word(rt, table_holder);
    if (table == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6384u});
    call(rt, ctx, 0x08A7CBE4u, {table, 0x08CA63ACu, self + 0x3Cu});
    table = word(rt, table_holder);
    if (table == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6384u});
    call(rt, ctx, 0x08A7CBE4u, {table, 0x08CA63BCu, self + 0x40u});
    call(rt, ctx, guest::holder_destroy, {table_holder});
}

// Lookup of key (a1) in self (a0): the cached node at +0x2C if 0x08C00C10 moves off it, else a search of the container at
// +0x14. Returns the node's value (node + 0x14), or 0 when the search ends at the container's header.
void func_089C7128(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 cached = word(rt, self + 0x2Cu);
    give(ctx, cached);
    if (cached != 0u) {
        const u32 next = call(rt, ctx, 0x08C00C10u, {cached});
        if (next != word(rt, self + 0x2Cu) + 4u) {
            give(ctx, next + 0x14u);
            return;
        }
    }
    const u32 found = call(rt, ctx, 0x08C00B08u, {self + 0x14u, key});
    give(ctx, found != self + 0x18u ? found + 0x14u : 0u);
}

// When count (a2) > 0: has the object referenced by a3 build a string (virtual +0xC) and passes it to virtual +0x108 of
// the object that 0x089C5850 yields.
void func_089C7418(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 value_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 target_holder = frame.at(8u);
    const u32 text_slot = frame.at(4u);
    call(rt, ctx, 0x089C5850u, {target_holder});
    const u32 target = word(rt, target_holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA63A0u});
    const u32 table = word(rt, target);
    const u32 source = word(rt, value_ref);
    const u32 setter = word(rt, table + 0x108u);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6304u});
    call_virtual(rt, ctx, source, 0xCu, {text_slot, source});
    call(rt, ctx, setter, {target, text_slot});
    release_string_070(rt, ctx, word(rt, text_slot), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

// When count (a2) > 0: has the object referenced by a3 build a string (virtual +0xC), asks 0x089C677C of the object that
// 0x089C5850 yields about it, and stores the answer as an integer object in the holder `out` (a0).
void func_089C7508(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 value_ref = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 target_holder = frame.at(8u);
    const u32 text_slot = frame.at(4u);
    const u32 boxed = frame.at(0xCu);
    call(rt, ctx, 0x089C5850u, {target_holder});
    const u32 target = word(rt, target_holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA63A0u});
    const u32 source = word(rt, value_ref);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6304u});
    call_virtual(rt, ctx, source, 0xCu, {text_slot, source});
    const u32 number = call(rt, ctx, 0x089C677Cu, {target, text_slot});
    call(rt, ctx, guest::new_integer_object, {boxed, number});
    if (out != boxed) call(rt, ctx, guest::holder_reset, {out, word(rt, boxed)});
    call(rt, ctx, guest::holder_destroy, {boxed});
    release_string_070(rt, ctx, word(rt, text_slot), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

} // namespace st_089C0360
} // namespace gt::game

GT_DECOMP(0x089C0360u, gt::game::st_089C0360::func_089C0360, gt::ReturnKind::Word);
GT_DECOMP(0x089C121Cu, gt::game::st_089C0360::func_089C121C, gt::ReturnKind::Word);
GT_DECOMP(0x089C1F00u, gt::game::st_089C0360::func_089C1F00, gt::ReturnKind::Word);
GT_DECOMP(0x089C2AC8u, gt::game::st_089C0360::func_089C2AC8, gt::ReturnKind::Void);
GT_DECOMP(0x089C2BB0u, gt::game::st_089C0360::func_089C2BB0, gt::ReturnKind::Void);
GT_DECOMP(0x089C3C04u, gt::game::st_089C0360::func_089C3C04, gt::ReturnKind::Word);
GT_DECOMP(0x089C4DE0u, gt::game::st_089C0360::func_089C4DE0, gt::ReturnKind::Word);
GT_DECOMP(0x089C6370u, gt::game::st_089C0360::func_089C6370, gt::ReturnKind::Word);
GT_DECOMP(0x089C7128u, gt::game::st_089C0360::func_089C7128, gt::ReturnKind::Word);
GT_DECOMP(0x089C7418u, gt::game::st_089C0360::func_089C7418, gt::ReturnKind::Word);
GT_DECOMP(0x089C7508u, gt::game::st_089C0360::func_089C7508, gt::ReturnKind::Word);
