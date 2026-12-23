// Structured rewrites of functions from 08A1D910 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1D910 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters pointer is at `slot`; the shared empty string is never counted.
static void release_string_580(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 allocator) {
    const u32 characters = word(rt, slot);
    const u32 representation = characters - 0xCu;
    if (representation == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {representation, allocator});
    }
}

// Copies the names of the list object held at `holder` into a new array of 20-byte records closed by a zero byte.
// `handle`, `string` and `allocator` are stack slots of the caller.
static u32 collect_names_580(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 handle, u32 string, u32 allocator) {
    const u32 list = word(rt, holder);
    const s32 names = signed_of(call_virtual(rt, ctx, list, 0x7Cu, {list}));
    const u32 records = call(rt, ctx, 0x08B6461Cu, {(static_cast<u32>(names) + 1u) * 20u});
    if (names > 0) {
        u32 record = records;
        s32 index = 0;
        do {
            const u32 owner = word(rt, holder);
            if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
            call_virtual(rt, ctx, owner, 0x84u, {handle, owner, static_cast<u32>(index)});
            ++index;
            const u32 item = word(rt, handle);
            if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
            call_virtual(rt, ctx, item, 0xCu, {string, item});
            call(rt, ctx, guest::holder_destroy, {handle});
            call(rt, ctx, 0x08B7C830u, {record, word(rt, string), 0x14u});
            record += 0x14u;
            release_string_580(rt, ctx, string, allocator);
        } while (index != names);
    }
    put8(rt, records + static_cast<u32>(names) * 20u, 0u);
    return records;
}

} // namespace

// Composes a value from the field objects of `source` (a0 context, a1 output holder, a2 lookup key, a3 field count,
// t0 array of objects) and stores it in the holder; with fewer than nine fields it stores the integer 13.
void func_08A1D910(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const s32 fields = signed_of(argument(ctx, 3));
    const u32 source = argument(ctx, 4);
    GuestFrame frame(ctx, 0xC0u);
    if (fields < 9) {
        const u32 fallback = frame.at(0x8u);
        call(rt, ctx, guest::new_integer_object, {fallback, 13u});
        if (out != fallback) call(rt, ctx, guest::holder_reset, {out, word(rt, fallback)});
        call(rt, ctx, guest::holder_destroy, {fallback});
        return;
    }

    const u32 lookup = frame.at(0x14u);
    call(rt, ctx, 0x08A1D50Cu, {lookup, key});
    const u32 entry = word(rt, lookup);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA370u});
    const u32 catalog = call(rt, ctx, 0x08A1CB14u, {entry});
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
        object = word(rt, source + offset);
        put(rt, destination, value);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
        const u32 unit = call_virtual(rt, ctx, object, 0xD8u, {object});
        put(rt, destination + 4u, unit);
    };
    read_field(0x1Cu, frame.at(0x74u));

    u32 records = 0u;
    if (word(rt, source + 0x20u) != 0u) {
        records = collect_names_580(rt, ctx, source + 0x20u, frame.at(0x10u), frame.at(0x34u), frame.at(0x6u));
    }
    put(rt, frame.at(0x80u), records);

    for (u32 offset = 0x38u; offset < 0x58u; offset += 4u) put(rt, frame.at(offset), 0u);
    if (fields >= 13) read_field(0x30u, frame.at(0x50u));
    if (fields >= 12) read_field(0x2Cu, frame.at(0x48u));
    if (fields >= 11) read_field(0x28u, frame.at(0x40u));
    if (fields >= 10) read_field(0x24u, frame.at(0x38u));

    const u32 composed = call(rt, ctx, 0x08A1D07Cu, {catalog, context, frame.at(0x58u), frame.at(0x38u), records});
    call(rt, ctx, 0x08B64654u, {records});
    const u32 result = frame.at(0xCu);
    call(rt, ctx, guest::new_integer_object, {result, composed});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {title_holder});

    // Drop the six name strings, last first.
    for (u32 i = 6u; i-- > 0u;) release_string_580(rt, ctx, frame.at(0x18u + i * 4u), frame.at(i));
}

// Builds an integer object into the holder `out` (a1) from the catalog found by `key` (a2): a0 is passed on to the
// composer, a3 is the object count and t0 the objects (two names, and with three an optional list of names).
void func_08A1E0BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const u32 objects = argument(ctx, 4);
    GuestFrame frame(ctx, 0x80u);
    const u32 lookup = frame.at(0xCu);
    call(rt, ctx, 0x08A1D50Cu, {lookup, key});
    const u32 entry = word(rt, lookup);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA370u});
    const u32 catalog = call(rt, ctx, 0x08A1CB14u, {entry});
    call(rt, ctx, guest::holder_destroy, {lookup});

    u32 composed;
    if (count < 2) {
        composed = call(rt, ctx, 0x08A1D398u, {catalog, context, 0u, 0u});
    } else {
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 object = word(rt, objects + i * 4u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
            call_virtual(rt, ctx, object, 0xCu, {frame.at(0x10u + i * 4u), object});
        }
        const u32 first_name = word(rt, frame.at(0x10u));
        const u32 second_name = word(rt, frame.at(0x14u));
        put(rt, frame.at(0x1Cu), first_name);
        put(rt, frame.at(0x20u), second_name);
        u32 records = 0u;
        if (count == 3 && word(rt, objects + 8u) != 0u) {
            records = collect_names_580(rt, ctx, objects + 8u, frame.at(0x8u), frame.at(0x18u), frame.at(0x2u));
        }
        composed = call(rt, ctx, 0x08A1D398u, {catalog, context, frame.at(0x1Cu), records});
        call(rt, ctx, 0x08B64654u, {records});
        release_string_580(rt, ctx, frame.at(0x14u), frame.at(0x1u));
        release_string_580(rt, ctx, frame.at(0x10u), frame.at(0x0u));
    }
    const u32 result = frame.at(0x4u);
    call(rt, ctx, guest::new_integer_object, {result, composed});
    give(ctx, out);
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_08A1D910
} // namespace gt::game

GT_DECOMP(0x08A1D910u, gt::game::st_08A1D910::func_08A1D910, gt::ReturnKind::Void);
GT_DECOMP(0x08A1E0BCu, gt::game::st_08A1D910::func_08A1E0BC, gt::ReturnKind::Word);
