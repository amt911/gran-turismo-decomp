// New batch main-1046 (draft, unverified): one function of the two assigned, 0x08C48488. 0x08B6D6B4 was skipped as
// not certain enough (the note is next to the function below). Written as structured C from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1046 {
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

// 0x08C48488 (a0 = vector header {begin, end, capacity}, a1 = position, a2 = element): inserts the 0xF0-byte element at
// `position`. The element at the old end is duplicated into the new slot (end += 0xF0), the staged copy of the source is
// written at the position and the elements between the position and the old last element are shifted one slot forward
// (copy_backward, count = (last - position) / 0xF0 via the signed-division trick (n >> 4) * 0xEEEEEEEF mod 2^32).
// With end == capacity the buffer grows first: count = (end - begin) / 0xF0 likewise; the new size is 2 * count elements
// (0xF0 bytes when count is 0), func_08C481C8 copies [begin, position) into it and answers the slot for the new element,
// func_08C481C8 copies [position, end) after that element, func_08C47014 runs over the old range, the old buffer is freed
// and the header takes the new buffer, the answered end and the new capacity end. v0: the word at source + 0xE0 on the
// no-growth path (the last word of the staged copy the original leaves in v0), the new capacity end after a growth.
//
// 0x08B6D6B4 was skipped: its 529 instructions are a float wheel-packing routine (a 3-float output, float constants read
// from 0x08CB64E8..0x08CB6500, two int/float staging arrays and a base-256 carry chain); a hand transcription was not
// certain enough to register.

constexpr u32 kElementBytes = 0xF0u;

void copy_element(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0u; i < kElementBytes; i += 4u) put(rt, to + i, word(rt, from + i));
}

// The low 32 bits of the product, as `mult` + `mflo` leave them.
u32 mul_lo(u32 a, u32 b) { return static_cast<u32>(static_cast<std::uint64_t>(a) * static_cast<std::uint64_t>(b)); }

} // namespace
} // namespace new_batch_main_1046
} // namespace gt::game

#define NEWMAIN1046(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1046::name, gt::ReturnKind::kind)
