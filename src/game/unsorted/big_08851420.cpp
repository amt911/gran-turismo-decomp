// 0x08851420 (an Adhoc native: a0 = the result holder, a1 = a pointer to the Ref holding `self`, cast to its class by
// 0x088547C4): builds the Adhoc value that carries one record of the tuning/status
// block the game keeps (the object 0x088547C4 hands back, then 0x08854678 / 0x088A5C18 fill a 0x28-byte local from it):
//   * three Adhoc arrays of 12 elements (0x08A98C1C, each Ref in the frame at +0x14, +0x18, +0x1C) are filled
//     element by element from three halfword tables the record gave (frame +0x28, +0x40, +0x58), each halfword made
//     an Int object (0x08A85B1C) and assigned into the element (0x08A5BAD8);
//   * a fourth, 4-element array (+0x20) takes the word at +0x24 into its element 0 and the three arrays as
//     elements 1..3;
//   * the result holder (a0) receives that array object.
// Every Ref in the frame is destroyed with 0x08A5B9EC; the return is the last call's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08851420 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kGetRecordRef = 0x088547C4u;
constexpr u32 kRecordFrom = 0x08854678u;
constexpr u32 kFillRecord = 0x088A5C18u;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kNewIntObject = 0x08A85B1Cu;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kRecordText = 0x08C9D3BCu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

s32 half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// element = Int(value): the element slot is the array object's storage (+0x14) plus the offset. `storage` is read
// before the Int is built, as the original does.
void set_element(Runtime &rt, AllegrexContext &ctx, u32 temp, u32 array_ref, u32 offset, s32 value) {
    const u32 array = word(rt, array_ref);
    const u32 storage = word(rt, array + 0x14u);
    (void)call(rt, ctx, kNewIntObject, {temp, static_cast<u32>(value)});
    const u32 element = storage + offset;
    if (element != temp) (void)call(rt, ctx, kAssign, {element, word(rt, temp)});
    (void)call(rt, ctx, kDestroy, {temp});
}

void func_08851420(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    const u32 result = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const u32 record_ref = frame.at(0x10u);
    (void)call(rt, ctx, kGetRecordRef, {record_ref, self_ref});
    u32 record = word(rt, record_ref);
    if (record == 0u) (void)call(rt, ctx, kNullCheck, {kRecordText});
    record = call(rt, ctx, kRecordFrom, {record});
    (void)call(rt, ctx, kDestroy, {record_ref});
    (void)call(rt, ctx, kFillRecord, {record, frame.at(0x24u)});
    const u32 first = frame.at(0x14u);
    const u32 second = frame.at(0x18u);
    const u32 third = frame.at(0x1Cu);
    (void)call(rt, ctx, kNewArray, {first, 0xCu});
    (void)call(rt, ctx, kNewArray, {second, 0xCu});
    (void)call(rt, ctx, kNewArray, {third, 0xCu});
    for (u32 index = 0u; index != 12u; ++index) {
        const u32 offset = index * 4u;
        set_element(rt, ctx, frame.at(0xCu), first, offset, half(rt, frame.at(0x28u + index * 2u)));
        set_element(rt, ctx, frame.at(8u), second, offset, half(rt, frame.at(0x40u + index * 2u)));
        set_element(rt, ctx, frame.at(4u), third, offset, half(rt, frame.at(0x58u + index * 2u)));
    }
    const u32 outer = frame.at(0x20u);
    (void)call(rt, ctx, kNewArray, {outer, 4u});
    {
        const u32 array = word(rt, outer);
        const u32 slot = word(rt, array + 0x14u);
        (void)call(rt, ctx, kNewIntObject, {frame.at(0u), word(rt, frame.at(0x24u))});
        if (slot != frame.at(0u)) (void)call(rt, ctx, kAssign, {slot, word(rt, frame.at(0u))});
        (void)call(rt, ctx, kDestroy, {frame.at(0u)});
    }
    const u32 members[3] = {first, second, third};
    for (u32 k = 0u; k != 3u; ++k) {
        const u32 slot = word(rt, word(rt, outer) + 0x14u) + 4u * (k + 1u);
        if (slot != members[k]) (void)call(rt, ctx, kAssign, {slot, word(rt, members[k])});
    }
    if (result != outer) (void)call(rt, ctx, kAssign, {result, word(rt, outer)});
    (void)call(rt, ctx, kDestroy, {outer});
    (void)call(rt, ctx, kDestroy, {third});
    (void)call(rt, ctx, kDestroy, {second});
    (void)call(rt, ctx, kDestroy, {first});
}

} // namespace
} // namespace big_08851420
} // namespace gt::game

GT_DECOMP(0x08851420u, gt::game::big_08851420::func_08851420, gt::ReturnKind::Word);
