// Big function 0x08C1C304 (a0 = the list header, a1 = the first node, a2 = the end node; the header's sentinel is
// a0 + 4, its size word at +0x14, its first-node word at +0xC, its last-node word at +0x10).
//
// Drops the nodes from a1 up to a2 (std::list-style range erase). When the range is the whole list (a1 is the first
// node and a2 the sentinel), 0x08B87AB0(header, word(header + 8)) drops it and the header is reset to empty; v0 is that
// answer. An empty range answers the shared 0x08D74FD0 word's high half (lui v0 0x08D70000). Otherwise each node is
// walked: 0x08B5F100(current) gives the next node, 0x08B5F444(previous, sentinel) the node to release; its +0x14 is
// released through 0x08A5B9EC, its text at +0x10 is dropped unless it is the shared empty 0x08D74FD0 (then 0x08B60804
// is asked whether the text is referenced, and 0x08B8542C frees it when not, signed <= 0), and the node goes through
// 0x08A5BC54(node, 0x18, 4). The size word is decremented per node; the walk ends at a2 with v0 = the decremented size.
//
// Written by hand from `tools.disasm 08C1C304` as structured C (the saved s-registers are restored by SavedRegisters,
// the frame by GuestFrame).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C1C304 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them (a0 in order); v0 / v1 / f0 are the
// callee's afterwards.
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

u32 call_value(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_set(rt, ctx, address, arguments).v0;
}

// The callee-saved general registers: the originals save and restore them, the bodies set them because callees may
// read them. Restored on every exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.gpr[reg];
            ++index;
        }
    }
    ~SavedRegisters() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.gpr[registers_[index]] = saved_[index];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    std::array<unsigned, 10> registers_{};
    std::array<u32, 10> saved_{};
};

} // namespace

} // namespace big_08C1C304
} // namespace gt::game

