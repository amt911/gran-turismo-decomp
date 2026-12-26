// 0x08C54E74 (a0 = this, a1 = the source): std::basic_ios::copyfmt-style copy of the format state of a stream object.
// The object keeps up to 8 callback records of 8 bytes inline at +0x24 (more go into a buffer 0x08B6461C allocates for
// count * 8 bytes and zero-fills); the data pointer is at +0x68, the count at +0x64, a reference-counted holder at +0x18
// (0x08B6085C adds a reference), the flags/width/precision words at +4 / +8 / +0xC / +0x70, the lazily widened fill at
// +0x74 / +0x75 (0x08C5477C(obj, 0x20) fills it in), the locale sub-object at +0x6C and the state word at +0x10.
//   * the copy goes through the library's own helpers in the original's order: 0x08B6534C(this, 0) (event: erase),
//     the old buffer released with 0x08B61FC0 unless it is the inline one, 0x08B653DC(this), the records and words,
//     the locale copy (0x08B5C450 into a frame temporary, 0x08B5D1E0 assigns it to this + 0x6C, 0x08B5D34C releases the
//     temporary), 0x08C548C4(this, this + 0x6C), 0x08B6534C(this, 2), the word at +0x10 and finally
//     0x08C54CFC(this, word(this + 0x14)) (set the state, which may throw).
// v0 = this (also when this == source, which does nothing).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C54E74 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08C5477C(obj, 0x20): the widened space character, cached in the object's +0x74 byte with its +0x75 flag.
void widen_fill(Runtime &rt, AllegrexContext &ctx, u32 object) {
    put_byte(rt, object + 0x74u, call(rt, ctx, 0x08C5477Cu, {object, 0x20u}));
    put_byte(rt, object + 0x75u, 1u);
}

} // namespace

} // namespace big_08C54E74
} // namespace gt::game

#define BIG1(address, name, kind) GT_DECOMP(address, gt::game::big_08C54E74::name, gt::ReturnKind::kind)
