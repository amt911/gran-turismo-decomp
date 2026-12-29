// Functions that share the helpers of this file.
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The shared body of 0x089D0D4C / 0x089D0E28 / 0x089E9544 / 0x089E9620 / 0x089E96FC / 0x089E97D8 / 0x08A084D4
// (a0 = output, a2 = a count, a3 = pointer to a source): a temporary at sp+4 comes from `make`, its value (the initial
// one when the count is not positive, else the source's virtual +0x3C) goes through the site's own builder and
// `finish`, which fills sp; the result is assigned to a0 when a0 is not sp and both temporaries are destroyed.
// v0 = the last destroy's.
u32 build_through_count(Game &game, u32 out, u32 make_source, u32 count, u32 source, u32 make, u32 assert_source, u32 assert_temp, u32 build, u32 finish, u32 initial_value) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    call_address(game, make, {address_of(local_4), make_source});
    u32 value = initial_value;
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(game, source);
        if (object == 0u) gt_core_null_object_check(game);
        value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    }
    const u32 temporary = local_4;
    if (temporary == 0u) gt_core_null_object_check(game);
    const u32 built = call_address(game, build, {temporary, value}).v0;
    call_address(game, finish, {address_of(local_0), built});
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

} // namespace

GT_FUNCTION(0x089E9544u, MIconBox_moveLeft, Word, (Game &game, u32 out, u32 make_source, u32 count, u32 source)) {
    return build_through_count(game, out, make_source, count, source, 0x089E5E50u, text_08CA78D8, text_08CA7A10, 0x089E80A4u, 0x08A85B1Cu, 1u);
}

GT_FUNCTION(0x089E97D8u, MIconBox_moveDown, Word, (Game &game, u32 out, u32 make_source, u32 count, u32 source)) {
    return build_through_count(game, out, make_source, count, source, 0x089E5E50u, text_08CA78D8, text_08CA7A10, 0x089E7D1Cu, 0x08A85B1Cu, 1u);
}

GT_FUNCTION(0x08A084D4u, MColorFace_getColor, Word, (Game &game, u32 out, u32 make_source, u32 count, u32 source)) {
    return build_through_count(game, out, make_source, count, source, 0x08A08228u, text_08CA90B8, text_08CA90C0, 0x08A06E94u, 0x08A042F4u, 0xFFFFFFFFu);
}

} // namespace gt::game
