// Main-session batch 704 (draft-only, unverified): two functions drafted by hand from tools.disasm.
// 0x088072F8 (4640 bytes, 1160 insns) was NOT drafted: it is a straight-line sequence of ~40 identical
// "string key, 0x38/0x44 object, vtable store, map insert" expansions plus two other variants, i.e. ~400
// guest calls with ~1600 distinct constants; transcribed without a gate run it would be a coin flip, so it
// stays for a batch where the verifier can iterate on it.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the
// synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_704 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08AA15C0 (a0 = the object the caller owns): allocates a 0x7C-byte record (0x08A5BC20(0x7C, 4)) and
// wraps it (0x08A8E85C), hands it to 0x08A8C1D4 through the frame word at 0x10, then builds two strings
// from the literals 0x08C8FBD8 / 0x08CB2A58 with the spare bytes at +3 / +2 and, when the word at frame
// +0xC (resp. +8) is not the shared-empty header 0x08D74FD0, releases it (0x08B60804(ptr-4, -1) and, on a
// non-positive answer, 0x08B8542C(ptr-0xC, ...)). The object at frame +0x14 drives two virtual calls:
// vtable slot 0xDC(a0, 0) then slot 0xD8(a0), whose answers go to 0x08A950D0(frame+4, first, second, 0x10)
// with the value at frame+4; the caller's own object is released when it is not that frame address. Five
// destructors (0x08A5B9EC) end it: frame+4, +0x34, +0x1C, +0x18, +0x14 — v0 is the last one's answer.

// 0x08B931BC (a0 = vector, a1 = position, a2 = count, a3 = value): libstdc++ vector insert of `count`
// copies of the 8-byte *a3 at `position`; fields +0 begin, +4 end, +8 end_of_storage.
//   tail room (end_of_storage - end) >> 3 >= count: copy the value into the frame (0xC / 0x10) and either
//   shift [position, end - count) up by count*8 (count < end - position, loop at 0x08B93270, when the
//   object below is 0x08B8E770) or construct at end and copy [position, old end) up; either way the fill
//   call 0x08B92974(position, position + count*8, &frame+0xC) ends it.
//   no room: 0x08B35DA0(8 * (size + min(size, count)), or -8 on the overflow path) is the new buffer;
//   0x08B92B58 copies the head and the tail around it, 0x08B92B90 constructs the inserted run, 0x08B8E584
//   destroys the old range, 0x08B35254 frees it; v0 = end_of_storage = buffer + bytes.
// v0 is left untouched (the caller's) when count is 0, as in the asm.
void func_08B931BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 vector = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    if (count == 0u) return;
    put(rt, frame.at(0x20), count);

    const u32 end = word(rt, vector + 4u);
    const u32 storage = word(rt, vector + 8u);
    const u32 room = static_cast<u32>(static_cast<s32>(storage - end) >> 3);
    if (room < count) {
        const u32 begin = word(rt, vector);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        put(rt, frame.at(8), size);
        if (0x1FFFFFFFu - size < count) call(rt, ctx, 0x08B5ADDCu, {0x08C9F600u});
        const u32 grown_by = size < count ? size : count;
        const u32 total = size + grown_by;
        u32 bytes = 0u;
        u32 buffer = 0u;
        if (total < size) {
            bytes = 0xFFFFFFF8u;
            buffer = call(rt, ctx, 0x08B35DA0u, {bytes});
        } else if (total != 0u) {
            bytes = total << 3;
            buffer = call(rt, ctx, 0x08B35DA0u, {bytes});
        }
        const u32 head = call(rt, ctx, 0x08B92B58u, {word(rt, vector), position, buffer, frame.at(3)});
        call(rt, ctx, 0x08B92B90u, {head, count, value, frame.at(2)});
        const u32 tail = call(rt, ctx, 0x08B92B58u,
                              {position, word(rt, vector + 4u), head + (count << 3), frame.at(1)});
        call(rt, ctx, 0x08B8E584u, {word(rt, vector), word(rt, vector + 4u), frame.at(0)});
        const u32 old = word(rt, vector);
        const u32 new_storage = buffer + bytes;
        if (old != 0u) call(rt, ctx, 0x08B35254u, {old});
        put(rt, vector + 8u, new_storage);
        put(rt, vector + 4u, tail);
        put(rt, vector, buffer);
        ctx.gpr[2] = new_storage;
        return;
    }

    const u32 after = static_cast<u32>(static_cast<s32>(end - position) >> 3);
    put(rt, frame.at(0xCu), word(rt, value));
    put(rt, frame.at(0x10), word(rt, value + 4u));
    if (count < after) {
        call(rt, ctx, 0x08B8E770u, {end - (count << 3), end, end, frame.at(6)});
        const u32 copies = word(rt, frame.at(0x20));
        const u32 moved = end - (copies << 3);
        const s32 items = static_cast<s32>(moved - position) >> 3;
        put(rt, vector + 4u, word(rt, vector + 4u) + (copies << 3));
        u32 destination = end;
        u32 source = moved;
        for (s32 done = 0; done < items; ++done) {
            const u32 low = word(rt, source - 8u);
            const u32 high = word(rt, source - 4u);
            destination -= 8u;
            source -= 8u;
            put(rt, destination, low);
            put(rt, destination + 4u, high);
        }
        call(rt, ctx, 0x08B92974u, {position, position + (copies << 3), frame.at(0xCu)});
        return;
    }

    call(rt, ctx, 0x08B92BF8u, {end, count - after, frame.at(0xCu), frame.at(5)});
    const u32 new_end = word(rt, vector + 4u) + ((word(rt, frame.at(0x20)) - after) << 3);
    put(rt, vector + 4u, new_end);
    call(rt, ctx, 0x08B92BC0u, {position, end, new_end, frame.at(4)});
    put(rt, vector + 4u, word(rt, vector + 4u) + (after << 3));
    call(rt, ctx, 0x08B92974u, {position, end, frame.at(0xCu)});
}
} // namespace
} // namespace new_batch_main_704
} // namespace gt::game

#define NEW704(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_704::name, gt::ReturnKind::kind)
NEW704(0x08B931BCu, func_08B931BC, Word);
