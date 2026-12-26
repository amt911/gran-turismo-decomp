// Structured rewrites of functions from 08B14E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Rounds size up to 64 bytes and tail-calls the aligned allocator (0x08B2B4D8 when the flag byte is set, 0x08B35840 otherwise) for 64 bytes.
GT_FUNCTION(0x08B15490u, func_08B15490, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 size = (a0 + 63u) & ~63u;
    const u32 allocator = (a1 & 0xFFu) != 0u ? 0x08B2B4D8u : 0x08B35840u;
    return call_pointer(game, allocator, {64u, size}).v0;
}

// Runs 0x08B0CE58 and 0x08B15C84 on the frame temporary at sp, then 0x08B0EA48(frame, source). If a record comes back, it fills
// the temporary from the pair (a2), 0x08B0DE3C(record), copies the 0x3C bytes of record + 0xA8 into the object, and 0x08B0EA58(record).
// 0x08B159F4 runs on the temporary last; returns the object.
GT_FUNCTION(0x08B15CB8u, func_08B15CB8, Void, (Game &game, u32 object, u32 source, u32 pair)) {
    Frame frame(game, 0x150u);
    func_08B0CE58(game, object);
    func_08B15C84(game, frame.at(0u));
    const u32 record = func_08B0EA48(game, frame.at(0u), source);
    if (record != 0u) {
        put(game, frame.at(0x120u), word(game, pair));
        put(game, frame.at(0x124u), word(game, pair + 4u));
        put8(game, frame.at(0x10Cu), 1u);
        put8(game, frame.at(0x128u), 0u);
        put(game, record + 0x7Cu, 0u);
        func_08B0DE3C(game, record);
        u32 from = record + 0xA8u;
        u32 to = object;
        const u32 end = record + 0xD8u;
        do {
            put(game, to, word(game, from));
            put(game, to + 4u, word(game, from + 4u));
            put(game, to + 8u, word(game, from + 8u));
            put(game, to + 0xCu, word(game, from + 0xCu));
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        put(game, to, word(game, from));
        put(game, to + 4u, word(game, from + 4u));
        put(game, to + 8u, word(game, from + 8u));
        func_08B0EA58(game, record);
    }
    func_08B159F4(game, frame.at(0u));
}

// Stores a record into target + 0xA8: when target + 0x7C is 1, 0x08B0CE58 builds it in the frame with words +0x10 = -1 and +0x14 = 0
// and the whole record is copied. Otherwise the provider's virtual +0xAC builds it at frame + 0x40 for (provider, target) and it is
// copied to the frame: a non-zero first word is stored alone, a zero one copies the whole record. Returns 1 when the whole record
// was stored, 0 when only the first word was.
GT_FUNCTION(0x08B16ECCu, func_08B16ECC, Word, (Game &game, u32 provider, u32 target)) {
    Frame frame(game, 0x90u);
    const auto copy_record = [&](u32 from, u32 to) {
        for (u32 i = 0u; i < 0x30u; i += 4u) put(game, to + i, word(game, from + i));
        put(game, to + 0x30u, word(game, from + 0x30u));
        put(game, to + 0x34u, word(game, from + 0x34u));
        put(game, to + 0x38u, word(game, from + 0x38u));
    };
    if (word(game, target + 0x7Cu) == 1u) {
        func_08B0CE58(game, frame.at(0u));
        put(game, frame.at(0x10u), 0xFFFFFFFFu);
        put(game, frame.at(0x14u), 0u);
        copy_record(frame.at(0u), target + 0xA8u);
        return 1u;
    }
    const u32 vtable = word(game, provider);
    call_pointer(game, word(game, vtable + 0xACu), {frame.at(0x40u), provider, target});
    copy_record(frame.at(0x40u), frame.at(0u));
    const u32 first = word(game, frame.at(0u));
    if (first != 0u) {
        put(game, target + 0xA8u, first);
        return 0u;
    }
    copy_record(frame.at(0u), target + 0xA8u);
    return 1u;
}

// Sets the object's vtable to 0x08CD91A0, initialises the six sub-objects at +0x18D4..+0x19B0 with 0x08B28BE0, then tail-calls
// 0x08B17FD8(object).
GT_FUNCTION(0x08B17118u, func_08B17118, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD91A0u);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
    }
    return func_08B17FD8(game, self);
}

// Same as 0x08B17118: sets the vtable 0x08CD91A0, initialises the six sub-objects at +0x18D4..+0x19B0 with 0x08B28BE0, then
// tail-calls 0x08B17FD8(object).
GT_FUNCTION(0x08B17178u, func_08B17178, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD91A0u);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
    }
    return func_08B17FD8(game, self);
}

// Locks 0x08D61100, stores 0x08D51100 at object + 0x10 and calls 0x08B181E0(object), then tail-calls the unlock 0x08B34B24.
GT_FUNCTION(0x08B17240u, func_08B17240, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, 0x08D61100u);
        put(game, self + 0x10u, 0x08D51100u);
        func_08B181E0(game, self);
    }
    func_08B34B24(game, 0x08D61100u);
}

// Installs the vtables 0x08CD91C8 at +0 and 0x08CD7C98 at +0xA0, calls 0x08B1FD74(self + 0xA0), then tail-calls 0x08B11918(self).
GT_FUNCTION(0x08B17CBCu, func_08B17CBC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD91C8u);
        put(game, self + 0xA0u, 0x08CD7C98u);
        func_08B1FD74(game, self + 0xA0u);
    }
    func_08B11918(game, self);
}

// Calls the virtual at vtable +0x1C (this, 0), hands the pair at this + 0x1860 + index * 8 (index at +0x1874) to 0x08B24D84(this, low, high),
// flips the index between 0 and 1, and tail-calls the virtual at vtable +0x18 (this).
GT_FUNCTION(0x08B180F4u, func_08B180F4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 vtable = word(game, self);
    call_pointer(game, word(game, vtable + 0x1Cu), {self, 0u});
    const u32 record = self + word(game, self + 0x1874u) * 8u + 0x1860u;
    func_08B24D84(game, self, word(game, record + 4u), word(game, record + 8u));
    put(game, self + 0x1874u, word(game, self + 0x1874u) ^ 1u);
    const u32 vtable_after = word(game, self);
    frame.close();
    return call_address(game, word(game, vtable_after + 0x18u), {self}).v0;
}

// Copies the pair source[0], source[4] and the byte source[8] to out; when the byte is set, tail-calls the virtual +0x18 of the
// object at source[0] with (object, source[4]); otherwise returns out.
GT_FUNCTION(0x08B18A58u, func_08B18A58, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    const u32 second = word(game, source + 4u);
    const u32 flag = u8_at(game, source + 8u);
    put8(game, out + 8u, flag);
    put(game, out, object);
    put(game, out + 4u, second);
    if (flag == 0u) {
        return;
    }
    const u32 vtable = word(game, object);
    call_address(game, word(game, vtable + 0x18u), {object, second});
}

// Returns the position after the first ':' in text (0x08B7C9E4(text, 0x3A)), or text itself when there is none.
GT_FUNCTION(0x08B18AE4u, func_08B18AE4, Word, (Game &game, u32 text)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08B7C9E4(game, text, 0x3Au);
    return found != 0u ? found + 1u : text;
}

// When a1 (the object) is non-null, tail-calls its virtual +0x1C with (object, word(a0 + 4)); otherwise returns with v0 untouched.
GT_FUNCTION(0x08B18BCCu, func_08B18BCC, Void, (Game &game, u32 holder, u32 object, u32 a2)) {
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x1Cu), {object, word(game, holder + 4u), a2});
}

} // namespace gt::game
