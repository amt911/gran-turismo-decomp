// Main-session batch 894: constructors and small forwarders whose call chains the earlier seeds could not reach.
// Hand-written structured C from tools.disasm; delay slots read as "before the branch / call". The callee-saved
// registers the original keeps values in are set where the asm sets them (a callee may read them) and put back at the
// end; v0 / v1 / f0 end as the asm leaves them on every path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_894 {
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
// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets no v0 hands
// the caller's own v0 on to the code after it.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {});
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// 0x08A55338 (a0 = object, a1 = argument): 0x08A52AB0(a0, 0x08CF6ED8), then a tail call of 0x08A5524C with the two
// arguments it was given.
void func_08A55338(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[16] = argument;
    ctx.gpr[17] = self;
    call_keep(rt, ctx, 0x08A52AB0u, {self, 0x08CF6ED8u});
    tail_call(ctx, 0x08A5524Cu, {self, argument});
}

// 0x08A55A30: the same shape as 0x08A55338, tail-calling 0x08A55984.

// 0x08A55A70: identical body to 0x08A55A30.
void func_08A55A70(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[16] = argument;
    ctx.gpr[17] = self;
    call_keep(rt, ctx, 0x08A52AB0u, {self, 0x08CF6ED8u});
    tail_call(ctx, 0x08A55984u, {self, argument});
}

// 0x0880BD18 (a0 = object): base constructor 0x0896BDF8, then the primary vtable at +0 and a second one at +0x38, and
// the words at +0xE8 / +0xEC cleared.
void func_0880BD18(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBA148u);
    put(rt, self + 0x38u, 0x08CBA380u);
    put(rt, self + 0xECu, 0u);
    put(rt, self + 0xE8u, 0u);
    ctx.gpr[2] = 0x08CBA148u;
    ctx.gpr[3] = 0x08CBA380u;
}

// 0x088704B0 (a0 = object, a1 = destination): reads the pointer at +0xC, copies its four floats at +0x30..+0x3C into the
// frame, and calls 0x08B4B114(destination, source, x, y, z) -- that callee builds the matrix at a1 and never writes v0,
// so v0 stays the source pointer.
void func_088704B0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 destination = ctx.gpr[5];
    const u32 source = word(rt, ctx.gpr[4] + 0xCu);
    const float x = float_at(rt, source + 0x30u);
    const float y = float_at(rt, source + 0x34u);
    const float z = float_at(rt, source + 0x38u);
    const float w = float_at(rt, source + 0x3Cu);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(8u), z);
    ctx.gpr[2] = source;
    ctx.fpr[12] = x;
    ctx.fpr[13] = y;
    ctx.fpr[14] = z;
    put_float(rt, frame.at(0xCu), w);
    call_keep(rt, ctx, 0x08B4B114u, {destination, source}, {x, y, z});
}

// 0x08921218 (a0 = object, a1 = a word, a2 = a word): base 0x08925FE4(a0, a1), vtable at +0, the third argument at +8,
// then a tail call of 0x089211A0 with the object.
void func_08921218(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 third = ctx.gpr[6];
    ctx.gpr[16] = self;
    ctx.gpr[17] = third;
    call_keep(rt, ctx, 0x08925FE4u, {self, ctx.gpr[5]});
    put(rt, self, 0x08CC5F20u);
    put(rt, self + 8u, third);
    ctx.gpr[2] = 0x08CC5F20u;
    tail_call(ctx, 0x089211A0u, {self});
}

// 0x08921290: the same shape as 0x08921218 with vtable 0x08CC5F40 and tail call 0x0892125C.
void func_08921290(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 third = ctx.gpr[6];
    ctx.gpr[16] = self;
    ctx.gpr[17] = third;
    call_keep(rt, ctx, 0x08925FE4u, {self, ctx.gpr[5]});
    put(rt, self, 0x08CC5F40u);
    put(rt, self + 8u, third);
    ctx.gpr[2] = 0x08CC5F40u;
    tail_call(ctx, 0x0892125Cu, {self});
}

