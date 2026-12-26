// Functions that share the helpers of this file.
#include "gt/functions/0881.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void put_byte(Runtime &rt, u32 address, u8 value) {
    put8(rt, address, value);
}

} // namespace

// --- 100 records copied from an array into this (a0 = this, a1 = the source) ---------------------------------------------
// 0x08817C2C: 0x08817988(this, source) and 0x08817960(this) prepare it, the source's word 0 goes to this's, and its word +4
// is a signed count. For each of 100 indices below that count the 0x94-byte record at source + 8 + index * 0x94 is copied to
// the local, and to this + 0x14 + word(this + 8) * 0x94; then 0x08B89DD4(this + 4, 1) runs. v0 = source + 8 + 0x94 * 100.
GT_FUNCTION(0x08817C2Cu, func_08817C2C, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0xC0u);
    const u32 local = frame.at(4u);
    func_08817988(game, self);
    func_08817960(game, self);
    put(game, self, word(game, source));
    const s32 count = static_cast<s32>(word(game, source + 4u));
    const u32 entries = source + 8u;
    for (u32 index = 0u; index != 0x64u; ++index) {
        if (static_cast<s32>(index) < count) {
            for (u32 byte = 0u; byte < 0x94u; ++byte) {
                put_byte(game, local + byte, static_cast<u8>(u8_at(game, (entries + index * 0x94u + byte))));
            }
            const u32 target = self + 4u + word(game, self + 8u) * 0x94u + 0x10u;
            for (u32 byte = 0u; byte < 0x94u; ++byte) put_byte(game, target + byte, static_cast<u8>(u8_at(game, (local + byte))));
            func_08B89DD4(game, self + 4u, 1u);
        }
    }
    return entries + 0x94u * 0x64u;
}

} // namespace gt::game
