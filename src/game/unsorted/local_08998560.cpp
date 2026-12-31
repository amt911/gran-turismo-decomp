// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 insert_bits(u32 target, u32 source, unsigned pos, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << pos;
    return (target & ~mask) | ((source << pos) & mask);
}

} // namespace

// 0x08998560 (a0 = self): a constructor: vtable 0x08CCBE20, base 0x089946BC, a flags word at +0x12C (bits 0-2 cleared, bits 3-4
// set to 2), the vtable 0x08CCC078 at +0x38, the floats 0.1 and 10.0 at +0x124/+0x128, two zeroed 12-byte records at +0x158,
// the word pair from 0x08C8C260 at +0x170/+0x174, 1.0 at +0x178, then 0x08A76AA0(+0x180) and 0x089D8A54(+0x184).
GT_FUNCTION(0x08998560u, mScrollClip_construct_2, Void, (Game &game, Ptr<Object_089699D8> self)) {
    GT_FRAME(0x10u);
    mScrollable_construct_2(game, pointer_cast<mScrollable>(self));
    self->method_table = pointer_cast<Object_089699D8_0>(methods_of_mScrollClip);
    // ins a0, zero, 0, 3 then ins a0, v1(=2), 3, 2
    const u32 flags = insert_bits(insert_bits(self->f12C, 0u, 0u, 3u), 2u, 3u, 2u);
    self->secondary_method_table = methods_08CCC078;
    self->ease_factor = float_of(0x3E99999Au);
    self->speed = float_of(0x41200000u);
    self->f12C = flags;
    self->mode = 0u;
    for (u32 offset = 0x130u; offset <= 0x154u; offset += 4u) {
        put(game, self + offset, 0u);
    }
    for (u32 k = 0; k < 2u; ++k) {
        const Ptr<Object_0899796C_record> record = self + 0x158u + 12u * k;
        record->f0 = 0u;
        record->f4 = 0u;
        record->f8 = 0u;
    }
    const Ptr<Object_08998560_global> global = &g_scroll_clip_global;
    const u32 second = global->f4;
    const u32 first = global->f0;
    self->f174 = second;
    put(game, self + 0x170u, first);
    self->follow_path_position = 1.0f;
    self->f17C = 0u;
    Holder_make_empty(game, self + 0x180u);
    func_089D8A54(game, self + 0x184u);
    self->f188 = 0.0f;
}

} // namespace gt::game
