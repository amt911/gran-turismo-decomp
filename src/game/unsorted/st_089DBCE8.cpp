// Structured rewrites of functions from 089DBCE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DBCE8 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_352(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Checks that `object` is not null (0x08CA752C is the class name) and then runs its virtual +0x50 with the table in v1.
static void call_checked_352(Runtime &rt, AllegrexContext &ctx, u32 object, std::initializer_list<u32> arguments) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA752Cu});
    const u32 table = word(rt, object);
    call_pointer(rt, ctx, word(rt, table + 0x50u), arguments);
}

} // namespace

// Destructor of the object at a0: resets its two vtables, releases the string at +0x134, destroys the three member arrays
// at +0x128, +0x110 and +0xF8 and finishes with 0x0896BC0C. Returns the last callee's v0.
void func_089DBCE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CBC738u);
    put(rt, self + 0x38u, 0x08CBC970u);
    call(rt, ctx, guest::holder_destroy, {self + 0x13Cu});
    call(rt, ctx, guest::holder_destroy, {self + 0x138u});
    release_string_352(rt, ctx, word(rt, self + 0x134u), frame.at(3u));
    for (u32 cursor = self + 0x128u; cursor != self + 0x11Cu; cursor -= 0xCu) {
        call(rt, ctx, 0x08C06684u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(2u)});
        const u32 block = word(rt, cursor);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    }
    for (u32 cursor = self + 0x110u; cursor != self + 0x104u; cursor -= 0xCu) {
        call(rt, ctx, 0x08BF0BF0u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(1u)});
        const u32 block = word(rt, cursor);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    }
    for (u32 cursor = self + 0xF8u; cursor != self + 0xECu; cursor -= 0xCu) {
        call(rt, ctx, 0x08BF0BF0u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(0u)});
        const u32 block = word(rt, cursor);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    }
    call(rt, ctx, 0x0896BC0Cu, {self});
}

// Sets the object (a1) up from the settings (a0), the source (a2, width/height at +0x18/+0x1C) and an extra argument (a3):
// computes the rectangle in the frame, calls the virtual +0x110, copies flags, positions and the source pointer, then
// runs 0x089A932C, 0x089A8C24 and the virtual +0x114. Returns the last callee's v0.
void func_089E02C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 settings = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const float width = float_at(rt, source + 0x18u);
    const float height = float_at(rt, source + 0x1Cu);
    call(rt, ctx, 0x089A8B68u, {object});
    const float first = call_float(rt, ctx, 0x089A8B80u, {object});
    const float left = psp_mul(width, float_at(rt, settings + 0x1E8u));
    const float bottom = psp_mul(height, float_at(rt, settings + 0x1FCu));
    const float right = psp_mul(width, float_at(rt, settings + 0x1F8u));
    const float top = psp_mul(height, float_at(rt, settings + 0x1ECu));
    const u32 table = word(rt, object);
    put_float(rt, frame.at(0x10u), left);
    put_float(rt, frame.at(0x1Cu), bottom);
    put_float(rt, frame.at(0xCu), first);
    put_float(rt, frame.at(8u), first);
    put_float(rt, frame.at(0x14u), top);
    put_float(rt, frame.at(0x18u), right);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call_pointer(rt, ctx, word(rt, table + 0x110u), {object, extra, table});
    put8(rt, object + 0x118u, 1u);
    const u32 flags = word(rt, settings + 0x1B0u);
    put8(rt, object + 0x150u, bit_field(flags, 7u, 1u));
    put8(rt, object + 0x151u, bit_field(flags, 8u, 1u));
    put8(rt, object + 0x152u, bit_field(flags, 9u, 1u));
    call(rt, ctx, 0x089641C4u, {object + 0x160u, settings + 0x1C0u});
    put(rt, object + 0x170u, word(rt, settings + 0x1E0u));
    put(rt, object + 0x11Cu, source);
    put(rt, object + 0x174u, word(rt, settings + 0x1E4u));
    call(rt, ctx, 0x089A932Cu, {object, frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x089A8C24u, {object});
    call_virtual(rt, ctx, object, 0x114u, {object});
}

