// Structured rewrites of functions from 0899CB44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899CB44 {

using namespace gt::game::structured;

// Rebuilds the container at this+0x28 (a {begin, end} pair at +0x14/+0x18, closed and one larger) into a scratch vector,
// installs this+0x1C as its first word and hands it to the virtual slot 0xCC of the object at this+0x24; returns 1.
// Returns 1 early when the virtual slot 0x10C of *this or this+0x24 is zero.
void func_0899CB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    // the callee leaves a1 in place; the calls that follow pass it explicitly
    auto invoke = [&](u32 target, std::initializer_list<u32> arguments) {
        return call(rt, ctx, target, arguments);
    };

    if (invoke(word(rt, word(rt, self) + 0x10Cu), {self}) == 0u) {
        give(ctx, 1u);
        return;
    }
    if (word(rt, self + 0x24u) == 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 source = self + 0x28u;
    u32 object = word(rt, source);
    if (object == 0u) (void)invoke(0x08A5BB7Cu, {0x08CA483Cu});
    const u32 last_index = static_cast<u32>(signed_of(word(rt, object + 0x18u) - word(rt, object + 0x14u)) >> 2);
    const u32 count = last_index + 1u;
    const u32 bytes = count * 4u;

    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    const u32 block = invoke(0x08A5BC20u, {bytes, 4u});
    put(rt, frame.at(0x1Cu), block + bytes);
    put(rt, frame.at(0x14u), block);
    put(rt, frame.at(0x18u), block);
    (void)invoke(0x08A76AA0u, {frame.at(4u)});
    (void)invoke(0x08B85AF4u, {block, count, frame.at(4u), frame.at(1u)});
    (void)invoke(0x08A5B9ECu, {frame.at(4u)});

    const u32 begin = word(rt, frame.at(0x14u));
    put(rt, frame.at(0x18u), begin + bytes);
    put(rt, frame.at(8u), word(rt, self + 0x1Cu));
    (void)invoke(0x08A76AACu, {frame.at(0xCu), frame.at(8u)});
    if (begin != frame.at(0xCu)) (void)invoke(0x08A5BAD8u, {begin, word(rt, frame.at(0xCu))});
    (void)invoke(0x08A5B9ECu, {frame.at(0xCu)});

    if (last_index != 0u) {
        u32 index = 0u;
        u32 cursor = 4u;
        do {
            const u32 vector = word(rt, source);
            const u32 to = word(rt, frame.at(0x14u)) + cursor;
            const u32 from = cursor - 4u + word(rt, vector + 0x14u);
            ++index;
            cursor += 4u;
            if (to != from) (void)invoke(0x08A5BAD8u, {to, word(rt, from)});
        } while (index < last_index);
    }

    const u32 holder = frame.at(0x10u);
    (void)invoke(0x08A76AA0u, {holder});
    object = word(rt, self + 0x24u);
    if (object == 0u) (void)invoke(0x08A5BB7Cu, {0x08CA47D4u});
    const u32 begin_now = word(rt, frame.at(0x14u));
    const u32 end_now = word(rt, frame.at(0x18u));
    (void)invoke(word(rt, word(rt, object) + 0xCCu),
                 {object, holder, static_cast<u32>(signed_of(end_now - begin_now) >> 2), begin_now});
    (void)invoke(0x08A5B9ECu, {holder});
    (void)invoke(0x08B856B0u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(0u)});

    const u32 free_begin = word(rt, frame.at(0x14u));
    const u32 free_bytes = static_cast<u32>(signed_of(word(rt, frame.at(0x1Cu)) - free_begin) >> 2) * 4u;
    if (free_begin != 0u) {
        (void)invoke(0x08A5BC54u, {free_begin, free_bytes, 4u});
    }
    give(ctx, 1u);
}

} // namespace st_0899CB44
} // namespace gt::game

GT_DECOMP(0x0899CB44u, gt::game::st_0899CB44::func_0899CB44, gt::ReturnKind::Word);
