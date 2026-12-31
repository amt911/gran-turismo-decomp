// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08825C00 {

using namespace gt::game::structured;

namespace {

// Releases a text whose header is text - 0xC; the empty string's header is left alone.
static void release_text_r146(Runtime &rt, AllegrexContext &ctx, u32 text, u32 tag) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, tag});
}

// Moves the holder object at `temporary` into `out`, then destroys the temporary.
static void move_holder_r146(Runtime &rt, AllegrexContext &ctx, u32 out, u32 temporary) {
    if (out != temporary) call(rt, ctx, guest::holder_reset, {out, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

} // namespace st_08825C00
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08825C00;

// Calls 0x08A0F560(target, source); when source is not null, copies its float +0x84 and bytes +0x80, +0x81 into the target
// and clears the target's word +0x78.
GT_FUNCTION(0x08835168u, mRaceFadeActor_copy_from, Void, (Game &game, Ptr<mRaceFadeActor> target, Ptr<Object_08835168_1> source)) {
    GT_FRAME(0x10u);
    mActor_copy_from(game, pointer_cast<mActor>(target), source);
    if (source == 0u) return;
    const float value = float_at(game, source + 0x84u);
    const u32 byte_80 = u8_at(game, source + 0x80u);
    const u32 byte_81 = u8_at(game, source + 0x81u);
    target->speed = value;
    put8(game, target + 0x80u, byte_80);
    put8(game, target + 0x81u, byte_81);
    target->target = 0u;
}

// One-time initialisation: if the flag byte at 0x08CE2C20 is zero, calls 0x08930864 and 0x08930844 and sets it to 1.
// v0 holds the flag byte when it was already set, else the result of the last call.
GT_FUNCTION(0x0883A45Cu, MSpecDB_loadMenuInfo, Word, (Game &game)) {
    constexpr u32 kFlag = &g_menu_info_is_loaded;
    GT_FRAME(0x10u);
    const u32 state = u8_at(game, kFlag);
    if (state != 0u) return state;
    load_databases_for_index_zero(game);
    const u32 result = load_databases_for_index_one(game);
    put8(game, kFlag, 1u);
    return result;
}

// (out, count, value): with count > 0 loads the spec of the car `value` names and puts into `out` a text: the default one, or the
// entry of a five-name table chosen by 0x08932890.
GT_FUNCTION(0x0883C5BCu, MSpecDB_getCarDriveTrain, Void, (Game &game, u32 out, s32 count, u32 value)) {
    constexpr Ptr<Object_0883C5BC_table> table = &g_car_drive_train_table;
    constexpr u32 empty_text = &g_empty_string_sentinel;
    const u32 name0 = table->name0;
    const u32 name1 = table->name1;
    const u32 name2 = table->name2;
    const u32 name3 = table->name3;
    const u32 name4 = table->name4;
    GT_FRAME(0x1D0u);
    put(game, frame.at(0x14u), name0);
    put(game, frame.at(0x18u), name1);
    put(game, frame.at(0x1Cu), name2);
    put(game, frame.at(0x20u), name3);
    put(game, frame.at(0x24u), name4);
    if (count <= 0) return;
    GT_LOCAL(Object_0892C9F0, spec, 0x28u);
    func_0893600C(game, &spec);
    const u64 code = get_code_from_value(game, value);
    dispatch_by_lookup_key(game, address_of(spec), static_cast<u32>(count), static_cast<u32>(code), static_cast<u32>(code >> 32));
    u32 source;
    u32 text;
    u32 name;
    u32 allocator;
    u32 scratch;
    if (is_drivetrain_flag_set(game, pointer_cast<Object_08932944>(&spec)) == 0u) {
        source = frame.at(0xCu);
        text = frame.at(0x10u);
        name = table_car_spec_defaults;
        allocator = frame.at(3u);
        scratch = frame.at(1u);
    } else {
        const u32 kind = get_drivetrain_type(game, pointer_cast<Object_08932890>(&spec));
        source = frame.at(4u);
        text = frame.at(8u);
        name = word(game, frame.at(0x14u) + kind * 4u);
        allocator = frame.at(2u);
        scratch = frame.at(0u);
    }
    String_from_text(game, pointer_cast<Object_08B85EB8>(Ptr<Object_0883C5BC_source>(source)), name, allocator);
    StringObject_make(game, text, pointer_cast<u32>(Ptr<Object_0883C5BC_source>(source)));
    if (out != text) gt_core_holder_reset(game, out, word(game, text));
    gt_core_holder_destroy(game, text);
    const u32 data = Ptr<Object_0883C5BC_source>(source)->f0;
    const u32 rep = data - 0xCu;
    if (rep != empty_text) {
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
    }
    func_08932448(game);
}

} // namespace gt::game

