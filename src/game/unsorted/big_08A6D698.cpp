// 0x08A6D698 (a0 = this, a1 = the Adhoc result holder, a3 = a Ref to a string-like object): removes the first
// occurrence of that object's text from the std::string at this+0x14 and hands the string back as a new Adhoc
// string through the holder (0x08A6D2D4 builds it, 0x08A5BAD8 assigns it unless the holder is the local one).
//   * the object's virtual +0xC (toString) fills the local std::string at sp+0xC; 0x08B8D750 finds it in this+0x14
//     (find(chars, 0, length)); the local string is released (shared count at chars-4, 0x08B8542C when it drops
//     to zero, nothing for the shared empty rep 0x08D74FD0);
//   * a hit at `pos` asks the object for its text again (into sp+4), throws out_of_range (0x08B5AEDC) when pos is past
//     the end, else erases min(length, size - pos) characters through 0x08B8634C(this+0x14, pos, count, 0); the
//     second local string is released after the result is built;
//   * a null Ref goes to the error stub 0x08A5BB7C and then reads the null pointer.
// v0 on return is the last call's result (0x08A5B9EC or the second release's), as in the original.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A6D698 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kErrorStub = 0x08A5BB7Cu;
constexpr u32 kFind = 0x08B8D750u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kErase = 0x08B8634Cu;
constexpr u32 kThrowOutOfRange = 0x08B5AEDCu;
constexpr u32 kNewStringObject = 0x08A6D2D4u;
constexpr u32 kHolderAssign = 0x08A5BAD8u;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;
constexpr u32 kErrorText = 0x08CB06B8u;
constexpr u32 kRangeText = 0x08CB0740u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Drops one reference to the std::string whose characters are at `chars`.
void release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    const s32 old = static_cast<s32>(call(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}));
    if (old > 0) return;
    call(rt, ctx, kStringRepDestroy, {rep, allocator});
}

// The object's toString (virtual +0xC) into the std::string slot `out`; v0 = the vtable and v1 = the slot as the
// original leaves them (`lw v0, 0(obj)` / `lw v1, 0xC(v0)`), except that the second call reloads them the other way.
void to_string(Runtime &rt, AllegrexContext &ctx, u32 object, u32 out, bool table_in_v1) {
    const u32 table = word(rt, object);
    const u32 slot = word(rt, table + 0xCu);
    ctx.gpr[2] = table_in_v1 ? slot : table;
    ctx.gpr[3] = table_in_v1 ? table : slot;
    ctx.gpr[2] = call_guest(rt, ctx, slot, {out, object});
}

void func_08A6D698(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 argument = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = self + 0x14u;
    u32 object = word(rt, argument);
    if (object == 0u) call(rt, ctx, kErrorStub, {kErrorText});
    to_string(rt, ctx, object, frame.at(0xCu), false);
    u32 needle = word(rt, frame.at(0xCu));
    const s32 position = static_cast<s32>(call(rt, ctx, kFind, {text, needle, 0u, word(rt, needle - 0xCu)}));
    release(rt, ctx, needle, frame.at(1u));
    bool erased = false;
    if (position != -1) {
        object = word(rt, argument);
        if (object == 0u) call(rt, ctx, kErrorStub, {kErrorText});
        to_string(rt, ctx, object, frame.at(4u), true);
        const u32 size = word(rt, word(rt, text) - 0xCu);
        const u32 needle_size = word(rt, word(rt, frame.at(4u)) - 0xCu);
        if (size < static_cast<u32>(position)) {
            call(rt, ctx, kThrowOutOfRange, {kRangeText});
            return;
        }
        const u32 rest = size - static_cast<u32>(position);
        call(rt, ctx, kErase, {text, static_cast<u32>(position), needle_size < rest ? needle_size : rest, 0u});
        erased = true;
    }
    const u32 local = frame.at(8u);
    call(rt, ctx, kNewStringObject, {local, text});
    if (holder != local) call(rt, ctx, kHolderAssign, {holder, word(rt, local)});
    call(rt, ctx, kHolderDestroy, {local});
    if (erased) release(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

} // namespace
} // namespace big_08A6D698
} // namespace gt::game

GT_DECOMP(0x08A6D698u, gt::game::big_08A6D698::func_08A6D698, gt::ReturnKind::Word);
