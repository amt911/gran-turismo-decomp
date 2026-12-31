// Functions that share the helpers of this file.
#include "gt/globals/08CE2.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Fills the holder from `source`, converts the object it holds and releases the holder.
static u32 resolve_object(Game &game, u32 holder, u32 source) {
    mCarParameter_holder_from(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, object);
    gt_core_holder_destroy(game, holder);
    return converted;
}
// Copies a 0x38-byte record: three groups of four words, then the last two words.
static void copy_record(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        const u32 first = word(game, from + offset);
        const u32 second = word(game, from + offset + 4u);
        const u32 third = word(game, from + offset + 8u);
        const u32 fourth = word(game, from + offset + 12u);
        put(game, to + offset, first);
        put(game, to + offset + 4u, second);
        put(game, to + offset + 8u, third);
        put(game, to + offset + 12u, fourth);
    }
    const u32 high = word(game, from + 0x34u);
    const u32 low = word(game, from + 0x30u);
    put(game, to + 0x34u, high);
    put(game, to + 0x30u, low);
}
// Registers a copy of the record at `record_offset` in the data looked up from `source`, gives its handle to *output
// and returns the new registration count.
static u32 register_record(Game &game, u32 output, u32 source, u32 record_offset, u32 list_address) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 converted = resolve_object(game, address_of(local_4), source);
    const u32 data = func_088A5D0C(game, converted);
    const u32 block = allocate_with_retry(game, 0x38u);
    copy_record(game, block, data + record_offset);
    GT_LOCAL(u32, handle, 0u);
    make_record_object(game, &handle, word(game, list_address), block, 0xFFFFFFFFu, 0x0884F734u, 0u);
    if (output != address_of(handle)) gt_core_holder_reset(game, output, handle);
    gt_core_holder_destroy(game, &handle);
    const u32 count = g_setting_info_count + 1u;
    g_setting_info_count = count;
    return count;
}

} // namespace

// Registers a copy of the first 0x38 bytes of the looked-up data and gives its handle to *output; returns the new count.
GT_FUNCTION(0x0884FE7Cu, adhoc_init_04B808_getSettingInfoGenericCar, Word, (Game &game, u32 output, u32 source)) {
    return register_record(game, output, source, 0u, table_generic_car_setting_descriptor);
}

// Registers a copy of the 0x38 bytes at +0x258 of the looked-up data and gives its handle to *output; returns the new count.
GT_FUNCTION(0x08850264u, adhoc_init_04B808_getSettingInfoDriveTrain, Word, (Game &game, u32 output, u32 source)) {
    return register_record(game, output, source, 0x258u, table_drivetrain_setting_descriptor);
}

} // namespace gt::game
