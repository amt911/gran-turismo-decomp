// Structured rewrites of functions from 089E02C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E02C4 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `text` (header 12 bytes before); the shared empty string stays.
static void release_text_r2133(gt::game::structured::Runtime &rt, gt::game::structured::AllegrexContext &ctx,
                               gt::game::structured::u32 text, gt::game::structured::u32 scratch) {
    using namespace gt::game::structured;
    const u32 header = text - 12u;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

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
    const float first = call_float(rt, ctx, 0x089A8B68u, {object});
    const float second = call_float(rt, ctx, 0x089A8B80u, {object});
    const float left = psp_mul(width, float_at(rt, settings + 0x1E8u));
    const float bottom = psp_mul(height, float_at(rt, settings + 0x1FCu));
    const float right = psp_mul(width, float_at(rt, settings + 0x1F8u));
    const float top = psp_mul(height, float_at(rt, settings + 0x1ECu));
    const u32 table = word(rt, object);
    put_float(rt, frame.at(0x10u), left);
    put_float(rt, frame.at(0x1Cu), bottom);
    put_float(rt, frame.at(0xCu), second);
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

// Initialises a session object from a parameter block and runs it to completion. Writes to *result 0 or the session's
// answer at +0x84; returns 0, the error of 0x08A1CB1C, or 14 when `check` is set and the answer is not accepted.
void func_08A1CECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 parameters = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    const u32 result = argument(ctx, 4);
    const u32 check = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 session = object + 8u;
    const u32 first_text = word(rt, parameters);
    const u32 second_text = word(rt, parameters + 4u);
    const u32 third_text = word(rt, parameters + 8u);
    const u32 field_10 = word(rt, parameters + 0x10u);
    const u32 field_0C = word(rt, parameters + 0xCu);
    put(rt, frame.at(0u), result);
    put(rt, frame.at(4u), check);
    call(rt, ctx, 0x08A1CDBCu, {session, owner, parameters, option, result, check});
    put(rt, session + 0x30u, owner);
    call(rt, ctx, 0x08B7C830u, {object + 0x44u, first_text, 0xDu});
    call(rt, ctx, 0x08B7C830u, {object + 0x54u, second_text, 0x14u});
    put(rt, session + 0x60u, option);
    call(rt, ctx, 0x08B7C830u, {object + 0x6Cu, third_text, 0xDu});

    const u32 source = 0x08C8E450u, key = object + 0x5E4u;
    const u32 key_0 = word(rt, source);
    const u32 key_1 = word(rt, source + 4u);
    const u32 key_2 = word(rt, source + 8u);
    const u32 key_3 = word(rt, source + 0xCu);
    put_unaligned(rt, key, key_0);
    put_unaligned(rt, key + 4u, key_1);
    put_unaligned(rt, key + 8u, key_2);
    put(rt, session + 0x74u, field_0C);
    put(rt, session + 0x78u, field_10);
    put(rt, session + 0x5ECu, 0u);
    put_unaligned(rt, key + 0xCu, key_3);
    give(ctx, key);
    call(rt, ctx, 0x08ACB5B4u, {object, session, key_0, key_1, key_3, key_2});

    while (call(rt, ctx, 0x08ACB1BCu, {object}) != 0u) {
    }
    const u32 error = call(rt, ctx, 0x08A1CB1Cu, {object});
    // The result pointer and the check flag come back from the frame, where they were stored before the calls.
    if (error != 0u) {
        put(rt, word(rt, frame.at(0u)), 0u);
        give(ctx, error);
        return;
    }
    const bool checked = word(rt, frame.at(4u)) != 0u;
    const u32 answer = word(rt, session + 0x7Cu);
    if (checked && answer != 0x7530u && (word(rt, session + 0x34u) & 3u) != 1u) {
        put(rt, word(rt, frame.at(0u)), 0u);
        give(ctx, 0xEu);
        return;
    }
    put(rt, word(rt, frame.at(0u)), answer);
    give(ctx, 0u);
}

