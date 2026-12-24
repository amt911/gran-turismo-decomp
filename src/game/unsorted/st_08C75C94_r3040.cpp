// Structured rewrites of functions from 08C75C94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C75C94_r3040 {

using namespace gt::game::structured;

// Appends up to count characters of the string *other, from position on, to the string *string and returns string. A position past
// the end of the other throws (0x08B5AEDC); a too-small or shared buffer is grown first through 0x08C75840.
void func_08C75C94(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    // Both built in place: the throw path has no epilogue, so there sp stays lowered and the s-registers keep their values.
    alignas(VisibleRegisters) unsigned char storage[sizeof(VisibleRegisters)];
    VisibleRegisters &registers = *::new (storage) VisibleRegisters(ctx);
    alignas(GuestFrame) unsigned char frame_storage[sizeof(GuestFrame)];
    GuestFrame &frame = *::new (frame_storage) GuestFrame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    registers.set(4, other);
    registers.set(3, string);
    registers.set(1, position);
    u32 source = word(rt, other);
    const u32 other_length = word(rt, source - 0xCu);
    registers.set(0, count);
    if (other_length < position) {
        {
            // ra holds the address after the jal, which is where the code goes on: loaded through a slot below the frame.
            GuestFrame scratch(ctx, 0x10u);
            SavedAndReloaded return_address(rt, ctx, scratch, {{31u, 0u}});
            put(rt, scratch.at(0u), 0x08C75D90u);
        }
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB591Cu, source, position, count});
        call(rt, ctx, 0x08C75D90u);  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = other_length - position;
    const u32 copied = count < rest ? count : rest;
    registers.set(0, copied);
    if (copied == 0u) {
        give(ctx, string);
        frame.~GuestFrame();
        registers.~VisibleRegisters();
        return;
    }
    u32 data = word(rt, string);
    const u32 new_length = copied + word(rt, data - 0xCu);
    registers.set(2, new_length);
    if (word(rt, data - 8u) < new_length || s32_at(rt, data - 4u) > 0) {
        call(rt, ctx, 0x08C75840u, {string, new_length, position, data});
        source = word(rt, other);
        data = word(rt, string);
    }
    const u32 end = data + word(rt, data - 0xCu);
    if (copied == 1u) {
        put8(rt, end, u8_at(rt, source + position));
    } else {
        call(rt, ctx, guest::memcpy, {end, source + position, copied, data});
    }
    data = word(rt, string);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, new_length);
    put8(rt, data + new_length, u8_at(rt, 0x08CDBE28u));
    give(ctx, string);
    frame.~GuestFrame();
    registers.~VisibleRegisters();
}

} // namespace st_08C75C94_r3040
} // namespace gt::game

GT_DECOMP(0x08C75C94u, gt::game::st_08C75C94_r3040::func_08C75C94, gt::ReturnKind::Word);
