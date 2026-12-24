// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CA2BC {

using namespace gt::game::structured;

namespace {

// Copies `count` bytes (a multiple of 16) from `source` to `destination` sixteen bytes at a time, reading the source
// and writing the destination with unaligned word accesses; for aligned source and destination a plain word loop.
static void copy_bytes_r276(Runtime &rt, u32 destination, u32 source, u32 count) {
    const u32 end = source + count;
    if (((source | destination) & 3u) == 0u) {
        while (source != end) {
            const u32 w0 = word(rt, source);
            const u32 w1 = word(rt, source + 4u);
            const u32 w2 = word(rt, source + 8u);
            const u32 w3 = word(rt, source + 0xCu);
            put(rt, destination, w0);
            put(rt, destination + 4u, w1);
            put(rt, destination + 8u, w2);
            put(rt, destination + 0xCu, w3);
            source += 16u;
            destination += 16u;
        }
        return;
    }
    while (source != end) {
        const u32 w0 = unaligned_word(rt, source);
        const u32 w1 = unaligned_word(rt, source + 4u);
        const u32 w2 = unaligned_word(rt, source + 8u);
        const u32 w3 = unaligned_word(rt, source + 0xCu);
        put_unaligned(rt, destination, w0);
        put_unaligned(rt, destination + 4u, w1);
        put_unaligned(rt, destination + 8u, w2);
        put_unaligned(rt, destination + 0xCu, w3);
        source += 16u;
        destination += 16u;
    }
}

} // namespace

// (self, value): scales the float argument by 1/1000 then by 1/0.0167 and adds the increment at +0x154 into +0xCC
// and, multiplied by the scaled rate, into +0xD4.
void func_088CF2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    float scaled = float_argument(ctx, 0);
    scaled = scaled / float_of(0x447A0000u);
    const float increment = float_at(rt, self + 0x154u);
    const float first = float_at(rt, self + 0xCCu);
    const float second = float_at(rt, self + 0xD4u);
    put_float(rt, self + 0xCCu, first + increment);
    scaled = scaled / float_of(0x3C88AB7Cu);
    put_float(rt, self + 0xD4u, second + increment * scaled);
}

// (self, destination): size = 0x088D4800(self); when size > 0x82 memset(destination, 0, size); copies 0x60 bytes, then
// (after re-reading *(self)) 0x20 bytes and two bytes from *(self) to destination; v0 = destination + size.
void func_088D53FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = call(rt, ctx, 0x088D4800u, {self});
    if (signed_of(size - 0x82u) > 0) call(rt, ctx, guest::memset, {destination, 0u, size});
    u32 source = word(rt, self);
    copy_bytes_r276(rt, destination, source, 0x60u);
    source = word(rt, self);
    copy_bytes_r276(rt, destination + 0x60u, source + 0x60u, 0x20u);
    put8(rt, destination + 0x80u, u8_at(rt, source + 0x80u));
    put8(rt, destination + 0x81u, u8_at(rt, source + 0x81u));
    give(ctx, destination + size);
}

} // namespace st_088CA2BC
} // namespace gt::game

GT_DECOMP(0x088CF2E0u, gt::game::st_088CA2BC::func_088CF2E0, gt::ReturnKind::Word);
GT_DECOMP(0x088D53FCu, gt::game::st_088CA2BC::func_088D53FC, gt::ReturnKind::Word);