// 0x089212D4: identical body to 0x08921290.
void func_089212D4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 third = ctx.gpr[6];
    ctx.gpr[16] = self;
    ctx.gpr[17] = third;
    call_keep(rt, ctx, 0x08925FE4u, {self, ctx.gpr[5]});
    put(rt, self, 0x08CC5F40u);
    put(rt, self + 8u, third);
    ctx.gpr[2] = 0x08CC5F40u;
    tail_call(ctx, 0x0892125Cu, {self});
}

// 0x08932644 (a0 = object): fills a frame struct through 0x08936584 and answers "the byte at +0x23 is 7".
void func_08932644(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 manager = call_keep(rt, ctx, 0x089363FCu, {}).v0;
    const u32 second = word(rt, self + 0x40u);
    const u32 third = word(rt, self + 0x44u);
    // a1 is not read by 0x08936584: the original hands it whatever the first call left.
    call_keep(rt, ctx, 0x08936584u, {manager, 0u, second, third, frame.at(0u)});
    ctx.gpr[2] = byte_u(rt, frame.at(0x23u)) == 7u ? 1u : 0u;
}

// 0x08985EE8 (a0 = object): base 0x089ECAE0, vtable at +0, a second table at +0x30 (+0xC into 0x08D74FD0) and the word
// at +0x34 cleared.

// 0x08991B10 (a0 = object): base 0x089FF16C, two vtables (+0, +0x38) and the words at +0x9C / +0xA0 cleared.
void func_08991B10(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x089FF16Cu, {self});
    put(rt, self, 0x08CCC310u);
    put(rt, self + 0x38u, 0x08CCC4F0u);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0x9Cu, 0u);
    ctx.gpr[2] = 0x08CCC310u;
    ctx.gpr[3] = 0x08CCC4F0u;
}

// 0x089B92E8 (a0 = object): base 0x089BB804, vtables at +0 and +0x38, then a tail call of 0x089B883C(member at +0x64,
// object).
void func_089B92E8(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x089BB804u, {self});
    put(rt, self, 0x08CCA7C8u);
    put(rt, self + 0x38u, 0x08CCA978u);
    ctx.gpr[2] = 0x08CCA978u;
    tail_call(ctx, 0x089B883Cu, {self + 0x64u, self});
}

// 0x089F531C (a0 = object, a1 = source): base 0x089E4AEC, vtable at +0, and the word at +0x14C of the source copied to
// +0x20.
void func_089F531C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.gpr[16] = self;
    ctx.gpr[17] = source;
    call_keep(rt, ctx, 0x089E4AECu, {self});
    put(rt, self, 0x08CCFB80u);
    put(rt, self + 0x20u, word(rt, source + 0x14Cu));
    ctx.gpr[2] = 0x08CCFB80u;
}

// 0x08A2150C (a0 = object): base 0x08A76ACC, vtable at +0, 1.0f at +0x1C, the words at +0x14 / +0x18 cleared.
void func_08A2150C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x08A76ACCu, {self});
    ctx.fpr[0] = 1.0f;
    put_float(rt, self + 0x1Cu, 1.0f);
    put(rt, self, 0x08CD0808u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    ctx.gpr[2] = 0x08CD0808u;
}

// 0x08A3EB50 (a0 = object): base 0x08A76ACC, vtable at +0, then a tail call of 0x08B215B8(member at +0x18, 0, 0, 0, 0).
void func_08A3EB50(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD1190u);
    ctx.gpr[2] = 0x08CD1190u;
    tail_call(ctx, 0x08B215B8u, {self + 0x18u, 0u, 0u, 0u, 0u});
}

