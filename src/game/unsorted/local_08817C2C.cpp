// Functions that share the helpers of this file.
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void put_byte(Game &game, u32 address, u8 value) {
    put8(game, address, value);
}

} // namespace

// --- 100 records copied from an array into this (a0 = this, a1 = the source) ---------------------------------------------
// 0x08817C2C: 0x08817988(this, source) and 0x08817960(this) prepare it, the source's word 0 goes to this's, and its word +4
// is a signed count. For each of 100 indices below that count the 0x94-byte record at source + 8 + index * 0x94 is copied to
// the local, and to this + 0x14 + word(this + 8) * 0x94; then 0x08B89DD4(this + 4, 1) runs. v0 = source + 8 + 0x94 * 100.
GT_FUNCTION(0x08817C2Cu, load_records_from_array, Word, (Game &game, Ptr<Object_08817C2C> self, Ptr<Object_08817C2C_1> source)) {
    GT_FRAME(0xC0u);
    const u32 local = frame.at(4u);
    func_08817988(game, pointer_cast<Object_08817988>(self));
    store_queried_value(game, address_of(self->queried_value));
    self->queried_value = source->f0;
    const s32 count = static_cast<s32>(source->count);
    const u32 entries = source + 8u;
    for (u32 index = 0u; index != 0x64u; ++index) {
        if (static_cast<s32>(index) < count) {
            for (u32 byte = 0u; byte < 0x94u; ++byte) {
                put_byte(game, local + byte, static_cast<u8>(u8_at(game, (entries + index * 0x94u + byte))));
            }
            const u32 target = self + 4u + self->record_ring.write_position * 0x94u + 0x10u;
            for (u32 byte = 0u; byte < 0x94u; ++byte) put_byte(game, target + byte, static_cast<u8>(u8_at(game, (local + byte))));
            add_ring_entries(game, address_of(self->record_ring), 1u);
        }
    }
    return entries + 0x94u * 0x64u;
}

} // namespace gt::game
