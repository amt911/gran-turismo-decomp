// Functions that share the helpers of this file.
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reads one cached byte of an object field pair (two words at self + key); returns -1 when both words are -1.
u32 cached_byte(Game &game, u32 self, u32 key, u32 out, bool signed_result, u32 frame_size) {
    Frame frame(game, frame_size);
    if (word(game, self + key) == 0xFFFFFFFFu && word(game, self + key + 4u) == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    const u32 container = SpecDB_instance(game);
    const u32 low = word(game, self + key);
    const u32 high = word(game, self + key + 4u);
    load_record_by_key(game, container, 0u, low, high, frame.at(0u));
    if (signed_result) return static_cast<u32>(s8_at(game, frame.at(out)));
    return u8_at(game, frame.at(out));
}

} // namespace

// Reads the cached byte at offset 0x2 of field pair 0x18 of self.
GT_FUNCTION(0x08932E00u, func_08932E00, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x18u, 0x2u, false, 0x20u);
}

// Reads the cached byte at offset 0x2 of field pair 0x20 of self.
GT_FUNCTION(0x08932E60u, func_08932E60, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x20u, 0x2u, false, 0x20u);
}

// Reads the signed cached byte at offset 0x1A of field pair 0x48 of self.
GT_FUNCTION(0x08932EC0u, get_cached_signed_byte, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x48u, 0x1Au, true, 0xB0u);
}

// Reads the cached byte at offset 0xE of field pair 0x38 of self.
GT_FUNCTION(0x08932F20u, func_08932F20, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x38u, 0xEu, false, 0x30u);
}

// Reads the cached byte at offset 0x2 of field pair 0x50 of self.
GT_FUNCTION(0x08932F80u, func_08932F80, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x50u, 0x2u, false, 0x30u);
}

// Reads the cached byte at offset 0xA of field pair 0x78 of self.
GT_FUNCTION(0x08932FE0u, func_08932FE0, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x78u, 0xAu, false, 0x30u);
}

// Reads the cached byte at offset 0x2 of field pair 0xD8 of self.
GT_FUNCTION(0x08933040u, func_08933040, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0xD8u, 0x2u, false, 0x30u);
}

// Reads the cached byte at offset 0x2 of field pair 0xE0 of self.
GT_FUNCTION(0x089330A0u, func_089330A0, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0xE0u, 0x2u, false, 0x20u);
}

// Reads the cached byte at offset 0x4 of field pair 0x70 of self.
GT_FUNCTION(0x08933100u, func_08933100, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x70u, 0x4u, false, 0x20u);
}

// Reads the cached byte at offset 0x6 of field pair 0x80 of self.
GT_FUNCTION(0x08933160u, func_08933160, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x80u, 0x6u, false, 0x20u);
}

// Reads the cached byte at offset 0x6 of field pair 0x88 of self.
GT_FUNCTION(0x089331C0u, func_089331C0, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x88u, 0x6u, false, 0x20u);
}

// Reads the cached byte at offset 0x6 of field pair 0x90 of self.
GT_FUNCTION(0x08933220u, func_08933220, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x90u, 0x6u, false, 0x20u);
}

// Reads the cached byte at offset 0x6 of field pair 0x98 of self.
GT_FUNCTION(0x08933280u, func_08933280, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0x98u, 0x6u, false, 0x20u);
}

// Reads the cached byte at offset 0x8 of field pair 0xA0 of self.
GT_FUNCTION(0x089332E0u, func_089332E0, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0xA0u, 0x8u, false, 0x20u);
}

// Reads the cached byte at offset 0x8 of field pair 0xA8 of self.
GT_FUNCTION(0x08933340u, func_08933340, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0xA8u, 0x8u, false, 0x30u);
}

// Reads the cached byte at offset 0x2 of field pair 0xB8 of self.
GT_FUNCTION(0x08933400u, func_08933400, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0xB8u, 0x2u, false, 0x20u);
}

// Reads the cached byte at offset 0x2 of field pair 0xC0 of self.
GT_FUNCTION(0x08933460u, func_08933460, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0xC0u, 0x2u, false, 0x20u);
}

// Reads the cached byte at offset 0x6 of field pair 0xD0 of self.
GT_FUNCTION(0x089334C0u, func_089334C0, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0xD0u, 0x6u, false, 0x20u);
}

// Reads the cached byte at offset 0x4 of field pair 0xF0 of self.
GT_FUNCTION(0x08933520u, func_08933520, Word, (Game &game, u32 self)) {
    return cached_byte(game, self, 0xF0u, 0x4u, false, 0x20u);
}

} // namespace gt::game