// When a2 > 0: 0x089E1104 fills the frame slot from a1, the object at word(a3) gets its virtual +0x54 run (result f0), then
// 0x089E0550 runs on the object in the slot with (3, 0 and f0) and (2, 1.0 and f0); 0x08A5B9EC releases the slot.
void func_089E126C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(0u);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    call(rt, ctx, 0x089E1104u, {slot});
    const u32 object = word(rt, out);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7770u});
    const float first = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    const u32 node = word(rt, slot);
    put_float(rt, frame.at(0xCu), 1.0f);
    put_float(rt, frame.at(0x10u), first);
    put(rt, frame.at(4u), 0u);
    put_float(rt, frame.at(8u), first);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CA77A4u});
    call(rt, ctx, 0x089E0550u, {node, 3u, frame.at(4u)});
    const u32 second = word(rt, slot);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA77A4u});
    call(rt, ctx, 0x089E0550u, {second, 2u, frame.at(0xCu)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Builds the name 0x08C8D41C with bit 9 of the record's word +0x1B0 into a frame string, hands it to 0x08B85EB8(object,
// value, frame) and returns the object.
void func_089E1674(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(4u);
    call(rt, ctx, 0x08B20920u, {scratch, 0x08C8D41Cu});
    const u32 value = call(rt, ctx, 0x08B20968u, {scratch, bit_field(word(rt, record + 0x1B0u), 9u, 1u)});
    call(rt, ctx, 0x08B85EB8u, {self, value, frame.at(0u)});
    give(ctx, self);
}

// Builds the name 0x08C8D42C with bit 8 of the record's word +0x1B0 into a frame string, hands it to 0x08B85EB8(object,
// value, frame) and returns the object.
void func_089E16E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(4u);
    call(rt, ctx, 0x08B20920u, {scratch, 0x08C8D42Cu});
    const u32 value = call(rt, ctx, 0x08B20968u, {scratch, bit_field(word(rt, record + 0x1B0u), 8u, 1u)});
    call(rt, ctx, 0x08B85EB8u, {self, value, frame.at(0u)});
    give(ctx, self);
}

// Builds the name 0x08C8D42C with bit 7 of the record's word +0x1B0 into a frame string, hands it to 0x08B85EB8(object,
// value, frame) and returns the object.
void func_089E174C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(4u);
    call(rt, ctx, 0x08B20920u, {scratch, 0x08C8D42Cu});
    const u32 value = call(rt, ctx, 0x08B20968u, {scratch, bit_field(word(rt, record + 0x1B0u), 7u, 1u)});
    call(rt, ctx, 0x08B85EB8u, {self, value, frame.at(0u)});
    give(ctx, self);
}

// With a positive count (a2): the source at word(a3) (virtual +0xC) formats a string into the frame, 0x089E1104 builds a
// value from a1 into the frame, 0x089E1C08(value, text, word(text - 0xC)) uses them, the value is destroyed and the
// string released. Returns the last callee's v0.
void func_089E2788(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 1);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7770u});
    call_virtual(rt, ctx, source, 0xCu, {frame.at(8u), source});
    call(rt, ctx, 0x089E1104u, {frame.at(4u), destination});
    const u32 made = word(rt, frame.at(4u));
    if (made == 0u) call(rt, ctx, guest::null_object_check, {0x08CA77A4u});
    const u32 text = word(rt, frame.at(8u));
    call(rt, ctx, 0x089E1C08u, {made, text, word(rt, text - 0xCu)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    release_string_352(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
}

// Formats into the frame through the virtual +8 of the object (a1) with the descriptor at frame +0xC, 0x089ECF44 builds
// a string from the result into frame +4, 0x08B855E0 stores it at a0 + 0x1AC and the three temporaries are released.
void func_089E3AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0) + 0x1ACu;
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    const u32 empty_header = 0x08D74FD0u + 0xCu;
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), empty_header);
    put(rt, frame.at(8u), empty_header);
    put(rt, frame.at(0xCu), 0x08CCD9D8u);
    put(rt, frame.at(0x18u), second);
    const u32 table = word(rt, object);
    call_pointer(rt, ctx, word(rt, table + 8u), {object, frame.at(0xCu), table});
    put(rt, frame.at(0xCu), 0x08CCD990u);
    release_string_352(rt, ctx, word(rt, frame.at(0x10u)), frame.at(2u));
    call(rt, ctx, 0x089ECF44u, {first, object, second});
    call(rt, ctx, 0x08B855E0u, {target, first});
    release_string_352(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
    const u32 last = word(rt, frame.at(8u));
    give(ctx, last);
    release_string_352(rt, ctx, last, frame.at(0u));
}

