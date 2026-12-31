// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

u32 compare_with_virtual(Game &game, u32 self, u32 other, u32 absent) {
    GT_FRAME(0x10u);
    u32 result = absent;
    if (other != 0u) {
        const u32 value = call_pointer(game, word(game, word(game, self) + 0xCu), {self}).v0;
        result = static_cast<u32>(libc_strcasecmp(game, value, other)) == 0u ? 1u : 0u;
    }
    return result;
}

u32 make_listener(Game &game, u32 initialize, u32 priority, u32 factory, u32 vtable) {
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = 1u;
    if (initialize == 1u) {
        low_word_before(game, 0xFFFFu); answer = 0xFFFFu;
        if (priority == 0xFFFFu) {
            const u32 object = call_address(game, factory, {initialize, priority}).v0;
            put(game, object + 8u, func_08B9BF48(game));
            put(game, object + 4u, vtable);
            answer = vtable;
        }
    }
    return answer;
}

} // namespace

GT_FUNCTION(0x0886A950u, compare_object_tag_string, Word, (Game &game, u32 self, Ptr<u8> text)) {
    return compare_with_virtual(game, self, text, 0u);
}

GT_FUNCTION(0x0886AE8Cu, filter_by_virtual_comparison, Word, (Game &game, Ptr<Object_08854CAC> self, Ptr<u8> filter)) {
    return compare_with_virtual(game, self, filter, 1u);
}

GT_FUNCTION(0x088F29ECu, register_static_listener, Word, (Game &game, u32 initialize, u32 priority)) {
    return make_listener(game, initialize, priority, 0x08BB9194u, text_08CA0B70);
}

GT_FUNCTION(0x088F4104u, register_static_listener_2, Word, (Game &game, u32 initialize, u32 priority)) {
    return make_listener(game, initialize, priority, 0x08BB9194u, text_08CA0B88);
}

GT_FUNCTION(0x089062A8u, make_listener_object, Word, (Game &game, u32 initialize, u32 priority)) {
    return make_listener(game, initialize, priority, 0x08BBD4A4u, text_08CA1660);
}

// 0x08AAB760: formats printed_value's sign-extended byte with 0x08B37640(sp, 0x08CB3190, it) and 0x08B35F60(sp), passes the text to
// 0x08BEED1C(a0, sp, text) and returns a0.
GT_FUNCTION(0x08AAB760u, append_signed_byte, Void, (Game &game, u32 self, u32 printed_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, buffer, 0u);
    gt_libc_sprintf(game, address_of(buffer), text_08CB3190, sext(printed_value & 0xFFu, 8u));
    const u32 text = gt_libc_strlen(game, address_of(buffer));
    String_append_text(game, self, &buffer, text);
}

// 0x08AAB800: the same with printed_value's sign-extended half and 0x08CB3190.
GT_FUNCTION(0x08AAB800u, append_signed_short, Void, (Game &game, u32 self, u32 printed_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, buffer, 0u);
    gt_libc_sprintf(game, address_of(buffer), text_08CB3190, sext(printed_value & 0xFFFFu, 16u));
    const u32 text = gt_libc_strlen(game, address_of(buffer));
    String_append_text(game, self, &buffer, text);
}

} // namespace gt::game
