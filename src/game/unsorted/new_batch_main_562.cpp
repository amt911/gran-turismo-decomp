// New batch main 562, draft: hand-written structured C from tools.disasm for functions the gate has no useful inputs for.
// Not a family: a name-table sizing pass, a timer state update, a 0xF0-byte block copy and a 4x4 matrix inverse.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_562 {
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
// A byte-for-byte block copy through guest memory (the originals use lwl/lwr + swl/swr, same bytes).
void copy_bytes(Runtime &rt, u32 destination, u32 source, u32 size) {
    for (u32 i = 0; i < size; ++i) rt.memory().store8(destination + i, rt.memory().load8(source + i));
}

// 0x08AD0C9C (a0 = object, a1 = array of eight string pointers): asks the object's vtable slot 0x6C, prepares the
// sizes of the eight named blocks (`((size + 0x7F) & ~0x7F) + 0x80` each) and uploads them; then for each name, builds
// one more block and installs the resource at object+0x74 (or 0). Ends in a tail call to 0x08B34B24(object + 4).

// 0x08B3177C (a0 = object): returns the signed word at +0xC when it is negative; otherwise flushes a pending byte flag
// at +8 (tail call 0x08B3027C), runs the two timer checks against the stored 64-bit value at +0x9640..+0x9644 and ends
// in a tail call to 0x08B3027C (handled) or 0x08B31600. 0x08B2E05C is the 64-bit clock (v0 = low, v1 = high).

// 0x08AAADC8 (a0 = object, a1 = an argument passed on): the object's +4 sub-object is released, a scratch structure at
// sp+0xC is built and filled from a1, the vectors at +0x38/+0x3C and the list at +0x20.. are trimmed, then the +4
// sub-object is called through its vtable slots 0x118 and 0x114. 0x08D74FD0 is the empty-list sentinel and
// 0x08A5BB7C an assert that this build leaves empty.

// 0x08C49F74 (a0 = source, a1 = end of the source range, a2 = destination): copies 0xF0-byte blocks from a0 up to a1
// (a null destination skips a block but still advances both pointers) and returns the advanced destination.

// 0x08B13388 (a0 = object): opens the stream at object+0xAC (the retry loop around 0x08C7A848 / 0x08B33C0C), reads the
// 0x40-byte header block the object filled into the scratch buffer at sp+0x80 and, for the two known fourcc tags
// (0x71D319F3, 0x515111D3), parses the seven fields and the 0x28-byte header into object+0x208..+0x22C, sets up the
// ring buffers and ends with 0x08B11E3C(object). Any other tag returns the 0x515111D3 constant.

} // namespace
} // namespace new_batch_main_562
} // namespace gt::game

#define MAIN562(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_562::name, gt::ReturnKind::kind)
