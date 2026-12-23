// Structured rewrites of functions from 08C75FF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C75FF8 {

using namespace gt::game::structured;

// In-place replace of `count` bytes at `position` in the buffer `self` with the `source_length` bytes at `source`;
// overlapping or foreign sources are handled through a temporary, and 0x08C74D38 does the work. Returns self or that call's result.
void func_08C75FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 source_length = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 data = word(rt, self);
    const u32 length = word(rt, data - 0xCu);
    u32 result = self;
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58D8u});
    } else {
        const u32 available = length - position;
        const u32 n = count < available ? count : available;
        if (0x3FFFFFFCu - (length - n) < source_length) {
            call(rt, ctx, 0x08B5ADDCu, {0x08CB58D8u});
        } else if (source < data || data + length < source || signed_of(word(rt, data - 4u)) > 0) {
            result = call(rt, ctx, 0x08C74D38u, {self, position, n, source, source_length});
        } else {
            const u32 position_pointer = data + position;
            u32 difference = source - data;
            bool overlap = false;
            if (position_pointer < source + source_length) {
                if (source < position_pointer + n) {
                    overlap = true;
                } else {
                    difference += source_length - n;
                }
            }
            if (overlap) {
                call(rt, ctx, 0x08C749D0u, {frame.at(4u), source, source_length, frame.at(1u)});
                result = call(rt, ctx, 0x08C74D38u, {self, position, n, word(rt, frame.at(4u)), source_length});
                const u32 text = word(rt, frame.at(4u));
                if (text - 0xCu != 0x08D77498u) {
                    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
                        call(rt, ctx, 0x08C74884u, {text - 0xCu, frame.at(0u)});
                    }
                }
            } else {
                call(rt, ctx, 0x08C74B68u, {self, position, n, source_length});
                const u32 text = word(rt, self);
                if (source_length == 1u) {
                    put8(rt, text + position, u8_at(rt, text + difference));
                } else {
                    call(rt, ctx, guest::memcpy, {text + position, text + difference, source_length});
                }
            }
        }
    }
    give(ctx, result);
}

// Replaces the bytes [a1, a2) of the buffer a0 with the bytes [a3, t0) of the buffer a3: relative to each buffer's data.
void func_08C76228(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 to = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 source_end = argument(ctx, 4);
    const u32 data = word(rt, self);
    tail_call(ctx, 0x08C75FF8u, {self, from - data, to - from, source, source_end - source});
}

// Same as 08C76228: replaces the bytes [a1, a2) of the buffer a0 with the bytes [a3, t0) of the buffer a3.
void func_08C76250(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 to = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 source_end = argument(ctx, 4);
    const u32 data = word(rt, self);
    tail_call(ctx, 0x08C75FF8u, {self, from - data, to - from, source, source_end - source});
}

// Replaces all of the buffer a0 with the contents of the buffer a3 (a1, a2 and t0 are passed through untouched).
void func_08C7631C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = word(rt, argument(ctx, 3));
    tail_call(ctx, 0x08C75FF8u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), source, word(rt, source - 0xCu)});
}

// Replaces the bytes [a1, a2) of the buffer a0 with all of the buffer object (a3 points to it).
void func_08C76328(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 to = argument(ctx, 2);
    const u32 object = word(rt, argument(ctx, 3));
    const u32 data = word(rt, self);
    tail_call(ctx, 0x08C75FF8u, {self, from - data, to - from, object, word(rt, object - 0xCu)});
}

// Calls 0x08C765E8(a1, a2, a3) and stores its result in the word at a0. Returns the result.
void func_08C766B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08C765E8u, {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    put(rt, out, result);
    give(ctx, result);
}

// Clears the buffers of the object a0: if the flag at +0x80 is set, frees the word at +0x78 (through 0x08B61FC0) and clears
// +0x78 and +0x80; then frees the word at +0x94 and clears +0xA0, +0x94, +0x98 and +0x9C. v0 ends as the freed +0x94 word or that call's result.
void func_08C76AFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (u8_at(rt, object + 0x80u) != 0u) {
        const u32 first = word(rt, object + 0x78u);
        if (first != 0u) call(rt, ctx, 0x08B61FC0u, {first});
        put(rt, object + 0x78u, 0u);
        put8(rt, object + 0x80u, 0u);
    }
    const u32 second = word(rt, object + 0x94u);
    give(ctx, second);
    if (second != 0u) call(rt, ctx, 0x08B61FC0u, {second});
    put(rt, object + 0xA0u, 0u);
    put(rt, object + 0x94u, 0u);
    put(rt, object + 0x98u, 0u);
    put(rt, object + 0x9Cu, 0u);
}

