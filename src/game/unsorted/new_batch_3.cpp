// New batch 3 (functions the extra seeds made emittable). Phase A functions, structured C from tools.disasm.
// Comparable by synthetic cases (likely): the lookup getters (a0 + a name constant, one load) and the destructor-shaped functions whose
// callees only read the object; to verify: B5A-style "call then tail call" shapes read through a0 only.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_3 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

enum class Load { Word, Half, Byte, UnsignedByte };

// The getters: v1 = lookup(a0, name); a null answer gives `fallback`, else the field at `offset` of the answer, loaded as `kind`; v0 = v1.
void lookup_getter(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 name, Load kind, u32 offset, u32 fallback) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, lookup, {ctx.gpr[4], name});
    u32 value = fallback;
    if (found != 0u) {
        const u32 at = found + offset;
        switch (kind) {
        case Load::Word: value = word(rt, at); break;
        case Load::Half: value = static_cast<u32>(signed_half(rt, at)); break;
        case Load::Byte: value = static_cast<u32>(signed_byte(rt, at)); break;
        case Load::UnsignedByte: value = rt.memory().load8(at); break;
        }
    }
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}

// A destructor-shaped function: the vtable word is stored at *this before the first call (it sits in the call's delay slot), s0 holds
// this for the call, the frame is popped and the work goes on in a tail call; v0 is the first call's result.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
};
void destroy_then_tail(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 first_call, u32 tail, u32 tail_argument_offset, bool through_pointer) {
    const u32 self = ctx.gpr[4];
    u32 result;
    u32 argument;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, vtable);
        result = call(rt, ctx, first_call, {self});
        argument = through_pointer ? word(rt, self + 4u) : self + tail_argument_offset;
        ctx.gpr[2] = result;
    }
    tail_call(ctx, tail, {argument});
}
// The other shape: the vtable is stored first, the first call gets this + offset (the add sits in the call's delay slot), then a tail call with this.
void store_then_destroy_member(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset, u32 first_call, u32 tail) {
    const u32 self = ctx.gpr[4];
    u32 result;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, vtable);
        result = call(rt, ctx, first_call, {self + offset});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self});
}

void func_08ADA748(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08AD9E74u, 0x08C90C68u, Load::Half, 0x10u, 0u); }
void func_08ADAF7C(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08AD9E74u, 0x08C90D10u, Load::Byte, 0x15u, 0u); }
// func_08ADAF7C with other constants:
void func_08ADAF4C(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08AD9E74u, 0x08C90D04u, Load::Byte, 0x14u, 0u); }
void func_08ADB248(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08AD9E74u, 0x08C90D3Cu, Load::Byte, 0x17u, 0u); }
void func_08ADBB1C(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADB278u, 0x08C90DF4u, Load::Word, 0x14u, 0u); }
void func_08ADBD28(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADB278u, 0x08C90E4Cu, Load::Word, 0x1A4u, 0u); }
void func_08ADC2E8(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADB278u, 0x08C90EACu, Load::Word, 0x198u, 0u); }
void func_08ADC318(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADB278u, 0x08C90EB8u, Load::Byte, 0x10u, 0u); }
void func_08ADC9D0(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADB278u, 0x08C90F34u, Load::Word, 0x30u, 0u); }
void func_08AE0B7C(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADDCD4u, 0x08C91214u, Load::Word, 0x94u, 0u); }
void func_08AE0CA8(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADDCD4u, 0x08C9123Cu, Load::Word, 0xD0u, 0u); }
void func_08AE0D98(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADDCD4u, 0x08C91268u, Load::UnsignedByte, 0xE4u, 0xFFFFFFFFu); }
void func_08AE0DC8(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADDCD4u, 0x08C91280u, Load::UnsignedByte, 0xE5u, 0xFFFFFFFFu); }
void func_08AE0E50(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADDCD4u, 0x08C912B0u, Load::Byte, 0xE6u, 0xFFFFFFFFu); }
void func_08AE0E80(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADDCD4u, 0x08C912CCu, Load::Byte, 0xE7u, 0xFFFFFFFFu); }
void func_08AE1CF0(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08ADDCD4u, 0x08C913BCu, Load::Half, 0xEAu, 0xFFFFFFFFu); }
void func_08AF09B0(Runtime &rt, AllegrexContext &ctx) { lookup_getter(rt, ctx, 0x08AEFD90u, 0x08C926B8u, Load::Word, 0x24u, 0xFFFFFFFFu); }
void func_08A12834(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD03E0u, 0x08A1256Cu, 0x089E4C98u, 0u, false); }
void func_08A20FA8(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD0918u, 0x08A20858u, 0x08A780B0u, 0u, false); }
void func_08A450DC(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CBE340u, 0x08A4455Cu, 0x08A780B0u, 0u, false); }
void func_08AD1E5C(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD6C70u, 0x08AD1DB0u, 0x08AB8888u, 0u, false); }
void func_08AD590C(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD6EA0u, 0x08AD5834u, 0x08AD7DF8u, 0u, false); }
void func_08AFB1D0(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD78A0u, 0x08AFAC7Cu, 0x08AFB12Cu, 0u, false); }
void func_08AFB274(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD7848u, 0x08AFAC7Cu, 0x08AFB12Cu, 0u, false); }
void func_08931C6C(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CC67A8u, 0x08931B20u, 0x08937B04u, 0u, true); }
void func_08B2C388(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CDA710u, 0x08B2C2E0u, 0x08B2C2D8u, 0x58u, false); }
void func_089F0B80(Runtime &rt, AllegrexContext &ctx) { store_then_destroy_member(rt, ctx, 0x08CCFA50u, 0xCu, 0x08B0B0FCu, 0x08A5BB5Cu); }
void func_08A190C4(Runtime &rt, AllegrexContext &ctx) { store_then_destroy_member(rt, ctx, 0x08CD0618u, 0x14u, 0x08A5B9ECu, 0x08A5D638u); }
void func_08A1A808(Runtime &rt, AllegrexContext &ctx) { store_then_destroy_member(rt, ctx, 0x08CD0678u, 0xCu, 0x08A5B9ECu, 0x08A5BB5Cu); }

// 0x08AF1280 (a0 = object): v0 = the word at +0x2B8 of the object the word at +4 points to.
void func_08AF1280(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[3] = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x2B8u);
}

