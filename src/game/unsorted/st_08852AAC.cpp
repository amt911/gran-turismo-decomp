// Structured rewrites of functions from 08852AAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08852AAC {

using namespace gt::game::structured;

namespace {

// The script accessor of a byte or halfword field of the selected block: with a2 > 0 it stores the integer of the value
// object *a3 (virtual +0x3C), otherwise it puts a new integer object with the field into the holder a0.
static void field_accessor_710(Runtime &rt, AllegrexContext &ctx, u32 offset, bool halfword) {
    const u32 result = argument(ctx, 0), script = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 handle = frame.at(count > 0 ? 8u : 4u);
    call(rt, ctx, 0x088547C4u, {handle, script});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    if (count > 0) {
        const u32 block = call(rt, ctx, guest::selected_block_address, {container});
        const u32 subject = word(rt, value_holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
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
    put(rt, node, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {node + 0x14u, name});
    put(rt, node_slot, node);
    call(rt, ctx, 0x08A76AB4u, {reference, node_slot});
    call(rt, ctx, 0x08A69D68u, {name});
    call_pointer(rt, ctx, lookup, {out, object, reference});
    call(rt, ctx, guest::holder_destroy, {reference});
}

} // namespace

// Script accessor of the byte field +0x127 (a0 result holder, a1 script context, a2 > 0 to write, a3 value holder).
void func_08852AAC(Runtime &rt, AllegrexContext &ctx) {
    field_accessor_710(rt, ctx, 0x127u, false);
}

// Script accessor of the byte field +0x128 (a0 result holder, a1 script context, a2 > 0 to write, a3 value holder).
void func_08852BB0(Runtime &rt, AllegrexContext &ctx) {
    field_accessor_710(rt, ctx, 0x128u, false);
}

// Script accessor of the byte field +0x129 (a0 result holder, a1 script context, a2 > 0 to write, a3 value holder).
void func_08852CB4(Runtime &rt, AllegrexContext &ctx) {
    field_accessor_710(rt, ctx, 0x129u, false);
}

// Script accessor of the halfword field +0x108 (a0 result holder, a1 script context, a2 > 0 to write, a3 value holder).
void func_08852EBC(Runtime &rt, AllegrexContext &ctx) {
    field_accessor_710(rt, ctx, 0x108u, true);
}

// Script accessor of the halfword field +0x10A (a0 result holder, a1 script context, a2 > 0 to write, a3 value holder).
void func_08852FC0(Runtime &rt, AllegrexContext &ctx) {
    field_accessor_710(rt, ctx, 0x10Au, true);
}

// Calls 0x08854694 with (1, 0xFFFF).
void func_088546E4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08854694u, {1u, 0xFFFFu});
}

// Calls 0x08854EB4 with the global word at 0x08CE2D20.
void func_088554CC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08854EB4u, {word(rt, 0x08CE2D20u)});
}

// Puts into the holder a0 the text of the spec's power ("value unit", and with a true option in *a3 when a2 > 0 also the
// half value and the rpm unit). a1 is the script context.
void func_088567F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0), script = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 option_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0xD0u);
    const u32 text = frame.at(4u), handle = frame.at(8u), spec_slot = frame.at(0xCu);
    const u32 power_slot = frame.at(0x10u), half_slot = frame.at(0x14u), buffer = frame.at(0x18u);
    const u32 unit_system = 0x08D6950Cu;

    call(rt, ctx, 0x088547C4u, {spec_slot, script});
    const u32 owner = word(rt, spec_slot);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E188u});
    const u32 record = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::power, {record, power_slot, half_slot});
    call(rt, ctx, guest::holder_destroy, {spec_slot});
    float power = float_at(rt, power_slot);

    bool detailed = false;
    if (count > 0) {
        const u32 option = word(rt, option_holder);
        if (option == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E14Cu});
        detailed = call_virtual(rt, ctx, option, 0x3Cu, {option}, {power}) != 0u;
        power = float_at(rt, power_slot);
    }

    const float shown = call_float(rt, ctx, guest::get_power_for_display, {unit_system}, {power});
    const u32 unit = call(rt, ctx, guest::get_unit_of_power, {unit_system});
    const u32 rounded = static_cast<u32>(gt::trunc_word(shown));
    if (!detailed) {
        call(rt, ctx, guest::snprintf, {buffer, 0x80u, 0x08C9E518u, rounded, unit});
    } else {
        const u32 half = word(rt, half_slot);
        const u32 rpm_unit = call(rt, ctx, guest::get_unit_of_rpm, {unit_system});
        call(rt, ctx, guest::snprintf, {buffer, 0x80u, 0x08C9E520u, rounded, unit, half, rpm_unit});
    }

    call(rt, ctx, 0x08B85EB8u, {text, buffer, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {handle, text});
    const u32 made = word(rt, handle);
    if (result != handle) {
        call(rt, ctx, guest::holder_reset, {result, made});
        call(rt, ctx, guest::holder_destroy, {handle});
    } else {
        call(rt, ctx, guest::holder_destroy, {handle, made});
    }

    // Release of the std::string: the shared empty one is left alone, the last reference destroys the block.
    const u32 characters = word(rt, text);
    const u32 block = characters - 0xCu;
    const u32 empty_block = 0x08D74FD0u;
    give(ctx, empty_block);
    if (block != empty_block) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
    }
}

