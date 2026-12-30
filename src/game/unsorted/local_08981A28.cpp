// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

enum class FieldKind { Word, Signed16, Float };
enum class StoreKind { Word, Call, Float, ByteAndFloat };
struct Accessor {
    u32 fill_handle;         // fills the handle slot with the object (a0 = slot, a1 = source)
    u32 null_handle_message; // reported when the object is null
    u32 null_holder_message; // reported when the value holder is null (set side)
    u32 read;                // turns the field into the result string (a0 = result slot, a1 = field; float: f12)
    FieldKind get_kind;
    u32 get_offset;
    u32 vcall_offset;        // the holder's virtual member that yields the new value
    StoreKind set_kind;
    u32 set_param;           // Word: field offset; Call: the setter; Float / ByteAndFloat: the base offset of the record
};

// Reads or writes one property through the accessor's handle and holder.
u32 property_accessor(Game &game, u32 out, u32 source, u32 mode, u32 holder, const Accessor &accessor) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, handle_slot, 4u);
        GT_LOCAL(u32, result_slot, 8u);
        call_address(game, accessor.fill_handle, {address_of(handle_slot), source});
        const u32 object = handle_slot;
        if (object == 0u) gt_core_null_object_check(game);
        if (accessor.get_kind == FieldKind::Float) {
            adhoc_new_float_object(game, address_of(result_slot), float_at(game, object + accessor.get_offset));
        } else {
            u32 field = 0u;
            if (accessor.get_kind == FieldKind::Word) {
                field = word(game, object + accessor.get_offset);
            } else {
                field = static_cast<u32>(s16_at(game, object + accessor.get_offset));
            }
            adhoc_new_integer_object(game, address_of(result_slot), field);
        }
        const u32 value = result_slot;
        if (out != address_of(result_slot)) gt_core_holder_reset(game, out, value);
        gt_core_holder_destroy(game, &result_slot);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, handle_slot, 0u);
    call_address(game, accessor.fill_handle, {address_of(handle_slot), source});
    const u32 object = handle_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    const GuestResult produced = call_virtual(game, member, accessor.vcall_offset, {member});
    switch (accessor.set_kind) {
    case StoreKind::Word:
        put(game, object + accessor.set_param, produced.v0);
        break;
    case StoreKind::Call:
        call_address(game, accessor.set_param, {object, produced.v0});
        break;
    case StoreKind::Float: {
        const u32 record = object + accessor.set_param;
        put(game, record + 0x10u, 0xFFFFFFFFu);
        put_float(game, record + 0xCu, produced.f0);
        break;
    }
    case StoreKind::ByteAndFloat: {
        const u32 record = object + accessor.set_param;
        put8(game, record + 0xC4u, mode);
        put_float(game, record + 0xA0u, produced.f0);
        break;
    }
    }
    return gt_core_holder_destroy(game, &handle_slot);
}

} // namespace

// Reads or writes the float property at offset 0x14C, storing it at record offset 0x140.
GT_FUNCTION(0x08981A28u, mToolTipFace_shadow_alpha, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x0897E844u, text_08CA3400, text_08CA3390, 0x08A87EECu, FieldKind::Float, 0x14Cu, 0x54u, StoreKind::Float, 0x140u});
}

// Reads or writes the float property at offset 0x190, storing a byte and float at record offset 0xF0.
GT_FUNCTION(0x08981D40u, mToolTipFace_nextline_offset, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x0897E844u, text_08CA3400, text_08CA3390, 0x08A87EECu, FieldKind::Float, 0x190u, 0x54u, StoreKind::ByteAndFloat, 0xF0u});
}

// Reads or writes the float property at offset 0x14C, storing it at record offset 0x140.
GT_FUNCTION(0x0898C848u, mTextFace_shadow_alpha, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x089896CCu, text_08CA39F0, text_08CA39E8, 0x08A87EECu, FieldKind::Float, 0x14Cu, 0x54u, StoreKind::Float, 0x140u});
}

// Reads or writes the float property at offset 0x190, storing a byte and float at record offset 0xF0.
GT_FUNCTION(0x0898CB60u, mTextFace_nextline_offset, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x089896CCu, text_08CA39F0, text_08CA39E8, 0x08A87EECu, FieldKind::Float, 0x190u, 0x54u, StoreKind::ByteAndFloat, 0xF0u});
}

// Reads or writes the float property at offset 0x18C, storing it at record offset 0x180.
GT_FUNCTION(0x0898F85Cu, mTextBoxFace_shadow_alpha, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x0898E170u, text_08CA3CB8, text_08CA3C7C, 0x08A87EECu, FieldKind::Float, 0x18Cu, 0x54u, StoreKind::Float, 0x180u});
}

// Reads or writes the float property at offset 0x1D0, storing a byte and float at record offset 0x130.
GT_FUNCTION(0x0898FB74u, mTextBoxFace_nextline_offset, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x0898E170u, text_08CA3CB8, text_08CA3C7C, 0x08A87EECu, FieldKind::Float, 0x1D0u, 0x54u, StoreKind::ByteAndFloat, 0x130u});
}

// Reads or writes the word property at offset 0x18, storing it at field offset 0x18.
GT_FUNCTION(0x089FDD0Cu, mEvent_priority, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x089FDB7Cu, text_08CA8818, text_08CA87B8, 0x08A85B1Cu, FieldKind::Word, 0x18u, 0x3Cu, StoreKind::Word, 0x18u});
}

// mBox_inner_pad_left with other constants: signed 16-bit property at 0x11E, setter 08A0D024.
GT_FUNCTION(0x08A0D870u, mBox_inner_pad_bottom, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x08A0D7D0u, text_08CA9574, text_08CA9484, 0x08A85B1Cu, FieldKind::Signed16, 0x11Eu, 0x3Cu, StoreKind::Call, 0x08A0D024u});
}

// Reads or writes the signed 16-bit property at offset 0x118 through setter 08A0D4B0.
GT_FUNCTION(0x08A0DA4Cu, mBox_inner_pad_left, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x08A0D7D0u, text_08CA9574, text_08CA9484, 0x08A85B1Cu, FieldKind::Signed16, 0x118u, 0x3Cu, StoreKind::Call, 0x08A0D4B0u});
}

// Reads or writes the signed 16-bit property at offset 0x11A through setter 08A0D4D4.
GT_FUNCTION(0x08A0DB48u, mBox_inner_pad_right, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x08A0D7D0u, text_08CA9574, text_08CA9484, 0x08A85B1Cu, FieldKind::Signed16, 0x11Au, 0x3Cu, StoreKind::Call, 0x08A0D4D4u});
}

// Reads or writes the signed 16-bit property at offset 0x11C through setter 08A0D4F8.
GT_FUNCTION(0x08A0DC44u, mBox_inner_pad_top, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return property_accessor(game, out, source, mode, holder, {0x08A0D7D0u, text_08CA9574, text_08CA9484, 0x08A85B1Cu, FieldKind::Signed16, 0x11Cu, 0x3Cu, StoreKind::Call, 0x08A0D4F8u});
}

} // namespace gt::game
