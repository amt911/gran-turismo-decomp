// Big function 0x08832E2C (MOrganizer::getRaceDisplayState, config/symbol_addrs.txt): an Adhoc native taking
// (a0 = the result slot, a1 = a pointer to the Ref holding `self`, a2 = argc, a3 = argv, an array of Refs).
//
// With at least one argument, the first (null reports through 0x08A5BB7C) is asked for a number through its virtual
// slot +0x3C. 0x088297A8 casts the Ref to its class (null reports again) and 0x088294D0 reads the field +0x18 of the
// object. That object goes to 0x0885EE58, whose answer and the number select, through 0x088936F8, a 0x14C-byte
// record: the record is copied into a fresh zeroed block (0x08B62344 new, 0x08B36018 memset) and 0x088221F4 loads
// the Ref that 0x08A52AB8 wraps around the block (callback 0x08829350, count -1). The wrapped Ref is assigned to the
// result slot (0x08A5BAD8) before the local Refs are released (0x08A5B9EC).
// v0 is the last call's (0x08A5B9EC on the local Ref), as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08832E2C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kCastToSelf = 0x088297A8u;
constexpr u32 kViewer = 0x088294D0u;
constexpr u32 kTableOf = 0x0885EE58u;
constexpr u32 kRecordAt = 0x088936F8u;
constexpr u32 kNew = 0x08B62344u;
constexpr u32 kMemset = 0x08B36018u;
constexpr u32 kLoadRef = 0x088221F4u;
constexpr u32 kWrap = 0x08A52AB8u;
constexpr u32 kCallback = 0x08829350u;
constexpr u32 kAssignRef = 0x08A5BAD8u;
constexpr u32 kReleaseRef = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;
constexpr u32 kRecordSize = 0x14Cu;

} // namespace

void func_08832E2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = ctx.gpr[4];
    const u32 self_ref = ctx.gpr[5];
    const s32 argc = static_cast<s32>(ctx.gpr[6]);
    const u32 argv = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 wrapped = frame.at(0u);  // the Ref 0x08A52AB8 fills
    const u32 self = frame.at(4u);     // `self` cast
    const u32 loaded = frame.at(8u);   // the Ref 0x088221F4 loads

    u32 number = 0u;
    if (argc > 0) {
        const u32 first = word(rt, argv);
        if (first == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9A2B4u});
        number = call_set(rt, ctx, word(rt, word(rt, first) + 0x3Cu), {first}).v0;
    }

    (void)call_set(rt, ctx, kCastToSelf, {self, self_ref});
    if (word(rt, self) == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9A2F8u});
    const u32 viewer = call_set(rt, ctx, kViewer, {word(rt, self)}).v0;
    (void)call_set(rt, ctx, kReleaseRef, {self});
    const u32 table = call_set(rt, ctx, kTableOf, {viewer}).v0;

    const u32 block = call_set(rt, ctx, kNew, {kRecordSize}).v0;
    (void)call_set(rt, ctx, kMemset, {block, 0u, kRecordSize});
    const u32 record = call_set(rt, ctx, kRecordAt, {table, number}).v0;
    for (u32 offset = 0u; offset < kRecordSize; offset += 4u) put(rt, block + offset, word(rt, record + offset));

    (void)call_set(rt, ctx, kLoadRef, {loaded});
    const u32 holder = word(rt, loaded);
    if (holder == 0u) (void)call_set(rt, ctx, kNullRef, {0x08C9B1D4u});
    (void)call_set(rt, ctx, kWrap, {wrapped, holder, block, 0xFFFFFFFFu, kCallback, 0u});
    if (result_slot != wrapped) (void)call_set(rt, ctx, kAssignRef, {result_slot, word(rt, wrapped)});
    (void)call_set(rt, ctx, kReleaseRef, {wrapped});
    (void)call_set(rt, ctx, kReleaseRef, {loaded});
}

} // namespace big_08832E2C
} // namespace gt::game

GT_DECOMP(0x08832E2Cu, gt::game::big_08832E2C::func_08832E2C, gt::ReturnKind::Word);