// Puts into the holder a0 a new bool object with what 0x08932598 says about the selected block; a1 is the script context.
void func_088578B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0), script = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 made_slot = frame.at(0u), spec_slot = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {spec_slot, script});
    const u32 owner = word(rt, spec_slot);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E188u});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    const u32 block = call(rt, ctx, guest::selected_block_address, {container});
    call(rt, ctx, guest::holder_destroy, {spec_slot});
    const u32 flag = call(rt, ctx, 0x08932598u, {block});
    call(rt, ctx, guest::new_bool_object, {made_slot, flag});
    if (result != made_slot) call(rt, ctx, guest::holder_reset, {result, word(rt, made_slot)});
    call(rt, ctx, guest::holder_destroy, {made_slot});
}

// Reads the attribute named at 0x08C9E55C of the object *a1; if its virtual +0x3C equals what 0x088A57F4 returns, the
// attribute named at 0x08C9E564 is passed (virtual +0xDC) to 0x088A6DE4 together with 0x08854678(a0).
void func_088584A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), object_holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 kind_holder = frame.at(0x18u), data_holder = frame.at(0x1Cu);

    const u32 object = word(rt, object_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E14Cu});
    fetch_attribute_710(rt, ctx, object, 0x08C9E55Cu, kind_holder, frame.at(8u), frame.at(0xCu), frame.at(0x14u));

    const u32 kind_object = word(rt, kind_holder);
    if (kind_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E14Cu});
    const u32 kind = call_virtual(rt, ctx, kind_object, 0x3Cu, {kind_object});
    const u32 wanted = call(rt, ctx, 0x088A57F4u);
    if (kind == wanted) {
        const u32 source = word(rt, object_holder);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E14Cu});
        fetch_attribute_710(rt, ctx, source, 0x08C9E564u, data_holder, frame.at(0u), frame.at(4u), frame.at(0x10u));
        const u32 context = call(rt, ctx, 0x08854678u, {self});
        const u32 data_object = word(rt, data_holder);
        if (data_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9E14Cu});
        const u32 data = call_virtual(rt, ctx, data_object, 0xDCu, {data_object, 0u});
        call(rt, ctx, 0x088A6DE4u, {context, data});
        call(rt, ctx, guest::holder_destroy, {data_holder});
    }
    call(rt, ctx, guest::holder_destroy, {kind_holder});
}

// Calls 0x08858708 with (1, 0xFFFF).
void func_08858758(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08858708u, {1u, 0xFFFFu});
}

// Calls 0x08858AC4 with the global word at 0x08CE2D3C.
void func_08858BD4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08858AC4u, {word(rt, 0x08CE2D3Cu)});
}

} // namespace st_08852AAC
} // namespace gt::game

GT_DECOMP(0x08852AACu, gt::game::st_08852AAC::func_08852AAC, gt::ReturnKind::Word);
GT_DECOMP(0x08852BB0u, gt::game::st_08852AAC::func_08852BB0, gt::ReturnKind::Word);
GT_DECOMP(0x08852CB4u, gt::game::st_08852AAC::func_08852CB4, gt::ReturnKind::Word);
GT_DECOMP(0x08852EBCu, gt::game::st_08852AAC::func_08852EBC, gt::ReturnKind::Word);
GT_DECOMP(0x08852FC0u, gt::game::st_08852AAC::func_08852FC0, gt::ReturnKind::Word);
GT_DECOMP(0x088546E4u, gt::game::st_08852AAC::func_088546E4, gt::ReturnKind::Word);
GT_DECOMP(0x088554CCu, gt::game::st_08852AAC::func_088554CC, gt::ReturnKind::Word);
GT_DECOMP(0x088567F4u, gt::game::st_08852AAC::func_088567F4, gt::ReturnKind::Word);
GT_DECOMP(0x088578B0u, gt::game::st_08852AAC::func_088578B0, gt::ReturnKind::Word);
GT_DECOMP(0x088584A0u, gt::game::st_08852AAC::func_088584A0, gt::ReturnKind::Word);
GT_DECOMP(0x08858758u, gt::game::st_08852AAC::func_08858758, gt::ReturnKind::Word);
GT_DECOMP(0x08858BD4u, gt::game::st_08852AAC::func_08858BD4, gt::ReturnKind::Word);
