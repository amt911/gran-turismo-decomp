// Structured rewrites of functions from 0898D3DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0898D3DC {

using namespace gt::game::structured;

// Constructor of an object (a0 = self): runs the base constructor, installs the vtables and embedded members, and
// finishes with the 0x0896A9C4 initialiser given a {256.0, 24.0} float pair in the frame.
void func_0898D3DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBC030u);
    put(rt, self + 0x38u, 0x08CBC26Cu);
    call(rt, ctx, 0x08984824u, {self + 0xF0u});
    call(rt, ctx, 0x089CC6C0u, {self + 0x1E0u});
    put(rt, self + 0x1F4u, 0x08D74FDCu);
    put(rt, self + 0x1E4u, 0u);
    put8(rt, self + 0x1E8u, 0u);
    put8(rt, self + 0x1E9u, 0u);
    put8(rt, self + 0x1EAu, 0u);
    put8(rt, self + 0x1EBu, 0u);
    put(rt, self + 0x1ECu, 0u);
    put(rt, self + 0x1F0u, 0u);
    put_float(rt, frame.at(0x4u), 256.0f);
    put_float(rt, frame.at(0x0u), 24.0f);
    call(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, frame.at(0x4u), frame.at(0x0u)});
}

// Looks up an object through the frame's smart pointer (0x0898E170), copies the two floats at object+0x170 into
// object+0x1EC, then destroys the pointer; the missing object is reported to 0x08A5BB7C.
void func_0898E210(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0898E170u, {frame.at(0x0u)});
    const u32 object = word(rt, frame.at(0x0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA3CB8u});
    const u32 base = object + 0x130u;
    const u32 first = word(rt, base + 0x40u);
    const u32 second = word(rt, base + 0x44u);
    put(rt, base + 0xBCu, first);
    put(rt, base + 0xC0u, second);
    give(ctx, base);
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}

// When a2 > 0, looks up an object through the frame's smart pointer (0x0898E170), hands it with a3 to 0x0898E268
// (reporting a null one to 0x08A5BB7C) and destroys the pointer.
void func_0898E2F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    call(rt, ctx, 0x0898E170u, {frame.at(0x0u)});
    const u32 object = word(rt, frame.at(0x0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA3CB8u});
    call(rt, ctx, 0x0898E268u, {object, extra});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}

