// Structured rewrites of functions from 08A1D910 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1D910 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text` (its header is 0xC bytes before it); the shared empty string is
// never counted. v0 is the empty string's header address when nothing was called.
static void release_text_r491(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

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
    if (signed_of(fields) < 9) {
        const u32 fallback = frame.at(0x8u);
        call(rt, ctx, guest::new_integer_object, {fallback, 13u});
        const u32 made = word(rt, fallback);
        if (out != fallback) call(rt, ctx, guest::holder_reset, {out, made});
        call(rt, ctx, guest::holder_destroy, {fallback});
        return;
    }

    put(rt, frame.at(0x88u), context);
    const u32 lookup = frame.at(0x14u);
    call(rt, ctx, 0x08A1D50Cu, {lookup, key});
    const u32 entry = word(rt, lookup);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA370u});
    const u32 catalog = call(rt, ctx, 0x08A1CB14u, {entry});
    put(rt, frame.at(0x84u), catalog);
    call(rt, ctx, guest::holder_destroy, {lookup});

    // One string from each of the first six objects.
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 object = word(rt, source + i * 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0x18u + i * 4u), object});
    }
    const u32 title_holder = frame.at(0x30u);
    call(rt, ctx, 0x08A85940u, {title_holder, source + 0x18u});

    const u32 title = word(rt, title_holder);
    for (u32 i = 0u; i < 6u; ++i) put(rt, frame.at(0x58u + i * 4u), word(rt, frame.at(0x18u + i * 4u)));
    if (title == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA410u});
    put(rt, frame.at(0x70u), call(rt, ctx, 0x08A855E8u, {title}));

    // The value (virtual +0xDC) and the unit (virtual +0xD8) of the field object at `offset`, stored as a pair.
    const auto read_field = [&](u32 offset, u32 destination) {
        u32 object = word(rt, source + offset);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
        const u32 value = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
        put(rt, destination, value);
        object = word(rt, source + offset);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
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
                if (field == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
                call_virtual(rt, ctx, field, 0x84u, {scratch, field, static_cast<u32>(index)});
                const u32 entry = word(rt, scratch);
                if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
                call_virtual(rt, ctx, entry, 0xCu, {frame.at(0x34u), entry});
                call(rt, ctx, guest::holder_destroy, {scratch});
                call(rt, ctx, 0x08B7C830u, {cursor, word(rt, frame.at(0x34u)), 0x14u});
                const u32 text = word(rt, frame.at(0x34u));
                cursor += 0x14u;
                release_text_r491(rt, ctx, text, frame.at(6u));
            }
        }
        put8(rt, word(rt, frame.at(0x80u)) + static_cast<u32>(count) * 20u, 0u);
    } else {
        put(rt, frame.at(0x80u), 0u);
    }

    for (u32 offset = 0x38u; offset < 0x58u; offset += 4u) put(rt, frame.at(offset), 0u);
    // Extra fields are filled from the highest one present down to field ten.
    switch (fields) {
    case 10u: read_field(0x24u, frame.at(0x38u)); break;
    case 11u: read_field(0x28u, frame.at(0x40u)); break;
    case 12u: read_field(0x2Cu, frame.at(0x48u)); break;
    case 13u: read_field(0x30u, frame.at(0x50u)); break;
    case 14u:
    case 15u:
    case 16u:
    case 17u:
        read_field(0x30u, frame.at(0x50u));
        read_field(0x2Cu, frame.at(0x48u));
        read_field(0x28u, frame.at(0x40u));
        read_field(0x24u, frame.at(0x38u));
        break;
    default: break;
    }

    const u32 composed = call(rt, ctx, 0x08A1D07Cu, {word(rt, frame.at(0x84u)), word(rt, frame.at(0x88u)),
                                                    frame.at(0x58u), frame.at(0x38u), word(rt, frame.at(0x80u))});
    call(rt, ctx, 0x08B64654u, {word(rt, frame.at(0x80u))});
    const u32 result = frame.at(0xCu);
    call(rt, ctx, guest::new_integer_object, {result, composed});
    if (word(rt, frame.at(0x8Cu)) != result) call(rt, ctx, guest::holder_reset, {word(rt, frame.at(0x8Cu)), word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {title_holder});

    // Drop the six name strings, last first.
    release_text_r491(rt, ctx, word(rt, frame.at(0x2Cu)), frame.at(5u));
    release_text_r491(rt, ctx, word(rt, frame.at(0x28u)), frame.at(4u));
    release_text_r491(rt, ctx, word(rt, frame.at(0x24u)), frame.at(3u));
    release_text_r491(rt, ctx, word(rt, frame.at(0x20u)), frame.at(2u));
    release_text_r491(rt, ctx, word(rt, frame.at(0x1Cu)), frame.at(1u));
    release_text_r491(rt, ctx, word(rt, frame.at(0x18u)), frame.at(0u));
}

} // namespace st_08A1D910
} // namespace gt::game

GT_DECOMP(0x08A1D910u, gt::game::st_08A1D910::func_08A1D910, gt::ReturnKind::Void);
