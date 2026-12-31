// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void construct_object_315(Game &game, u32 self) {
    const u32 empty_list = table_shared_text;

    put(game, self + 0x50u, methods_08CC1798);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    put(game, self + 0x4Cu, 0u);
    const u32 field_64 = word(game, self + 0x64u);
    put(game, self + 0x60u, 0u);
    put(game, self + 0x64u, field_64 & ~3u);

    const u32 part = static_cast<u32>(operator_new(game, 0xECu));
    put(game, part, methods_08CC1800);
    put(game, part + 4u, 0u);
    put(game, part + 8u, 0u);
    for (u32 offset = 0xCu; offset < 0x14u; offset += 4u) put(game, part + offset, empty_list);
    for (u32 offset = 0x14u; offset < 0x24u; offset += 8u) {
        put(game, part + offset, 0u);
        put(game, part + offset + 4u, 0u);
    }
    put8(game, part + 0x24u, 0u);
    put8(game, part + 0x25u, 0u);
    const u32 part_flags = word(game, part + 0x24u);
    put(game, part, methods_08CC17C0);
    put(game, part + 0x24u, with_bit_field(part_flags, 0u, 16u, 1u));
    put(game, self + 0x68u, part);

    const u32 node = static_cast<u32>(operator_new(game, 0x10u));
    put(game, node, methods_08CC1840);
    put(game, node + 4u, 1u);
    put(game, node + 8u, 1u);
    put(game, node + 0xCu, part);
    put(game, self + 0x6Cu, node);
    ignore_variadic_arguments(game, self + 0x6Cu, part, part, 1u);

    const u32 flags = word(game, self + 0x78u);
    put_float(game, self + 0x160u, 3.0f);
    put(game, self + 0x78u, with_bit_field(with_bit_field(flags, 0u, 0u, 12u) | 0x1000u, 0u, 13u, 3u));
    put_float(game, self + 0x168u, 1.0f / 60.0f);
    put_float(game, self + 0x170u, 1.0f);
    put(game, self + 0x188u, empty_list);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x74u, 0u);
    put16(game, self + 0x7Au, 0u);
    put16(game, self + 0x9Au, 0u);
    put(game, self + 0x15Cu, 0u);
    put(game, self + 0x164u, 0u);
    put(game, self + 0x16Cu, 0u);
    put(game, self + 0x184u, empty_list);
    put(game, self + 0x18Cu, 0u);
    put(game, self + 0x190u, 0u);
    put(game, self + 0x194u, 0u);
    for (u32 i = 0u; i < 0x20u; ++i) put(game, self + 0x198u + i * 4u, 0u);
    for (u32 i = 0u; i < 0x10u; ++i) {
        const u32 record = self + 0x2B8u + i * 6u;
        put8(game, record, 0u);
        put16(game, record + 2u, 0xFFFFu);
        put16(game, record + 4u, 0xFFFFu);
    }

    func_08B4E648(game, self);
    assign_chars_2(game, self + 0x188u, table_08C89A48, 0u);
    fill_all_flags(game, self, 1u);
    for (u32 i = 0u; i < 2u; ++i) {
        put(game, self + 0x174u + i * 4u, 0u);
        put(game, self + 0x17Cu + i * 4u, 0u);
    }
}

} // namespace

// Constructor of the object in a0: its 0xEC-byte shared part, default floats and flags, zeroed tables and sixteen empty
// 6-byte records. Returns 2 in v0.
GT_FUNCTION(0x088865C8u, construct_shared_part_object, Word, (Game &game, Ptr<Object_088737EC> self)) {
    GT_FRAME(0x20u);
    construct_object_315(game, self);
    return 2u;
}

// Constructor of the object in a0, the same code as 0x088865C8. Returns 2 in v0.
GT_FUNCTION(0x08886814u, construct_subobject_block, Word, (Game &game, Ptr<Object_088737EC> self)) {
    GT_FRAME(0x20u);
    construct_object_315(game, self);
    return 2u;
}

} // namespace gt::game
