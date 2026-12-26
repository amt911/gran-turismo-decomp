// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08818F28_r201 {

using namespace gt::game::structured;

namespace {

// `object->vtable[slot / 4](object, second)` that also gives back $a1 as the method leaves it (v0 the method, v1 the table at the call).
static auto method_call_r201(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    give_pair(ctx, method, table);
    return call_full(rt, ctx, method, {object, second});
}

} // namespace

// Collects text and values from a record of seven virtual getters (record at a3) and passes them to 0x08818210 with the
// id of a name (a3's list, a2 the count: a2 < 7 returns at once, v0 untouched). Returns what 0x08818210 returns.
void func_08818F28(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    if (signed_of(count) < 7) {
        return;
    }

    // $a1 is handed from each callee to the next one; $a2 is 0 after the test of the count.
    u32 passed = call_full(rt, ctx, 0x08817FCCu, {frame.at(0x18u), argument(ctx, 1), 0u}).a1;
    const u32 name = word(rt, frame.at(0x18u));
    if (name == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D6Cu, passed}).a1;
    const GuestResult id = call_full(rt, ctx, 0x08817A54u, {name, passed});
    put(rt, frame.at(0x24u), id.v0);
    passed = call_full(rt, ctx, guest::holder_destroy, {frame.at(0x18u), id.a1}).a1;

    const u32 first = word(rt, record);
    if (first == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const GuestResult first_pair = method_call_r201(rt, ctx, first, 0x50u, passed);
    passed = first_pair.a1;

    const u32 second = word(rt, record + 0x4u);
    if (second == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const GuestResult second_value = method_call_r201(rt, ctx, second, 0x4Cu, passed);
    passed = second_value.a1;
    put(rt, frame.at(0x20u), second_value.v0);

    const u32 third = word(rt, record + 0x8u);
    if (third == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const GuestResult third_pair = method_call_r201(rt, ctx, third, 0x50u, passed);
    passed = third_pair.a1;

    const u32 text_holder = word(rt, record + 0xCu);
    if (text_holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u, passed});
    const u32 text_table = word(rt, text_holder);
    const u32 text_method = word(rt, text_table + 0xCu);
    give_pair(ctx, text_method, text_table);
    call(rt, ctx, text_method, {frame.at(0x14u), text_holder});
    const GuestResult text_result = call_full(rt, ctx, 0x08B20A54u, {0x08CE2A9Cu, word(rt, frame.at(0x14u)), 0u});
    passed = text_result.a1;
    const u32 text = word(rt, frame.at(0x14u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const GuestResult left = call_full(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        passed = left.a1;
        if (signed_of(left.v0) <= 0) passed = call_full(rt, ctx, 0x08B8542Cu, {header, frame.at(0x10u)}).a1;
    }

    const u32 fourth = word(rt, record + 0x10u);
    if (fourth == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const GuestResult fourth_value = method_call_r201(rt, ctx, fourth, 0x44u, passed);
    passed = fourth_value.a1;

    const u32 fifth = word(rt, record + 0x14u);
    u32 fifth_value = 0u;
    if (fifth != 0u) {
        const GuestResult result = method_call_r201(rt, ctx, fifth, 0x44u, passed);
        fifth_value = result.v0;
        passed = result.a1;
    }

    const u32 sixth = word(rt, record + 0x18u);
    if (sixth == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const u32 sixth_value = method_call_r201(rt, ctx, sixth, 0x3Cu, passed).v0;

    const u32 name_id = word(rt, frame.at(0x24u));
    const u32 id_value = word(rt, name_id);
    const u32 flags = word(rt, frame.at(0x20u)) & 0xFFu;
    put(rt, frame.at(0x0u), text_result.v0);
    put(rt, frame.at(0x4u), fourth_value.v0);
    put(rt, frame.at(0x8u), fifth_value);
    put(rt, frame.at(0xCu), sixth_value);
    call(rt, ctx, 0x08818210u, {name_id, id_value, first_pair.v0, first_pair.v1, flags, argument(ctx, 5), third_pair.v0, third_pair.v1});
}

} // namespace st_08818F28_r201
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08818F28_r201;

// Calls virtual slot 2 (+8) of `self`, then tail-calls virtual slot 5 (+0x14) of the same object; v0 is left as the table.
GT_FUNCTION(0x08B10598u, func_08B10598, Void, (Game &game, u32 self)) {
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        call_virtual(game, self, 8u, {self});
        const u32 table = word(game, self);
        target = word(game, table + 0x14u);
    }
    call_address(game, target, {self});
}

} // namespace gt::game

GT_DECOMP(0x08818F28u, gt::game::st_08818F28_r201::func_08818F28, gt::ReturnKind::Word);
