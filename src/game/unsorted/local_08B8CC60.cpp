// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// ptmf_chain(this, object, flag) with the member's two pointer-to-member offsets: r = (object->*first)(object, ...);
// then (r->*second)(r, flag & 0xFF) (tail call).
u32 ptmf_chain(Game &game, u32 self, u32 base, u32 flag_word, u32 first, u32 second) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const u32 tagged = word(game, self + first + 4u);
    const u32 function = word(game, self + first);
    const u32 object = base + static_cast<u32>(static_cast<s32>(tagged) >> 1);
    const u32 target = ((tagged & 1u) != 0u ? word(game, word(game, object) + function) : function);
    const u32 result = call_pointer(game, target, {object, base, function}).v0;
    const u32 second_tagged = word(game, self + second + 4u);
    const u32 second_function = word(game, self + second);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(second_tagged) >> 1);
    const u32 receiver = result + adjustment;
    const u32 next = ((second_tagged & 1u) != 0u ? word(game, word(game, receiver) + second_function) : second_function);
    if ((second_tagged & 1u) != 0u) {
        low_word_before(game, word(game, receiver) + second_function);
    } else {
        low_word_before(game, 0u);
    }
    frame.close();
    return call_address(game, next, {receiver, flag}).v0;
}

// guarded_init() with the member's guard, instance, factory and table: once (the guard byte clear and
// cxa_guard_acquire(&guard) granting it): o = instance(), o->+8 = table, o->+0x2C = factory(), o->+0x30 = 0,
// append_to_global_list(instance()), then cxa_guard_release(&guard) (tail call).
void guarded_init(Game &game, u32 guard, u32 instance, u32 factory, u32 table) {
    u32 guard_value = 0u;
    GT_FRAME(0x10u);
    guard_value = static_cast<u32>(s8_at(game, guard));
    if (guard_value != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    const u32 object = call_address(game, instance, {}).v0;
    const u32 made = call_address(game, factory, {}).v0;
    guard_value = table;
    put(game, object + 8u, table);
    put(game, object + 0x2Cu, made);
    put(game, object + 0x30u, 0u);
    const u32 again = call_address(game, instance, {}).v0;
    append_to_global_list(game, again);
    frame.close();
    cxa_guard_release(game, guard);
}

} // namespace

// Batch 154 rows (tools.family_rows).
GT_FUNCTION(0x08B8CC60u, Class_08CBE9C8_call_chained_member_functions_2, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08B9D1F0u, init_registrar_static_entry, Void, (Game &game)) {
    guarded_init(game, data_08D75688, 0x08B9D090u, 0x08B9BDE0u, text_08CA0104);
}

GT_FUNCTION(0x08B9D41Cu, func_08B9D41C, Void, (Game &game)) {
    guarded_init(game, data_08D75700, 0x08B9D2BCu, 0x08B9ADA8u, text_08CA0110);
}

GT_FUNCTION(0x08B9D648u, func_08B9D648, Void, (Game &game)) {
    guarded_init(game, data_08D75698, 0x08B9D4E8u, 0x08B9BED0u, text_08CA0118);
}

GT_FUNCTION(0x08B9D88Cu, func_08B9D88C, Void, (Game &game)) {
    guarded_init(game, data_08D756A0, 0x08B9D714u, 0x08B9BED0u, text_08CA0124);
}

GT_FUNCTION(0x08B9DAB8u, func_08B9DAB8, Void, (Game &game)) {
    guarded_init(game, data_08D756A8, 0x08B9D958u, 0x08B9BED0u, text_08CA012C);
}

GT_FUNCTION(0x08B9DCE4u, func_08B9DCE4, Void, (Game &game)) {
    guarded_init(game, data_08D756B0, 0x08B9DB84u, 0x08B9BED0u, text_08CA0130);
}

GT_FUNCTION(0x08B9E328u, init_eight_record_entry, Void, (Game &game)) {
    guarded_init(game, data_08D75690, 0x08B9E208u, 0x08B9BED0u, text_08CA0134);
}

GT_FUNCTION(0x08B9E5DCu, func_08B9E5DC, Void, (Game &game)) {
    guarded_init(game, data_08D756B8, 0x08B9E47Cu, 0x08B9BED0u, text_08CA015C);
}

GT_FUNCTION(0x08B9E808u, func_08B9E808, Void, (Game &game)) {
    guarded_init(game, data_08D756C0, 0x08B9E6A8u, 0x08B9BED0u, text_08CA0164);
}

GT_FUNCTION(0x08BB97B0u, func_08BB97B0, Void, (Game &game)) {
    guarded_init(game, data_08D76040, 0x08BB964Cu, 0x08BB9194u, text_08CA0B94);
}

GT_FUNCTION(0x08BB99C4u, func_08BB99C4, Void, (Game &game)) {
    guarded_init(game, data_08D76038, 0x08BB9860u, 0x08BB9194u, text_08CA0BA4);
}

GT_FUNCTION(0x08BC5250u, func_08BC5250, Void, (Game &game)) {
    guarded_init(game, data_08D76290, 0x08BC50ACu, 0x08BBD42Cu, text_08CA0DF4);
}

GT_FUNCTION(0x08BC5AE0u, func_08BC5AE0, Void, (Game &game)) {
    guarded_init(game, data_08D762A0, 0x08BC593Cu, 0x08BBD42Cu, text_08CA0E50);
}

GT_FUNCTION(0x08BC5F4Cu, func_08BC5F4C, Void, (Game &game)) {
    guarded_init(game, data_08D762A8, 0x08BC5DA8u, 0x08BBD42Cu, text_08CA0E70);
}

GT_FUNCTION(0x08BC61BCu, func_08BC61BC, Void, (Game &game)) {
    guarded_init(game, data_08D76298, 0x08BC6018u, 0x08BBD42Cu, text_08CA0E80);
}

// Templates of their families (pending members; the other members are the batch 154 rows below).
GT_FUNCTION(0x08BEB47Cu, Class_08CCDC90_call_member_chain_with_flag, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08BEE1E4u, Class_08CCE0B0_call_member_chain_2, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08BF2BC0u, Class_08CCE330_call_member_chain_with_flag, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08BF40F0u, Class_08CCE698_call_member_chain, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08BF67ACu, Class_08CCE880_call_member_pointer_chain, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08BFC02Cu, Class_08CCEC90_call_member_chain_2, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08BFDBD4u, Class_08CCEE38_call_chained_members_2, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08BFF4E0u, Class_08CCEF68_call_chained_members_2, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C004ACu, Class_08CCF0C8_run_member_pointer_chain, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C03FE4u, Class_08CCF368_call_member_chain_with_flag, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C05D14u, Class_08CCF4F0_call_member_pointer_chain, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C07AB8u, Class_08CCF6A0_call_member_pointer_chain, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C0A5A8u, Class_08CCF958_call_member_chain_with_flag, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C0BD68u, Class_08CCFC00_call_member_chain_with_flag, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C15454u, Class_08CD0350_call_chained_member_pointers, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C1D100u, func_08C1D100, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

GT_FUNCTION(0x08C1E4FCu, func_08C1E4FC, Word, (Game &game, u32 self, u32 base, u32 flag_word)) {
    return ptmf_chain(game, self, base, flag_word, 0x14u, 0x24u);
}

} // namespace gt::game
