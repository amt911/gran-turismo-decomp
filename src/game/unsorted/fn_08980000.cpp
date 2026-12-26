// Functions from 08980000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Event handler: forwards to the child if there is one; otherwise swallows it in a small window around zero.
GT_FUNCTION(0x08982BE8u, func_08982BE8, Word, (Game &game, u32 self, u32 event)) {
    u32 result = 0u;
    u32 next = 0x08982BA4u;
    u32 receiver = self;
    {
        Frame frame(game, 0x20u);
        const u32 child = word(game, self + 0x1F0u);
        if (child != 0u) {
            const u32 vtable = word(game, child);
            low_word_before(game, vtable); low_word_before(game, vtable);
            next = word(game, vtable + 8u);
            receiver = child;
        } else {
            const s32 state = s8_at(game, self + 0x206u);
            const float difference = float_at(game, self + 0x218u) - float_at(game, self + 0x230u);
            result = state < 4 ? 1u : 0u;
            if (state >= 4 && std::bit_cast<float>(0xBDCCCCCDu) < difference && difference < std::bit_cast<float>(0x3DCCCCCDu)) {
                const u32 flags = word(game, event + 0x70u);
                const u32 pad = word(game, event + 0x14u);
                bool held = false;
                if ((flags & 1u) != 0u) held = ((result = func_08977270(game, pad, 0u)) & 0x400u) != 0u;
                if ((flags & 2u) != 0u && ((result = func_08977270(game, pad, 1u)) & 0x400u) != 0u) {
                    return 0x400u;
                }
                low_word_before(game, 0u); low_word_before(game, 0u);
                if (held) return result;
            }
        }
    }
    return call_address(game, next, {receiver, event}).v0;
}

// 0x08982D24: constructor of the 0x240-byte object (the three tables at +0x21C/+0x228 and the F0 block included).
GT_FUNCTION(0x08982D24u, func_08982D24, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    func_0896BDF8(game, self);
    put(game, self, 0x08CCCAB8u);
    put(game, self + 0x38u, 0x08CCCCF4u);
    const u32 block = self + 0xF0u;
    func_08984824(game, block);
    const u32 sentinel = 0x08D74FD0u;
    const u32 node = self + 0x1E4u;
    put(game, self + 0x1E0u, sentinel + 0xCu);
    put(game, self + 0x1E4u, node);
    put(game, node + 4u, node);
    put(game, frame.at(4), sentinel + 0xCu);
    const u32 allocated = func_08A5BC20(game, 0xCu, 4u);
    const u32 spare = allocated + 8u;
    if (spare != 0u) func_08B88F44(game, spare, frame.at(4));
    func_08B5C078(game, allocated, node);
    const u32 block_start = word(game, frame.at(4));
    const u32 header = block_start - 0xCu;
    if (header != sentinel) {
        const u32 counted = func_08B60804(game, block_start - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(counted) <= 0u) func_08B8542C(game, header);
    }
    put(game, self + 0x1ECu, 1u);
    put(game, self + 0x1F0u, 0u);
    func_08A76AA0(game, self + 0x1F4u);
    func_08A76AA0(game, self + 0x1F8u);
    put_float(game, self + 0x200u, 1.0f);
    const u32 first = self + 0x21Cu;
    const u32 second = self + 0x228u;
    put8(game, self + 0x1FCu, 0u);
    put8(game, self + 0x204u, 0u);
    put8(game, self + 0x205u, 0u);
    put8(game, self + 0x206u, 0u);
    put(game, self + 0x208u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x210u, 0u);
    put(game, self + 0x214u, 0u);
    put(game, self + 0x218u, 0u);
    put(game, self + 0x21Cu, 0u);
    put(game, first + 8u, 0u);
    put(game, first + 4u, 0u);
    put(game, second + 8u, 0u);
    put(game, second + 4u, 0u);
    put(game, self + 0x228u, 0u);
    put_float(game, self + 0x238u, 10.0f);
    put(game, self + 0x23Cu, 0u);
    put(game, self + 0x234u, 0u);
    put8(game, block + 0xC4u, 1u);
    put8(game, block + 0x38u, 0u);
    put8(game, block + 0x36u, 0u);
    put8(game, block + 0x37u, 0u);
    return self + 0x21Cu;
}

