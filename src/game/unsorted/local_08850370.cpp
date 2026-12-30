// Functions that share the helpers of this file.
#include "gt/globals/08CE2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The holder's content is filled from `source`, converted, and the holder destroyed again; returns the converted object.
u32 resolve_holder(Game &game, u32 holder, u32 source) {
    mCarParameter_holder_from(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, object);
    gt_core_holder_destroy(game, holder);
    return converted;
}
// Copies `size` bytes in groups of four words, each group read whole before it is written.
void copy_quads(Game &game, u32 to, u32 from, u32 size) {
    for (u32 offset = 0u; offset != size; offset += 0x10u) {
        const u32 first = word(game, from + offset);
        const u32 second = word(game, from + offset + 4u);
        const u32 third = word(game, from + offset + 8u);
        const u32 fourth = word(game, from + offset + 12u);
        put(game, to + offset, first);
        put(game, to + offset + 4u, second);
        put(game, to + offset + 8u, third);
        put(game, to + offset + 12u, fourth);
    }
}
// Registers `block` under the name at `name_address`, gives the handle to *output and returns the new count of registrations.
u32 register_block(Game &game, u32 output, u32 handle, u32 name_address, u32 block) {
    make_record_object(game, handle, word(game, name_address), block, 0xFFFFFFFFu, 0x0884F734u, 0u);
    if (output != handle) gt_core_holder_reset(game, output, word(game, handle));
    gt_core_holder_destroy(game, handle);
    const u32 count = g_setting_info_count + 1u;
    g_setting_info_count = count;
    return count;
}

} // namespace

// Registers a copy of the 0x70 bytes at +0x290 of the data looked up from `source` and gives its handle to *output; returns the new count.
GT_FUNCTION(0x08850370u, adhoc_init_04B808_getSettingInfoGear, Word, (Game &game, u32 output, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_088A5D0C> converted = resolve_holder(game, address_of(local_4), source);
    const u32 data = func_088A5D0C(game, converted);
    const Ptr<u8> block = allocate_with_retry(game, 0x70u);
    copy_quads(game, block, data + 0x290u, 0x70u);
    return register_block(game, output, address_of(local_0), table_gear_setting_descriptor, block);
}

} // namespace gt::game
