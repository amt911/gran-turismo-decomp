// Big function 0x08A44F5C (a0 = a record, a1 = the result holder, a3 = a holder whose word 0 is a second record): the Adhoc
// native that answers whether two records differ. Slot 0xD8 of each record's vtable answers its size (called with the result
// holder as a1, which the getters ignore); sizes that differ answer 1 at once. Otherwise slot 0xDC (index 0) answers each
// record's bytes and 0x08B36170 compares them over the first record's size: the answer is (result != 0). The answer is built
// into a frame holder with 0x08A97A6C, handed to the result holder with 0x08A5BAD8 (unless that is the frame itself) and the
// frame holder released with 0x08A5B9EC. A null second record calls the null check 0x08A5BB7C(0x08CADDF4) first, which is an
// empty function, so the reads go on. v0 / v1 / f0 are the last release's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A44F5C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, with `v1` and `f0` too.
void call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// s0-s5 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

}  // namespace
}  // namespace big_08A44F5C
}  // namespace gt::game

