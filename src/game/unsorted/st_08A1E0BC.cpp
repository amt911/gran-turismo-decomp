// Structured rewrites of functions from 08A1E0BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1E0BC {

using namespace gt::game::structured;

// Builds an integer object into the holder `out` (a1) from the catalog found by `key` (a2): a0 is passed on to the
// composer, a3 is the object count and t0 the objects (two names, and with three an optional list of names).
void func_08A1E0BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const u32 objects = argument(ctx, 4);
    GuestFrame frame(ctx, 0x80u);
    put(rt, frame.at(0x40u), context);
    put(rt, frame.at(0x44u), out);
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
        const u32 name_list = word(rt, objects + 8u);
        if (count == 3 && name_list != 0u) {
            const u32 list = frame.at(0x8u);
            const s32 name_count = static_cast<s32>(call_virtual(rt, ctx, name_list, 0x7Cu, {name_list}));
            const u32 bytes = static_cast<u32>(name_count + 1) * 0x14u;
            records = call(rt, ctx, 0x08B6461Cu, {bytes});
            for (s32 i = 0; i < name_count; ++i) {
                const u32 item = word(rt, name_list);
                if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
                call_virtual(rt, ctx, item, 0x84u, {list, item, static_cast<u32>(i)});
                const u32 name = word(rt, list);
                if (name == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
                call_virtual(rt, ctx, name, 0xCu, {frame.at(0x18u), name});
                call(rt, ctx, 0x08A5B9ECu, {list});
                call(rt, ctx, 0x08B7C830u, {records + static_cast<u32>(i) * 0x14u, word(rt, frame.at(0x18u)), 0x14u});
                const u32 string = word(rt, frame.at(0x18u));
                if (string - 0xCu != 0x08D74FD0u) {
                    if (call(rt, ctx, 0x08B60804u, {string - 4u, 0xFFFFFFFFu}) <= 0) {
                        call(rt, ctx, 0x08B8542Cu, {string - 0xCu, frame.at(0x2u)});
                    }
                }
            }
            put8(rt, records + static_cast<u32>(name_count) * 0x14u, 0u);
        }
        composed = call(rt, ctx, 0x08A1D398u, {catalog, context, frame.at(0x1Cu), records});
        call(rt, ctx, 0x08B64654u, {records});
        const u32 second = word(rt, frame.at(0x14u));
        if (second - 0xCu != 0x08D74FD0u) {
            if (call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu}) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0x1u)});
            }
        }
        const u32 first = word(rt, frame.at(0x10u));
        if (first - 0xCu != 0x08D74FD0u) {
            if (call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu}) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(0x0u)});
            }
        }
    }
    const u32 result = frame.at(0x4u);
    call(rt, ctx, guest::new_integer_object, {result, composed});
    give(ctx, out);
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_08A1E0BC
} // namespace gt::game

GT_DECOMP(0x08A1E0BCu, gt::game::st_08A1E0BC::func_08A1E0BC, gt::ReturnKind::Word);
