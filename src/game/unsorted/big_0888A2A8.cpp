// 0x0888A2A8 (a0 = this, a1 = a source object): fills the record vector at this + 0x40 ({+0 begin, +4 end,
// +8 capacity end} of 0xAC-byte records) from the source object. A null source first empties the vector
// (0x08BAAD9C erases [begin, end), or 0x08BAB0A0 inserts nothing when it already is empty) and then falls
// into the common part, which faults on the null object in the original just the same. The common part:
// 0x088CD73C(this, source) copies the object's header fields; the source's virtual slot 8 gives the record
// count, the vector is erased down to it (0x08BAAD9C from begin + count * 0xAC) or grown with default records
// (0x08BAB0A0, count - size of them at the end); then each record i gets 0x088CD9C8(record, object, value)
// where object = virtual slot 0x18 of the source (skipped when 0) and value = virtual slot 0x3C.
// The record count is (end - begin) >> 2 times 0x2FA0BE83, the low word of the division by 43 (0xAC / 4)
// as the original's `mult` leaves it. The frame holds the two element templates (0x08CC3528 / 0x08CC1AA8
// are their vtables).
// v0 = 0 (the loop test's last slt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0888A2A8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCopyHeader = 0x088CD73Cu;
constexpr u32 kCopyRecord = 0x088CD9C8u;
constexpr u32 kErase = 0x08BAAD9Cu;    // (vector *, first, last)
constexpr u32 kInsert = 0x08BAB0A0u;   // (vector *, position, count, template *)
constexpr u32 kTemplateVtable = 0x08CC3528u;
constexpr u32 kRecordVtable = 0x08CC1AA8u;
constexpr u32 kRecordInverse = 0x2FA0BE83u;
constexpr u32 kRecordSize = 0xACu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 record_count(u32 begin, u32 end) { return static_cast<u32>(static_cast<s32>(end - begin) >> 2) * kRecordInverse; }

void func_0888A2A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x180u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 vector = self + 0x40u;
    if (source == 0u) {
        const u32 begin = word(rt, vector);
        const u32 end = word(rt, vector + 4u);
        const u32 size = record_count(begin, end);
        put(rt, frame.at(0x150u), kTemplateVtable);
        put(rt, frame.at(0x154u), 0u);
        if (size != 0u) call(rt, ctx, kErase, {vector, begin, end});
        else call(rt, ctx, kInsert, {vector, end, 0u, frame.at(0xACu)});
        put(rt, frame.at(0x150u), kRecordVtable);
    }
    call(rt, ctx, kCopyHeader, {self, source});
    const u32 count = call_indirect(rt, ctx, word(rt, word(rt, source) + 8u), {source});
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 size = record_count(begin, end);
    put(rt, frame.at(0xA4u), kTemplateVtable);
    put(rt, frame.at(0xA8u), 0u);
    if (count < size) call(rt, ctx, kErase, {vector, begin + count * kRecordSize, end});
    else call(rt, ctx, kInsert, {vector, end, count - size, frame.at(0u)});
    put(rt, frame.at(0xA4u), kRecordVtable);
    u32 offset = 0u;
    for (s32 index = 0;; ++index) {
        const u32 first = word(rt, vector);
        const u32 record = first + offset;
        offset += kRecordSize;
        if (!(index < static_cast<s32>(record_count(first, word(rt, vector + 4u))))) break;
        const u32 object = call_indirect(rt, ctx, word(rt, word(rt, source) + 0x18u), {source});
        if (object == 0u) continue;
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, source) + 0x3Cu), {source});
        call(rt, ctx, kCopyRecord, {record, object, value});
    }
    ctx.gpr[2] = 0u;
}

} // namespace
} // namespace big_0888A2A8
} // namespace gt::game

GT_DECOMP(0x0888A2A8u, gt::game::big_0888A2A8::func_0888A2A8, gt::ReturnKind::Word);