GT_FUNCTION(0x0898302Cu, func_0898302C, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x240u, 0x4u);
    func_08982EA8(game, object);
    put(game, frame.at(0u), object);
    func_08969190(game, out, frame.at(0u));
}

GT_FUNCTION(0x0898307Cu, func_0898307C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_0898302C(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089830BCu, func_089830BC, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x240u, 4u);
    func_08982EA8(game, object);
    put(game, block, object);
    return func_08969190(game, out, block);
}

GT_FUNCTION(0x089833C8u, func_089833C8, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 200u, value);
}

GT_FUNCTION(0x089833FCu, func_089833FC, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 224u, value);
}

// Whether the flag at +0x37 applies in the current mode (not in modes 0, 11, 12, 13).
GT_FUNCTION(0x08983404u, func_08983404, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    if (u8_at(game, a0 + 0x37u) != 0u) {
        const u32 mode = word(game, 0x08D69524u);
        const bool excluded = mode < 0xEu && ((1u << (mode & 31u)) & 0x3801u) != 0u;
        if (!excluded) result = 1u;
    }
    return result;
}

// func_08983440(this): copies the renderer's floats at +0x34/+0x38 to +0xAC/+0xB0 and clears
// the renderer's flag 0x2000 (+0x58).
GT_FUNCTION(0x08983440u, func_08983440, Void, (Game &game, u32 a0)) {
    constexpr u32 kRenderer = 0x08CF68E8u;
    const u32 renderer = word(game, kRenderer);
    put(game, a0 + 0xACu, word(game, renderer + 0x34u));
    put(game, a0 + 0xB0u, word(game, renderer + 0x38u));
    const u32 flags = word(game, renderer + 0x58u) & ~0x2000u;
    put(game, renderer + 0x58u, flags);
}