// 0x0887661C (a0 = object, a1 = a word): stores the word at +0 and clears +4 / +8, constructs the members at +0x10,
// +0x3E0 and +0x814, then tail-calls 0x088763E8 with the member at +0x82C.
void func_0887661C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    call_keep(rt, ctx, 0x08AD07B8u, {self + 0x10u});
    call_keep(rt, ctx, 0x08AD04ACu, {self + 0x3E0u});
    call_keep(rt, ctx, 0x0887BE64u, {self + 0x814u});
    tail_call(ctx, 0x088763E8u, {self + 0x82Cu});
}

// 0x08898F30 (a0 = object): base 0x088F8884, vtable 0x08CC2020 at +0, the member at +0x20 constructed by 0x08897B8C,
// then the derived vtable 0x08CC2190 and a zero byte at +0x50.
void func_08898F30(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x088F8884u, {self});
    put(rt, self, 0x08CC2020u);
    call_keep(rt, ctx, 0x08897B8Cu, {self + 0x20u});
    put(rt, self, 0x08CC2190u);
    put8(rt, self + 0x50u, 0u);
    ctx.gpr[2] = 0x08CC2190u;
}

// 0x088EAA34 (a0 = object): base 0x088EAFA8(a0, 0), vtable at +0, then a new object through 0x08B0979C handed to
// 0x08B0A458(created, 5), whose result goes to +0x538.
void func_088EAA34(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x088EAFA8u, {self, 0u});
    put(rt, self, 0x08CC3800u);
    // 0x08B0979C (-> 0x08B09314) answers a global and reads no argument.
    const u32 created = call_keep(rt, ctx, 0x08B0979Cu, {}).v0;
    call_keep(rt, ctx, 0x08B0A458u, {created, 5u});
    put(rt, self + 0x538u, ctx.gpr[2]);
}

// 0x0899501C (a0 = object): base 0x089946BC, vtables at +0 and +0x38, the words at +0x120 / +0x124 / +0x128 cleared.
void func_0899501C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x089946BCu, {self});
    put(rt, self, 0x08CC9AE8u);
    put(rt, self + 0x38u, 0x08CC9D40u);
    put(rt, self + 0x128u, 0u);
    put(rt, self + 0x120u, 0u);
    put(rt, self + 0x124u, 0u);
    ctx.gpr[2] = 0x08CC9AE8u;
    ctx.gpr[3] = 0x08CC9D40u;
}

// 0x089CC760 (a0 = object): base 0x08A5B828, vtable at +0 and the table 0x08D74FDC (0xC into 0x08D74FD0) at +0xC,
// +0x10 and +0x14.
void func_089CC760(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x08A5B828u, {self});
    put(rt, self + 0x14u, 0x08D74FD0u + 0xCu);
    put(rt, self, 0x08CCF240u);
    put(rt, self + 0x0Cu, 0x08D74FD0u + 0xCu);
    put(rt, self + 0x10u, 0x08D74FD0u + 0xCu);
    ctx.gpr[2] = 0x08CCF240u;
    ctx.gpr[3] = 0x08D74FD0u + 0xCu;
}

// 0x089E4B34 (a0 = object): base 0x089FE2F8, vtable at +0, 1.0f at +0x18 and +0x1C, zero halfwords at +0x12 / +0x14.
void func_089E4B34(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x089FE2F8u, {self, ctx.gpr[5]});
    ctx.fpr[0] = 1.0f;
    put_float(rt, self + 0x1Cu, 1.0f);
    put(rt, self, 0x08CCF8B0u);
    put16(rt, self + 0x12u, 0u);
    put16(rt, self + 0x14u, 0u);
    put_float(rt, self + 0x18u, 1.0f);
    ctx.gpr[2] = 0x08CCF8B0u;
}

// 0x08A0E888 (a0 = object): base 0x08A76ACC, vtable at +0, 1.0f at +0x18, the word at +0x14 and the bytes at +0x1C /
// +0x1D cleared.
void func_08A0E888(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x08A76ACCu, {self});
    ctx.fpr[0] = 1.0f;
    put(rt, self, 0x08CC6BD0u);
    put_float(rt, self + 0x18u, 1.0f);
    put8(rt, self + 0x1Du, 0u);
    put(rt, self + 0x14u, 0u);
    put8(rt, self + 0x1Cu, 0u);
    ctx.gpr[2] = 0x08CC6BD0u;
}

