// New batch main 1016 (draft, unverified): six functions handed to this batch, structured C from tools.disasm.
// Drafts of 089A2C00 / 08A192D4 / 08A7B8C8 / 08BBAA74 existed in earlier batches; each was checked against the asm again
// here and corrected where it differed (089A2C00's out-of-range phase answers 0xFFFF, not 1; 08BBAA74's null-world exit
// leaves v0 = 0; 08BA86F4 leaves v0 untouched when count is 0).
// Registration: v0 is what the asm leaves on every path, argument registers are set per call, and delay slots run before
// the call they belong to. Skip notes: none of the six is a setjmp-shaped record save.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1016 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the context like the original's, with the arguments in a0-a3 / t0-t3.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// ---------------------------------------------------------------------------------------------------------------------
// 0x089A2C00 (a0 = phase, a1 = id): the module's event handler. Phase 1 with id 0xFFFF registers the module: two helper
// calls, then fourteen name/handler pairs (each a two-word descriptor read from a table at 0x08C8C580..0x08C8C5E8 into the
// frame, the pair handed to 0x08BF5AC0). Phase 0 with id 0xFFFF tail-calls 0x08B28DC4. v0 = 0xFFFF for an unknown phase or
// a non-wildcard id; the last registration's answer on the success path.

// ---------------------------------------------------------------------------------------------------------------------
// The child-walk pair 0x08A192D4 / 0x08A7B8C8: one body, two constant sets. The node at a0 + 0x14 is walked for the visitor
// a1: its path is built (0x08A7F8E8), announced (0x08A8DB8C) and the child list (0x08A7D1F8 over a frame sentinel) is
// iterated; a child whose owner is the walked node goes straight to the visitor's slot 0x28, another owner is looked up
// (0x08A7C0E0), given its own path and passed through 0x08A8CE2C (or wrapped through 0x08A7BCC0 / 0x08A7B544), then
// 0x08A9032C applies the visitor to the child. The temporaries and the two strings are destroyed on the way out.
struct ChildWalk {
    u32 container_null;
    u32 child_null;
    u32 output_null;
    u32 wrapper_null;
    u32 separator;
    u32 path1;
    u32 held;
    u32 path2;
    u32 output;
    u32 cursor;
    u32 alternate;
    u32 key;
};

// 0x08A192D4 — the walk of the children of a0->+0x14 for the visitor a1.

// 0x08A7B8C8 — the same body with its own constants (and its own frame slots).

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B2D824 (a0 unused, a1 = an argument block whose first word it reads): a worker entry. It opens 0x08CB5454, prepares
// a stream, writes a header through the stream buffer, copies the block at 0x08D68D54 (0x08D68D50 bytes, 0x10000 at a
// time), reads it back in 0x10000-byte chunks (counting the chunks 0x08B36170 finds equal), writes the count twice,
// closes the stream and leaves the thread state 0x08D68CF8 at 1; v0 = 0x08C7AA68(0)'s answer.
struct SavedSlot {
    unsigned reg;
    u32 offset;
};
class SavedRegisters {
public:
    SavedRegisters(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots)
        : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (const SavedSlot &slot : slots) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
};
// ---------------------------------------------------------------------------------------------------------------------
// 0x08BBAA74 (self, actor): returns with v0 = 0 when self->+8 (the world object) is null. Otherwise it sets two graphics
// states up, reads the actor's position (0x08AF26F0) and direction (0x08AF2724), passes the world's +0x68 to
// 0x08AF8904 and walks self->+0xC: for each element (virtual slot 8 is the count, slot 0xC fills an index half at frame
// +0x1C and the box/plane/point pointers at +0x20 / +0x28 / +0x24) the record world->+0xA4[world->+0x30[i].half(+0x2C)]
// is tested against the scale at 0x08CE9ECC (squared distance and dot product), and a passing record runs the graphics
// calls below; the world is closed with 0x08AF8434.

} // namespace
} // namespace new_batch_main_1016
} // namespace gt::game

#define NEW1016(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1016::name, gt::ReturnKind::kind)
