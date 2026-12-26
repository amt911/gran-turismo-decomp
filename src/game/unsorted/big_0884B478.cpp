// 0x0884B478: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc, a3 = argv).
// `self` is cast to the class of the static getter 0x08846E0C through 0x08847008 (-> 0x08846F5C); its field +0x14 is a
// holder whose word 0 is a record carrying two triples of bytes (0x088D4E4C / 0x088D4EC8 / 0x088D4F2C read them at
// +0x6E..+0x70 for index 0 and +0x72..+0x74 for index 1, 0x088D4E68 / 0x088D4EE4 / 0x088D4F48 write them).
//   argc > 0: argv (a3, a pointer to a Ref) is cast by 0x08A98674 (class of the getter 0x08A98330); that object's field
//             +0x14 is an array of six value objects whose vtable slot 0x3C gives each byte (a null entry reports the
//             error 0x08A5BB7C and is dereferenced anyway, as the original does); the six bytes are stored into the record.
//   argc <= 0: the six bytes are read from the record, 0x08A98C1C builds an entry table of six strings, each byte is
//             converted by 0x08A85B1C and assigned into its slot (a slot that is its own temporary is skipped), and the
//             table itself is copied to the result slot a0.
// Every call goes through call_keep: the stub 0x08A5BB7C is a `jr ra` that leaves v0/v1 alone, and the epilogue's v0 is the
// last call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0884B478 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCastSelf = 0x08847008u;       // (out Ref, in Ref *): cast to the class of 0x08846E0C
constexpr u32 kCastArgv = 0x08A98674u;       // (out Ref, in Ref *): cast to the class of 0x08A98330
constexpr u32 kHolderRecord = 0x08846E50u;   // (self) -> self + 0x14
constexpr u32 kRefRelease = 0x08A5B9ECu;
constexpr u32 kRefAssign = 0x08A5BAD8u;      // (dest Ref, source object)
constexpr u32 kNullError = 0x08A5BB7Cu;
constexpr u32 kNewEntryTable = 0x08A98C1Cu;  // (out Ref, count)
constexpr u32 kByteToString = 0x08A85B1Cu;   // (out Ref, value)
constexpr u32 kGetFirst = 0x088D4E4Cu;       // (record holder, index)
constexpr u32 kGetSecond = 0x088D4EC8u;
constexpr u32 kGetThird = 0x088D4F2Cu;
constexpr u32 kSetFirst = 0x088D4E68u;       // (record holder, index, value)
constexpr u32 kSetSecond = 0x088D4EE4u;
constexpr u32 kSetThird = 0x088D4F48u;
constexpr u32 kSelfNullText = 0x08C9CBBCu;
constexpr u32 kEntryNullText = 0x08C9CB80u;

u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `lw v1, 0(object); lw v0, 0x3C(v1); jalr v0` with a0 = object.
u32 call_value_slot(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x3Cu);
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    return call_keep(rt, ctx, method, {object});
}

// Casts the Ref at `source` and returns the holder record (self + 0x14) after releasing the temporary Ref at `temporary`.
u32 cast_self_record(Runtime &rt, AllegrexContext &ctx, u32 temporary, u32 source) {
    call_keep(rt, ctx, kCastSelf, {temporary, source});
    const u32 self = word(rt, temporary);
    if (self == 0u) call_keep(rt, ctx, kNullError, {kSelfNullText});
    const u32 record = call_keep(rt, ctx, kHolderRecord, {self});
    call_keep(rt, ctx, kRefRelease, {temporary});
    return record;
}

} // namespace
} // namespace big_0884B478
} // namespace gt::game

