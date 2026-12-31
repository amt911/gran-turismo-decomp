// Structured rewrites of functions from 08C65F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/stream_failure.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Converts the iterator ranges at a1 and a2 with 0x08C684A4 into the temporary string at frame+8 (reserved to 0x20
// first), hands its text to 0x08B61BD8 with t1 and t0 and the first half of the reader's pair, releases the string and
// returns that pair.
GT_FUNCTION(0x08C69534u, NumGet_do_get_float, DoubleWord,
            (Game &game, Ptr<Object_08C59B3C> self, Ptr<Object_08C69534_1> first_range, Ptr<Object_08C69534_2> second_range, Ptr<Object_08C684A4_3> format, Ptr<Object_08B61BD8_2> flags, Ptr<float> last_value)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08C684A4_2, local_14, 0x14u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u},
                                          {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu}, {31u, 0x60u}});
    const u32 second_stream = second_range->f0;
    const u32 first_position = first_range->f4;
    const u32 first_stream = first_range->f0;
    const u32 second_position = second_range->f4;
    put(game, frame.at(0x20u), first_position);
    local_14.end_char = second_position;
    put(game, frame.at(0x1Cu), first_stream);
    local_14.end_buffer = second_stream;
    put(game, frame.at(8u), table_shared_empty_string);
    const OnException leave([&] { leave_characters(game, frame.at(8u)); });
    reserve_string_capacity_2(game, frame.at(8u), 0x20u);
    const u64 converted = extract_float(game, self, frame.at(0x1Cu), &local_14, format, flags, frame.at(8u));
    put(game, frame.at(0x1Cu), static_cast<u32>(converted));
    put(game, frame.at(0x20u), static_cast<u32>(converted >> 32));
    put(game, frame.at(0x30u), static_cast<u32>(converted));
    put(game, frame.at(0x34u), static_cast<u32>(converted >> 32));
    const Ptr<u8> text = word(game, frame.at(8u));
    local_4 = get_or_init_global_word(game);
    parse_float_in_c_locale(game, text, last_value, flags);
    const u32 stream = word(game, frame.at(0x1Cu));
    const u32 position = word(game, frame.at(0x20u));
    put(game, frame.at(0xCu), stream);
    put(game, frame.at(0x10u), position);
    // Drop the counted string at frame+8: the shared empty representation 0x08D77498 is left alone, otherwise
    // 0x08B60804 drops a reference on text-4 and, when it was the last, 0x08C74884 frees the representation.
    const u32 data = word(game, frame.at(8u));
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_rep) {
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08C74884(game, header);
        }
    }
    return pair(word(game, frame.at(0xCu)), word(game, frame.at(0x10u)));
}

} // namespace gt::game
