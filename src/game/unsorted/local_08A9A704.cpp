// Functions that share the helpers of this file.
#include "gt/types/08A9.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release(Game &game, u32 string, u32 scratch) {
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    const u32 data = word(game, string);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

} // namespace

GT_FUNCTION(0x08A9A704u, func_08A9A704, Word, (Game &game, Ptr<Object_08A987EC> output, Ptr<Object_08A9A704_1> list)) {
    constexpr u32 kLiteralHead = 0x08CB23D4u;
    constexpr u32 kLiteralCount = 0x08CB23D8u;
    constexpr u32 kLiteralOpen = 0x08CB23DCu;
    constexpr u32 kLiteralSeparator = 0x08CB23E0u;
    constexpr u32 kLiteralNull = 0x08CB23E4u;
    constexpr u32 kLiteralLong = 0x08CB23E8u;
    constexpr u32 kLiteralClose = 0x08CB23F0u;
    constexpr u32 kLiteralEnd = 0x08CB23F4u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 8u);
    const u32 temporary = frame.at(4u);
    const u32 scratch = frame.at(0u);

    func_08AAB5DC(game, &text);
    const u32 first = func_08AABA8C(game, address_of(text), kLiteralHead);
    const u32 target = list->f0->f24;
    const u32 named = call_pointer(game, target, {list}).v0;
    const u32 name = func_08A7BDB0(game, named);
    func_08AABA8C(game, first, name);
    const u32 stream = func_08AABA8C(game, address_of(text), kLiteralHead);
    const Ptr<u32> begin = list->f14;
    const u32 end = list->f18;
    const u32 counted = func_08AAB8F0(game, stream, static_cast<u32>(static_cast<s32>(end - begin) >> 2));
    func_08AABA8C(game, counted, kLiteralCount);
    func_08AABA8C(game, address_of(text), kLiteralOpen);

    Ptr<u32> cursor = list->f14;
    if (cursor != list->f18) {
        for (;;) {
            if (list->f14 != cursor) func_08AABA8C(game, address_of(text), kLiteralSeparator);
            const Ptr<Object_08A9A704_element> element = *cursor;
            if (element == 0u) {
                func_08AABA8C(game, address_of(text), kLiteralNull);
            } else {
                call_pointer(game, element->f0->fC, {temporary, element});
                func_08AAB710(game, address_of(text), temporary);
                release(game, temporary, frame.at(1u));
            }
            const Ptr<u32> so_far = func_08AAB540(game, &text);
            const u32 length = word(game, *so_far - 0xCu);
            if (length >= 0x81u) {
                func_08AABA8C(game, address_of(text), kLiteralLong);
                break;
            }
            ++cursor;
            if (cursor == list->f18) break;
        }
    }
    func_08AABA8C(game, address_of(text), kLiteralClose);
    func_08AABA8C(game, address_of(text), kLiteralEnd);
    const Ptr<u32> whole = func_08AAB540(game, &text);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(output), whole);
    release(game, address_of(text), scratch);
    return output;
}

} // namespace gt::game