GT_FUNCTION(0x08983468u, func_08983468, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Static initialiser: registers the object at 0x08CF4128 once and its named members.
// The two arguments gate it: the first must be 1 and the second 0xFFFF.
GT_FUNCTION(0x089834A4u, func_089834A4, Word, (Game &game, u32 mode, u32 marker)) {
    if (mode != 1u) return 1u;
    if (marker != 0xFFFFu) return 0xFFFFu;
    Frame frame(game, 0xE0u);
    func_0897D534(game, 0x08CF4128u, 0x08CA36D0u, 0x0898447Cu, 0x08984314u);
    // Copies the 8-byte descriptor onto the stack and registers the member.
    u32 result = 0u;
    const auto add = [&](u32 member, u32 name, u32 offset, u32 descriptor) {
        const u32 second = word(game, descriptor + 0x4u);
        const u32 first = word(game, descriptor);
        put(game, frame.at(offset), first);
        put(game, frame.at(offset + 0x4u), second);
        result = func_08BEF04C(game, member, name, frame.at(offset));
    };
    add(0x08CF42BCu, 0x08CA36E0u, 0xC0u, 0x08C8C050u);
    add(0x08CF42ACu, 0x08CA36ECu, 0xB8u, 0x08C8C048u);
    add(0x08CF429Cu, 0x08CA36F4u, 0xB0u, 0x08C8C040u);
    add(0x08CF428Cu, 0x08CA3700u, 0xA8u, 0x08C8C038u);
    add(0x08CF427Cu, 0x08CA370Cu, 0xA0u, 0x08C8C030u);
    add(0x08CF426Cu, 0x08CA3718u, 0x98u, 0x08C8C028u);
    add(0x08CF425Cu, 0x08CA3720u, 0x90u, 0x08C8C020u);
    add(0x08CF424Cu, 0x08CA3730u, 0x88u, 0x08C8C018u);
    add(0x08CF423Cu, 0x08CA3738u, 0x80u, 0x08C8C010u);
    add(0x08CF422Cu, 0x08CA3740u, 0x78u, 0x08C8C008u);
    add(0x08CF421Cu, 0x08CA3748u, 0x70u, 0x08C8C000u);
    add(0x08CF420Cu, 0x08CA3750u, 0x68u, 0x08C8BFF8u);
    add(0x08CF41FCu, 0x08CA3758u, 0x60u, 0x08C8BFF0u);
    add(0x08CF41ECu, 0x08CA3768u, 0x58u, 0x08C8BFE8u);
    add(0x08CF41DCu, 0x08CA3778u, 0x50u, 0x08C8BFE0u);
    add(0x08CF41CCu, 0x08CA3788u, 0x48u, 0x08C8BFD8u);
    add(0x08CF41BCu, 0x08CA3798u, 0x40u, 0x08C8BFD0u);
    add(0x08CF41ACu, 0x08CA37A8u, 0x38u, 0x08C8BFC8u);
    add(0x08CF419Cu, 0x08CA37B8u, 0x30u, 0x08C8BFC0u);
    add(0x08CF418Cu, 0x08CA37C8u, 0x28u, 0x08C8BFB8u);
    add(0x08CF417Cu, 0x08CA37DCu, 0x20u, 0x08C8BFB0u);
    add(0x08CF416Cu, 0x08CA37F0u, 0x18u, 0x08C8BFA8u);
    add(0x08CF415Cu, 0x08CA37F8u, 0x10u, 0x08C8BFA0u);
    add(0x08CF414Cu, 0x08CA3804u, 0x8u, 0x08C8BF98u);
    add(0x08CF413Cu, 0x08CA380Cu, 0x0u, 0x08C8BF90u);
    return result;
}

// func_08983B2C(this, draw *out, const layout *layout): fills a text draw record — func_08A4D57C with the font
// +0x30, the sizes +0xBC / +0xC0, the three colours (func_08964254 of +0x50 / +0x80 / +0x10, alpha 1), the
// spacing floats, the flag bits from +0x34.. / +0xA8 / +0xA9, the clip box (func_08969B98 of the layout, or
// the screen size at 0x08CDE764 / 0x08CDE760), and the wrap width +0x3C when +0x38 (func_08A4CCE8, else
// func_08A4D738 with 0).
GT_FUNCTION(0x08983B2Cu, func_08983B2C, Void, (Game &game, u32 self, u32 out, u32 layout)) {
    Frame frame(game, 0x20u);
    const auto colour = [&](u32 at) { return func_08964254(game, self + at, 1.0f); };
    const auto bit = [&](u32 flags, u32 at, unsigned shift) {
        flags = (flags & ~(1u << shift)) | ((u8_at(game, self + at) & 1u) << shift);
        put(game, out + 88u, flags);
        return flags;
    };
    (void)func_08A4D57C(game, out, word(game, self + 48u));
    put(game, out + 32u, word(game, self + 188u));
    put(game, out + 36u, word(game, self + 192u));
    put(game, out + 92u, word(game, self + 72u));
    put(game, out + 64u, colour(80u));
    put(game, out + 96u, word(game, self + 112u));
    put(game, out + 68u, colour(128u));
    put(game, out + 104u, word(game, self + 160u));
    put(game, out + 100u, word(game, self + 164u));
    u32 flags = word(game, out + 88u);
    flags = bit(flags, 52u, 10u);
    flags = bit(flags, 53u, 11u);
    flags = bit(flags, 57u, 14u);
    (void)bit(flags, 54u, 9u);
    put(game, out + 60u, colour(16u));
    (void)bit(word(game, out + 88u), 168u, 12u);
    if (layout != 0u) {
        (void)func_08969B98(game, layout, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(12u));
        const float x = float_at(game, frame.at(0u)), y = float_at(game, frame.at(4u));
        put_float(game, out + 72u, x);
        put_float(game, out + 76u, y);
        put_float(game, out + 80u, x + float_at(game, frame.at(8u)));
        put_float(game, out + 84u, y + float_at(game, frame.at(12u)));
    } else {
        put(game, out + 72u, 0u);
        put_float(game, out + 76u, 0.0f);
        put_float(game, out + 80u, float_at(game, 0x08CDE764u) + 0.0f);
        put_float(game, out + 84u, float_at(game, 0x08CDE760u) + 0.0f);
    }
    if (u8_at(game, self + 56u) != 0u) {
        put8(game, out + 88u, static_cast<u8>(static_cast<u8>((func_08A4CCE8(game, out, word(game, self + 60u))))));
        put(game, out + 88u, word(game, out + 88u) | 256u);
    } else {
        (void)func_08A4D738(game, out, 0.0f, 0.0f);
    }
    (void)bit(word(game, out + 88u), 169u, 16u);
}

} // namespace gt::game
