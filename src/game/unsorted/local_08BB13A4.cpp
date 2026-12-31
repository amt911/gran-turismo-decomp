// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// copy_words(first, last, out): std::copy of the words [first, last) to out, skipping the store while out is null (out
// still advances); the end of out back.
u32 copy_words(Game &game, u32 from, u32 last, u32 out) {
    u32 answer = 0u;
    if (from != last) {
        u32 next = from;
        do {
            next += 4u;
            if (out != 0u) {
                answer = word(game, from);
                put(game, out, answer);
            }
            from = next;
            out += 4u;
        } while (last != next);
    }
    return out;
}

} // namespace

GT_FUNCTION(0x08BB13A4u, copy_words_for_vector_insert, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08BB1CACu, copy_words_2, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08BB1CDCu, copy_words_for_pool_vector_insert, Word, (Game &game, u32 from, Ptr<Object_08BB1CDC_1> last, Ptr<Object_08BB1B8C> out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08BF90D4u, copy_words_for_vector_growth, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08BF91E8u, copy_words_for_fill_insert, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08C0A870u, func_08C0A870, Word, (Game &game, u32 from, Ptr<Object_08C0A860_1> last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08C1FC10u, copy_word_range_for_vector_insert, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08C2AA90u, copy_vector_word_range, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08C2AAD0u, func_08C2AAD0, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08C2BF70u, func_08C2BF70, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08C3F618u, copy_words_3, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08C46F64u, copy_words_4, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

GT_FUNCTION(0x08C46FE4u, func_08C46FE4, Word, (Game &game, u32 from, u32 last, u32 out)) {
    return copy_words(game, from, last, out);
}

} // namespace gt::game
