// Functions that share the helpers of this file.
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// 0x08AA51E0 (a0 = a result, a1 = a text pointer, a2 = a handle to an object): when the object's word at -0xC is 0, or 0x08AA43CC on the
// handle answers non-zero, 0x08B88F44(result, handle) runs. Else the text is read through once more when 0x08AA43CC answered 0. A letter-led
// name in the text (letters and digits) followed by ':' starts the section after it. The handle's object is scanned the same way (a ':' after its
// name moves the cursor past it). A frame buffer gets the text copied with 0x08B7B9AC and 0x08B35F60 (its length), a '/' when a section follows,
// and then the object's text appended with 0x08B7B9AC; the result is built into a second buffer by 0x08AA4C64 and 0x08B85EB8 writes it out.
// v0 = the result. The callee-saved registers hold what the asm keeps in them (their stores land on the stack).
GT_FUNCTION(0x08AA51E0u, func_08AA51E0, Void, (Game &game, u32 result, u32 text, Ptr<Object_08808608> handle)) {
    Frame frame(game, 0x830u);
    const auto letter = [](u32 c) { return (c - 0x41u) < 0x1Au || (c - 0x61u) < 0x1Au; };
    const auto alnum = [&](u32 c) { return letter(c) || (c - 0x30u) < 0xAu; };
    const u32 buffer = frame.at(0x1u);
    const u32 scratch = frame.at(0x401u);

    if (word(game, handle->f0[0u] - 0xCu) == 0u) {
        func_08B88F44(game, result, handle);
        return;
    }
    const u32 answer = func_08AA43CC(game, handle);
    if (answer != 0u) {
        func_08B88F44(game, result, handle);
        return;
    }
    text = Ptr<Object_08AA51E0_1>(text)->f0;

    // The text's section: a letter-led run of letters and digits, followed by ':' when it is a section.
    Ptr<u8> section = text;
    if (letter(sext(*Ptr<u8>{text}, 8))) {
        u32 scan = text;
        while (alnum(sext(Ptr<u8>{scan}[1u], 8))) ++scan;
        if (sext(Ptr<u8>{scan}[1u], 8) == 0x3Au) section = address_of(Ptr<u8>{scan}[2u]);
    }

    // The handle's object: the same scan, and a ':' moves the cursor past the name; the frame's byte +1 is 0 on every path.
    Ptr<Object_08838DA8_1> cursor = handle->f0[0u];
    if (letter(sext(u8_at(game, cursor), 8))) {
        u32 scan = cursor;
        while (alnum(sext(u8_at(game, scan + 1u), 8))) ++scan;
        if (sext(u8_at(game, scan + 1u), 8) == 0x3Au) cursor = scan + 2u;
    }
    put8(game, buffer, 0u);

    u32 end = buffer;
    if (sext(u8_at(game, cursor), 8) != 0x2Fu) {
        func_08B7B9AC(game, buffer, text);
        const u32 length = gt_libc_strlen(game, text);
        end = buffer + length;
        if (*section != 0u) {
            *Ptr<u8>{end} = 0x2Fu;
            ++end;
        }
        *Ptr<u8>{end} = 0u;
    }
    func_08B7B9AC(game, end, pointer_cast<u8>(cursor));
    func_08AA4C64(game, scratch, buffer);
    func_08B85EB8(game, result, scratch, frame.at(0x0u));
}

} // namespace gt::game
