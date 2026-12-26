// Functions that share the helpers of this file.
#include "gt/functions/08A4.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Unless bit 0x200 of self->flags (+0x58) is set, clears self +0x28, prints `first` with a stacked copy of the six words
// (0x08A4D79C) and restores self +0x3C. Returns self +0x28 after the print, or 0 when skipped.
GT_FUNCTION(0x08A4DAA0u, func_08A4DAA0, Float, (Game &game, u32 self, u32 first, u32 w0, u32 w1, u32 w2, u32 w3, u32 w4, u32 w5)) {
    Frame frame(game, 0x40u);
    const Saved saved_registers(game, frame, {{17u, 0x14u}, {31u, 0x18u}, {16u, 0x10u}});
    const u32 block = frame.at(0x28u);
    const u32 words[6] = {w0, w1, w2, w3, w4, w5};
    for (u32 i = 0u; i < 6u; ++i) put(game, block + i * 4u, words[i]);
    if ((word(game, self + 0x58u) & 0x200u) != 0u) return 0.0f;
    VisibleRegisters visible(game);
    const u32 kept = word(game, self + 0x3Cu);
    visible.set(0u, kept);
    visible.set(1u, self);
    put_float(game, self + 0x28u, 0.0f);
    put(game, frame.at(0u), block);
    func_08A4D79C(game, self, first, block, 0u, 1u);
    const float result = float_at(game, self + 0x28u);
    put(game, self + 0x3Cu, kept);
    return result;
}

// Lists entries in a stack buffer (0x08ADE2B4) and hands them to 0x08AE0F64 with the level, clamped to [-0x80, 0x80]
// and converted, and the float scale.
GT_FUNCTION(0x08AE16ECu, func_08AE16EC, Void, (Game &game, u32 level, float scale)) {
    Frame frame(game, 0x30u);
    const SavedAndReloaded saved(game, frame, {{30u, 0x18u}, {31u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    const SavedFloats floats(game, frame, 0x20u, 1u);
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    visible.set(0u, level);
    func_08AEB808(game);
    VariableFrame buffer(game, 0u);
    const u32 entries = buffer.alloca_bytes(word(game, 0x08D4069Cu) * 4u, 0xFu, 4u);
    const u32 count = func_08ADE2B4(game, entries, 0u);
    visible.set(1u, count);
    func_08AEB82C(game);
    const s32 value = signed_of(level);
    const s32 clamped = value < -0x80 ? -0x80 : (value < 0x80 ? value : 0x80);
    visible.set(0u, entries);
    const u32 converted = func_08ADFC5C(game, static_cast<u32>(clamped));
    func_08AE0F64(game, entries, signed_of(count), converted, scale);
}

// Returns record `index` (0x60B0 bytes each) of the table at 0x08D41AD0 when it is in range and its byte +0x3A is zero;
// otherwise logs when `complain` is set and bit 0 of 0x08CDFB3C is set, and returns 0.
GT_FUNCTION(0x08AEDA20u, func_08AEDA20, Word, (Game &game, u32 index, u32 complain)) {
    const u32 extra0 = later_argument(game, 6u);
    const u32 extra1 = later_argument(game, 7u);
    constexpr u32 kBlock = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    const Saved saved(game, frame, {{31u, 0x0u}});
    if (signed_of(index) >= 0 && signed_of(index) <= signed_of(word(game, kBlock + 0x47Cu) - 1u)) {
        const u32 record = word(game, kBlock + 0x478u) + index * 0x60B0u;
        if (record != 0u && u8_at(game, record + 0x3Au) == 0u) return record;
    }
    if (complain != 0u && (word(game, 0x08CDFB3Cu) & 1u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0x9D4u, 0x08C92334u, complain, index, extra0, extra1);
    }
    return 0u;
}

// Allocates unit * (width rounded up to 64) * height bytes, unit 4 for kind 3 else 2, and describes the block in the object.
// Returns 1 when the block was allocated, else 0.
GT_FUNCTION(0x08B52870u, func_08B52870, Word, (Game &game, u32 object, u32 width, u32 height, u32 kind)) {
    Frame frame(game, 0x20u);
    const SavedAndReloaded callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    VisibleRegisters visible(game);
    visible.set(0u, object);
    visible.set(1u, height);
    visible.set(2u, width);
    visible.set(3u, kind);
    const u32 unit = kind == 3u ? 4u : 2u;
    const u32 stride = (width + 0x3Fu) & ~0x3Fu;
    const u32 block = func_08B59AC8(game, unit * stride * height);
    put(game, object, block);
    if (block == 0u) return 0u;
    put(game, object + 0x1Cu, height);
    put(game, object + 4u, kind);
    put(game, object + 0x18u, width);
    put(game, object + 8u, width);
    put(game, object + 0xCu, height);
    put(game, object + 0x10u, 0u);
    put(game, object + 0x14u, 0u);
    return 1u;
}

} // namespace gt::game
