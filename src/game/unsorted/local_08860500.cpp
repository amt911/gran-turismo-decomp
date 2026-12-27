// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Sets the busy byte +0x3FDB of *self, rebuilds the list (0x08860080 with flags), hands it to 0x088D7DFC with first and
// second, then clears the byte.
GT_FUNCTION(0x08860500u, func_08860500, Word, (Game &game, Ptr<Object_08860500> self, u32 first, u32 second, u32 flags)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08860080> data = self->f0;
    data->f3FDB = 1u;
    const Ptr<Object_08860080> rebuilt = self->f0;
    const Ptr<Object_08865F04_2> handle = data->f5AC;
    VisibleRegisters visible(game);
    visible.set(0u, handle);
    visible.set(1u, self);
    visible.set(2u, second & 0xFFu);
    visible.set(3u, first);
    func_08860080(game, rebuilt, flags & 0xFFu);
    const u32 answer = func_088D7DFC(game, handle, first, second & 0xFFu, address_of(self->f0->f3E7C));
    self->f0->f3FDB = 0u;
    return answer;
}

// (self, value): the object 0x08927120(self) answers has its slot 0x24 called; the result goes with value to 0x08B4E734.
// When the byte at self + 0x2107 is set, 0x08B4F47C(value, pi / 2) is a tail call.
GT_FUNCTION(0x08927A0Cu, func_08927A0C, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_0886CBE8_1> value)) {
    Frame frame(game, 0x10u);
    const Saved saved(game, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = func_08927120(game, self);
    const u32 result = call_virtual(game, object, 0x24u, {object}).v0;
    func_08B4E734(game, value, result);
    if (self->f2107 != 0u) {
        frame.close();
        func_08B4F47C(game, value, float_of(0x3FC90FDBu));
    }
}

// Formats a number taken from the source's float and builds the object from that text.
GT_FUNCTION(0x08A87B50u, func_08A87B50, Word, (Game &game, Ptr<Object_08A876C8> self, Ptr<Object_08A87B50_1> source)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(0x1u);
    const u64 number = func_08B70F28(game, source->f14);
    const u32 leftover = later_argument(game, 3u);
    gt_libc_snprintf(game, text, 0x20u, 0x08CB19BCu, leftover, static_cast<u32>(number), static_cast<u32>(number >> 32));
    func_08B85EB8(game, pointer_cast<Object_08B85EB8>(self), text, frame.at(0x0u));
    return self;
}

// Formats into buffer with format and the variable arguments after them: builds a string stream over the buffer's current
// length and hands it to 0x08B7F220.
GT_FUNCTION(0x08B7B5D8u, func_08B7B5D8, Word, (Game &game, Ptr<u8> buffer, u32 format)) {
    Frame frame(game, 0x90u);
    const u32 va_list_slot = frame.at(0u);
    const u32 stream = frame.at(4u);
    const u32 variadic = frame.at(0x78u);
    for (u32 n = 0u; n < 6u; ++n) put(game, variadic + n * 4u, later_argument(game, 2u + n));
    put(game, stream + 0x10u, buffer);
    put(game, stream, buffer);
    put16(game, stream + 0xCu, 4u);
    const u32 length = gt_libc_strlen(game, buffer);
    put(game, stream + 0x20u, 0x08B7B5D0u);
    put(game, va_list_slot, variadic);
    put(game, stream + 0x14u, length);
    put(game, stream + 4u, length);
    put(game, stream + 0x30u, 0u);
    put(game, stream + 0x44u, 0u);
    const u32 locale = func_08B796C4(game);
    return func_08B7F220(game, locale, stream, format, word(game, va_list_slot));
}

} // namespace gt::game