// 0x08A55058 (a0 = object): vtable 0x08CB75B8 at +0, 0x08C1D728(member at +0x38, the word at +0x40 of the object), then
// the vtable 0x08CB7440 and a tail call of 0x08A7D4E4 with the object.
void func_08A55058(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 member = ctx.gpr[4] + 0x38u;
    ctx.gpr[16] = self;
    put(rt, self, 0x08CB75B8u);
    const u32 argument = word(rt, member + 8u);
    call_keep(rt, ctx, 0x08C1D728u, {member, argument});
    put(rt, self, 0x08CB7440u);
    ctx.gpr[2] = 0x08CB7440u;
    tail_call(ctx, 0x08A7D4E4u, {self});
}

// 0x0886C74C (a0 = object): takes the pointer at +4, resets the list at +0x1F4 of it around the node at its +8 (into
// 0x08B95120), then links the list at +0x1F8: head/tail at +0x0C / +0x10 of the 0x1F4 block, next/previous cleared.
void func_0886C74C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 base = word(rt, ctx.gpr[4] + 4u);
    const u32 block = base + 0x1F4u;
    const u32 node = base + 0x1F8u;
    ctx.gpr[16] = block;
    ctx.gpr[17] = node;
    const u32 argument = word(rt, block + 8u);
    const u32 result = call_keep(rt, ctx, 0x08B95120u, {block, argument}).v0;
    put(rt, block + 0x10u, node);
    put(rt, block + 0x14u, 0u);
    put(rt, block + 0x0Cu, node);
    put(rt, block + 8u, 0u);
    ctx.gpr[2] = result;
}

// 0x088F121C (a0 = object): 0x08B498AC(a0 = frame + 4, a1 = frame, f12 = the angle at +0x34), then
// f0 = (+0x24) * frame[0] + (+0x28) * frame[1]; v0 stays the callee's.
void func_088F121C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const float angle = float_at(rt, self + 0x34u);
    ctx.fpr[12] = angle;
    const GuestResult result = call_keep(rt, ctx, 0x08B498ACu, {frame.at(4u), frame.at(0u)}, {angle});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    ctx.fpr[0] = psp_mul(float_at(rt, self + 0x24u), first) + psp_mul(float_at(rt, self + 0x28u), second);
    ctx.gpr[2] = result.v0;
}

// 0x0890804C (a0 = object, a1 = an index, a2 = passed as both a1 and a2): v0 = the word at +0x30 plus
// index * 48 (index = 0x08907D64(a0, a2, a2) + a1), v1 = index << 4.
void func_0890804C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    ctx.gpr[16] = self;
    ctx.gpr[17] = offset;
    const u32 base = call_keep(rt, ctx, 0x08907D64u, {self, third, third}).v0;
    const u32 index = base + offset;
    ctx.gpr[3] = index << 4;
    ctx.gpr[2] = word(rt, self + 0x30u) + ((index << 6) - (index << 4));
}

// 0x08932B28 (a0 = object): 0x08936584(0x089363FC(), a2 = +0x30, a3 = +0x34, t0 = frame), then
// 0x08937D90(word at +0x1EC of 0x089363FC(), the word at frame + 8).
void func_08932B28(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x90u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 manager = call_keep(rt, ctx, 0x089363FCu, {}).v0;
    const u32 second = word(rt, self + 0x30u);
    const u32 third = word(rt, self + 0x34u);
    // a1 is not read by 0x08936584: the original hands it whatever the first call left.
    call_keep(rt, ctx, 0x08936584u, {manager, 0u, second, third, frame.at(0u)});
    const u32 again = call_keep(rt, ctx, 0x089363FCu, {}).v0;
    call_keep(rt, ctx, 0x08937D90u, {word(rt, again + 0x1ECu), word(rt, frame.at(8u))});
}

