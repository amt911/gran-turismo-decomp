// Functions that share the helpers of this file.
#include "gt/game/stream_failure.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor: releases the shared block at +0x100, then destroys the owned members at +0x28, +0x20, +0x18, +0x10, +0x8 and +0.
GT_FUNCTION(0x0890B7ACu, destroy_shared_block_and_members, Void, (Game &game, Ptr<Object_0890B3D0> self)) {
    GT_FRAME(0x10u);
    func_0890B3D0(game, self);
    release_block(game, self->f100);
    // Each element is destroyed through virtual slot 0 with the member word it came from.
    for (const u32 offset : {0x28u, 0x20u, 0x18u, 0x10u, 0x8u}) {
        const u32 element = word(game, self + offset + 4u);
        if (element != 0u) {
            call_virtual(game, element, 0u, {element, word(game, self + offset)});
            put(game, self + offset + 4u, 0u);
            put(game, self + offset, 0u);
        }
    }
    const u32 last = self->f4;
    if (last != 0u) {
        call_virtual(game, last, 0u, {last, self->f0});
        self->f0 = 0u;
        self->f4 = 0u;
    }
}

// Converts the iterator ranges at first_range and second_range (the wide reader when the byte `wide` is non-zero) into a temporary
// string, hands its text to 0x08B61A80 with `out` and `flags`, releases the string and returns the converter's pair.
GT_FUNCTION(0x08C64BB4u, MoneyGet_do_get_long_double, DoubleWord, (Game &game, Ptr<Object_08C592D4> self, Ptr<Object_08C64BB4_1> first_range, Ptr<Object_08C64BB4_2> second_range, u32 wide, Ptr<Object_08C61C54_3> format, Ptr<u32> flags,
                                                         Ptr<Object_08B61A80_1> out)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32[3], local_8, 8u);
    GT_LOCAL(Object_08C61C54_2, local_14, 0x14u);
    const u32 first_position = first_range->f4;
    const u32 first_stream = first_range->f0;
    const u32 second_stream = second_range->f0;
    const u32 second_position = second_range->f4;
    put(game, frame.at(0x1Cu), first_stream);
    put(game, frame.at(0x20u), first_position);
    local_14.f4 = second_position;
    local_14.f0 = second_stream;
    local_8[0] = table_shared_empty_string;
    const OnException leave([&] { leave_characters(game, address_of(local_8[0])); });
    const u64 converted = (wide & 0xFFu) != 0u
        ? extract_money_amount_2(game, self, frame.at(0x1Cu), pointer_cast<Object_08C637BC_2>(&local_14), format, flags, address_of(local_8[0]))
        : extract_money_amount(game, self, frame.at(0x1Cu), &local_14, format, flags, address_of(local_8[0]));
    const u32 low = static_cast<u32>(converted);
    const u32 high = static_cast<u32>(converted >> 32);
    put(game, frame.at(0x1Cu), low);
    put(game, frame.at(0x20u), high);
    put(game, frame.at(0x30u), low);
    put(game, frame.at(0x34u), high);
    const u32 text = local_8[0];
    local_4 = get_or_init_global_word(game);
    scan_long_double_c_locale(game, text, out, flags);
    const u32 stream = word(game, frame.at(0x1Cu));
    const u32 position = word(game, frame.at(0x20u));
    local_8[1] = stream;
    local_8[2] = position;
    const u32 data = local_8[0];
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_rep) {
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, header);
    }
    return pair(local_8[1], local_8[2]);
}

} // namespace gt::game
