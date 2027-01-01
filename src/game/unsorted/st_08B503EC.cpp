// Structured rewrites of functions from 08B503EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B503EC {

using namespace gt::game::structured;

} // namespace st_08B503EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B503EC;

// Evaluates 0x08B503AC(index, a, b, d) for the two indices (a1, a2): a tail call when their sum is even, else the call
// with the float result negated.
GT_FUNCTION(0x08B503ECu, compute_cofactor_by_parity, Float, (Game &game, Ptr<float> table, u32 index_a, u32 index_b)) {
    if (((index_a + index_b) & 1u) == 0u) {
        return get_value_by_parity(game, table, index_a, index_b);
    }
    GT_FRAME(0x10u);
    const float result = get_value_by_parity(game, table, index_a, index_b);
    return -result;
}

// Same as 0x08B503EC with worker 0x08B504F4.
GT_FUNCTION(0x08B50660u, compute_cofactor_2, Float, (Game &game, Ptr<u32> matrix, u32 index_a, u32 index_b)) {
    if (((index_a + index_b) & 1u) == 0u) {
        return compute_minor_determinant(game, matrix, index_a, index_b);
    }
    Frame frame(game, 0x10u);
    const float result = compute_minor_determinant(game, matrix, index_a, index_b);
    return -result;
}

// Same as 0x08B503EC with worker 0x08B507FC.
GT_FUNCTION(0x08B50900u, compute_cofactor, Float, (Game &game, Ptr<u32> matrix, u32 index_a, u32 index_b)) {
    if (((index_a + index_b) & 1u) == 0u) {
        return compute_matrix_minor(game, matrix, index_a, index_b);
    }
    Frame frame(game, 0x10u);
    const float result = compute_matrix_minor(game, matrix, index_a, index_b);
    return -result;
}

// Classifies the 16-bit value at leading_code: 0x3C00 -> 3, 0x003C -> 2, 0xFEFF -> 2, 0xFFFE -> 3, anything else -> 1.
GT_FUNCTION(0x08B51508u, detect_text_encoding, Word, (Game &game, Ptr<Object_08B51508>, Ptr<u16> leading_code)) {
    const u32 value = *leading_code;
    if (value == 0x3C00u) {
        return 3u;
    }
    if (value < 0x3C01u) {
        return value == 0x3Cu ? 2u : 1u;
    }
    if (value == 0xFEFFu) {
        return 2u;
    }
    return value == 0xFFFEu ? 3u : 1u;
}

// Calls 0x08B52148 with the word at object+0xC20 and 0x3E; returns its result.
GT_FUNCTION(0x08B51754u, skip_to_tag_end, Word, (Game &game, Ptr<Object_08B51508> object)) {
    GT_FRAME(0x10u);
    return skip_until_character(game, object->node, 0x3Eu);
}

// Tail call to 0x08B51898(1, 0xFFFF).
GT_FUNCTION(0x08B518DCu, func_08B518DC, Word, (Game &game)) {
    return init_or_flush_static_streams(game, 1u, 0xFFFFu);
}

// Tail call to 0x08B51898(0, 0xFFFF).
GT_FUNCTION(0x08B518E8u, func_08B518E8, Word, (Game &game)) {
    return init_or_flush_static_streams(game, 0u, 0xFFFFu);
}

// Runs the token loop over state[0xC20] (a0): returns 1 unless state[0x14] == 1; reports text between '<' tokens to
// state[0xC], dispatches '!' to 0x08B51774, '?' to 0x08B51754 and other tokens to 0x08B51BF8 (depth +-1, 0 -> 5) plus
// 0x08B518F4; codes 0 (no token), 2 (no token after '<'), 3, 4, 5 as noted.
GT_FUNCTION(0x08B51D60u, parse_markup_document, Word, (Game &game, Ptr<Object_08B51508> state)) {
    GT_FRAME(0x20u);
    if (state->mode != 1u) {
        return 1u;
    }
    u32 fresh = 1u;
    u32 position = 0u;
    s32 depth = 0;
    for (;;) {
        const Ptr<Object_08B51D60_token> token = read_next_or_mark_end(game, state->node);
        if (token == 0u) {
            return 0u;
        }
        const Ptr<Object_08B51EE8> text = state->node;
        const u32 last = text->cursor - 1u;
        s32 kind = 0;
        if (token->fC != 0u) kind = token->kind;
        if (fresh != 0u) position = last;
        fresh = 0u;
        if (kind != 0x3C) continue;
        if (depth > 0 && position != last) {
            const u32 callback = state->third_callback;
            if (callback != 0u) call_pointer(game, callback, {state->context, position, last - position});
        }
        const Ptr<Object_08B51D60_next> next = read_next_or_mark_end(game, state->node);
        if (next == 0u) {
            return 2u;
        }
        s32 next_kind = 0;
        if (next->fC != 0u) next_kind = next->kind;
        if (next_kind == 0x21) {
            if (skip_angle_bracket_tag(game, state) == 0u) {
                return 4u;
            }
        } else if (next_kind == 0x3F) {
            if (skip_to_tag_end(game, state) == 0u) {
                return 3u;
            }
        } else {
            const u32 code = read_next_tag_segment(game, state);
            if (code == 1u) {
                depth += 1;
            } else if (code == 2u) {
                depth -= 1;
            } else if (code == 0u) {
                return 5u;
            }
            parse_command_and_dispatch(game, state);
        }
        fresh = 1u;
    }
}

} // namespace gt::game

