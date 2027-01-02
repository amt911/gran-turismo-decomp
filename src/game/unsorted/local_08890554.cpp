// Functions that share the helpers of this file.
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 swapped(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}

void unswap_sub(Game &game, u32 address, u32 delta) {
    put(game, address, swapped(swapped(word(game, address)) + delta));
}

} // namespace

GT_FUNCTION(0x08890554u, unrelocate_file_pointers, Void, (Game &game, Ptr<Object_0888F53C> self)) {
    const Ptr<Object_0888F53C_1> header = self->header;
    const u32 stored = swapped(header->base_address);
    if (stored == 0u) {
        return;
    }
    const u32 delta = 0u - stored;
    const u32 first = swapped(header->halfword_table.f4);
    header->base_address = 0u;
    for (s32 i = 0; i < static_cast<s32>(swapped(header->halfword_table.f0)); ++i)
        unswap_sub(game, first + static_cast<u32>(i) * 0x10u + 0x8u, delta);
    const u32 second = swapped(header->word_table.f4);
    for (s32 i = 0; i < static_cast<s32>(swapped(header->word_table.f0)); ++i)
        unswap_sub(game, second + static_cast<u32>(i) * 0x20u + 0x8u, delta);
    const Ptr<Object_08890554_record> records = swapped(header->records);
    for (s32 i = 0; i < static_cast<s32>(swapped(header->record_count)); ++i) {
        const Ptr<Object_08890554_record> record = records + static_cast<u32>(i) * 0x20u;
        const u32 entries = swapped(record->f14);
        for (s32 j = 0; j < static_cast<s32>(swapped(record->entry_count)); ++j) {
            unswap_sub(game, entries + static_cast<u32>(j) * 0x10u, delta);
            unswap_sub(game, entries + static_cast<u32>(j) * 0x10u + 0x4u, delta);
        }
        unswap_sub(game, record + 0x14u, delta);
        unswap_sub(game, record + 0xCu, delta);
        unswap_sub(game, record + 0x8u, delta);
        unswap_sub(game, record + 0x4u, delta);
    }
    unswap_sub(game, header + 0xF4u, delta);
    unswap_sub(game, header + 0xECu, delta);
    unswap_sub(game, header + 0xDCu, delta);
    unswap_sub(game, header + 0xCCu, delta);
    unswap_sub(game, header + 0xBCu, delta);
    unswap_sub(game, header + 0xACu, delta);
    unswap_sub(game, header + 0xB4u, delta);
    unswap_sub(game, header + 0xA4u, delta);
    unswap_sub(game, header + 0xA0u, delta);
}

} // namespace gt::game
