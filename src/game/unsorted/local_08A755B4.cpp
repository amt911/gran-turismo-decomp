// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_release_block(Game &game, u32 block, u32 scratch) {
    const u32 header = block - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    const s32 count = static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu));
    if (count <= 0) String_free_block(game, header);
}

} // namespace

// Builds `out` from `source`, a text made from `arg` and `last`: three temporary texts in the frame, released from the last to the first.
GT_FUNCTION(0x08A755B4u, Class_08CD3AE8_construct, Word, (Game &game, Ptr<Object_08A7531C> out, Ptr<Object_08A755B4_1> source, Ptr<Object_08808D54> arg, Ptr<u32> last)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<u32> first_text = sp + 4u;
    const Ptr<u32> second_text = sp + 8u;
    const Ptr<Object_08A755B4_t3> third_text = sp + 0xCu;
    Class_08CD4730_construct(game, address_of(out->method_table), source);
    out->method_table = methods_08CD3AE8;
    build_qualified_path(game, first_text, arg, 0u, text_08CB0D94);
    String_copy(game, pointer_cast<Object_08B88F44>(second_text), first_text);
    String_append_text(game, pointer_cast<Object_08BEED1C>(second_text), text_08CB0D94, 2u);
    const Ptr<Object_08A755B4_inner> inner = source->inner;
    const Ptr<u8> suffix = inner->suffix;
    String_copy(game, pointer_cast<Object_08B88F44>(third_text), second_text);
    const u32 length = gt_libc_strlen(game, suffix);
    String_append_text(game, pointer_cast<Object_08BEED1C>(third_text), suffix, length);
    set_interned_name(game, out + 0x14u, third_text);
    own_release_block(game, third_text->owned_block, sp + 2u);
    own_release_block(game, *second_text, sp + 1u);
    own_release_block(game, *first_text, sp);
    return Holder_copy_3(game, out + 0x18u, last);
}

} // namespace gt::game
