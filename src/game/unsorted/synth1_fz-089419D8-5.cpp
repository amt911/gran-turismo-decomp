// New batch, main session 245: functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools/disasm` as structured C; a draft batch, not yet verified by the differential gate. The helpers below
// cover the shapes it repeats: a guest call that leaves v0/v1/f0 as the callee leaves them, the byte readers, and the
// frame guard for the callee-saved floats.
//
// Input shapes (the gate's synthetic generator needs them; see /tmp/claude-1000/shapes_main245.txt): 0x089419D8 writes
// a 0x60-byte section and reads a 0x18-byte record, 0x08AA6E38 reads a cursor word and walks the byte string it points
// at, 0x08B137E0 walks the record array at +0x2D4 of a large section (its record count at +0x4D4 is past the 1024-byte
// shape cap, so most synthetic inputs end in the same fault as the original and are simply not comparable).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_245_s1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;
using s8 = std::int8_t;
using GuestResult = gt::GuestResult;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them (a callee that never writes v0 hands the caller's value on).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments in $f12-$f19.
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lbu` / `lhu` / `lh` / `seb` widen a loaded field the way the instruction does.
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s16 half_s(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<s8>(value))); }

// $f20 and $f22 are callee-saved: the body sets them where the original does and the caller's values come back at exit.
class SavedFloats {
public:
    SavedFloats(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0u) {
        for (const unsigned reg : registers) {
            saved_[count_] = ctx.fpr[reg];
            indexes_[count_] = reg;
            ++count_;
        }
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < count_; ++i) ctx_.fpr[indexes_[i]] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[8]{};
    unsigned indexes_[8]{};
    unsigned count_;
};

// The flag word the two vector writers check (0x08CDE508 + 0x14D); nonzero stores the vectors straight.
constexpr u32 kVectorFlagBase = 0x08CDE508u;

// 0x08AA6E38 (a0 = a flag byte: zero takes the signed form, anything else the unsigned one; a1 = the format
// character; a2 = the reader's cursor word; a3 = a word holding the destination object): reads the value the character
// asks for out of the byte stream the cursor points at (B/b one byte, s two, i/f four, l/d eight, big-endian across the
// bytes), formats it into a temporary string object on the frame and appends that to the destination's vector at
// +0x14. Every formatter is picked by the character (0x08AB19B0 unsigned byte, 0x08A960C0 signed byte, 0x08AB022C
// unsigned half, 0x08A7334C signed half, 0x08A5FA8C int, 0x08A5DEE8 64-bit, 0x08A85B1C unsigned, 0x08A87EEC float,
// 0x08A8B098 another 64-bit); the temporary is released after the append. With the append room exhausted the vector
// grows through 0x08B8A03C, else the write pointer advances.

// 0x08B137E0 (a0 = the section, a1 = a key, a2 = a class byte): finds the key among the 8-byte records at +0x2D4
// (count at +0x4D4, the key being the halfword at record+4) by bubbling the matching record into order (the class
// bytes at record+6/+7 through 0x08B1205C decide); when it is absent, allocates the record's buffer for the key's
// range (the halfword pair at word(+0x248)[2*key] / [2*key+1], 64 bytes each) through 0x08B2BFDC, dropping the last
// record while that fails, finds the insertion point by the class bytes and stores the record. The buffer's answer
// from 0x08B2C1C0 is returned, and 0x08B2C1C0's argument (the record) is left at +0x2D0.

// 0x08908A14 (a0 = the output object, a1 = a path object whose word at +0x98 is the node list, a2 = the control
// array of six floats: four values at 0,4,8,0xC and their weights at 0xC,0x10,0x14, i.e. four (value, rate) pairs).
// 0x08908260 fills sp+0/sp+4 with two parameters (the path object at +0x20, the control array, the two outputs).
// The frame holds a table of 24-byte records from sp+8, each {node, parent level, step, value[3]}: levels 0 and 1
// are seeded with the two interpolations of the control array's first and last pair, then the loop walks the node
// list. A node's low two bits pick which of the four stencils it uses (0 ends the branch and asks 0x0890835C
// whether to accept it, storing the node's offset at a0+0x34); the stencil is evaluated (the node's value at +4
// against the four values and weights), the result pushed as a new level, and the walk either follows the node's
// +8 link or backtracks to the record's saved node and parent level. The return is 1 when a branch was accepted and
// 0 when the list is exhausted.
} // namespace
} // namespace new_batch_main_245_s1
} // namespace gt::game

#define NEW245(address, name) GT_DECOMP(address, gt::game::new_batch_main_245_s1::name, gt::ReturnKind::Word)
