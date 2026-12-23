// 0x08B42710 (a0 = this, a1 = a mode byte): a 64-bit stamp throttle, written from tools.disasm. The object at
// word(this + 0xB0) answers a 64-bit stamp (v0, v1) through its vtable slot +0x1C; the distance to the stamp kept at
// +0x918 / +0x91C becomes a magnitude (sign applied to both halves, then a two's-complement negation with a borrow).
// A nonzero mode, a magnitude whose high word is positive, or a low word from 0x4E21 on runs the work at once. A
// smaller one asks the object at word(this + 0x930): when its word +0x644 is 0x64 the function ends with v0 = that
// object; otherwise the work runs only when the low word reaches 0xBB9 (and the high word is zero), else v0 is the
// `sltiu` answer (1) left by the delay slot. The work builds a record in the 0x550-byte frame through 0x08B47AB8 /
// 0x08B47AD4 / 0x08B47B40, fills its words +8 / +0xC with the stamp, stores the stamp at +0x918 / +0x91C and calls
// 0x08B426A8(this, this's virtual +0x94, record, 1) before 0x08B47ACC(record) ends it (v0 is that call's).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B42710 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0-s3 hold what the original keeps in them: the callees save them on the guest stack, and 0x08B3EE18's search of a
// garbage list can walk that far and find `this` there.
struct KeptRegisters {
    explicit KeptRegisters(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 4u; ++i) value[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters() {
        for (unsigned i = 0u; i < 4u; ++i) ctx.gpr[16u + i] = value[i];
    }
    AllegrexContext &ctx;
    u32 value[4];
};

} // namespace
} // namespace big_08B42710
} // namespace gt::game