// Composes a value from the field objects of `source` (a0 context, a1 output holder, a2 lookup key, a3 field count,
// t0 array of objects) and stores it in the holder; with fewer than nine fields it stores the integer 13.
void func_08A1D910(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 fields = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    GuestFrame frame(ctx, 0xC0u);
    put(rt, frame.at(0x8Cu), out);
    put(rt, frame.at(0x88u), context);
    if (signed_of(fields) < 9) {
        const u32 fallback = frame.at(0x8u);
        call(rt, ctx, 0x08A85B1Cu, {fallback, 13u});
        const u32 holder = word(rt, frame.at(0x8Cu));
        if (holder != fallback) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, fallback)});
        call(rt, ctx, 0x08A5B9ECu, {fallback});
        return;
    }

    const u32 lookup = frame.at(0x14u);
    call(rt, ctx, 0x08A1D50Cu, {lookup, key});
    const u32 entry = word(rt, lookup);
    if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA370u});
    const u32 catalog = call(rt, ctx, 0x08A1CB14u, {entry});
    put(rt, frame.at(0x84u), catalog);
    call(rt, ctx, 0x08A5B9ECu, {lookup});

    // One string from each of the first six objects.
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 object = word(rt, source + i * 4u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0x18u + i * 4u), object});
    }
    const u32 title_holder = frame.at(0x30u);
    call(rt, ctx, 0x08A85940u, {title_holder, source + 0x18u});

    const u32 title = word(rt, title_holder);
    for (u32 i = 0u; i < 6u; ++i) put(rt, frame.at(0x58u + i * 4u), word(rt, frame.at(0x18u + i * 4u)));
    if (title == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA410u});
    put(rt, frame.at(0x70u), call(rt, ctx, 0x08A855E8u, {title}));

    // The value (virtual +0xDC) and the unit (virtual +0xD8) of the field object at `offset`, stored as a pair.
    const auto read_field = [&](u32 offset, u32 destination) {
        u32 object = word(rt, source + offset);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
        const u32 value = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
        put(rt, destination, value);
        object = word(rt, source + offset);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
        const u32 unit = call_virtual(rt, ctx, object, 0xD8u, {object});
        put(rt, destination + 4u, unit);
    };
    read_field(0x1Cu, frame.at(0x74u));

    if (word(rt, source + 0x20u) != 0u) {
        const u32 holder = word(rt, source + 0x20u);
        const s32 count = signed_of(call_virtual(rt, ctx, holder, 0x7Cu, {holder}));
        const u32 buffer = call(rt, ctx, 0x08B6461Cu, {(static_cast<u32>(count) + 1u) * 20u});
        put(rt, frame.at(0x80u), buffer);
        if (count > 0) {
            u32 cursor = word(rt, frame.at(0x80u));
            const u32 scratch = frame.at(0x10u);
            for (s32 index = 0; index != count; ++index) {
                const u32 field = word(rt, source + 0x20u);
                if (field == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
                call_virtual(rt, ctx, field, 0x84u, {scratch, field, static_cast<u32>(index)});
                const u32 entry = word(rt, scratch);
                if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
                call_virtual(rt, ctx, entry, 0xCu, {frame.at(0x34u), entry});
                call(rt, ctx, 0x08A5B9ECu, {scratch});
                call(rt, ctx, 0x08B7C830u, {cursor, word(rt, frame.at(0x34u)), 0x14u});
                const u32 text = word(rt, frame.at(0x34u));
                cursor += 0x14u;
                give(ctx, 0x08D74FD0u);
                release_text_r2133(rt, ctx, text, frame.at(6u));
            }
        }
        put8(rt, word(rt, frame.at(0x80u)) + static_cast<u32>(count) * 20u, 0u);
    } else {
        put(rt, frame.at(0x80u), 0u);
    }

    for (u32 offset = 0x38u; offset < 0x58u; offset += 4u) put(rt, frame.at(offset), 0u);
    // Extra fields are filled from the highest one present down to field ten.
    const s32 total = signed_of(fields);
    if (total >= 13) read_field(0x30u, frame.at(0x50u));
    if (total >= 12) read_field(0x2Cu, frame.at(0x48u));
    if (total >= 11) read_field(0x28u, frame.at(0x40u));
    if (total >= 10) read_field(0x24u, frame.at(0x38u));

    const u32 composed = call(rt, ctx, 0x08A1D07Cu, {word(rt, frame.at(0x84u)), word(rt, frame.at(0x88u)),
                                                    frame.at(0x58u), frame.at(0x38u), word(rt, frame.at(0x80u))});
    call(rt, ctx, 0x08B64654u, {word(rt, frame.at(0x80u))});
    const u32 result = frame.at(0xCu);
    call(rt, ctx, 0x08A85B1Cu, {result, composed});
    if (word(rt, frame.at(0x8Cu)) != result) call(rt, ctx, 0x08A5BAD8u, {word(rt, frame.at(0x8Cu)), word(rt, result)});
    call(rt, ctx, 0x08A5B9ECu, {result});
    call(rt, ctx, 0x08A5B9ECu, {title_holder});

    // Drop the six name strings, last first.
    release_text_r2133(rt, ctx, word(rt, frame.at(0x2Cu)), frame.at(5u));
    give(ctx, 0x08D74FD0u);
    release_text_r2133(rt, ctx, word(rt, frame.at(0x28u)), frame.at(4u));
    release_text_r2133(rt, ctx, word(rt, frame.at(0x24u)), frame.at(3u));
    give(ctx, 0x08D74FD0u);
    release_text_r2133(rt, ctx, word(rt, frame.at(0x20u)), frame.at(2u));
    release_text_r2133(rt, ctx, word(rt, frame.at(0x1Cu)), frame.at(1u));
    give(ctx, 0x08D74FD0u);
    release_text_r2133(rt, ctx, word(rt, frame.at(0x18u)), frame.at(0u));
}

} // namespace st_089E02C4
} // namespace gt::game

GT_DECOMP(0x089E02C4u, gt::game::st_089E02C4::func_089E02C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A1CECCu, gt::game::st_089E02C4::func_08A1CECC, gt::ReturnKind::Word);
GT_DECOMP(0x08A1D910u, gt::game::st_089E02C4::func_08A1D910, gt::ReturnKind::Void);
