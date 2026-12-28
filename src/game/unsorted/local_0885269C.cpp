// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Field { UnsignedByte, SignedByte, UnsignedHalf };

void store_field(Runtime &rt, u32 address, u32 value, Field kind) {
    if (kind == Field::UnsignedHalf) put16(rt, address, static_cast<u16>(value));
    else put8(rt, address, static_cast<u8>(value));
}

u32 load_field(Runtime &rt, u32 address, Field kind) {
    switch (kind) {
    case Field::SignedByte:
        return static_cast<u32>(s8_at(rt, address));
    case Field::UnsignedHalf:
        return u16_at(rt, address);
    case Field::UnsignedByte:
        break;
    }
    return u8_at(rt, address);
}

u32 attribute_accessor_keeping_a1(Game &game, u32 text, u32 a1, u32 a2, u32 holder, u32 field, Field kind) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 converted = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const u32 object = CarParameter_selected_block_address(game, converted);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        kept_v1 = word(game, subject);
        const u32 vtable_slot = word(game, kept_v1 + 0x3Cu);
          // jalr v0: the callee starts with v0 = its own address
        const GuestResult result = call_pointer(game, vtable_slot, {subject});
        store_field(game, object + field, result.v0, kind);
        return result.v0;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 object = func_088A65E8(game, converted);
    const u32 appended = frame.at(0u);
    adhoc_new_integer_object(game, appended, load_field(game, object + field, kind));
    const u32 line = word(game, appended);
      // lw a1 in the beq's delay slot: set even when the assignment is skipped
    if (text != appended) gt_core_holder_reset(game, text, line);
    return gt_core_holder_destroy(game, appended);
}

} // namespace

// --- the attribute accessors (one per field) ---
GT_FUNCTION(0x0885269Cu, func_0885269C, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_0885269C_3> holder)) {
    return attribute_accessor_keeping_a1(game, text, a1, a2, holder, 0x139u, Field::SignedByte);
}

} // namespace gt::game
