// Functions that share the helpers of this file.
#include "gt/types/088D.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_bytes(Game &game, u32 destination, u32 source, u32 bytes) {
    u8 buffer[16];
    for (u32 done = 0u; done < bytes;) {
        const u32 chunk = bytes - done < 16u ? bytes - done : 16u;
        for (u32 i = 0u; i < chunk; ++i) buffer[i] = u8_at(game, source + done + i);
        for (u32 i = 0u; i < chunk; ++i) put8(game, destination + done + i, buffer[i]);
        done += chunk;
    }
}

} // namespace

GT_FUNCTION(0x088D2098u, unpack_record, Void, (Game &game, Ptr<u8> destination, Ptr<Object_088D2098_1> source)) {
    *destination = source->f0;
    copy_bytes(game, destination + 4u, source + 1u, 4u);
    copy_bytes(game, destination + 8u, source + 5u, 4u);
    const Ptr<Object_088D2098_head> head = source + 9u;
    copy_bytes(game, destination + 0x0Cu, head, 0xC0u);
    const u32 middle = head + 0xC0u;
    copy_bytes(game, destination + 0xCCu, middle, 0x40u);
    const u32 late = middle + 0x40u;
    copy_bytes(game, destination + 0x14Cu, late, 0xC0u);
    copy_bytes(game, destination + 0x20Cu, late + 0xC0u, 0x0Cu);
    copy_bytes(game, destination + 0x218u, late + 0xCCu, 4u);
    copy_bytes(game, destination + 0x220u, late + 0xD0u, 0x0Cu);
    copy_bytes(game, destination + 0x304u, late + 0xDCu, 0x10u);
}

} // namespace gt::game
