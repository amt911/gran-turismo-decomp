// New batch (main session 986). Structured C from tools.disasm, drafted only: the differential gate is the proof.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_986 {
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
// Same, for callees with float arguments (or a v1/f0 the caller reads back).
GuestResult callx(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// 0x08850958: for each of the 11 objects a list points at, takes vtable slot 0x3C into a halfword table, builds two
// 11-element arrays from it (0x08949730), then copy-assigns the result into *(a0)'s member at +0x14 and destroys the
// temporaries.

// 0x088BCE94: a distance falloff in f0: measures the offset of an entry found through self+0x24 (088C50B8 / 088C5324 /
// 088C50C4) against self+8, scales the radius by self+8's 0x6C4 field and the range, takes the falloff 088C4A30(self)
// times the byte at +0x50, and soft-clamps the remainder against self+8's 0x6B4 / 0x538 fields.

// 0x08890554: undoes the load relocation of a module header: the byte-swapped address at +4 is the delta, the field is
// cleared, the three tables (+0xF4 / +0xEC / +0xDC with 0x10, 0x20 and 0x20-byte records) and the header's pointer
// fields get the delta removed. The table counts are signed (`slt`), so a byte-swapped count with bit 31 set runs no
// iterations. Returns 0 when the header was not relocated, 1 otherwise.
inline u32 swapped(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}
inline void unswap_sub(Runtime &rt, u32 address, u32 delta) {
    put(rt, address, swapped(swapped(word(rt, address)) + delta));
}
// 0x088E9838: grades the segment a1..a2 of self: 088DA788(self, node) gives the two nodes' +0x14 / +0x18 keys and +0
// floats, 088D0F98 packs them into a code (v0) plus a float (v1), and the segment's size (088D4F64 / 088D4F00 /
// 088D4E84 on self+4 with the code's sign) turns into a 1 + fraction value stored at the end node's +0x50 and handed to
// self+0x148's vtable slot 0x74 as f12. v0 = that call's answer.

// 0x08905594 (a0 = out, a1 = point, a2 / a3 / t0 / t1 = four 12-byte xyz vertices): the segment / triangle test. The two
// edges of the a2..t0 and a3..t1 pairs give two barycentric parameters (out[0] / out[1], the degenerate case divides
// directly) and the point's y is interpolated into out[2]; v0 = 1 when the point is inside. Two early exits (a negative
// cross product at the b edge, a positive one at the c-d edge) leave v0 as it was, the other two answer 0.

// 0x08B8B7B4 (a0 = 28-byte records, a1 = index, a2 = count, a3 = a string view: begin at +8, end at +0xC, key words at
// +0 / +4): the heap sift-down. While 2 * index + 2 < count it picks the larger of the two children (08B8A72C on their key
// words at +8 / +0xC), moves that child's record (28 bytes: two words inline, the rest through 08B8AD88) up into the
// parent, and descends; a last lone child is moved up when the count ends there. The value's view is then copied out
// into a 08A5BC20 allocation, the record is inserted (08B8B630) and the copy freed (08A5BC54). v0 = that free's answer
// (or the halfword count when the allocation was null).

// 0x088BD6BC (a0 = a pose, a1 = the object with the 0x2C height, a2 = the sound object, a3 = the state with 0x1AC,
// t0 = passed through): a volume/attenuation value in f0. Reads two indexed entries (0894268C of a2's object, mode 0 and
// 2, index = the signed byte at a0+0x12) and the 0x1350 scale, applies the a1+0x2C height (0.5-biased when the object's
// +0x578 byte or the a2 object's +0x13E2 byte asks) and the 0.9 factor, then the a0+0x18 / a0+0x20 pair: the positive
// angle takes sin / cos from 08B498AC and adds the -9.8 / +9.8 term, and the a3+0x1AC term scales the result by
// 1 - it plus 088BB4B8's wave, floored at 0.1.

// 0x08A13BE0 (a0 = the 0x788-byte object): the re-init loop. Each pass resets the 0x10 sub-object (08B34888 / 08B28C04 /
// 08B34B24), clears the +0x1C0..+0x1C4 words and the +0x60..+0x64 block, stores +0xC = 1, copies the 0x178 sub-object's
// 0x80-byte text (08A19A9C), reconfigures the 0x240 subsystem (08ACCCA0 / 08ACDEF0 / 08ACCCA8, and when 08A1369C(self, 2)
// answers: 08ACCD2C, 08ACE9DC, 08ACCDFC, 08ACCC60 / 08ACEB40 / 08ACCC50), updates the 08ACD174 time with the 0x178 float
// at +0x18, and steps the 0x200 state (08B28C44 / 08ACE760 / 08ACDD14). Exits when the byte at +0x41 turns non-zero.

} // namespace
} // namespace new_batch_main_986
} // namespace gt::game

#define NEW986(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_986::name, gt::ReturnKind::kind)