// Writes `count` characters from `characters` to the stream `self` through its facet at +0x90: converts them into a stack
// buffer (virtual +0x20 gives the size, +8 converts, +0x18 checks whether conversion is needed) and writes with 0x08B617A8.
// Returns 1 when the whole input was written, 0 otherwise. Throws 0x08B5AA30 on failure and 0x08B5A9FC when the facet is null.
void func_08C773A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 characters = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestVarFrame frame(ctx, 0x50u);
    const u32 to_next = frame.at(0u);
    const u32 from_next = frame.at(4u);
    // A throw helper with the original's s0-s6 and fp: the unwinder starts from them.
    const auto leave = [&](u32 helper, u32 return_address, u32 saved16, u32 saved17, u32 saved18, u32 saved19,
                           u32 saved20, u32 saved21, u32 saved22) {
        put(rt, frame.at(0x20u), saved16);
        put(rt, frame.at(0x24u), saved17);
        put(rt, frame.at(0x28u), saved18);
        put(rt, frame.at(0x2Cu), saved19);
        put(rt, frame.at(0x30u), saved20);
        put(rt, frame.at(0x34u), saved21);
        put(rt, frame.at(0x38u), saved22);
        put(rt, frame.at(0x3Cu), frame.base());
        frame.leave_by_throw();
        put(rt, frame.at(0x40u), return_address);
        tail_call(ctx, helper, {0x08CB5C58u});
    };

    u32 facet = word(rt, self + 0x90u);
    if (facet == 0u) {
        leave(0x08B5A9FCu, 0x08C77590u, self, 0u, 0u, 0u, count, 0u, 0u);
        return;
    }
    if (call_virtual(rt, ctx, facet, 0x18u, {facet}) != 0u) {  // no conversion needed
        const u32 written = call(rt, ctx, 0x08B617A8u, {self + 0x24u, characters, count});
        give(ctx, written == count ? 1u : 0u);
        return;
    }
    facet = word(rt, self + 0x90u);
    const u32 state = self + 0x48u;
    const u32 longest = call_virtual(rt, ctx, facet, 0x20u, {facet});
    facet = word(rt, self + 0x90u);
    const u32 room = longest * count;
    const u32 converted = frame.alloca_bytes(room, 0x1Eu, 4u);
    const u32 result = call_virtual(rt, ctx, facet, 8u,
                                    {facet, state, characters, characters + count, from_next, converted,
                                     converted + room, to_next});

    u32 source = converted;
    u32 length = 0u;
    if (result < 2u) {
        length = word(rt, to_next) - converted;
    } else if (result == 3u) {
        source = characters;
        length = count;
    } else {
        leave(0x08B5AA30u, 0x08C7759Cu, self, characters, count, result, characters, state, from_next);
        return;
    }

    const u32 sink = self + 0x24u;
    u32 written = call(rt, ctx, 0x08B617A8u, {sink, source, length});
    u32 expected = length;
    if (result == 1u && length == written) {  // partial: convert the rest and write it
        facet = word(rt, self + 0x90u);
        const u32 again = call_virtual(rt, ctx, facet, 8u,
                                       {facet, state, word(rt, from_next), word(rt, self + 0x14u), from_next, source,
                                        source + written, to_next});
        const u32 next = word(rt, to_next);
        if (again == 2u) {
            leave(0x08B5AA30u, 0x08C7759Cu, sink, source, length, result, next, state, from_next);
            return;
        }
        expected = next - source;
        written = call(rt, ctx, 0x08B617A8u, {sink, source, expected});
    }
    give(ctx, written == expected ? 1u : 0u);
}