// 0x08936370: the same shape as 0x08932B28, reading the word at frame + 0xC instead of frame + 8.
void func_08936370(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x90u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 manager = call_keep(rt, ctx, 0x089363FCu, {}).v0;
    const u32 second = word(rt, self + 0x30u);
    const u32 third = word(rt, self + 0x34u);
    // a1 is not read by 0x08936584: the original hands it whatever the first call left.
    call_keep(rt, ctx, 0x08936584u, {manager, 0u, second, third, frame.at(0u)});
    const u32 again = call_keep(rt, ctx, 0x089363FCu, {}).v0;
    call_keep(rt, ctx, 0x08937D90u, {word(rt, again + 0x1ECu), word(rt, frame.at(0xCu))});
}

// 0x08973BE0 (a0 = object): base 0x08A76ACC, vtable 0x08CBA718 at +0, zeros at +0x18 / +0x20 / +0x24 and the byte 1 at
// +0x14.
void func_08973BE0(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBA718u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
    put(rt, self + 0x20u, 0u);
    ctx.gpr[2] = 1u;
    put(rt, self + 0x24u, 0u);
    put8(rt, self + 0x14u, 1u);
    put(rt, self + 0x18u, 0u);
}

// 0x089FE344 (a0 = object, a1 = a word): base 0x08A5B828, the flag byte 1 at +0x11, vtable 0x08CCFD98 at +0, the word
// at +0xC and a zero byte at +0x10.
void func_089FE344(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[16] = self;
    ctx.gpr[17] = argument;
    call_keep(rt, ctx, 0x08A5B828u, {self});
    ctx.gpr[3] = 1u;
    put8(rt, self + 0x11u, 1u);
    put(rt, self, 0x08CCFD98u);
    put(rt, self + 0xCu, argument);
    put8(rt, self + 0x10u, 0u);
    ctx.gpr[2] = 0x08CCFD98u;
}
} // namespace
} // namespace new_batch_main_894
} // namespace gt::game

#define NEW894(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_894::name, gt::ReturnKind::kind)
NEW894(0x08A55338u, func_08A55338, Word);
NEW894(0x08A55A70u, func_08A55A70, Word);
NEW894(0x0880BD18u, func_0880BD18, Word);
NEW894(0x088704B0u, func_088704B0, Word);
NEW894(0x08921218u, func_08921218, Word);
NEW894(0x08921290u, func_08921290, Word);
NEW894(0x089212D4u, func_089212D4, Word);
NEW894(0x08932644u, func_08932644, Word);
NEW894(0x08991B10u, func_08991B10, Word);
NEW894(0x089B92E8u, func_089B92E8, Word);
NEW894(0x089F531Cu, func_089F531C, Word);
NEW894(0x08A2150Cu, func_08A2150C, Word);
NEW894(0x08A3EB50u, func_08A3EB50, Word);
NEW894(0x0887661Cu, func_0887661C, Word);
NEW894(0x08898F30u, func_08898F30, Word);
NEW894(0x088EAA34u, func_088EAA34, Word);
NEW894(0x0899501Cu, func_0899501C, Word);
NEW894(0x089CC760u, func_089CC760, Word);
NEW894(0x089E4B34u, func_089E4B34, Word);
NEW894(0x08A0E888u, func_08A0E888, Word);
NEW894(0x08A55058u, func_08A55058, Word);
NEW894(0x0886C74Cu, func_0886C74C, Word);
NEW894(0x088F121Cu, func_088F121C, Word);
NEW894(0x0890804Cu, func_0890804C, Word);
NEW894(0x08932B28u, func_08932B28, Word);
NEW894(0x08936370u, func_08936370, Word);
NEW894(0x08973BE0u, func_08973BE0, Word);
NEW894(0x089FE344u, func_089FE344, Word);