// The same as 0x089E3AC0 with the object's +0x1A8 as the target of the formatted text.
void func_089E3C0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0) + 0x1A8u;
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    const u32 empty_header = 0x08D74FD0u + 0xCu;
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), empty_header);
    put(rt, frame.at(8u), empty_header);
    put(rt, frame.at(0xCu), 0x08CCD9D8u);
    put(rt, frame.at(0x18u), second);
    const u32 table = word(rt, object);
    call_pointer(rt, ctx, word(rt, table + 8u), {object, frame.at(0xCu), table});
    put(rt, frame.at(0xCu), 0x08CCD990u);
    release_string_352(rt, ctx, word(rt, frame.at(0x10u)), frame.at(2u));
    call(rt, ctx, 0x089ECF44u, {first, object, second});
    call(rt, ctx, 0x08B855E0u, {target, first});
    release_string_352(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
    const u32 last = word(rt, frame.at(8u));
    give(ctx, last);
    release_string_352(rt, ctx, last, frame.at(0u));
}

// Locks the heap, and for an index (a1) >= 0 below the object's count returns the record 0x089E5A1C(self, index)'s signed
// halfword at +0x20 (else 0), then unlocks and returns it.
void func_089E716C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {0x08CF575Cu});
    s32 result = 0;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(call(rt, ctx, 0x089E6B00u, {self}))) {
        const u32 record = call(rt, ctx, 0x089E5A1Cu, {self, index});
        result = s16_at(rt, record + 0x20u);
    }
    call(rt, ctx, guest::heap_unlock, {0x08CF575Cu});
    give(ctx, static_cast<u32>(result));
}

} // namespace st_089DBCE8
} // namespace gt::game

GT_DECOMP(0x089DBCE8u, gt::game::st_089DBCE8::func_089DBCE8, gt::ReturnKind::Word);
GT_DECOMP(0x089E02C4u, gt::game::st_089DBCE8::func_089E02C4, gt::ReturnKind::Word);
GT_DECOMP(0x089E126Cu, gt::game::st_089DBCE8::func_089E126C, gt::ReturnKind::Word);
GT_DECOMP(0x089E1674u, gt::game::st_089DBCE8::func_089E1674, gt::ReturnKind::Word);
GT_DECOMP(0x089E16E0u, gt::game::st_089DBCE8::func_089E16E0, gt::ReturnKind::Word);
GT_DECOMP(0x089E174Cu, gt::game::st_089DBCE8::func_089E174C, gt::ReturnKind::Word);
GT_DECOMP(0x089E2788u, gt::game::st_089DBCE8::func_089E2788, gt::ReturnKind::Word);
GT_DECOMP(0x089E3AC0u, gt::game::st_089DBCE8::func_089E3AC0, gt::ReturnKind::Word);
GT_DECOMP(0x089E3C0Cu, gt::game::st_089DBCE8::func_089E3C0C, gt::ReturnKind::Word);
GT_DECOMP(0x089E716Cu, gt::game::st_089DBCE8::func_089E716C, gt::ReturnKind::Word);
