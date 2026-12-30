// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Fills the 12-byte wrapper at `self` from a maker: stores the maker's low result word at +0, the second argument at +4,
// and clears the byte at +8, leaving the stored word as v0.
void handle_wrapper(Game &game, u32 maker, u32 self, u32 next) {
    GT_SHARED_FRAME(0x30u);
    const Saved saved(game, frame, {{31u, 8u}, {17u, 4u}, {16u, 0u}});
    for (u32 n = 2u; n < 8u; ++n) put(game, frame.at(0x10u + 4u * n), later_argument(game, n));
    const u32 payload = call_address(game, maker, {}).v0;
    put(game, self, payload);
    put(game, self + 4u, next);
    put8(game, self + 8u, 0u);
}

} // namespace

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9BCB8.

GT_FUNCTION(0x08B9BD70u, construct_global_list_record_handle, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9BCB8u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9CEBC.

GT_FUNCTION(0x08B9CF6Cu, construct_current_thread_handle, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9CEBCu, self, next);
}

// Batch 140 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9D090.

GT_FUNCTION(0x08B9D15Cu, func_08B9D15C, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9D090u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9D2BC.

GT_FUNCTION(0x08B9D388u, func_08B9D388, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9D2BCu, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9D4E8.

GT_FUNCTION(0x08B9D5B4u, func_08B9D5B4, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9D4E8u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9D714.

GT_FUNCTION(0x08B9D7E0u, construct_indexed_record_handle, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9D714u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9D958.

GT_FUNCTION(0x08B9DA24u, func_08B9DA24, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9D958u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9DB84.

GT_FUNCTION(0x08B9DC50u, func_08B9DC50, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9DB84u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9DDB0.

GT_FUNCTION(0x08B9DE60u, construct_holding_thread_handle, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9DDB0u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9E208.

GT_FUNCTION(0x08B9E2D4u, construct_default_settings_handle, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9E208u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9E47C.

GT_FUNCTION(0x08B9E548u, func_08B9E548, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9E47Cu, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9E6A8.

GT_FUNCTION(0x08B9E774u, func_08B9E774, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9E6A8u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08B9E8D4.

GT_FUNCTION(0x08B9E984u, func_08B9E984, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08B9E8D4u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BB964C.

GT_FUNCTION(0x08BB9718u, func_08BB9718, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BB964Cu, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BB9860.

GT_FUNCTION(0x08BB992Cu, func_08BB992C, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BB9860u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BBD034.

GT_FUNCTION(0x08BBD0E4u, wrap_static_object_record_handle, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BBD034u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC3FE4.

GT_FUNCTION(0x08BC4094u, func_08BC4094, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC3FE4u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC415C.

GT_FUNCTION(0x08BC420Cu, func_08BC420C, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC415Cu, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC42D4.

GT_FUNCTION(0x08BC4384u, wrap_signed_int_type, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC42D4u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC444C.

GT_FUNCTION(0x08BC44FCu, wrap_unsigned_short_type, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC444Cu, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC45C4.

GT_FUNCTION(0x08BC4674u, wrap_signed_short_type, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC45C4u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC473C.

GT_FUNCTION(0x08BC47ECu, wrap_signed_char_type, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC473Cu, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC48B4.

GT_FUNCTION(0x08BC4964u, wrap_unsigned_char_type, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC48B4u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC4A2C.

GT_FUNCTION(0x08BC4ADCu, func_08BC4ADC, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC4A2Cu, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC4BA4.

GT_FUNCTION(0x08BC4C54u, func_08BC4C54, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC4BA4u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC4EB4.

GT_FUNCTION(0x08BC4F64u, func_08BC4F64, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC4EB4u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC593C.

GT_FUNCTION(0x08BC5A08u, wrap_handle_with_static_pair, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC593Cu, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08BC5DA8.

GT_FUNCTION(0x08BC5E74u, func_08BC5E74, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08BC5DA8u, self, next);
}

// Builds a wrapper at `self` with `next` as its second word, using maker 0x08C4D18C.

GT_FUNCTION(0x08C4D23Cu, wrap_64_bit_value_handle, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 next)) {
    handle_wrapper(game, 0x08C4D18Cu, self, next);
}

} // namespace gt::game
