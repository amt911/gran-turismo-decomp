// Structured rewrites of functions from 08852AAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08852AAC {

using namespace gt::game::structured;

namespace {

// The script accessor of a byte or halfword field of the selected block: with a2 > 0 it stores the integer of the value
// object *a3 (virtual +0x3C), otherwise it puts a new integer object with the field into the holder a0.
static void field_accessor_710(Runtime &rt, AllegrexContext &ctx, u32 offset, bool halfword) {
    const u32 result = argument(ctx, 0);
    const u32 script = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 handle = frame.at(count > 0 ? 8u : 4u);
    call(rt, ctx, 0x088547C4u, {handle, script});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {text_08C9D3BC});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    if (count > 0) {
        const u32 block = call(rt, ctx, guest::selected_block_address, {container});
        const u32 subject = word(rt, value_holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {text_08C9D394});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        if (halfword) put16(rt, block + offset, value);
        else put8(rt, block + offset, value);
        return;
    }
    const u32 block = call(rt, ctx, 0x088A65E8u, {container});
    const u32 value = halfword ? u16_at(rt, block + offset) : u8_at(rt, block + offset);
    const u32 made_slot = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {made_slot, value});
    const u32 made = word(rt, made_slot);
    if (result != made_slot) {
        call(rt, ctx, guest::holder_reset, {result, made});
        call(rt, ctx, guest::holder_destroy, {made_slot});
    } else {
        call(rt, ctx, guest::holder_destroy, {made_slot, made});
    }
}

// Builds the attribute object for the name at name_text and asks `object` for it through the virtual function at +0x9C;
// the attribute's holder ends up in `out`. The other three addresses are stack slots for the temporaries.
static void fetch_attribute_710(Runtime &rt, AllegrexContext &ctx, u32 object, u32 name_text, u32 out, u32 name,
                                u32 node_slot, u32 reference) {
    const u32 lookup = word(rt, word(rt, object) + 0x9Cu);
    call(rt, ctx, 0x08A69B3Cu, {name, name_text});
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {node});
    put(rt, node, methods_of_hSymbol);
    call(rt, ctx, 0x08A6972Cu, {node + 0x14u, name});
    put(rt, node_slot, node);
    call(rt, ctx, 0x08A76AB4u, {reference, node_slot});
    call(rt, ctx, 0x08A69D68u, {name});
    call_pointer(rt, ctx, lookup, {out, object, reference});
    call(rt, ctx, guest::holder_destroy, {reference});
}

} // namespace

} // namespace st_08852AAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08852AAC;

// Calls 0x08854694 with (1, 0xFFFF).
GT_FUNCTION(0x088546E4u, mCarParameter_enlist_at_start, Word, (Game &game)) {
    return mCarParameter_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08854EB4 with the global word at 0x08CE2D20.
GT_FUNCTION(0x088554CCu, mCarParameter_fill_class, Word, (Game &game)) {
    return mCarParameter_register_members(game, g_mcarparameter_class);
}

// Puts into the holder value the text of the spec's power ("value unit", and with a true option in *a3 when a2 > 0 also the
// half value and the rpm unit). script_context is the script context.
GT_FUNCTION(0x088567F4u, MCarParameter_getPowerString, Void, (Game &game, u32 value, Ptr<Object_0881BF5C_2> script_context, s32 count, Ptr<Object_088567F4_3> option_holder)) {
    const u32 result = value;
    const Ptr<Object_0881BF5C_2> script = script_context;
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, handle, 8u);
    GT_LOCAL(u32, spec_slot, 0xCu);
    GT_LOCAL(u32, power_slot, 0x10u);
    GT_LOCAL(u32, half_slot, 0x14u);
    GT_LOCAL(u8, buffer, 0x18u);
    const Ptr<Object_08B48C30> unit_system = pointer_cast<Object_08B48C30>(&g_unit_system);

    mCarParameter_holder_from(game, &spec_slot, script);
    const Ptr<Object_0881B068> owner = spec_slot;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 record = func_08854678(game, owner);
    CarParameter_power(game, record, &power_slot, &half_slot);
    gt_core_holder_destroy(game, &spec_slot);
    float power = float_of(power_slot);

    bool detailed = false;
    if (count > 0) {
        const u32 option = option_holder->option;
        if (option == 0u) gt_core_null_object_check(game);
        detailed = call_virtual(game, option, 0x3Cu, {option}, {power}).v0 != 0u;
        power = float_of(power_slot);
    }

    const float shown = UnitSystem_get_power_for_display(game, unit_system, power);
    const u32 unit = UnitSystem_get_unit_of_power(game, unit_system);
    const u32 rounded = static_cast<u32>(gt::trunc_word(shown));
    if (!detailed) {
        gt_libc_snprintf(game, address_of(buffer), 0x80u, text_08C9E518, rounded, unit);
    } else {
        const u32 half = half_slot;
        const u32 rpm_unit = UnitSystem_get_unit_of_rpm(game, unit_system);
        gt_libc_snprintf(game, address_of(buffer), 0x80u, text_08C9E520, rounded, unit, half, rpm_unit);
    }

    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), &buffer, frame.at(1u));
    StringObject_make(game, &handle, &text);
    const u32 made = handle;
    if (result != address_of(handle)) {
        gt_core_holder_reset(game, result, made);
        gt_core_holder_destroy(game, &handle);
    } else {
        gt_core_holder_destroy(game, &handle);
    }

    // Release of the std::string: the shared empty one is left alone, the last reference destroys the block.
    const u32 characters = text;
    const u32 block = characters - 0xCu;
    const u32 empty_block = &g_empty_string_sentinel;
    if (block != empty_block) {
        const s32 references = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (references <= 0) String_free_block(game, block);
    }
}

// Puts into the holder value a new bool object with what 0x08932598 says about the selected block; script_context is the script context.
GT_FUNCTION(0x088578B0u, MCarParameter_isCVT, Word, (Game &game, u32 value, Ptr<Object_0881BF5C_2> script_context)) {
    const u32 result = value;
    const Ptr<Object_0881BF5C_2> script = script_context;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made_slot, 0u);
    GT_LOCAL(u32, spec_slot, 4u);
    mCarParameter_holder_from(game, &spec_slot, script);
    const Ptr<Object_0881B068> owner = spec_slot;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    const Ptr<Object_08932598> block = CarParameter_selected_block_address(game, container);
    gt_core_holder_destroy(game, &spec_slot);
    const u32 flag = is_cvt(game, block);
    adhoc_new_bool_object(game, address_of(made_slot), flag);
    if (result != address_of(made_slot)) gt_core_holder_reset(game, result, made_slot);
    return gt_core_holder_destroy(game, &made_slot);
}

// Calls 0x08858708 with (1, 0xFFFF).
GT_FUNCTION(0x08858758u, mCarObject_enlist_at_start, Word, (Game &game)) {
    return mCarObject_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08858AC4 with the global word at 0x08CE2D3C.
GT_FUNCTION(0x08858BD4u, mCarObject_fill_class, Word, (Game &game)) {
    return mCarObject_register_members(game, g_mcarobject_class);
}

} // namespace gt::game
