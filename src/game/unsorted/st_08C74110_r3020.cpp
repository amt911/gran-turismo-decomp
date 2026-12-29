// Structured rewrites of functions from 08C74110 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C74110_r3020 {

using namespace gt::game::structured;

namespace {

// Register values that stay after the function: a throw leaves without this function's epilogue.
union KeptRegisters_r3020 {
    explicit KeptRegisters_r3020(AllegrexContext &ctx) : registers(ctx) {}
    ~KeptRegisters_r3020() {}
    VisibleRegisters registers;
};

} // namespace

// Compares count characters of the string (argument 0 points to its data, length at data-0xC) from position with the C string
// text: returns memcmp's answer, or compared length - text length when that is 0. A position past the end throws.
void func_08C74110(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 text = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {31u, 0x34u}});
    const u32 data = word(rt, string);
    put(rt, frame.at(0x10u), count);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        KeptRegisters_r3020 kept(ctx);
        kept.registers.set(2, position);
        kept.registers.set(3, text);
        kept.registers.set(4, data);
        give(ctx, 1u);
        gt::throw_call(frame, ctx, 0x08B5AEDCu, 0x08C741BCu, {text_08CB5830});  // the out-of-range throw: does not return
        return;
    }
    VisibleRegisters registers(ctx);
    registers.set(2, position);
    registers.set(3, text);
    registers.set(4, data);
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0x10u), cut);
    registers.set(0, cut);
    const u32 text_length = call(rt, ctx, guest::strlen, {text, position, count, text});
    put(rt, frame.at(0u), text_length);
    const u32 shorter = word(rt, frame.at(text_length < cut ? 0u : 0x10u));  // reread from the stack
    const u32 difference = cut - text_length;
    registers.set(1, text_length);
    registers.set(0, difference);
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, text, shorter});
    give(ctx, answer == 0u ? difference : answer);
}

} // namespace st_08C74110_r3020
} // namespace gt::game

GT_DECOMP(0x08C74110u, gt::game::st_08C74110_r3020::func_08C74110, gt::ReturnKind::Word);