// Fills the pair a0 and the object a1 for the source a3 with the extra arguments a2, a3, t0: copies six words from the
// buffer at source (t1) and calls 0x08C76B7C; when that fails the pair holds -1 and 0s, otherwise 0x08B618AC links the
// two and the words are stored in the object and the pair. Returns the pair.
void func_08C77B74(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 argument2 = argument(ctx, 2);
    const u32 argument3 = argument(ctx, 3);
    const u32 argument4 = argument(ctx, 4);
    const u32 source = argument(ctx, 5);
    GuestFrame frame(ctx, 0x90u);
    Saved saved(rt, ctx, frame, {{20u, 0x80u}, {19u, 0x7Cu}, {18u, 0x78u}, {17u, 0x74u}, {16u, 0x70u}, {31u, 0x84u}});
    u32 words[6];
    for (unsigned i = 0u; i < 6u; ++i) words[i] = word(rt, source + i * 4u);
    put(rt, pair, 0xFFFFFFFFu);
    for (unsigned i = 0u; i < 6u; ++i) put(rt, pair + 8u + i * 4u, 0u);
    put(rt, pair + 4u, 0xFFFFFFFFu);
    for (unsigned i = 0u; i < 6u; ++i) put(rt, frame.at(0x18u + i * 4u), words[i]);
    if (call(rt, ctx, 0x08C76B7Cu, {object, argument2, argument3, argument4}) == 0u) {
        give(ctx, pair);
        return;
    }
    call(rt, ctx, 0x08B618ACu, {object + 0x24u});
    const u32 low = given(ctx), high = given_high(ctx);
    put(rt, frame.at(0x48u), low);
    put(rt, frame.at(0x4Cu), high);
    u32 copied[6];
    for (unsigned i = 0u; i < 6u; ++i) copied[i] = word(rt, frame.at(0x18u + i * 4u));
    const u32 field = word(rt, object + 0x78u);
    const u32 linked = word(rt, object + 0x94u);
    put(rt, pair, low);
    put(rt, pair + 4u, high);
    put(rt, object + 0x9Cu, linked);
    for (unsigned i = 0u; i < 6u; ++i) put(rt, frame.at(0x50u + i * 4u), 0u);
    put(rt, object + 0xCu, field);
    put8(rt, object + 0x81u, 0u);
    put8(rt, object + 0x82u, 0u);
    put(rt, object + 0xA0u, linked);
    put(rt, object + 4u, field);
    put(rt, object + 8u, field);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x10u, 0u);
    put(rt, object + 0x18u, 0u);
    for (unsigned i = 0u; i < 6u; ++i) put(rt, object + 0x48u + i * 4u, copied[i]);
    for (unsigned i = 0u; i < 6u; ++i) put(rt, pair + 8u + i * 4u, copied[i]);
    for (unsigned i = 0u; i < 6u; ++i) put(rt, frame.at(0x30u + i * 4u), copied[i]);
    for (unsigned i = 0u; i < 6u; ++i) put(rt, frame.at(i * 4u), copied[i]);
    give(ctx, pair);
}

// Calls 0x08C7835C(a0 + 0xC), then tail-calls 0x08C54CFC(self + word(vtable - 0xC), flags) where vtable = word(self) and
// flags is 0 if the call returned non-zero, else word(target + 0x14) | 4. v0 = vtable.
void func_08C78514(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 vtable = 0u;
    u32 target = 0u;
    u32 flags = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 ok = call(rt, ctx, 0x08C7835Cu, {self + 0xCu});
        vtable = word(rt, self);
        target = self + word(rt, vtable - 0xCu);
        if (ok == 0u) flags = word(rt, target + 0x14u) | 4u;
    }
    give(ctx, vtable);
    tail_call(ctx, 0x08C54CFCu, {target, flags});
}

// Copies the object described by source into self: primary at source+0 points at the vtable, its sub-object at +0xC
// goes through 0x08C786B4(self + 8, sub); then the secondary at source+4 and its word at source+8 fill self. v0 = secondary.
void func_08C7978C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{17u, 4u}, {16u, 0u}, {31u, 8u}});
    const u32 primary = word(rt, source);
    const u32 source_sub = word(rt, source + 0xCu);
    const u32 primary_displacement = word(rt, primary - 0xCu);
    put(rt, self, primary);
    put(rt, self + primary_displacement, source_sub);
    call(rt, ctx, 0x08C786B4u, {self + 8u, source_sub});
    const u32 secondary = word(rt, source + 4u);
    const u32 last = word(rt, source + 8u);
    const u32 displacement = word(rt, secondary - 0xCu);
    put(rt, self, secondary);
    put(rt, self + displacement, last);
    put(rt, self + 4u, 0u);
    give(ctx, secondary);
}

} // namespace st_08C75FF8
} // namespace gt::game

GT_DECOMP(0x08C75FF8u, gt::game::st_08C75FF8::func_08C75FF8, gt::ReturnKind::Word);
GT_DECOMP(0x08C76228u, gt::game::st_08C75FF8::func_08C76228, gt::ReturnKind::Word);
GT_DECOMP(0x08C76250u, gt::game::st_08C75FF8::func_08C76250, gt::ReturnKind::Word);
GT_DECOMP(0x08C7631Cu, gt::game::st_08C75FF8::func_08C7631C, gt::ReturnKind::Word);
GT_DECOMP(0x08C76328u, gt::game::st_08C75FF8::func_08C76328, gt::ReturnKind::Word);
GT_DECOMP(0x08C766B4u, gt::game::st_08C75FF8::func_08C766B4, gt::ReturnKind::Word);
GT_DECOMP(0x08C76AFCu, gt::game::st_08C75FF8::func_08C76AFC, gt::ReturnKind::Word);
GT_DECOMP(0x08C773A4u, gt::game::st_08C75FF8::func_08C773A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C77B74u, gt::game::st_08C75FF8::func_08C77B74, gt::ReturnKind::Word);
GT_DECOMP(0x08C78514u, gt::game::st_08C75FF8::func_08C78514, gt::ReturnKind::Word);
GT_DECOMP(0x08C7978Cu, gt::game::st_08C75FF8::func_08C7978C, gt::ReturnKind::Word);
