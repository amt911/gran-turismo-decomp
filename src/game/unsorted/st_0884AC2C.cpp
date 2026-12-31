// Structured rewrites of functions from 0884AC2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884AC2C {

using namespace gt::game::structured;

namespace {

// Stores `number` in *output as a new integer object, through the temporary holder at `holder`.
static void assign_integer_016(Runtime &rt, AllegrexContext &ctx, u32 output, u32 holder, u32 number) {
    call(rt, ctx, guest::new_integer_object, {holder, number});
    if (output != holder) call(rt, ctx, guest::holder_reset, {output, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Looks up the object behind the temporary holder at `holder`, converts it and releases the holder.
static u32 resolve_016(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x088547C4u, {holder, argument(ctx, 1)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08C9D3BC});
    const u32 converted = call(rt, ctx, 0x08854678u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    return converted;
}

// Copies `size` bytes in groups of four words, each group read whole before it is written.
static void copy_quads_016(Runtime &rt, u32 to, u32 from, u32 size) {
    for (u32 offset = 0u; offset != size; offset += 0x10u) {
        const u32 first = word(rt, from + offset);
        const u32 second = word(rt, from + offset + 4u);
        const u32 third = word(rt, from + offset + 8u);
        const u32 fourth = word(rt, from + offset + 12u);
        put(rt, to + offset, first);
        put(rt, to + offset + 4u, second);
        put(rt, to + offset + 8u, third);
        put(rt, to + offset + 12u, fourth);
    }
}

// Copies a 0x38-byte record.
static void copy_record_016(Runtime &rt, u32 to, u32 from) {
    copy_quads_016(rt, to, from, 0x30u);
    const u32 high = word(rt, from + 0x34u);
    const u32 low = word(rt, from + 0x30u);
    put(rt, to + 0x34u, high);
    put(rt, to + 0x30u, low);
}

// Registers `block` in the global list named at `list_address`, gives the handle to *output and counts the registration.
static void register_block_016(Runtime &rt, AllegrexContext &ctx, u32 output, u32 handle, u32 list_address, u32 block) {
    call(rt, ctx, 0x08A52AB8u, {handle, word(rt, list_address), block, 0xFFFFFFFFu, 0x0884F734u, 0u});
    if (output != handle) call(rt, ctx, guest::holder_reset, {output, word(rt, handle)});
    call(rt, ctx, guest::holder_destroy, {handle});
    const u32 count = word(rt, &g_setting_info_count) + 1u;
    put(rt, &g_setting_info_count, count);
    give(ctx, count);
}

// Drops one reference of the string whose characters are at `characters`; the shared empty string is left alone.
static void release_string_016(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 header = characters - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_0884AC2C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0884AC2C;

// Allocates a 0x28-byte object, constructs it from value, a3, t0, t1 and hands it to 0x08A76AB4 with a0.
static u32 build_object_016(Game &game, u32 slot, u32 value, u32 a3, u32 a4, u32 a5) {
    const u32 first = value;
    const u32 second = a3;
    const u32 third = a4;
    const u32 fourth = a5;
    GT_FRAME(0x30u);
    const u32 block = allocate_memory(game, 0x28u, 4u);
    mCarThin_construct_3(game, block, 4u, first, second, third, fourth);
    put(game, frame.at(0u), block);
    return Holder_copy(game, slot, frame.at(0u));
}

// Builds a 0x28-byte object from the four values and passes it to 0x08A76AB4 with `slot`.
GT_FUNCTION(0x0884CC98u, assign_new_car_thin_2, Word, (Game &game, u32 slot, u32, u32 first, u32 second, u32 third, u32 fourth)) {
    return build_object_016(game, slot, first, second, third, fourth);
}

// Builds a 0x28-byte object from four words and passes it to 0x08A76AB4 with the slot.
GT_FUNCTION(0x0884CD28u, func_0884CD28, Void, (Game &game, u32 slot, u32, u32 first, u32 second, u32 third, u32 fourth)) {
    build_object_016(game, slot, first, second, third, fourth);
}

// The 8 bytes at +0x80 of a looked-up record: with a2 > 0 copies them from the string the value object in *a3 gives,
// else builds a value from them and stores it in *a0.
GT_FUNCTION(0x0884EFACu, MCarDriverParameter_region, Void, (Game &game, u32 output, u32 script_context, s32 mode, Ptr<Object_0884EFAC_3> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, holder, 0xCu);
    mCarDriverParameter_holder_from(game, &holder, script_context);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_0884D3D8(game, object);
    gt_core_holder_destroy(game, &holder);
    if (mode > 0) {
        const u32 subject = source->region;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x10u);
        call_virtual(game, subject, 0xCu, {text, subject});
        const Ptr<Object_0884EFAC_record> record = func_08896FB0(game, converted);
        libc_strncpy(game, address_of(record->region_name), word(game, text), 8u);
        release_string_016(game.rt, game.ctx, word(game, text), frame.at(1u));
    } else {
        const u32 record = func_08896FB0(game, converted);
        GT_LOCAL(u32, text, 4u);
        GT_LOCAL(u32, value, 8u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&text), record + 0x80u, frame.at(2u));
        StringObject_make(game, &value, &text);
        if (output != address_of(value)) gt_core_holder_reset(game, output, value);
        gt_core_holder_destroy(game, &value);
        release_string_016(game.rt, game.ctx, text, frame.at(0u));
    }
}

} // namespace gt::game

