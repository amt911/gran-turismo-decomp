// Functions that share the helpers of this file.
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_put_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 i = 0; i < 4u; ++i) {
        put8(rt, address + i, (value >> (8u * i)) & 0xFFu);
    }
}

void copy_bytes(Runtime &rt, u32 source, u32 destination, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        put8(rt, destination + i, u8_at(rt, source + i));
    }
}

} // namespace

// Two unaligned copies of a 128-byte table and an 8-word pointer table, then a constructor and a tail call.
GT_FUNCTION(0x08A151FCu, func_08A151FC, Word, (Game &game, u32 arg0)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 obj = func_08A5BC20(game, 0x1B0u, 4u);
    func_08A2A154(game, obj);
    put(game, obj, 0x08CD04B0u);
    const u32 s2 = obj + 0x18u;
    func_08A1A914(game, s2);
    func_08B28D34(game, obj + 0xACu);
    func_08B28D34(game, obj + 0xD8u);

    const u32 s1 = obj + 0x10Du;
    put(game, obj + 0x104u, 0u);
    put(game, obj + 0x108u, 0u);
    put8(game, obj + 0x10Cu, 0u);
    copy_bytes(game, 0x08C8E2B0u, s1, 0x80u);

    const u32 table = 0x08C8E290u;
    own_put_unaligned(game, obj + 0x18Du, word(game, table));
    own_put_unaligned(game, obj + 0x191u, word(game, table + 0x4u));
    own_put_unaligned(game, obj + 0x195u, word(game, table + 0x8u));
    own_put_unaligned(game, obj + 0x199u, word(game, table + 0xCu));
    own_put_unaligned(game, obj + 0x19Du, word(game, table + 0x10u));
    own_put_unaligned(game, obj + 0x1A1u, word(game, table + 0x14u));
    own_put_unaligned(game, obj + 0x1A5u, word(game, table + 0x18u));
    own_put_unaligned(game, obj + 0x1A9u, word(game, table + 0x1Cu));
    gt_libc_memset(game, s1, 0u, 0x80u);
    gt_libc_memset(game, obj + 0x18Du, 0u, 0x20u);
    func_08B7C830(game, s1, 0x08CA9A84u, 0x80u);
    put(game, obj + 0x14u, s2);

    put(game, sp, obj);  // delay slot of the call below
    return func_08A2A218(game, arg0, sp);
}

} // namespace gt::game