// Splits the text read from the reader's stream (reader+0x12C) into lines stored in the slot array at reader+0x228,
// advancing the line counters at +0x220/+0x224; returns the number of lines that advanced them (0 when the stream is
// missing or empty).
void func_08990A1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    GuestFrame frame(ctx, 0x150u);
    const auto release_holder = [&](u32 holder, u32 flag) {
        if (holder - 0xCu != 0x08D74FD0u &&
            static_cast<s32>(call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {holder - 0xCu, flag});
    };
    const u32 stream = word(rt, reader + 0x12Cu);
    if (stream == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 stream_length = word(rt, stream + 0x20u);
    const u32 length = call(rt, ctx, 0x08A39BE0u, {stream, frame.at(0x1Cu), 0x101u});
    if (static_cast<s32>(length) <= 0) {
        give(ctx, 0u);
        return;
    }
    put8(rt, frame.at(0x1Cu + length), 0u);
    u32 lines = 0u;
    const u32 index = word(rt, reader + 0x224u);
    if (index != word(rt, reader + 0x220u)) {
        put(rt, frame.at(0x18u), index);
        call(rt, ctx, 0x0898D9E8u, {reader, frame.at(0x18u), 0x80u, 0xFFFFFFFFu});
    } else {
        put(rt, frame.at(0x14u), 0x08D74FDCu);
        call(rt, ctx, 0x08B855E0u, {reader + 0x228u + index * 4u, frame.at(0x14u)});
        release_holder(word(rt, frame.at(0x14u)), frame.at(3u));
        const u32 current = word(rt, reader + 0x224u);
        put8(rt, reader + 0x428u + current, 1u);
        put(rt, frame.at(0x18u), current);
        call(rt, ctx, 0x0898D9E8u, {reader, reader + 0x224u, 0x80u, 1u});
        if (word(rt, reader + 0x224u) == word(rt, reader + 0x220u))
            call(rt, ctx, 0x0898D9E8u, {reader, reader + 0x220u, 0x80u, 1u});
        lines = 1u;
    }
    if (static_cast<s32>(stream_length) > 0) {
        u32 start = 0u;
        u32 position = 0u;
        do {
            u32 end = position;
            while (end < stream_length && s8_at(rt, frame.at(0x1Cu + end)) != '\n') ++end;
            const u32 slot = reader + 0x228u + word(rt, frame.at(0x18u)) * 4u;
            if (end < stream_length) {
                put8(rt, frame.at(0x1Cu + end), 0u);
                call(rt, ctx, 0x08B85EB8u, {frame.at(0x10u), frame.at(0x1Cu) + start, frame.at(5u)});
                call(rt, ctx, 0x08B89054u, {slot, frame.at(0x10u)});
                release_holder(word(rt, frame.at(0x10u)), frame.at(2u));
                put(rt, frame.at(0xCu), 0x08D74FDCu);
                call(rt, ctx, 0x08B855E0u, {reader + 0x228u + word(rt, reader + 0x224u) * 4u, frame.at(0xCu)});
                release_holder(word(rt, frame.at(0xCu)), frame.at(1u));
                const u32 current = word(rt, reader + 0x224u);
                put8(rt, reader + 0x428u + current, 1u);
                put(rt, frame.at(0x18u), current);
                call(rt, ctx, 0x0898D9E8u, {reader, reader + 0x224u, 0x80u, 1u});
                if (word(rt, reader + 0x224u) == word(rt, reader + 0x220u))
                    call(rt, ctx, 0x0898D9E8u, {reader, reader + 0x220u, 0x80u, 1u});
                lines += 1u;
            } else {
                call(rt, ctx, 0x08B85EB8u, {frame.at(0x8u), frame.at(0x1Cu) + start, frame.at(4u)});
                call(rt, ctx, 0x08B89054u, {slot, frame.at(0x8u)});
                release_holder(word(rt, frame.at(0x8u)), frame.at(0u));
            }
            position = end + 1u;
            if (!(static_cast<s32>(position) < static_cast<s32>(stream_length))) break;
            start = position;
        } while (true);
    }
    give(ctx, lines);
}

// Constructor of an object (a0 = self): builds the callback list in the frame, allocates a 0x38-byte object and
// attaches it to self, then registers five (name, callback) pairs on self's holder; returns self.
void func_08991490(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0x0u), 0x08CA3F0Cu});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {object, frame.at(0x0u)});
    put(rt, frame.at(0x4u), object);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0x4u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0x0u)});
    struct Pair {
        u32 name, callback;
    };
    static constexpr Pair pairs[] = {{0x08CA3F20u, 0x08A11E08u}, {0x08CA3F28u, 0x08A11E10u},
                                     {0x08CA3F2Cu, 0x08A11E18u}, {0x08CA3F34u, 0x08A11E20u},
                                     {0x08CA3F44u, 0x08A11E28u}};
    for (const Pair &pair : pairs) {
        const u32 holder = word(rt, self);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA3F18u});
        call(rt, ctx, 0x08B86FB0u, {holder, pair.name, pair.callback});
    }
    give(ctx, self);
}

// Constructor (a0 = self): calls 0x089FF16C, sets the vtables 0x08CCC310 at +0 and 0x08CCC4F0 at +0x38, clears
// +0x9C and +0xA0.
void func_08991B10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089FF16Cu, {self});
    put(rt, self, 0x08CCC310u);
    put(rt, self + 0x38u, 0x08CCC4F0u);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0x9Cu, 0u);
    give_pair(ctx, 0x08CCC310u, 0x08CCC4F0u);
}

