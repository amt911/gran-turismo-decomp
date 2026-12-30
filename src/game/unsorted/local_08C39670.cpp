// Functions that share the helpers of this file.
#include "gt/globals/08CD5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08C38B2C / 0x08C39000 / 0x08C39670 / 0x08C3AC60 / 0x08C3B134 (a0 = this, text = a name, a2 and a3 = two 8-byte records):
// 0x08A69B3C fills the local at sp+8, a 0x24-byte block comes from 0x08A5BC20 and is constructed by 0x08A80214 with that
// local; its vtable goes to +0, a2's first word to +0x14 and its second to +0x18, a3's first to +0x1C and its second to
// +0x20, and 0x08A69D68(local, a2's first word) runs. The block is then held by the smart pointer at sp+4 (0x08A5D414),
// handed to 0x08A7C5C8(this, that pointer), and the pointer is released. v0 = the release's.
void build_record_object(Game &game, u32 self, u32 text, u32 from, u32 to, u32 vtable) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A69B3C, local, 8u);
    GT_LOCAL(Object_08A7C5C8_1, pointer, 4u);
    const u32 from0 = word(game, from);
    const u32 from1 = word(game, from + 4u);
    const u32 to0 = word(game, to);
    const u32 to1 = word(game, to + 4u);
    Symbol_from_text(game, &local, text);
    const u32 block = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, block, address_of(local));
    put(game, block, vtable);
    put(game, block + 0x18u, from1);
    put(game, block + 0x14u, from0);
    put(game, block + 0x20u, to1);
    put(game, block + 0x1Cu, to0);
    Symbol_release(game, &local.symbol);
    local_0 = block;
    func_08A5D414(game, &pointer.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, self, &pointer);
    gt_core_holder_destroy(game, &pointer.value_holder);
}

} // namespace

GT_FUNCTION(0x08C39670u, build_record_object_2, Void, (Game &game, Ptr<Object_08808D54> self, u32 text_08CB3F74, u32 from, u32 to)) {
    build_record_object(game, self, text_08CB3F74, from, to, methods_08CD5848);
}

GT_FUNCTION(0x08C3AC60u, build_record_object_3, Void, (Game &game, Ptr<Object_08808D54> self, u32 text_08CB412C, u32 from, u32 to)) {
    build_record_object(game, self, text_08CB412C, from, to, methods_08CD5D58);
}

} // namespace gt::game
