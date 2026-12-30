// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/089F.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 component_byte(float value) {
    if (value < 0.0f) return truncated_word(0.0f);
    if (!(1.0f < value)) return truncated_word(psp_mul(value, 255.0f));
    return truncated_word(255.0f);
}
void hand_back(Game &game, u32 dst, u32 scratch) {
    if (dst != scratch) gt_core_holder_reset(game, dst, word(game, scratch));
    gt_core_holder_destroy(game, scratch);
}
void string_release(Game &game, u32 chars) {
    const u32 representation = chars - 0xCu;
    if (representation == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, representation);
}

} // namespace

// Builds an Adhoc array of four entries in out from source: either the four colour components of
// one value, or per-value arrays of four components or a single string, as the value's flag says.
GT_FUNCTION(0x089FA8B4u, build_color_array, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, array_holder, 0x2Cu);

    Holder_make_empty(game, out);

    if (func_089FA8A0(game, source) == 1u) {
        ArrayObject_make(game, &array_holder, 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 slots = word(game, array_holder + 0x14u) + 4u * i;
            const Ptr<float> value = func_089F9B54(game, source, 0u);
            adhoc_new_integer_object(game, frame.at(0x28u - 4u * i), component_byte(value[i]));
            hand_back(game, slots, frame.at(0x28u - 4u * i));
        }
    } else {
        ArrayObject_make(game, &array_holder, 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            GT_LOCAL(u32, inner_holder, 0x30u);
            if (static_cast<s32>(Ptr<Object_089FA8B4_given>(func_089F9B54(game, source, i))->f10) >= 0) {
                ArrayObject_make(game, &inner_holder, 1u);
                const u32 temp_slot = word(game, inner_holder + 0x14u);
                const Ptr<Object_08A0AD70_1> value = func_089F9B54(game, source, i);
                construct_field_name(game, address_of(local_14), value);
                StringObject_make(game, &local_18, &local_14);
                hand_back(game, temp_slot, address_of(local_18));
                string_release(game, local_14);
            } else {
                ArrayObject_make(game, &inner_holder, 4u);
                for (u32 j = 0u; j < 4u; ++j) {
                    const u32 slots = word(game, inner_holder + 0x14u) + 4u * j;
                    const Ptr<float> value = func_089F9B54(game, source, i);
                    adhoc_new_integer_object(game, frame.at(0x10u - 4u * j), component_byte(value[j]));
                    hand_back(game, slots, frame.at(0x10u - 4u * j));
                }
            }
            hand_back(game, word(game, array_holder + 0x14u) + 4u * i, address_of(inner_holder));
        }
    }

    hand_back(game, out, address_of(array_holder));
}

} // namespace gt::game
