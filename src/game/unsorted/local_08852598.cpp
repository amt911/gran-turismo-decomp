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

void store_field(Game &game, u32 address, u32 value, Field kind) {
    if (kind == Field::UnsignedHalf) put16(game, address, static_cast<u16>(value));
    else put8(game, address, static_cast<u8>(value));
}

u32 load_field(Game &game, u32 address, Field kind) {
    switch (kind) {
    case Field::SignedByte:
        return static_cast<u32>(s8_at(game, address));
    case Field::UnsignedHalf:
        return u16_at(game, address);
    case Field::UnsignedByte:
        break;
    }
    return u8_at(game, address);
}

// One managed-attribute accessor: count > 0 writes, anything else reads, a3 points at the holder of the object.
u32 attribute_accessor(Game &game, u32 text, u32 source, u32 count, u32 holder, u32 field, Field kind) {
    u32 vtable = 0u;
    GT_FRAME(0x20u);
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const u32 owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 converted = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const u32 object = CarParameter_selected_block_address(game, converted);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        vtable = word(game, subject);
        const u32 value = call_pointer(game, word(game, vtable + 0x3Cu), {subject}).v0;
        store_field(game, object + field, value, kind);
        return value;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const u32 owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const u32 object = get_selected_parameter_block(game, converted);
    GT_LOCAL(u32, appended, 0u);
    adhoc_new_integer_object(game, address_of(appended), load_field(game, object + field, kind));
    const u32 line = appended;
    if (text != address_of(appended)) gt_core_holder_reset(game, text, line);
    return gt_core_holder_destroy(game, &appended);
}

} // namespace

// --- the attribute accessors (one per field) ---
// mCarParameter_FrontToe is the same 65 instructions as mCarParameter_RearToe (diffed instruction by instruction: only the field turns
// up as `sb $v0, 0x138` and `lb $source, 0x138` here against 0x139 there), so it is the shared body with that field. Its
// `jalr` goes through the vtable slot as `call_indirect`, which starts the callee with v0 = its own address as the
// `lw v0, 0x3C(v1); jalr v0` does — through the plain `call` a virtual that never writes v0 returned a stale v0.
GT_FUNCTION(0x08852598u, mCarParameter_FrontToe, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_08852598_3> holder)) {
    return attribute_accessor(game, text, source, count, holder, 0x138u, Field::SignedByte);
}

} // namespace gt::game
