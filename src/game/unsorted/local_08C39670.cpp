// Functions that share the helpers of this file.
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

// 0x08C38B2C / 0x08C39000 / 0x08C39670 / 0x08C3AC60 / 0x08C3B134 (a0 = this, a1 = a name, a2 and a3 = two 8-byte records):
// 0x08A69B3C fills the local at sp+8, a 0x24-byte block comes from 0x08A5BC20 and is constructed by 0x08A80214 with that
// local; its vtable goes to +0, a2's first word to +0x14 and its second to +0x18, a3's first to +0x1C and its second to
// +0x20, and 0x08A69D68(local, a2's first word) runs. The block is then held by the smart pointer at sp+4 (0x08A5D414),
// handed to 0x08A7C5C8(this, that pointer), and the pointer is released. v0 = the release's.
void build_record_object(Game &game, u32 self, u32 a1, u32 from, u32 to, u32 vtable) {
    Frame frame(game, 0x40u);
    const u32 local = frame.at(8u);
    const u32 pointer = frame.at(4u);
    const u32 from0 = word(game, from);
    const u32 from1 = word(game, from + 4u);
    const u32 to0 = word(game, to);
    const u32 to1 = word(game, to + 4u);
    func_08A69B3C(game, local, a1);
    const u32 block = func_08A5BC20(game, 0x24u, 4u);
    func_08A80214(game, block, local);
    put(game, block, vtable);
    put(game, block + 0x18u, from1);
    put(game, block + 0x14u, from0);
    put(game, block + 0x20u, to1);
    put(game, block + 0x1Cu, to0);
    func_08A69D68(game, local);
    put(game, frame.at(0u), block);
    func_08A5D414(game, pointer, frame.at(0u));
    func_08A7C5C8(game, self, pointer);
    gt_core_holder_destroy(game, pointer);
}

} // namespace

GT_FUNCTION(0x08C39670u, func_08C39670, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u8> a1, u32 from, u32 to)) {
    build_record_object(game, self, a1, from, to, 0x08CD5848u);
}

GT_FUNCTION(0x08C3AC60u, func_08C3AC60, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u8> a1, u32 from, u32 to)) {
    build_record_object(game, self, a1, from, to, 0x08CD5D58u);
}

} // namespace gt::game