// Constructor (a0 = self): calls 0x089FF16C, sets the vtables 0x08CCC310 at +0 and 0x08CCC4F0 at +0x38, clears
// +0x9C and +0xA0.
void func_08991B54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089FF16Cu, {self});
    put(rt, self, 0x08CCC310u);
    put(rt, self + 0x38u, 0x08CCC4F0u);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0x9Cu, 0u);
    give_pair(ctx, 0x08CCC310u, 0x08CCC4F0u);
}

// Destructor (a0 = self): sets the vtables 0x08CCC098 / 0x08CCC2F0, releases the weak references at +0x130 and
// +0x12C when set, then tail-calls 0x08A0DD40.
void func_0899315C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCC098u);
        put(rt, self + 0x38u, 0x08CCC2F0u);
        const u32 first = word(rt, self + 0x130u);
        if (first != 0u) call(rt, ctx, 0x08A5B930u, {first});
        const u32 second = word(rt, self + 0x12Cu);
        if (second != 0u) call(rt, ctx, 0x08A5B930u, {second});
    }
    tail_call(ctx, 0x08A0DD40u, {self});
}

// Under the heap lock, returns the node at self+0x144 when it is set and its word at +4 is nonzero, else 0.
void func_08993668(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {0x08CF442Cu});
    const u32 node = word(rt, self + 0x144u);
    u32 result = 0u;
    if (node != 0u && word(rt, node + 4u) != 0u) result = node;
    call(rt, ctx, 0x08B3457Cu, {0x08CF442Cu});
    give(ctx, result);
}

// Destructor (a0 = self): sets the vtables 0x08CC89D0 / 0x08CC8C28, releases the weak reference at +0x144 when set,
// then tail-calls 0x08A0DD40.
void func_08993F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x144u);
        put(rt, self, 0x08CC89D0u);
        put(rt, self + 0x38u, 0x08CC8C28u);
        if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    }
    tail_call(ctx, 0x08A0DD40u, {self});
}

// Constructor (a0 = self): calls 0x08A02B98, sets the vtable word 0x08CC8EC0 at +0 and 0x08CC9118 at +0x38, then
// runs 0x08A0EB5C on self+0x118 and tail-calls it on self+0x11C, both with 0x08CF6ED8.
void func_08994660(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A02B98u, {self});
        put(rt, self, 0x08CC8EC0u);
        put(rt, self + 0x38u, 0x08CC9118u);
        call(rt, ctx, 0x08A0EB5Cu, {self + 0x118u, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A0EB5Cu, {self + 0x11Cu, 0x08CF6ED8u});
}

} // namespace st_0898D3DC
} // namespace gt::game

GT_DECOMP(0x0898D3DCu, gt::game::st_0898D3DC::func_0898D3DC, gt::ReturnKind::Word);
GT_DECOMP(0x0898E210u, gt::game::st_0898D3DC::func_0898E210, gt::ReturnKind::Word);
GT_DECOMP(0x0898E2F4u, gt::game::st_0898D3DC::func_0898E2F4, gt::ReturnKind::Word);
GT_DECOMP(0x08990A1Cu, gt::game::st_0898D3DC::func_08990A1C, gt::ReturnKind::Word);
GT_DECOMP(0x08991490u, gt::game::st_0898D3DC::func_08991490, gt::ReturnKind::Word);
GT_DECOMP(0x08991B10u, gt::game::st_0898D3DC::func_08991B10, gt::ReturnKind::Word);
GT_DECOMP(0x08991B54u, gt::game::st_0898D3DC::func_08991B54, gt::ReturnKind::Word);
GT_DECOMP(0x0899315Cu, gt::game::st_0898D3DC::func_0899315C, gt::ReturnKind::Word);
GT_DECOMP(0x08993668u, gt::game::st_0898D3DC::func_08993668, gt::ReturnKind::Word);
GT_DECOMP(0x08993F1Cu, gt::game::st_0898D3DC::func_08993F1C, gt::ReturnKind::Word);
GT_DECOMP(0x08994660u, gt::game::st_0898D3DC::func_08994660, gt::ReturnKind::Word);
