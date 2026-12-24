// Structured rewrites of functions from 0881BF5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881BF5C {

using namespace gt::game::structured;

// Resolves the object in args[0] to a 64-bit car code (*code_out) and a value (*value_out), by the object's class.
// owner->+0 bounds the car index, selector < 2 gives value -1. Returns 1 or 2 by the source of the value, 0 for an unknown class.
void func_0881BF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const s32 selector = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    const u32 code_out = argument(ctx, 3);
    const u32 value_out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x2B0u);
    const auto checked_object = [&](u32 slot_address) {
        const u32 loaded = word(rt, slot_address);
        if (loaded == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        return loaded;
    };
    const auto is_a = [&](u32 object, u32 class_getter) {
        const u32 type = call(rt, ctx, class_getter);
        return call(rt, ctx, guest::isInstanceOf, {object, type}) != 0u;
    };

    u32 result = 0u;
    bool has_code = false;  // the code is stored and the value still follows the selector
    u32 object = checked_object(args);
    bool direct = is_a(object, 0x08A5D70Cu);
    if (!direct) {
        object = checked_object(args);
        direct = is_a(object, 0x08A82A5Cu);
    }
    if (direct) {
        object = checked_object(args);
        const u32 low = call_virtual(rt, ctx, object, 0x50u, {object});
        const u32 high = given_high(ctx);
        put(rt, code_out, low);
        put(rt, code_out + 4u, high);
        has_code = true;
    } else {
        object = checked_object(args);
        bool indexed = is_a(object, 0x08A85448u);
        if (!indexed) {
            object = checked_object(args);
            indexed = is_a(object, 0x08A5F374u);
        }
        if (indexed) {
            object = checked_object(args);
            const s32 index = signed_of(call_virtual(rt, ctx, object, 0x3Cu, {object}));
            if (index < 0 || index >= s32_at(rt, owner)) {
                put(rt, code_out, 0xFFFFFFFFu);
                put(rt, code_out + 4u, 0xFFFFFFFFu);
                result = 2u;
                put(rt, value_out, 0xFFFFFFFFu);
            } else {
                const u32 name = frame.at(4u);
                call(rt, ctx, 0x0893119Cu, {static_cast<u32>(index), name, 0x100u});
                const u64 code = call_wide(rt, ctx, 0x08930170u, {name});
                put(rt, code_out, static_cast<u32>(code));
                put(rt, code_out + 4u, static_cast<u32>(code >> 32));
                has_code = true;
            }
        } else {
            object = checked_object(args);
            if (is_a(object, 0x08854634u)) {
                const u32 holder = frame.at(0u);
                call(rt, ctx, 0x088547C4u, {holder, args});
                const u32 held = word(rt, holder);
                if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F58u});
                const u32 car = call(rt, ctx, 0x08854678u, {held});
                call(rt, ctx, guest::holder_destroy, {holder});
                const u64 code = call_wide(rt, ctx, guest::car_code, {car});
                put(rt, code_out, static_cast<u32>(code));
                result = 1u;
                put(rt, code_out + 4u, static_cast<u32>(code >> 32));
                const u32 color = call(rt, ctx, guest::color, {car});
                put(rt, value_out, color);
            }
        }
    }
    if (has_code) {
        if (selector < 2) {
            result = 1u;
            put(rt, value_out, 0xFFFFFFFFu);
        } else {
            const u32 second = checked_object(args + 4u);
            result = 2u;
            const u32 value = call_virtual(rt, ctx, second, 0x3Cu, {second});
            put(rt, value_out, value);
        }
    }

    const u32 database = frame.at(0x108u);
    call(rt, ctx, 0x0893600Cu, {database});
    const u32 low = word(rt, code_out);
    const u32 high = word(rt, code_out + 4u);
    if (call(rt, ctx, 0x08935B10u, {database, 0u, low, high}) == 0u) {
        put(rt, code_out, 0xFFFFFFFFu);
        put(rt, code_out + 4u, 0xFFFFFFFFu);
        put(rt, value_out, 0u);
    }
    call(rt, ctx, 0x08932448u, {database});
    give(ctx, result);
}

} // namespace st_0881BF5C
} // namespace gt::game

GT_DECOMP(0x0881BF5Cu, gt::game::st_0881BF5C::func_0881BF5C, gt::ReturnKind::Word);
