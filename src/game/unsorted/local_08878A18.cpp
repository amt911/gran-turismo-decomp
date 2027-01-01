// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08BA.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Runs the shared side-effect sequence on an object and a value, selecting one of two paths.
void side_effect_sequence(Game &game, u32 self, u32 value, u32 selector) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, temporary, 4u);
    Tokenizer_start(game, &temporary, value);
    Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&temporary));
    const u32 number = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&temporary));
    shut_down_named_object(game, self, number);
    create_child_from_arguments(game, self, value, selector, 0u);
    const u32 word_at = temporary.f0;
    if (word_at - 0xCu != data_shared_empty_cell) {
        const u32 status = exchange_and_add(game, word_at - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) {
            free_memory_3(game, word_at - 0xCu);
        }
    }
}

} // namespace

// Runs the side-effect sequence with selector 0.
GT_FUNCTION(0x08878A18u, run_sequence_with_zero, Void, (Game &game, Ptr<Object_088756F0> self, u32 value)) {
    side_effect_sequence(game, self, value, 0u);
}

// Runs the side-effect sequence with selector 1.
GT_FUNCTION(0x08878AC0u, run_sequence_with_one, Void, (Game &game, Ptr<Object_088756F0> self, u32 value)) {
    side_effect_sequence(game, self, value, 1u);
}

// Calls a member through a possibly adjusted this pointer, then releases the block at +0x2C.
GT_FUNCTION(0x08BAF064u, invoke_callback_and_clear_child, Word, (Game &game, Ptr<Object_088AFBA4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BAF064_block> block = self->block;
    if (block != 0u) retain_block(game, block);
    const u32 adjustment = self->selector;
    const u32 base = self->base;
    const Ptr<Object_08BAF064_this_pointer> this_pointer = base + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
    u32 function = self->method_offset;
    if ((adjustment & 1u) != 0u) {
        function = word(game, this_pointer->method_table + function);
        low_word_before(game, this_pointer);
    } else {
        low_word_before(game, 0u);
    }
    call_address(game, function, {this_pointer});
    u32 result = self->voice_active;
    if (result == 0u) {
        result = clear_child_four_words(game, self);
        self->child = 0u;
    }
    if (block != 0u) {
        if (!count_down(game, block + 4u)) return 1u;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return 1u;
        frame.close();
        return call_slot(game, block, 0xCu, {block}).v0;
    }
    return result;
}

} // namespace gt::game