// 0x08B79788: v0 = the address 0x08C96E60 (a table).
void func_08B79788(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C96E60u; }
// func_08B79788 with other constants:
void func_08929A8C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CF28F0u; }
// func_08929A8C with other constants:
void func_0886B2CC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C9F668u; }
void func_08875508(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C891F0u; }
void func_08955230(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CDE714u; }
void func_08960FC8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CDE714u; }
void func_08B154C8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08D47840u; }
void func_08B36258(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C93BA4u; }
void func_08B96768(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08D75378u; }
void func_08C734D0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08D77498u; }
void func_08C738DC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08D77498u; }
void func_08929AD0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CF28D8u; }
void func_08929E10(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CF2900u; }
void func_08929E34(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CF2910u; }
void func_08929E40(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CF2910u; }
void func_08AB9544(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CB4318u; }
void func_08ABB3C0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CB436Cu; }
void func_08ABB478(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C905F4u; }
void func_08ABBD08(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CB437Cu; }
void func_08AC8628(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CB477Cu; }
void func_08AC8C90(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CB48E8u; }
void func_08AC8DF4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CB48ECu; }
void func_08AC9348(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CB4914u; }
void func_08B32D94(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08B32A74u; }
void func_08B85138(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87CD8u; }
void func_08B8517C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87CD8u; }
void func_08B851AC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87CD8u; }
void func_08B8522C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87CD8u; }
void func_08B8525C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87CD8u; }
void func_08B8528C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87CD8u; }
void func_08B852D8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87CD8u; }
void func_08B85308(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87CD8u; }
void func_08B867B4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B86820(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B86860(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B868A0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B868E4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B86928(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B8696C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B869B0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B869F4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B86A38(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B86A7C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B86AC8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B86B08(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D00u; }
void func_08B87484(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D0Cu; }
void func_08B874F8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D0Cu; }
void func_08B875B4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D0Cu; }
void func_08B875EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D0Cu; }
void func_08B87624(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D0Cu; }
void func_08B87654(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D0Cu; }
void func_08B87684(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D0Cu; }
void func_08B87D38(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87D78(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87DA8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87E18(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87E60(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87EF0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87F20(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87F50(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87FCC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B87FFC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B8802C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B8805C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D18u; }
void func_08B8808C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B880BC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B880EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B88124(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B88154(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B8818C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B881BC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B881EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B88224(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B8825C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B88294(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B882CC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D1Cu; }
void func_08B883DC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D28u; }
void func_08B8840C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D28u; }
void func_08B885B0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B8860C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B88654(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B886B0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B88740(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B88770(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B887A0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B887D0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B88828(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D38u; }
void func_08B88A58(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D44u; }
void func_08B89174(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87D54u; }
void func_08B897A4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B897D4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89804(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89834(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89864(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89894(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B898C4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B898F4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89924(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89954(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89984(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B899B4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B899E4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89A14(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DA4u; }
void func_08B89B38(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DF8u; }
void func_08B89B94(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DF8u; }
void func_08B89CA4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87DF8u; }
void func_08B8A1FC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87E14u; }
void func_08B8A270(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87E14u; }
void func_08B8A3DC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87E74u; }
void func_08B8A40C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87E74u; }
void func_08B8C2D4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C87FDCu; }
void func_08B8C44C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C88090u; }
void func_08B8C468(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C88090u; }
void func_08B8C48C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C88090u; }
void func_08B8C540(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C88090u; }
void func_08B8CF08(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C881F0u; }
void func_08B8D388(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C881FCu; }
void func_08B8DFCC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C885E4u; }
void func_08B8E010(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C885E4u; }
void func_08B8E050(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C885E4u; }
void func_08B95514(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C9F784u; }
void func_08B9562C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C9F78Cu; }
void func_08BA4530(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CA0380u; }
void func_08BA453C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CA0384u; }
void func_08BA4548(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CA0388u; }
void func_08BA4554(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CA038Cu; }
void func_08BA4560(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CA0390u; }
void func_08BA4688(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CA0394u; }
void func_08BA481C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08CA03B4u; }
void func_08BAEC74(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08BAF588u; }
void func_08BBC788(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08BC0F50u; }
void func_08BCF750(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08BD0364u; }
void func_08BD2DB8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08BD3DE4u; }
void func_08BD5D3C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08BD787Cu; }
void func_08BD5D48(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08BD74BCu; }
void func_08BE0578(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08BE16D0u; }
void func_08BE0584(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08BE1430u; }
void func_08BE4C0C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4C44(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4C7C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4CA4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4CB8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4CE8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4D18(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4D48(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4D78(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4DA8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4DD8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4E40(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4E70(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4EA0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4ED0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4F00(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4F30(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4F6C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4F9C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4FCC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE4FFC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE502C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE505C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE508C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE50BC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE50EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE511C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5154(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5184(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE51B4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE51E4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5214(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5244(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE527C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE52AC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE52DC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5318(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5348(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE53A0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE53D0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5400(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5430(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5460(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5490(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE54C0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE54F0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5528(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5558(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5588(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE55B8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE55E8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5618(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5648(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5678(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE56A8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE56D8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5708(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5798(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE57C8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE57F8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5828(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE5858(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5B4u; }
void func_08BE8C34(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8D48(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8D88(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8DB8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8E70(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8E8C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8EA0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8EB4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8ED0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8EF4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8F10(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8F2C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8F48(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8F5C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8F78(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE8F8C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BE902C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8B5D4u; }
void func_08BEC920(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8BD18u; }
void func_08BEC934(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8BD18u; }
void func_08BEDC78(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8BDBCu; }
void func_08BEDD3C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8BDBCu; }
void func_08BEDD50(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8BDBCu; }
void func_08BEEA94(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8BF14u; }
void func_08BEFD24(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C0C4u; }
void func_08BEFD38(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C0C4u; }
void func_08BEFDEC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C0C4u; }
void func_08BF0C00(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C1E4u; }
void func_08BF0C14(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C1E4u; }
void func_08BF0C28(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C1E4u; }
void func_08BF0C3C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C1E4u; }
void func_08BF0C50(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C1E4u; }
void func_08BF0C64(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C1E4u; }
void func_08BF0C78(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C1E4u; }
void func_08BF34AC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C374u; }
void func_08BF3AF8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C420u; }
void func_08BF3BAC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C420u; }
void func_08BF406C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C460u; }
void func_08BF40DC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C460u; }
void func_08BF4700(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C4E4u; }
void func_08BF4714(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C4E4u; }
void func_08BF5B48(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C574u; }
void func_08BF5B5C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C574u; }
void func_08BF5C08(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C574u; }
void func_08BF7A40(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C6A8u; }
void func_08BF7A64(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C6A8u; }
void func_08BF7A80(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C6A8u; }
void func_08BF7A9C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C6A8u; }
void func_08BF7AE4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C6A8u; }
void func_08BF7B98(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C6A8u; }
void func_08BF8C94(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BF8CA8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BF8CBC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BF8CD0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BF8CE4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BF8CF8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BF8D0C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BF8D20(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BF8D34(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C74Cu; }
void func_08BFD400(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C924u; }
void func_08BFD438(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C924u; }
void func_08BFD44C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C924u; }
void func_08BFDF1C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C974u; }
void func_08BFDF30(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C974u; }
void func_08BFE6FC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C9FCu; }
void func_08BFE710(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C9FCu; }
void func_08BFE7BC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8C9FCu; }
void func_08BFFD6C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CB0Cu; }
void func_08BFFE00(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CB10u; }
void func_08BFFE14(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CB10u; }
void func_08C007DC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CC2Cu; }
void func_08C02268(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CCC0u; }
void func_08C0250C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CCD4u; }
void func_08C02520(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CCD4u; }
void func_08C02534(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CCD4u; }
void func_08C02548(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CCD4u; }
void func_08C0255C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CCD4u; }
void func_08C025F8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8CCD4u; }
void func_08C045BC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D18Cu; }
void func_08C045D0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D18Cu; }
void func_08C045E4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D18Cu; }
void func_08C045F8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D18Cu; }
void func_08C0460C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D18Cu; }
void func_08C04620(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D18Cu; }
void func_08C04634(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D18Cu; }
void func_08C06478(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D300u; }
void func_08C0648C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D300u; }
void func_08C064A0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D300u; }
void func_08C064B4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D300u; }
void func_08C08028(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D43Cu; }
void func_08C0803C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D43Cu; }
void func_08C08050(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D43Cu; }
void func_08C08064(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D43Cu; }
void func_08C0950C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D608u; }
void func_08C0977C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D60Cu; }
void func_08C09790(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D60Cu; }
void func_08C097A4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D60Cu; }
void func_08C097B8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D60Cu; }
void func_08C0B3B0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D8E8u; }
void func_08C0B3C4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D8ECu; }
void func_08C0B500(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D974u; }
void func_08C0B5A0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D990u; }
void func_08C0B5B4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D990u; }
void func_08C0B5C8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8D990u; }
void func_08C0C3EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DA5Cu; }
void func_08C0C400(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DA5Cu; }
void func_08C0EE44(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DB34u; }
void func_08C0EF80(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DB50u; }
void func_08C0F5FC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DBA4u; }
void func_08C0F610(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DBA4u; }
void func_08C0F624(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DBA4u; }
void func_08C10134(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DC4Cu; }
void func_08C10148(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DC4Cu; }
void func_08C109EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DD18u; }
void func_08C10A00(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DD18u; }
void func_08C120A4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DDC4u; }
void func_08C120B8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DDC4u; }
void func_08C120CC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DDC4u; }
void func_08C12180(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DDC4u; }
void func_08C13DB4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DF40u; }
void func_08C13DC8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DF40u; }
void func_08C13DDC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8DF40u; }
void func_08C1486C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E084u; }
void func_08C14880(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E084u; }
void func_08C14894(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E084u; }
void func_08C148A8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E084u; }
void func_08C148BC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E084u; }
void func_08C15D08(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E284u; }
void func_08C15D1C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E288u; }
void func_08C15DA4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E28Cu; }
void func_08C18E78(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E348u; }
void func_08C18F4C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E420u; }
void func_08C18F60(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E428u; }
void func_08C18F90(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E428u; }
void func_08C18FC0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E428u; }
void func_08C18FF0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E428u; }
void func_08C19020(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E428u; }
void func_08C19050(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E428u; }
void func_08C19E14(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19E44(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19E7C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19EB4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19EE4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19F14(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19F44(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19F74(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19FA4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C19FD4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C1A004(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C1A034(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C1A064(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C1A094(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E648u; }
void func_08C1C66C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E840u; }
void func_08C1D0C8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E98Cu; }
void func_08C1D0EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E98Cu; }
void func_08C1DFEC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E9D4u; }
void func_08C1E0CC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E9D8u; }
void func_08C1E0E0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E9DCu; }
void func_08C1E0F4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8E9DCu; }
void func_08C1E3F8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EA34u; }
void func_08C1E4E8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EA38u; }
void func_08C1EBF8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EA6Cu; }
void func_08C1EC30(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EA6Cu; }
void func_08C1F09C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EA74u; }
void func_08C1F0B0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EA78u; }
void func_08C1F2E0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EBCCu; }
void func_08C1F570(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8ED2Cu; }
void func_08C1F5A8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8ED2Cu; }
void func_08C1F970(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8ED2Cu; }
void func_08C1F9D0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8ED2Cu; }
void func_08C1FA74(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8ED2Cu; }
void func_08C24234(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8ED5Cu; }
void func_08C24464(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EDDCu; }
void func_08C244C0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EDDCu; }
void func_08C2451C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EDDCu; }
void func_08C24C70(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EEA0u; }
void func_08C24C84(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EEA8u; }
void func_08C24EB4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8EFFCu; }
void func_08C24EC8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F000u; }
void func_08C24EDC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F004u; }
void func_08C24EF0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F008u; }
void func_08C258E4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C25914(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C2594C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C25960(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C25974(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C25988(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C2599C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C259B0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C259C4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C259D8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C259EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C25A00(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C25A14(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C25A28(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F030u; }
void func_08C27CEC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F168u; }
void func_08C28204(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F188u; }
void func_08C28218(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F18Cu; }
void func_08C298F0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F1DCu; }
void func_08C29B78(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F330u; }
void func_08C2A0AC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F378u; }
void func_08C2A2DC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F4CCu; }
void func_08C2A2F0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F4D0u; }
void func_08C2A5D0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F4FCu; }
void func_08C2A800(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F62Cu; }
void func_08C2C8A4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F764u; }
void func_08C2C8D8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F790u; }
void func_08C2C8EC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F790u; }
void func_08C2C900(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F790u; }
void func_08C2C914(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F790u; }
void func_08C2D568(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F814u; }
void func_08C2D798(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F968u; }
void func_08C2D7AC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F968u; }
void func_08C2D858(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F96Cu; }
void func_08C2D86C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F96Cu; }
void func_08C2D880(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F96Cu; }
void func_08C2D978(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F970u; }
void func_08C2DBA8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F9ECu; }
void func_08C2DBBC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F9F0u; }
void func_08C2DBD0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F9F0u; }
void func_08C2DBE4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F9F0u; }
void func_08C2DBF8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8F9F0u; }
void func_08C2F990(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FA68u; }
void func_08C30428(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FBD8u; }
void func_08C30458(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FBD8u; }
void func_08C30490(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FBD8u; }
void func_08C304D4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FBD8u; }
void func_08C30518(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FBD8u; }
void func_08C307B4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FC1Cu; }
void func_08C30CB4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FC28u; }
void func_08C30CE4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FC28u; }
void func_08C30D14(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FC28u; }
void func_08C3512C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FFB4u; }
void func_08C35140(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FFB4u; }
void func_08C36BAC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FFB8u; }
void func_08C36BC0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FFB8u; }
void func_08C375E0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C8FFFCu; }
void func_08C37810(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C90150u; }
void func_08C37A40(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E4u; }
void func_08C37D9C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37DB0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37DC4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37DD8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37DEC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37E00(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37E14(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37E28(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37E3C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37E50(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37E64(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C37E78(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C902E8u; }
void func_08C39EB8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39ECC(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39EE0(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39EF4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39F08(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39F1C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39F30(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39F44(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39F58(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39F6C(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C39F80(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C903CCu; }
void func_08C3BA90(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C904B0u; }
void func_08C3BAA4(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C904B0u; }
void func_08C3BAB8(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 0x08C904B0u; }

// 0x088E862C (a0 = object, a1 = a byte): when the object at +0x2E4 exists and the word at +0x1C is 0, stores the byte at +0x36 of it.
void func_088E862C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 inner = word(rt, object + 0x2E4u);
    ctx.gpr[3] = inner;
    ctx.gpr[5] &= 0xFFu;
    if (inner == 0u) return;
    ctx.gpr[2] = word(rt, object + 0x1Cu);
    if (ctx.gpr[2] == 0u) rt.memory().store8(inner + 0x36u, static_cast<std::uint8_t>(ctx.gpr[5]));
}

// 0x088E7F48 (a0 = object, a1 = a byte): with the word at +0x1C zero, stores the byte at +0x22 and, when the object at +0x2E4 exists, at its +1.
void func_088E7F48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const auto value = static_cast<std::uint8_t>(ctx.gpr[5]);
    const u32 locked = word(rt, object + 0x1Cu);
    ctx.gpr[2] = locked;
    if (locked != 0u) return;
    const u32 child = word(rt, object + 0x2E4u);
    ctx.gpr[2] = child;
    rt.memory().store8(object + 0x22u, value);
    if (child != 0u) rt.memory().store8(child + 1u, value);
}

// 0x08B1A824: calls 0x08C19BEC with a0 = 0x08D68A0C.
void func_08B1A824(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08C19BECu, {0x08D68A0Cu});
}

// 0x08ADC9AC: 0x08ADC8DC(a0, a1, 0x40, 0x08C90F28); v0 = its result.
void func_08ADC9AC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[7] = 0x08C90F28u;
    ctx.gpr[6] = 0x40u;
    call(rt, ctx, 0x08ADC8DCu, {ctx.gpr[4], ctx.gpr[5], 0x40u, 0x08C90F28u});
}
// 0x08B18C78 (a0 = object, a1 = another object): null a1 gives 0, else a tail call of the virtual at +0x18 of a1's vtable with a0 = a1, a1 = word +4 of the object.
void func_08B18C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    if (other == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 target = word(rt, word(rt, other) + 0x18u);
    ctx.gpr[3] = word(rt, other);
    ctx.gpr[2] = target;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {other, word(rt, object + 4u)});
}
// 0x08B18AE4 (a0 = text): the position after the first ':' (0x08B7C9E4(text, 0x3A)), else the text itself.
void func_08B18AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = ctx.gpr[4];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = text;
    ctx.gpr[5] = 0x3Au;
    const u32 found = call(rt, ctx, 0x08B7C9E4u, {text, 0x3Au});
    ctx.gpr[2] = found != 0u ? found + 1u : text;
}
// 0x08ADBBA0: v1 = 0x08ADB278(a0, 0x08C90E08); v0 = the word at +0x18 of it, or the table 0x08C90E14 when null.
void func_08ADBBA0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADB278u, {ctx.gpr[4], 0x08C90E08u});
    ctx.gpr[3] = found;
    ctx.gpr[2] = found != 0u ? word(rt, found + 0x18u) : 0x08C90E14u;
}
// 0x08AE186C: lookup 0x08ADDCD4(a0, 0x08C912FC); 0 when null, else the halfword at +0x2A shifted right (arithmetic) by 5.
void func_08AE186C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {ctx.gpr[4], 0x08C912FCu});
    ctx.gpr[3] = found != 0u ? static_cast<u32>(signed_half(rt, found + 0x2Au) >> 5) : 0u;
    ctx.gpr[2] = ctx.gpr[3];
}
// 0x08AE07E0: lookup 0x08ADDCD4(a0, 0x08C9118C); when found, clears bit 0 of the byte at +0x11 (v0 = the new byte); null leaves v0 = 0.
void func_08AE07E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {ctx.gpr[4], 0x08C9118Cu});
    if (found == 0u) return;
    const u32 cleared = rt.memory().load8(found + 0x11u) & ~1u;
    rt.memory().store8(found + 0x11u, static_cast<std::uint8_t>(cleared));
    ctx.gpr[2] = cleared;
}
} // namespace
} // namespace new_batch_3
} // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_3::name, gt::ReturnKind::kind)
NEW3(0x088E7F48u, func_088E7F48, Word);
NEW3(0x088E862Cu, func_088E862C, Word);
NEW3(0x08931C6Cu, func_08931C6C, Word);
NEW3(0x089F0B80u, func_089F0B80, Word);
NEW3(0x08A12834u, func_08A12834, Word);
NEW3(0x08A190C4u, func_08A190C4, Word);
NEW3(0x08A1A808u, func_08A1A808, Word);
NEW3(0x08A20FA8u, func_08A20FA8, Word);
NEW3(0x08A450DCu, func_08A450DC, Word);
NEW3(0x08AD1E5Cu, func_08AD1E5C, Word);
NEW3(0x08AD590Cu, func_08AD590C, Word);
NEW3(0x08ADA748u, func_08ADA748, Word);
NEW3(0x08ADAF7Cu, func_08ADAF7C, Word);
NEW3(0x08ADAF4Cu, func_08ADAF4C, Word);
NEW3(0x08ADB248u, func_08ADB248, Word);
NEW3(0x08ADBB1Cu, func_08ADBB1C, Word);
NEW3(0x08ADBBA0u, func_08ADBBA0, Word);
NEW3(0x08ADBD28u, func_08ADBD28, Word);
NEW3(0x08ADC2E8u, func_08ADC2E8, Word);
NEW3(0x08ADC318u, func_08ADC318, Word);
NEW3(0x08ADC9ACu, func_08ADC9AC, Word);
NEW3(0x08ADC9D0u, func_08ADC9D0, Word);
NEW3(0x08AE07E0u, func_08AE07E0, Word);
NEW3(0x08AE0B7Cu, func_08AE0B7C, Word);
NEW3(0x08AE0CA8u, func_08AE0CA8, Word);
NEW3(0x08AE0D98u, func_08AE0D98, Word);
NEW3(0x08AE0DC8u, func_08AE0DC8, Word);
NEW3(0x08AE0E50u, func_08AE0E50, Word);
NEW3(0x08AE0E80u, func_08AE0E80, Word);
NEW3(0x08AE186Cu, func_08AE186C, Word);
NEW3(0x08AE1CF0u, func_08AE1CF0, Word);
NEW3(0x08AF09B0u, func_08AF09B0, Word);
NEW3(0x08AF1280u, func_08AF1280, Word);
NEW3(0x08AFB1D0u, func_08AFB1D0, Word);
NEW3(0x08AFB274u, func_08AFB274, Word);
NEW3(0x08B18AE4u, func_08B18AE4, Word);
NEW3(0x08B18C78u, func_08B18C78, Word);
NEW3(0x08B1A824u, func_08B1A824, Word);
NEW3(0x08B2C388u, func_08B2C388, Word);
NEW3(0x08B79788u, func_08B79788, Word);
NEW3(0x08929A8Cu, func_08929A8C, Word);
NEW3(0x0886B2CCu, func_0886B2CC, Word);
NEW3(0x08875508u, func_08875508, Word);
NEW3(0x08955230u, func_08955230, Word);
NEW3(0x08960FC8u, func_08960FC8, Word);
NEW3(0x08B154C8u, func_08B154C8, Word);
NEW3(0x08B36258u, func_08B36258, Word);
NEW3(0x08B96768u, func_08B96768, Word);
NEW3(0x08C734D0u, func_08C734D0, Word);
NEW3(0x08C738DCu, func_08C738DC, Word);
NEW3(0x08929AD0u, func_08929AD0, Word);
NEW3(0x08929E10u, func_08929E10, Word);
NEW3(0x08929E34u, func_08929E34, Word);
NEW3(0x08929E40u, func_08929E40, Word);
NEW3(0x08AB9544u, func_08AB9544, Word);
NEW3(0x08ABB3C0u, func_08ABB3C0, Word);
NEW3(0x08ABB478u, func_08ABB478, Word);
NEW3(0x08ABBD08u, func_08ABBD08, Word);
NEW3(0x08AC8628u, func_08AC8628, Word);
NEW3(0x08AC8C90u, func_08AC8C90, Word);
NEW3(0x08AC8DF4u, func_08AC8DF4, Word);
NEW3(0x08AC9348u, func_08AC9348, Word);
NEW3(0x08B32D94u, func_08B32D94, Word);
NEW3(0x08B85138u, func_08B85138, Word);
NEW3(0x08B8517Cu, func_08B8517C, Word);
NEW3(0x08B851ACu, func_08B851AC, Word);
NEW3(0x08B8522Cu, func_08B8522C, Word);
NEW3(0x08B8525Cu, func_08B8525C, Word);
NEW3(0x08B8528Cu, func_08B8528C, Word);
NEW3(0x08B852D8u, func_08B852D8, Word);
NEW3(0x08B85308u, func_08B85308, Word);
NEW3(0x08B867B4u, func_08B867B4, Word);
NEW3(0x08B86820u, func_08B86820, Word);
NEW3(0x08B86860u, func_08B86860, Word);
NEW3(0x08B868A0u, func_08B868A0, Word);
NEW3(0x08B868E4u, func_08B868E4, Word);
NEW3(0x08B86928u, func_08B86928, Word);
NEW3(0x08B8696Cu, func_08B8696C, Word);
NEW3(0x08B869B0u, func_08B869B0, Word);
NEW3(0x08B869F4u, func_08B869F4, Word);
NEW3(0x08B86A38u, func_08B86A38, Word);
NEW3(0x08B86A7Cu, func_08B86A7C, Word);
NEW3(0x08B86AC8u, func_08B86AC8, Word);
NEW3(0x08B86B08u, func_08B86B08, Word);
NEW3(0x08B87484u, func_08B87484, Word);
NEW3(0x08B874F8u, func_08B874F8, Word);
NEW3(0x08B875B4u, func_08B875B4, Word);
NEW3(0x08B875ECu, func_08B875EC, Word);
NEW3(0x08B87624u, func_08B87624, Word);
NEW3(0x08B87654u, func_08B87654, Word);
NEW3(0x08B87684u, func_08B87684, Word);
NEW3(0x08B87D38u, func_08B87D38, Word);
NEW3(0x08B87D78u, func_08B87D78, Word);
NEW3(0x08B87DA8u, func_08B87DA8, Word);
NEW3(0x08B87E18u, func_08B87E18, Word);
NEW3(0x08B87E60u, func_08B87E60, Word);
NEW3(0x08B87EF0u, func_08B87EF0, Word);
NEW3(0x08B87F20u, func_08B87F20, Word);
NEW3(0x08B87F50u, func_08B87F50, Word);
NEW3(0x08B87FCCu, func_08B87FCC, Word);
NEW3(0x08B87FFCu, func_08B87FFC, Word);
NEW3(0x08B8802Cu, func_08B8802C, Word);
NEW3(0x08B8805Cu, func_08B8805C, Word);
NEW3(0x08B8808Cu, func_08B8808C, Word);
NEW3(0x08B880BCu, func_08B880BC, Word);
NEW3(0x08B880ECu, func_08B880EC, Word);
NEW3(0x08B88124u, func_08B88124, Word);
NEW3(0x08B88154u, func_08B88154, Word);
NEW3(0x08B8818Cu, func_08B8818C, Word);
NEW3(0x08B881BCu, func_08B881BC, Word);
NEW3(0x08B881ECu, func_08B881EC, Word);
NEW3(0x08B88224u, func_08B88224, Word);
NEW3(0x08B8825Cu, func_08B8825C, Word);
NEW3(0x08B88294u, func_08B88294, Word);
NEW3(0x08B882CCu, func_08B882CC, Word);
NEW3(0x08B883DCu, func_08B883DC, Word);
NEW3(0x08B8840Cu, func_08B8840C, Word);
NEW3(0x08B885B0u, func_08B885B0, Word);
NEW3(0x08B8860Cu, func_08B8860C, Word);
NEW3(0x08B88654u, func_08B88654, Word);
NEW3(0x08B886B0u, func_08B886B0, Word);
NEW3(0x08B88740u, func_08B88740, Word);
NEW3(0x08B88770u, func_08B88770, Word);
NEW3(0x08B887A0u, func_08B887A0, Word);
NEW3(0x08B887D0u, func_08B887D0, Word);
NEW3(0x08B88828u, func_08B88828, Word);
NEW3(0x08B88A58u, func_08B88A58, Word);
NEW3(0x08B89174u, func_08B89174, Word);
NEW3(0x08B897A4u, func_08B897A4, Word);
NEW3(0x08B897D4u, func_08B897D4, Word);
NEW3(0x08B89804u, func_08B89804, Word);
NEW3(0x08B89834u, func_08B89834, Word);
NEW3(0x08B89864u, func_08B89864, Word);
NEW3(0x08B89894u, func_08B89894, Word);
NEW3(0x08B898C4u, func_08B898C4, Word);
NEW3(0x08B898F4u, func_08B898F4, Word);
NEW3(0x08B89924u, func_08B89924, Word);
NEW3(0x08B89954u, func_08B89954, Word);
NEW3(0x08B89984u, func_08B89984, Word);
NEW3(0x08B899B4u, func_08B899B4, Word);
NEW3(0x08B899E4u, func_08B899E4, Word);
NEW3(0x08B89A14u, func_08B89A14, Word);
NEW3(0x08B89B38u, func_08B89B38, Word);
NEW3(0x08B89B94u, func_08B89B94, Word);
NEW3(0x08B89CA4u, func_08B89CA4, Word);
NEW3(0x08B8A1FCu, func_08B8A1FC, Word);
NEW3(0x08B8A270u, func_08B8A270, Word);
NEW3(0x08B8A3DCu, func_08B8A3DC, Word);
NEW3(0x08B8A40Cu, func_08B8A40C, Word);
NEW3(0x08B8C2D4u, func_08B8C2D4, Word);
NEW3(0x08B8C44Cu, func_08B8C44C, Word);
NEW3(0x08B8C468u, func_08B8C468, Word);
NEW3(0x08B8C48Cu, func_08B8C48C, Word);
NEW3(0x08B8C540u, func_08B8C540, Word);
NEW3(0x08B8CF08u, func_08B8CF08, Word);
NEW3(0x08B8D388u, func_08B8D388, Word);
NEW3(0x08B8DFCCu, func_08B8DFCC, Word);
NEW3(0x08B8E010u, func_08B8E010, Word);
NEW3(0x08B8E050u, func_08B8E050, Word);
NEW3(0x08B95514u, func_08B95514, Word);
NEW3(0x08B9562Cu, func_08B9562C, Word);
NEW3(0x08BA4530u, func_08BA4530, Word);
NEW3(0x08BA453Cu, func_08BA453C, Word);
NEW3(0x08BA4548u, func_08BA4548, Word);
NEW3(0x08BA4554u, func_08BA4554, Word);
NEW3(0x08BA4560u, func_08BA4560, Word);
NEW3(0x08BA4688u, func_08BA4688, Word);
NEW3(0x08BA481Cu, func_08BA481C, Word);
NEW3(0x08BAEC74u, func_08BAEC74, Word);
NEW3(0x08BBC788u, func_08BBC788, Word);
NEW3(0x08BCF750u, func_08BCF750, Word);
NEW3(0x08BD2DB8u, func_08BD2DB8, Word);
NEW3(0x08BD5D3Cu, func_08BD5D3C, Word);
NEW3(0x08BD5D48u, func_08BD5D48, Word);
NEW3(0x08BE0578u, func_08BE0578, Word);
NEW3(0x08BE0584u, func_08BE0584, Word);
NEW3(0x08BE4C0Cu, func_08BE4C0C, Word);
NEW3(0x08BE4C44u, func_08BE4C44, Word);
NEW3(0x08BE4C7Cu, func_08BE4C7C, Word);
NEW3(0x08BE4CA4u, func_08BE4CA4, Word);
NEW3(0x08BE4CB8u, func_08BE4CB8, Word);
NEW3(0x08BE4CE8u, func_08BE4CE8, Word);
NEW3(0x08BE4D18u, func_08BE4D18, Word);
NEW3(0x08BE4D48u, func_08BE4D48, Word);
NEW3(0x08BE4D78u, func_08BE4D78, Word);
NEW3(0x08BE4DA8u, func_08BE4DA8, Word);
NEW3(0x08BE4DD8u, func_08BE4DD8, Word);
NEW3(0x08BE4E40u, func_08BE4E40, Word);
NEW3(0x08BE4E70u, func_08BE4E70, Word);
NEW3(0x08BE4EA0u, func_08BE4EA0, Word);
NEW3(0x08BE4ED0u, func_08BE4ED0, Word);
NEW3(0x08BE4F00u, func_08BE4F00, Word);
NEW3(0x08BE4F30u, func_08BE4F30, Word);
NEW3(0x08BE4F6Cu, func_08BE4F6C, Word);
NEW3(0x08BE4F9Cu, func_08BE4F9C, Word);
NEW3(0x08BE4FCCu, func_08BE4FCC, Word);
NEW3(0x08BE4FFCu, func_08BE4FFC, Word);
NEW3(0x08BE502Cu, func_08BE502C, Word);
NEW3(0x08BE505Cu, func_08BE505C, Word);
NEW3(0x08BE508Cu, func_08BE508C, Word);
NEW3(0x08BE50BCu, func_08BE50BC, Word);
NEW3(0x08BE50ECu, func_08BE50EC, Word);
NEW3(0x08BE511Cu, func_08BE511C, Word);
NEW3(0x08BE5154u, func_08BE5154, Word);
NEW3(0x08BE5184u, func_08BE5184, Word);
NEW3(0x08BE51B4u, func_08BE51B4, Word);
NEW3(0x08BE51E4u, func_08BE51E4, Word);
NEW3(0x08BE5214u, func_08BE5214, Word);
NEW3(0x08BE5244u, func_08BE5244, Word);
NEW3(0x08BE527Cu, func_08BE527C, Word);
NEW3(0x08BE52ACu, func_08BE52AC, Word);
NEW3(0x08BE52DCu, func_08BE52DC, Word);
NEW3(0x08BE5318u, func_08BE5318, Word);
NEW3(0x08BE5348u, func_08BE5348, Word);
NEW3(0x08BE53A0u, func_08BE53A0, Word);
NEW3(0x08BE53D0u, func_08BE53D0, Word);
NEW3(0x08BE5400u, func_08BE5400, Word);
NEW3(0x08BE5430u, func_08BE5430, Word);
NEW3(0x08BE5460u, func_08BE5460, Word);
NEW3(0x08BE5490u, func_08BE5490, Word);
NEW3(0x08BE54C0u, func_08BE54C0, Word);
NEW3(0x08BE54F0u, func_08BE54F0, Word);
NEW3(0x08BE5528u, func_08BE5528, Word);
NEW3(0x08BE5558u, func_08BE5558, Word);
NEW3(0x08BE5588u, func_08BE5588, Word);
NEW3(0x08BE55B8u, func_08BE55B8, Word);
NEW3(0x08BE55E8u, func_08BE55E8, Word);
NEW3(0x08BE5618u, func_08BE5618, Word);
NEW3(0x08BE5648u, func_08BE5648, Word);
NEW3(0x08BE5678u, func_08BE5678, Word);
NEW3(0x08BE56A8u, func_08BE56A8, Word);
NEW3(0x08BE56D8u, func_08BE56D8, Word);
NEW3(0x08BE5708u, func_08BE5708, Word);
NEW3(0x08BE5798u, func_08BE5798, Word);
NEW3(0x08BE57C8u, func_08BE57C8, Word);
NEW3(0x08BE57F8u, func_08BE57F8, Word);
NEW3(0x08BE5828u, func_08BE5828, Word);
NEW3(0x08BE5858u, func_08BE5858, Word);
NEW3(0x08BE8C34u, func_08BE8C34, Word);
NEW3(0x08BE8D48u, func_08BE8D48, Word);
NEW3(0x08BE8D88u, func_08BE8D88, Word);
NEW3(0x08BE8DB8u, func_08BE8DB8, Word);
NEW3(0x08BE8E70u, func_08BE8E70, Word);
NEW3(0x08BE8E8Cu, func_08BE8E8C, Word);
NEW3(0x08BE8EA0u, func_08BE8EA0, Word);
NEW3(0x08BE8EB4u, func_08BE8EB4, Word);
NEW3(0x08BE8ED0u, func_08BE8ED0, Word);
NEW3(0x08BE8EF4u, func_08BE8EF4, Word);
NEW3(0x08BE8F10u, func_08BE8F10, Word);
NEW3(0x08BE8F2Cu, func_08BE8F2C, Word);
NEW3(0x08BE8F48u, func_08BE8F48, Word);
NEW3(0x08BE8F5Cu, func_08BE8F5C, Word);
NEW3(0x08BE8F78u, func_08BE8F78, Word);
NEW3(0x08BE8F8Cu, func_08BE8F8C, Word);
NEW3(0x08BE902Cu, func_08BE902C, Word);
NEW3(0x08BEC920u, func_08BEC920, Word);
NEW3(0x08BEC934u, func_08BEC934, Word);
NEW3(0x08BEDC78u, func_08BEDC78, Word);
NEW3(0x08BEDD3Cu, func_08BEDD3C, Word);
NEW3(0x08BEDD50u, func_08BEDD50, Word);
NEW3(0x08BEEA94u, func_08BEEA94, Word);
NEW3(0x08BEFD24u, func_08BEFD24, Word);
NEW3(0x08BEFD38u, func_08BEFD38, Word);
NEW3(0x08BEFDECu, func_08BEFDEC, Word);
NEW3(0x08BF0C00u, func_08BF0C00, Word);
NEW3(0x08BF0C14u, func_08BF0C14, Word);
NEW3(0x08BF0C28u, func_08BF0C28, Word);
NEW3(0x08BF0C3Cu, func_08BF0C3C, Word);
NEW3(0x08BF0C50u, func_08BF0C50, Word);
NEW3(0x08BF0C64u, func_08BF0C64, Word);
NEW3(0x08BF0C78u, func_08BF0C78, Word);
NEW3(0x08BF34ACu, func_08BF34AC, Word);
NEW3(0x08BF3AF8u, func_08BF3AF8, Word);
NEW3(0x08BF3BACu, func_08BF3BAC, Word);
NEW3(0x08BF406Cu, func_08BF406C, Word);
NEW3(0x08BF40DCu, func_08BF40DC, Word);
NEW3(0x08BF4700u, func_08BF4700, Word);
NEW3(0x08BF4714u, func_08BF4714, Word);
NEW3(0x08BF5B48u, func_08BF5B48, Word);
NEW3(0x08BF5B5Cu, func_08BF5B5C, Word);
NEW3(0x08BF5C08u, func_08BF5C08, Word);
NEW3(0x08BF7A40u, func_08BF7A40, Word);
NEW3(0x08BF7A64u, func_08BF7A64, Word);
NEW3(0x08BF7A80u, func_08BF7A80, Word);
NEW3(0x08BF7A9Cu, func_08BF7A9C, Word);
NEW3(0x08BF7AE4u, func_08BF7AE4, Word);
NEW3(0x08BF7B98u, func_08BF7B98, Word);
NEW3(0x08BF8C94u, func_08BF8C94, Word);
NEW3(0x08BF8CA8u, func_08BF8CA8, Word);
NEW3(0x08BF8CBCu, func_08BF8CBC, Word);
NEW3(0x08BF8CD0u, func_08BF8CD0, Word);
NEW3(0x08BF8CE4u, func_08BF8CE4, Word);
NEW3(0x08BF8CF8u, func_08BF8CF8, Word);
NEW3(0x08BF8D0Cu, func_08BF8D0C, Word);
NEW3(0x08BF8D20u, func_08BF8D20, Word);
NEW3(0x08BF8D34u, func_08BF8D34, Word);
NEW3(0x08BFD400u, func_08BFD400, Word);
NEW3(0x08BFD438u, func_08BFD438, Word);
NEW3(0x08BFD44Cu, func_08BFD44C, Word);
NEW3(0x08BFDF1Cu, func_08BFDF1C, Word);
NEW3(0x08BFDF30u, func_08BFDF30, Word);
NEW3(0x08BFE6FCu, func_08BFE6FC, Word);
NEW3(0x08BFE710u, func_08BFE710, Word);
NEW3(0x08BFE7BCu, func_08BFE7BC, Word);
NEW3(0x08BFFD6Cu, func_08BFFD6C, Word);
NEW3(0x08BFFE00u, func_08BFFE00, Word);
NEW3(0x08BFFE14u, func_08BFFE14, Word);
NEW3(0x08C007DCu, func_08C007DC, Word);
NEW3(0x08C02268u, func_08C02268, Word);
NEW3(0x08C0250Cu, func_08C0250C, Word);
NEW3(0x08C02520u, func_08C02520, Word);
NEW3(0x08C02534u, func_08C02534, Word);
NEW3(0x08C02548u, func_08C02548, Word);
NEW3(0x08C0255Cu, func_08C0255C, Word);
NEW3(0x08C025F8u, func_08C025F8, Word);
NEW3(0x08C045BCu, func_08C045BC, Word);
NEW3(0x08C045D0u, func_08C045D0, Word);
NEW3(0x08C045E4u, func_08C045E4, Word);
NEW3(0x08C045F8u, func_08C045F8, Word);
NEW3(0x08C0460Cu, func_08C0460C, Word);
NEW3(0x08C04620u, func_08C04620, Word);
NEW3(0x08C04634u, func_08C04634, Word);
NEW3(0x08C06478u, func_08C06478, Word);
NEW3(0x08C0648Cu, func_08C0648C, Word);
NEW3(0x08C064A0u, func_08C064A0, Word);
NEW3(0x08C064B4u, func_08C064B4, Word);
NEW3(0x08C08028u, func_08C08028, Word);
NEW3(0x08C0803Cu, func_08C0803C, Word);
NEW3(0x08C08050u, func_08C08050, Word);
NEW3(0x08C08064u, func_08C08064, Word);
NEW3(0x08C0950Cu, func_08C0950C, Word);
NEW3(0x08C0977Cu, func_08C0977C, Word);
NEW3(0x08C09790u, func_08C09790, Word);
NEW3(0x08C097A4u, func_08C097A4, Word);
NEW3(0x08C097B8u, func_08C097B8, Word);
NEW3(0x08C0B3B0u, func_08C0B3B0, Word);
NEW3(0x08C0B3C4u, func_08C0B3C4, Word);
NEW3(0x08C0B500u, func_08C0B500, Word);
NEW3(0x08C0B5A0u, func_08C0B5A0, Word);
NEW3(0x08C0B5B4u, func_08C0B5B4, Word);
NEW3(0x08C0B5C8u, func_08C0B5C8, Word);
NEW3(0x08C0C3ECu, func_08C0C3EC, Word);
NEW3(0x08C0C400u, func_08C0C400, Word);
NEW3(0x08C0EE44u, func_08C0EE44, Word);
NEW3(0x08C0EF80u, func_08C0EF80, Word);
NEW3(0x08C0F5FCu, func_08C0F5FC, Word);
NEW3(0x08C0F610u, func_08C0F610, Word);
NEW3(0x08C0F624u, func_08C0F624, Word);
NEW3(0x08C10134u, func_08C10134, Word);
NEW3(0x08C10148u, func_08C10148, Word);
NEW3(0x08C109ECu, func_08C109EC, Word);
NEW3(0x08C10A00u, func_08C10A00, Word);
NEW3(0x08C120A4u, func_08C120A4, Word);
NEW3(0x08C120B8u, func_08C120B8, Word);
NEW3(0x08C120CCu, func_08C120CC, Word);
NEW3(0x08C12180u, func_08C12180, Word);
NEW3(0x08C13DB4u, func_08C13DB4, Word);
NEW3(0x08C13DC8u, func_08C13DC8, Word);
NEW3(0x08C13DDCu, func_08C13DDC, Word);
NEW3(0x08C1486Cu, func_08C1486C, Word);
NEW3(0x08C14880u, func_08C14880, Word);
NEW3(0x08C14894u, func_08C14894, Word);
NEW3(0x08C148A8u, func_08C148A8, Word);
NEW3(0x08C148BCu, func_08C148BC, Word);
NEW3(0x08C15D08u, func_08C15D08, Word);
NEW3(0x08C15D1Cu, func_08C15D1C, Word);
NEW3(0x08C15DA4u, func_08C15DA4, Word);
NEW3(0x08C18E78u, func_08C18E78, Word);
NEW3(0x08C18F4Cu, func_08C18F4C, Word);
NEW3(0x08C18F60u, func_08C18F60, Word);
NEW3(0x08C18F90u, func_08C18F90, Word);
NEW3(0x08C18FC0u, func_08C18FC0, Word);
NEW3(0x08C18FF0u, func_08C18FF0, Word);
NEW3(0x08C19020u, func_08C19020, Word);
NEW3(0x08C19050u, func_08C19050, Word);
NEW3(0x08C19E14u, func_08C19E14, Word);
NEW3(0x08C19E44u, func_08C19E44, Word);
NEW3(0x08C19E7Cu, func_08C19E7C, Word);
NEW3(0x08C19EB4u, func_08C19EB4, Word);
NEW3(0x08C19EE4u, func_08C19EE4, Word);
NEW3(0x08C19F14u, func_08C19F14, Word);
NEW3(0x08C19F44u, func_08C19F44, Word);
NEW3(0x08C19F74u, func_08C19F74, Word);
NEW3(0x08C19FA4u, func_08C19FA4, Word);
NEW3(0x08C19FD4u, func_08C19FD4, Word);
NEW3(0x08C1A004u, func_08C1A004, Word);
NEW3(0x08C1A034u, func_08C1A034, Word);
NEW3(0x08C1A064u, func_08C1A064, Word);
NEW3(0x08C1A094u, func_08C1A094, Word);
NEW3(0x08C1C66Cu, func_08C1C66C, Word);
NEW3(0x08C1D0C8u, func_08C1D0C8, Word);
NEW3(0x08C1D0ECu, func_08C1D0EC, Word);
NEW3(0x08C1DFECu, func_08C1DFEC, Word);
NEW3(0x08C1E0CCu, func_08C1E0CC, Word);
NEW3(0x08C1E0E0u, func_08C1E0E0, Word);
NEW3(0x08C1E0F4u, func_08C1E0F4, Word);
NEW3(0x08C1E3F8u, func_08C1E3F8, Word);
NEW3(0x08C1E4E8u, func_08C1E4E8, Word);
NEW3(0x08C1EBF8u, func_08C1EBF8, Word);
NEW3(0x08C1EC30u, func_08C1EC30, Word);
NEW3(0x08C1F09Cu, func_08C1F09C, Word);
NEW3(0x08C1F0B0u, func_08C1F0B0, Word);
NEW3(0x08C1F2E0u, func_08C1F2E0, Word);
NEW3(0x08C1F570u, func_08C1F570, Word);
NEW3(0x08C1F5A8u, func_08C1F5A8, Word);
NEW3(0x08C1F970u, func_08C1F970, Word);
NEW3(0x08C1F9D0u, func_08C1F9D0, Word);
NEW3(0x08C1FA74u, func_08C1FA74, Word);
NEW3(0x08C24234u, func_08C24234, Word);
NEW3(0x08C24464u, func_08C24464, Word);
NEW3(0x08C244C0u, func_08C244C0, Word);
NEW3(0x08C2451Cu, func_08C2451C, Word);
NEW3(0x08C24C70u, func_08C24C70, Word);
NEW3(0x08C24C84u, func_08C24C84, Word);
NEW3(0x08C24EB4u, func_08C24EB4, Word);
NEW3(0x08C24EC8u, func_08C24EC8, Word);
NEW3(0x08C24EDCu, func_08C24EDC, Word);
NEW3(0x08C24EF0u, func_08C24EF0, Word);
NEW3(0x08C258E4u, func_08C258E4, Word);
NEW3(0x08C25914u, func_08C25914, Word);
NEW3(0x08C2594Cu, func_08C2594C, Word);
NEW3(0x08C25960u, func_08C25960, Word);
NEW3(0x08C25974u, func_08C25974, Word);
NEW3(0x08C25988u, func_08C25988, Word);
NEW3(0x08C2599Cu, func_08C2599C, Word);
NEW3(0x08C259B0u, func_08C259B0, Word);
NEW3(0x08C259C4u, func_08C259C4, Word);
NEW3(0x08C259D8u, func_08C259D8, Word);
NEW3(0x08C259ECu, func_08C259EC, Word);
NEW3(0x08C25A00u, func_08C25A00, Word);
NEW3(0x08C25A14u, func_08C25A14, Word);
NEW3(0x08C25A28u, func_08C25A28, Word);
NEW3(0x08C27CECu, func_08C27CEC, Word);
NEW3(0x08C28204u, func_08C28204, Word);
NEW3(0x08C28218u, func_08C28218, Word);
NEW3(0x08C298F0u, func_08C298F0, Word);
NEW3(0x08C29B78u, func_08C29B78, Word);
NEW3(0x08C2A0ACu, func_08C2A0AC, Word);
NEW3(0x08C2A2DCu, func_08C2A2DC, Word);
NEW3(0x08C2A2F0u, func_08C2A2F0, Word);
NEW3(0x08C2A5D0u, func_08C2A5D0, Word);
NEW3(0x08C2A800u, func_08C2A800, Word);
NEW3(0x08C2C8A4u, func_08C2C8A4, Word);
NEW3(0x08C2C8D8u, func_08C2C8D8, Word);
NEW3(0x08C2C8ECu, func_08C2C8EC, Word);
NEW3(0x08C2C900u, func_08C2C900, Word);
NEW3(0x08C2C914u, func_08C2C914, Word);
NEW3(0x08C2D568u, func_08C2D568, Word);
NEW3(0x08C2D798u, func_08C2D798, Word);
NEW3(0x08C2D7ACu, func_08C2D7AC, Word);
NEW3(0x08C2D858u, func_08C2D858, Word);
NEW3(0x08C2D86Cu, func_08C2D86C, Word);
NEW3(0x08C2D880u, func_08C2D880, Word);
NEW3(0x08C2D978u, func_08C2D978, Word);
NEW3(0x08C2DBA8u, func_08C2DBA8, Word);
NEW3(0x08C2DBBCu, func_08C2DBBC, Word);
NEW3(0x08C2DBD0u, func_08C2DBD0, Word);
NEW3(0x08C2DBE4u, func_08C2DBE4, Word);
NEW3(0x08C2DBF8u, func_08C2DBF8, Word);
NEW3(0x08C2F990u, func_08C2F990, Word);
NEW3(0x08C30428u, func_08C30428, Word);
NEW3(0x08C30458u, func_08C30458, Word);
NEW3(0x08C30490u, func_08C30490, Word);
NEW3(0x08C304D4u, func_08C304D4, Word);
NEW3(0x08C30518u, func_08C30518, Word);
NEW3(0x08C307B4u, func_08C307B4, Word);
NEW3(0x08C30CB4u, func_08C30CB4, Word);
NEW3(0x08C30CE4u, func_08C30CE4, Word);
NEW3(0x08C30D14u, func_08C30D14, Word);
NEW3(0x08C3512Cu, func_08C3512C, Word);
NEW3(0x08C35140u, func_08C35140, Word);
NEW3(0x08C36BACu, func_08C36BAC, Word);
NEW3(0x08C36BC0u, func_08C36BC0, Word);
NEW3(0x08C375E0u, func_08C375E0, Word);
NEW3(0x08C37810u, func_08C37810, Word);
NEW3(0x08C37A40u, func_08C37A40, Word);
NEW3(0x08C37D9Cu, func_08C37D9C, Word);
NEW3(0x08C37DB0u, func_08C37DB0, Word);
NEW3(0x08C37DC4u, func_08C37DC4, Word);
NEW3(0x08C37DD8u, func_08C37DD8, Word);
NEW3(0x08C37DECu, func_08C37DEC, Word);
NEW3(0x08C37E00u, func_08C37E00, Word);
NEW3(0x08C37E14u, func_08C37E14, Word);
NEW3(0x08C37E28u, func_08C37E28, Word);
NEW3(0x08C37E3Cu, func_08C37E3C, Word);
NEW3(0x08C37E50u, func_08C37E50, Word);
NEW3(0x08C37E64u, func_08C37E64, Word);
NEW3(0x08C37E78u, func_08C37E78, Word);
NEW3(0x08C39EB8u, func_08C39EB8, Word);
NEW3(0x08C39ECCu, func_08C39ECC, Word);
NEW3(0x08C39EE0u, func_08C39EE0, Word);
NEW3(0x08C39EF4u, func_08C39EF4, Word);
NEW3(0x08C39F08u, func_08C39F08, Word);
NEW3(0x08C39F1Cu, func_08C39F1C, Word);
NEW3(0x08C39F30u, func_08C39F30, Word);
NEW3(0x08C39F44u, func_08C39F44, Word);
NEW3(0x08C39F58u, func_08C39F58, Word);
NEW3(0x08C39F6Cu, func_08C39F6C, Word);
NEW3(0x08C39F80u, func_08C39F80, Word);
NEW3(0x08C3BA90u, func_08C3BA90, Word);
NEW3(0x08C3BAA4u, func_08C3BAA4, Word);
NEW3(0x08C3BAB8u, func_08C3BAB8, Word);
