// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_record(Game &game, u32 record) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    if (record == 0u) return;
    const u32 first = word(game, record + 4u);
    put(game, record + 4u, first - 1u);
    if (first != 1u) return;
    answer = word(game, word(game, record) + 8u);
    call_pointer(game, answer, {record});
    const u32 second = word(game, record + 8u);
    put(game, record + 8u, second - 1u);
    if (second != 1u) return;
    answer_2 = word(game, word(game, record) + 0xCu);
    call_pointer(game, answer_2, {record});
}

} // namespace

GT_FUNCTION(0x08BA42D0u, build_name_record_from_pair, Void, (Game &game, Ptr<Object_08BA42D0> pair_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_088AFB34> first_block = static_cast<u32>(operator_new(game, 0x2Cu));
    Class_08CC2F78_construct_2(game, first_block);
    put(game, frame.at(8u), first_block);
    const Ptr<Object_08BA3C50> first_record = static_cast<u32>(operator_new(game, 0x10u));
    first_record->method_table = methods_08CC0F70;
    first_record->f4 = 1u;
    first_record->f8 = 1u;
    first_record->child = first_block;
    local_C = first_record;
    ignore_variadic_arguments(game, address_of(local_C), first_block, first_block, 1u);
    const Ptr<Object_08BA42D0_control> control = pair_value->control;
    put(game, frame.at(0x14u), control);
    put(game, frame.at(0x10u), pair_value->target);
    if (control != 0u) {
        control->counter += 1u;
          // the sc's success flag
    }
    const Ptr<Object_088B0418> block = static_cast<u32>(operator_new(game, 0x68u));
    Class_08CC2FC0_construct(game, block, frame.at(0x10u), frame.at(8u));
    local_0 = block;
    const Ptr<Object_08B97770> second_record = static_cast<u32>(operator_new(game, 0x10u));
    second_record->f4 = 1u;
    second_record->child = block;
    second_record->method_table = methods_08CBFBF8;
    second_record->f8 = 1u;
    put(game, frame.at(4u), second_record);
    replace_refcounted_slot(game, frame.at(4u), block != 0u ? block + 0x20u : 0u, block);
    load_next_listed_entry(game, local_0);
    release_record(game, word(game, frame.at(4u)));
    release_record(game, word(game, frame.at(0x14u)));
    release_record(game, local_C);
}

} // namespace gt::game
