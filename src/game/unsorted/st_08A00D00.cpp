// Structured rewrites of functions from 08A00D00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A00D00 {

using namespace gt::game::structured;

// (a0, argc, args): when argc > 0 and args[0] is an instance of 0x08A80ED0, builds two member records from args, sets
// their holders (a1 = record 0x08A6BA34) and releases both held objects; the records are destroyed in order.
void func_08A1F174(Runtime &rt, AllegrexContext &ctx) {
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(0u), first_holder = frame.at(4u), second_holder = frame.at(8u);
    if (argc <= 0) return;
    const u32 value = word(rt, args);
    if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
    const u32 type = call(rt, ctx, 0x08A80ED0u);
    if (call(rt, ctx, 0x08A76F20u, {value, type}) == 0u) return;
    call(rt, ctx, 0x08A6BA34u, {record, args});
    if (call(rt, ctx, 0x08A6BE64u, {record, 0x08CAA624u}) == 0u) {
        call(rt, ctx, 0x08A5B9ECu, {record});
        return;
    }
    if (call(rt, ctx, 0x08A6BE64u, {record, 0x08CAA62Cu}) != 0u) {
        call(rt, ctx, 0x08A76AACu, {first_holder, 0x08CF6ED8u});
        const u32 first_source = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAA62Cu});
        if (first_holder != first_source) call(rt, ctx, 0x08A5BAD8u, {first_holder, word(rt, first_source)});
        const u32 first = word(rt, first_holder);
        if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
        const u32 first_result = call_virtual(rt, ctx, first, 0xDCu, {first, 0u});
        if (first_result != 0u) call(rt, ctx, 0x08B59ADCu, {first_result});
        call(rt, ctx, 0x08A76AACu, {second_holder, 0x08CF6ED8u});
        const u32 second_source = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAA624u});
        if (second_holder != second_source) call(rt, ctx, 0x08A5BAD8u, {second_holder, word(rt, second_source)});
        const u32 second = word(rt, second_holder);
        if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
        const u32 second_result = call_virtual(rt, ctx, second, 0xDCu, {second, 0u});
        if (second_result != 0u) {
            call(rt, ctx, 0x08AF75A0u, {second_result});
            call(rt, ctx, 0x08B35254u, {second_result});
        }
        call(rt, ctx, 0x08A5B9ECu, {second_holder});
        call(rt, ctx, 0x08A5B9ECu, {first_holder});
    }
    call(rt, ctx, 0x08A5B9ECu, {record});
}

} // namespace st_08A00D00
} // namespace gt::game

GT_DECOMP(0x08A1F174u, gt::game::st_08A00D00::func_08A1F174, gt::ReturnKind::Word);
