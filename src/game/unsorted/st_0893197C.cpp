// Structured rewrites of functions from 0893197C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893197C {

using namespace gt::game::structured;

// Returns the signed byte at `index` (argument 1) of the table at 0x08C8B25C.
void func_0893197C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 1);
    give(ctx, static_cast<u32>(s8_at(rt, 0x08C8B25Cu + index)));
}

// Returns byte `index` (argument 1) of the array at +0x78 of the data at object+4, or 0 for an index of 16 or more.
void func_08931ADC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 value = 0u;
    if (signed_of(index) < 16) value = u8_at(rt, word(rt, object + 4u) + index + 0x78u);
    give(ctx, value);
}

// Returns halfword `index` (argument 1, signed) of the array at +0x38 of the data at object+4, or 0 for an index of 16 or more.
void func_08931AFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    s32 value = 0;
    if (signed_of(index) < 16) value = s16_at(rt, word(rt, object + 4u) + index * 2u + 0x38u);
    give(ctx, static_cast<u32>(value));
}

// Sets the two 64-bit fields at +8 and +0x10 of the object to all ones and goes on in 0x08931B20.
void func_08931B58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 all_ones = 0xFFFFFFFFu;
    put(rt, object + 0x10u, all_ones);
    put(rt, object + 0x14u, all_ones);
    put(rt, object + 8u, all_ones);
    put(rt, object + 0xCu, all_ones);
    give_pair(ctx, all_ones, all_ones);
    tail_call(ctx, 0x08931B20u, {object});
}

// Returns 1 unless the 64-bit field at object+8 is all ones.
void func_089324B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const bool all_ones = word(rt, object + 8u) == 0xFFFFFFFFu && word(rt, object + 0xCu) == 0xFFFFFFFFu;
    give(ctx, all_ones ? 0u : 1u);
}

// Returns 1 unless the 64-bit field at object+0x100 is all ones.
void func_08932570(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const bool all_ones = word(rt, object + 0x100u) == 0xFFFFFFFFu && word(rt, object + 0x104u) == 0xFFFFFFFFu;
    give(ctx, all_ones ? 0u : 1u);
}

// Looks up the 64-bit id at object+0x100 (argument 1 selects what for) and returns byte 6 of the 16-byte record that
// 0x08936584 fills; -1 when the id is all ones.
void func_08933580(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, object + 0x100u) == 0xFFFFFFFFu && word(rt, object + 0x104u) == 0xFFFFFFFFu) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 table = call(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
    const u32 selector = argument(ctx, 1);  // a1 as 0x089363FC leaves it
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08936584u, {table, selector, word(rt, object + 0x100u), word(rt, object + 0x104u), record});
    give(ctx, u8_at(rt, record + 6u));
}

// Returns 1 when the 64-bit field at object+0xE8 is all ones.
void func_08933844(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const bool all_ones = word(rt, object + 0xE8u) == 0xFFFFFFFFu && word(rt, object + 0xECu) == 0xFFFFFFFFu;
    give(ctx, all_ones ? 1u : 0u);
}

// Returns 1 when the 64-bit field at object+0xF8 is all ones.
void func_08933868(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const bool all_ones = word(rt, object + 0xF8u) == 0xFFFFFFFFu && word(rt, object + 0xFCu) == 0xFFFFFFFFu;
    give(ctx, all_ones ? 1u : 0u);
}

// Takes the block held by the global at 0x08CF2968, clears the global and passes the block on to 0x08B64654.
void func_0893388C(Runtime &rt, AllegrexContext &ctx) {
    const u32 global = 0x08CF2968u;
    const u32 block = word(rt, global);
    put(rt, global, 0u);
    give(ctx, 0x08CF0000u);  // the high half of the global's address
    tail_call(ctx, 0x08B64654u, {block});
}

// Has 0x08935D44 fill a record on the stack for its first two arguments and returns the word at +0x14 of it.
void func_08935F44(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08935D44u, {argument(ctx, 0), argument(ctx, 1), record});
    give(ctx, word(rt, record + 0x14u));
}

// Calls 0x08936154(object, i, i) for the signed byte i at object+0x10, unless i is -1.
void func_08936184(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 index = s8_at(rt, object + 0x10u);
    give(ctx, 0u);
    if (index != -1) {
        const u32 slot = static_cast<u32>(index);
        tail_call(ctx, 0x08936154u, {object, slot, slot});
    }
}

} // namespace st_0893197C
} // namespace gt::game

GT_DECOMP(0x0893197Cu, gt::game::st_0893197C::func_0893197C, gt::ReturnKind::Word);
GT_DECOMP(0x08931ADCu, gt::game::st_0893197C::func_08931ADC, gt::ReturnKind::Word);
GT_DECOMP(0x08931AFCu, gt::game::st_0893197C::func_08931AFC, gt::ReturnKind::Word);
GT_DECOMP(0x08931B58u, gt::game::st_0893197C::func_08931B58, gt::ReturnKind::Word);
GT_DECOMP(0x089324B4u, gt::game::st_0893197C::func_089324B4, gt::ReturnKind::Word);
GT_DECOMP(0x08932570u, gt::game::st_0893197C::func_08932570, gt::ReturnKind::Word);
GT_DECOMP(0x08933580u, gt::game::st_0893197C::func_08933580, gt::ReturnKind::Word);
GT_DECOMP(0x08933844u, gt::game::st_0893197C::func_08933844, gt::ReturnKind::Word);
GT_DECOMP(0x08933868u, gt::game::st_0893197C::func_08933868, gt::ReturnKind::Word);
GT_DECOMP(0x0893388Cu, gt::game::st_0893197C::func_0893388C, gt::ReturnKind::Word);
GT_DECOMP(0x08935F44u, gt::game::st_0893197C::func_08935F44, gt::ReturnKind::Word);
GT_DECOMP(0x08936184u, gt::game::st_0893197C::func_08936184, gt::ReturnKind::Word);
