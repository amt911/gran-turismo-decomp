// Hot batch 167: three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (getters, setters, flag tests and tail calls that set up their arguments in the delay slot). No
// names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_167 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
bool positive(std::uint32_t value) { return static_cast<std::int32_t>(value) > 0; }

} // namespace

#define G ctx.gpr

// Tail calls with arguments set up in the delay slot.
void func_0880456C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x0880451Cu); }
// func_0880456C with other constants:
void func_08B1A62C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1A5E8u); }
void func_08B32A1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B329D8u); }
// func_0880456C with other constants:
void func_08804C00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088046ACu); }
void func_08804E40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08804C0Cu); }
void func_08804F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08804E4Cu); }
void func_08805084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08805034u); }
void func_08805178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08805090u); }
void func_088053C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08805320u); }
void func_08805438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088053D4u); }
void func_0880556C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08805510u); }
void func_0880B720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x0880B678u); }
void func_08820A48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088209A0u); }
void func_0882944C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08829370u); }
void func_0885E3F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x0885E360u); }
void func_08866504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088664B4u); }
void func_08866A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088669F8u); }
void func_0886B7DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x0886B6F0u); }
void func_088B551C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088B5414u); }
void func_088C7D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088C7C40u); }
void func_088C98D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088C97DCu); }
void func_088CBE54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x088CBC70u); }
void func_0890B560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x0890B504u); }
void func_0891152C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089112C8u); }
void func_089162D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089161F0u); }
void func_08929C38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08929ADCu); }
void func_08929FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08929F14u); }
void func_08968538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089675C8u); }
void func_0897E698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x0897E594u); }
void func_08993474(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08993304u); }
void func_08994568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089944CCu); }
void func_089961A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08995F54u); }
void func_0899988C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08999784u); }
void func_089A2FC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089A2C00u); }
void func_089A6A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089A698Cu); }
void func_089A9300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089A91D4u); }
void func_089B88F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089B88A4u); }
void func_089C4DCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089C4CD0u); }
void func_089CBFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089CBF78u); }
void func_089CD054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089CCAA4u); }
void func_089DAD90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089DA994u); }
void func_089E0080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089DFAD4u); }
void func_089E5560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089E519Cu); }
void func_089EDED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x089EDC38u); }
void func_08A00850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A00648u); }
void func_08A0F7F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A0F5D4u); }
void func_08A1759C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A174CCu); }
void func_08A26E8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A26E3Cu); }
void func_08A29724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A29688u); }
void func_08A3EEF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A3ED98u); }
void func_08A50FC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A50F70u); }
void func_08A5CB10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A5BE8Cu); }
void func_08A6C328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A6C258u); }
void func_08A7BDA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08A7BD0Cu); }
void func_08AB9E18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AB9D48u); }
void func_08ABA24C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ABA200u); }
void func_08ABA750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ABA6A4u); }
void func_08ABD718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ABD6BCu); }
void func_08ABDFFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ABDF94u); }
void func_08AC0B14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AC0AC4u); }
void func_08AC4778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AC46B8u); }
void func_08AC6D2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AC6C60u); }
void func_08AC8A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AC899Cu); }
void func_08AC8F68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AC8E2Cu); }
void func_08ACA12C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ACA02Cu); }
void func_08ACAA14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ACA9B4u); }
void func_08ACB300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ACB1C8u); }
void func_08ACB904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ACB7CCu); }
void func_08ACC44C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ACC314u); }
void func_08ACF2C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08ACF190u); }
void func_08AD0230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AD00F8u); }
void func_08AD35BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AD3558u); }
void func_08AD5E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AD5E4Cu); }
void func_08AF4F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08AF4F34u); }
void func_08B0ACC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B0AC14u); }
void func_08B0C3D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B0C380u); }
void func_08B1179C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1171Cu); }
void func_08B12564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B12490u); }
void func_08B15524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B154D4u); }
void func_08B15B8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B15B20u); }
void func_08B1772C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B17698u); }
void func_08B17DB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B17D00u); }
void func_08B188A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B187E4u); }
void func_08B1A9B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1A904u); }
void func_08B1C3D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1C388u); }
void func_08B1C45C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1C40Cu); }
void func_08B1C4F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1C4A4u); }
void func_08B1D7B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1D748u); }
void func_08B1DD20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1DCB8u); }
void func_08B1E03C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1E00Cu); }
void func_08B1E510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B1E484u); }
void func_08B213A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B212D8u); }
void func_08B21B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B21B10u); }
void func_08B22E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B22DB8u); }
void func_08B23F88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B23F3Cu); }
void func_08B2B484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B2B434u); }
void func_08B2EA88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B2EA38u); }
void func_08B2F170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B2F120u); }
void func_08B32EB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B32DA0u); }
void func_08B331A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B330E0u); }
void func_08B333BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B33328u); }
void func_08B3393C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B338ECu); }
void func_08B3558C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B3553Cu); }
void func_08B388BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B3883Cu); }
void func_08B49528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B49504u); }
void func_08B49628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B495F8u); }
void func_08B518E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B51898u); }
void func_08B520EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08B5209Cu); }
void func_0880B774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5]); G[4] += 0x30u; jump(ctx, 0x08869244u); }
void func_0885E164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = G[5]; G[5] = G[6]; jump(ctx, 0x088912CCu); }
// func_0885E164 with other constants:
void func_08AC94B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = G[5]; G[5] = G[6]; jump(ctx, 0x08AD5098u); }
void func_08B2B06C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = G[5]; G[5] = G[6]; jump(ctx, 0x08B35840u); }
void func_08BBC794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = G[5]; G[5] = G[6]; jump(ctx, 0x08C75EFCu); }
void func_08BBD948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = G[5]; G[5] = G[6]; jump(ctx, 0x08B957D8u); }
void func_0885EC8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[7] = 1u; jump(ctx, 0x0885DFF4u); }
void func_08869230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] += 0x1B0u; G[6] = 1u; jump(ctx, 0x0886A074u); }
void func_088852C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08884DA0u, {word(rt, first + 0xCu), second & 0xFFu});
}
// func_088852C4 with other constants:
void func_0885E2C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x088DB7F8u, {word(rt, first + 0x5ACu), second & 0xFFu});
}
// func_088852C4 with other constants:
void func_088A1438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x0894D038u, {word(rt, first + 0x54u), second & 0xFFu});
}
void func_088852D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08884DF4u, {word(rt, first + 0xCu), second, third & 0xFFu});
}
// func_088852D0 with other constants:
void func_0887AD08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x0887ACDCu, {word(rt, first + 0x4u), second, third & 0xFFu});
}
void func_08892468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[10] = 1u; jump(ctx, 0x088921E0u); }
void func_088A5814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x088A5660u, {word(rt, first), word(rt, second)});
}
void func_088D47F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B29D9Cu, {word(rt, first), 0x118u});
}
void func_088D4810(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B29D9Cu, {word(rt, first), 0x60u});
}
void func_0892A68C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    set_half(rt, first, 0u);
    tail_call(ctx, 0x0892A604u, {first + 4u});
}
// func_0892A68C with other constants:
void func_0892A7A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    set_half(rt, first, 0u);
    tail_call(ctx, 0x0892A604u, {first + 4u});
}
void func_0892B74C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x0892B724u, {first, 1u, 7u});
}
void func_089301B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x089300CCu, {0u, first});
}
void func_0894020C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 8u); put(rt, G[2] + 0x714u, bits_of(ctx.fpr[12])); jump(ctx, 0x089401FCu); }
void func_089A6A7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08A76AB4u, {first, 0x08CF6ED8u});
}
void func_089B17AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[6] = G[4] + 0x18u; G[5] = G[4] + 0x30u; jump(ctx, 0x089B14F0u); }
void func_089C1AD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[12] = float_at(rt, G[4] + 0xA0u); G[5] = G[4] + 0x90u; jump(ctx, 0x089C1A1Cu); }
void func_089E0270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    set_byte(rt, first + 0x20Bu, third);
    set_byte(rt, first + 0x20Au, second);
    tail_call(ctx, 0x089E0188u, {});
}
void func_089E027C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    set_byte(rt, first + 0x209u, third);
    set_byte(rt, first + 0x208u, second);
    tail_call(ctx, 0x089E0188u, {});
}
void func_08A1B3B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08ACAFFCu, {first, word(rt, first + 8u), second});
}
// func_08A1B3B8 with other constants:
void func_08ABF7E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08ABF770u, {first, word(rt, first + 8u), second});
}
void func_08AFA1FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08AFA0F0u, {first, word(rt, first + 104u), second});
}
void func_08AB3DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B1EB50u, {first + 0x14u, word(rt, second)});
}
void func_08ABF7D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08ABF770u, {first, 0u, second});
}
void func_08ABFA0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4]; G[4] = word(rt, G[4] + 0xCu); jump(ctx, 0x08B1FA64u); }
void func_08ABFE64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4]; G[4] = word(rt, G[4] + 0xCu); jump(ctx, 0x08ABFDD0u); }
void func_08AFEA88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08AFE3F8u, {first, first + 0x5Cu, first});
}
void func_08B00764(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B0066Cu, {first, second, third, first, first + 0x20u});
}
void func_08B0DF0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4]; G[4] = word(rt, G[4] + 0x38u); jump(ctx, 0x08B10C74u); }
void func_08B0F82C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B0F824u, {first, 0u, 0u});
}
void func_08B2B3EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B2B37Cu, {1u, first});
}
void func_08B35E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B35DDCu, {second, third});
}
void func_08B35EB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B35E3Cu, {second, third});
}
void func_08B48A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    put(rt, first, second);
    tail_call(ctx, 0x08B489D0u, {second});
}
void func_08B4B858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B4B7B4u, {first, first, second});
}
void func_08B59C90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    put(rt, first + 0x210u, third);
    put(rt, first + 0x20Cu, second);
    tail_call(ctx, 0x08B59C14u, {});
}
void func_08B76904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    tail_call(ctx, 0x08B768A4u, {first, second, 0u, 0u});
}
void func_08C54D74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    (void)first;
    (void)second;
    (void)third;
    put(rt, first + 0x10u, second);
    tail_call(ctx, 0x08C54CFCu, {first, word(rt, first + 0x14u)});
}
void func_08C54D80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x14u); G[5] = G[2] | G[5]; jump(ctx, 0x08C54CFCu); }
// A COW string's length word (-0xC from its characters) as the extra argument.
void func_08C73718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5]); G[7] = word(rt, G[5] - 0xCu); jump(ctx, 0x08C735D0u); }
// func_08C73718 with other constants:
void func_08C73724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5]); G[7] = word(rt, G[5] - 0xCu); jump(ctx, 0x08C7366Cu); }
void func_08C739C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5]); G[7] = word(rt, G[5] - 0xCu); jump(ctx, 0x08C73920u); }
void func_08C73B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5]); G[7] = word(rt, G[5] - 0xCu); jump(ctx, 0x08C73A98u); }
void func_08C73BF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5]); G[7] = word(rt, G[5] - 0xCu); jump(ctx, 0x08C73B40u); }
void func_08C73C98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5]); G[7] = word(rt, G[5] - 0xCu); jump(ctx, 0x08C73C00u); }
void func_08C75504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[6]); G[7] = word(rt, G[6] - 0xCu); jump(ctx, 0x08C752BCu); }
void func_08C7631C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[7]); G[8] = word(rt, G[7] - 0xCu); jump(ctx, 0x08C75FF8u); }

// Stores.
void func_0885F460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); rt.memory().store8(G[2] + 0x5AAu, 0u); }
void func_088E4120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); rt.memory().store8(G[2] + 0x524u, 0u); }
void func_089178A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0xCu); rt.memory().store8(G[2] + 0x204Cu, 0u); }
void func_08B09918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); rt.memory().store8(G[2] + 0x11Cu, 0u); }
void func_08893244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4] + 0x30u, G[5]); put(rt, G[4] + 0x34u, G[6]); }
void func_08B2933C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4] + 0x24u, G[7]); put(rt, G[4] + 0x20u, G[6]); }
void func_0889362C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; put(rt, G[4] + 0x2Cu, 1u); }
// func_0889362C with other constants:
void func_08AD0660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 4294967294u; put(rt, G[4] + 0x0u, 4294967294u); }
void func_08B2E1EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 4294967295u; put(rt, G[4] + 0x0u, 4294967295u); }
void func_08C734C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 4294967295u; put(rt, G[4] + 0x8u, 4294967295u); }
// func_0889362C with other constants:
void func_08918F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; put(rt, G[4] + 0x1F8u, 1u); }
void func_089E04EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; put(rt, G[4] + 0x228u, 1u); }
void func_08BDCDB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 4294967295u; put(rt, G[4] + 0x248u, 4294967295u); }
void func_08BEDD00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 4294967295u; put(rt, G[4] + 0x4u, 4294967295u); }
void func_088CF0E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; put(rt, G[4] + 0x98u, 1u); }
void func_0891A7CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4] + 0x18u, bits_of(ctx.fpr[13])); put(rt, G[4] + 0x14u, bits_of(ctx.fpr[12])); }
// func_0891A7CC with other constants:
void func_08BDCA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4] + 0x88u, bits_of(ctx.fpr[13])); put(rt, G[4] + 0x84u, bits_of(ctx.fpr[12])); }
void func_08946710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; rt.memory().store16(G[4], static_cast<std::uint16_t>(G[5])); }
void func_0894671C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; put(rt, G[4] + 4u, G[5]); }
void func_08946728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; put(rt, G[4] + 8u, G[5]); }
void func_0894CCAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF2F08u); put(rt, 0x08CF2F08u, 0u); }
// func_0894CCAC with other constants:
void func_08808550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE28FCu); put(rt, 0x08CE28FCu, 0u); }
// func_08808550 with other constants:
void func_088C9774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE6DE0u); put(rt, 0x08CE6DE0u, 0u); }
void func_08AF7EC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08D472B0u); put(rt, 0x08D472B0u, 0u); }
void func_08809B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2940u); put(rt, 0x08CE2940u, 0u); }
void func_0880A524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE295Cu); put(rt, 0x08CE295Cu, 0u); }
void func_0880AA40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2978u); put(rt, 0x08CE2978u, 0u); }
void func_0880B66C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2994u); put(rt, 0x08CE2994u, 0u); }
void func_0880D65C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE29CCu); put(rt, 0x08CE29CCu, 0u); }
void func_0880DB78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE29E8u); put(rt, 0x08CE29E8u, 0u); }
void func_08817A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2A94u); put(rt, 0x08CE2A94u, 0u); }
void func_0881B054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2AC0u); put(rt, 0x08CE2AC0u, 0u); }
void func_0882465C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2B34u); put(rt, 0x08CE2B34u, 0u); }
void func_08829300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2B54u); put(rt, 0x08CE2B54u, 0u); }
void func_088350D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2BA8u); put(rt, 0x08CE2BA8u, 0u); }
void func_0883596C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2BC4u); put(rt, 0x08CE2BC4u, 0u); }
void func_08837424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2BF8u); put(rt, 0x08CE2BF8u, 0u); }
void func_08838D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2C14u); put(rt, 0x08CE2C14u, 0u); }
void func_08841768(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2C38u); put(rt, 0x08CE2C38u, 0u); }
void func_088433F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2C54u); put(rt, 0x08CE2C54u, 0u); }
void func_08844620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2C70u); put(rt, 0x08CE2C70u, 0u); }
void func_08845784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2C8Cu); put(rt, 0x08CE2C8Cu, 0u); }
void func_08846E3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2CA8u); put(rt, 0x08CE2CA8u, 0u); }
void func_0884C488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2CC4u); put(rt, 0x08CE2CC4u, 0u); }
void func_0884D3C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2CE0u); put(rt, 0x08CE2CE0u, 0u); }
void func_08854664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2D20u); put(rt, 0x08CE2D20u, 0u); }
void func_088586E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2D3Cu); put(rt, 0x08CE2D3Cu, 0u); }
void func_08965448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF3A4Cu); put(rt, 0x08CF3A4Cu, 0u); }
void func_08965BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF3A78u); put(rt, 0x08CF3A78u, 0u); }
void func_08973B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF3F7Cu); put(rt, 0x08CF3F7Cu, 0u); }
void func_089742DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF3FB8u); put(rt, 0x08CF3FB8u, 0u); }
void func_089767E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4028u); put(rt, 0x08CF4028u, 0u); }
void func_08976D08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4044u); put(rt, 0x08CF4044u, 0u); }
void func_0897724C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4060u); put(rt, 0x08CF4060u, 0u); }
void func_0897D6F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF40BCu); put(rt, 0x08CF40BCu, 0u); }
void func_0897E2BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF40E8u); put(rt, 0x08CF40E8u, 0u); }
void func_08988F10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF42F4u); put(rt, 0x08CF42F4u, 0u); }
void func_0898D848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4370u); put(rt, 0x08CF4370u, 0u); }
void func_08991628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4390u); put(rt, 0x08CF4390u, 0u); }
void func_08991B04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF43ACu); put(rt, 0x08CF43ACu, 0u); }
void func_08992314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF43C8u); put(rt, 0x08CF43C8u, 0u); }
void func_0899326C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF43F4u); put(rt, 0x08CF43F4u, 0u); }
void func_089944C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4468u); put(rt, 0x08CF4468u, 0u); }
void func_08994FC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF44BCu); put(rt, 0x08CF44BCu, 0u); }
void func_08995CA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4518u); put(rt, 0x08CF4518u, 0u); }
void func_089996AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF45E4u); put(rt, 0x08CF45E4u, 0u); }
void func_0899A924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4648u); put(rt, 0x08CF4648u, 0u); }
void func_0899B8E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF46C4u); put(rt, 0x08CF46C4u, 0u); }
void func_0899C240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF46E0u); put(rt, 0x08CF46E0u, 0u); }
void func_0899D038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF470Cu); put(rt, 0x08CF470Cu, 0u); }
void func_089A0704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF47C8u); put(rt, 0x08CF47C8u, 0u); }
void func_089A251C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4834u); put(rt, 0x08CF4834u, 0u); }
void func_089A2B88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4860u); put(rt, 0x08CF4860u, 0u); }
void func_089A6958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF498Cu); put(rt, 0x08CF498Cu, 0u); }
void func_089A88E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF49D4u); put(rt, 0x08CF49D4u, 0u); }
void func_089B343C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4B8Cu); put(rt, 0x08CF4B8Cu, 0u); }
void func_089B482C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4BB8u); put(rt, 0x08CF4BB8u, 0u); }
void func_089B4FFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4BD4u); put(rt, 0x08CF4BD4u, 0u); }
void func_089B581C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4C00u); put(rt, 0x08CF4C00u, 0u); }
void func_089B92DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4C7Cu); put(rt, 0x08CF4C7Cu, 0u); }
void func_089B9E90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4CB8u); put(rt, 0x08CF4CB8u, 0u); }
void func_089BA414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4CE4u); put(rt, 0x08CF4CE4u, 0u); }
void func_089BE828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4D74u); put(rt, 0x08CF4D74u, 0u); }
void func_089C1720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4DA4u); put(rt, 0x08CF4DA4u, 0u); }
void func_089C3620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4E40u); put(rt, 0x08CF4E40u, 0u); }
void func_089C40D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4E90u); put(rt, 0x08CF4E90u, 0u); }
void func_089C4130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4E78u); put(rt, 0x08CF4E78u, 0u); }
void func_089C4584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4E60u); put(rt, 0x08CF4E60u, 0u); }
void func_089CA6F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4EE4u); put(rt, 0x08CF4EE4u, 0u); }
void func_089CC8C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF4F8Cu); put(rt, 0x08CF4F8Cu, 0u); }
void func_089D4CD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5170u); put(rt, 0x08CF5170u, 0u); }
void func_089D5028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF518Cu); put(rt, 0x08CF518Cu, 0u); }
void func_089D5488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF51A8u); put(rt, 0x08CF51A8u, 0u); }
void func_089D5B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF51C4u); put(rt, 0x08CF51C4u, 0u); }
void func_089D83AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5294u); put(rt, 0x08CF5294u, 0u); }
void func_089DA8E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5330u); put(rt, 0x08CF5330u, 0u); }
void func_089DFA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5474u); put(rt, 0x08CF5474u, 0u); }
void func_089E4D48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF564Cu); put(rt, 0x08CF564Cu, 0u); }
void func_089ECFD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF579Cu); put(rt, 0x08CF579Cu, 0u); }
void func_089ED4F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF57B8u); put(rt, 0x08CF57B8u, 0u); }
void func_089EDA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF57E4u); put(rt, 0x08CF57E4u, 0u); }
void func_089F0C20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF58C0u); put(rt, 0x08CF58C0u, 0u); }
void func_089F1718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF58ECu); put(rt, 0x08CF58ECu, 0u); }
void func_089F546C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF59ACu); put(rt, 0x08CF59ACu, 0u); }
void func_089F5AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF59C8u); put(rt, 0x08CF59C8u, 0u); }
void func_089F611C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF59F4u); put(rt, 0x08CF59F4u, 0u); }
void func_089F7890(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5AB0u); put(rt, 0x08CF5AB0u, 0u); }
void func_089FB90C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5B5Cu); put(rt, 0x08CF5B5Cu, 0u); }
void func_089FC8F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5B88u); put(rt, 0x08CF5B88u, 0u); }
void func_089FD964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5BBCu); put(rt, 0x08CF5BBCu, 0u); }
void func_089FDFB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5BD8u); put(rt, 0x08CF5BD8u, 0u); }
void func_089FE44C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5C08u); put(rt, 0x08CF5C08u, 0u); }
void func_089FEE2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5C44u); put(rt, 0x08CF5C44u, 0u); }
void func_089FF160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5C70u); put(rt, 0x08CF5C70u, 0u); }
void func_08A003EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5CCCu); put(rt, 0x08CF5CCCu, 0u); }
void func_08A03594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5D70u); put(rt, 0x08CF5D70u, 0u); }
void func_08A03AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5D8Cu); put(rt, 0x08CF5D8Cu, 0u); }
void func_08A04C08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5DC8u); put(rt, 0x08CF5DC8u, 0u); }
void func_08A06E44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5E44u); put(rt, 0x08CF5E44u, 0u); }
void func_08A0B9E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5FD8u); put(rt, 0x08CF5FD8u, 0u); }
void func_08A0C090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF5FF4u); put(rt, 0x08CF5FF4u, 0u); }
void func_08A0C4EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6010u); put(rt, 0x08CF6010u, 0u); }
void func_08A0C948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF602Cu); put(rt, 0x08CF602Cu, 0u); }
void func_08A0CFB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6058u); put(rt, 0x08CF6058u, 0u); }
void func_08A0E87C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6114u); put(rt, 0x08CF6114u, 0u); }
void func_08A0F074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6140u); put(rt, 0x08CF6140u, 0u); }
void func_08A1173C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF61ECu); put(rt, 0x08CF61ECu, 0u); }
void func_08A11E68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF620Cu); put(rt, 0x08CF620Cu, 0u); }
void func_08A141DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6230u); put(rt, 0x08CF6230u, 0u); }
void func_08A1B30C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6428u); put(rt, 0x08CF6428u, 0u); }
void func_08A1C0E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6444u); put(rt, 0x08CF6444u, 0u); }
void func_08A1CB08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6460u); put(rt, 0x08CF6460u, 0u); }
void func_08A2084C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6484u); put(rt, 0x08CF6484u, 0u); }
void func_08A21500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF64A0u); put(rt, 0x08CF64A0u, 0u); }
void func_08A21E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF64BCu); put(rt, 0x08CF64BCu, 0u); }
void func_08A239A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF64E8u); put(rt, 0x08CF64E8u, 0u); }
void func_08A2A140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6580u); put(rt, 0x08CF6580u, 0u); }
void func_08A2D140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6624u); put(rt, 0x08CF6624u, 0u); }
void func_08A2DDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6640u); put(rt, 0x08CF6640u, 0u); }
void func_08A31628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6668u); put(rt, 0x08CF6668u, 0u); }
void func_08A31CF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6684u); put(rt, 0x08CF6684u, 0u); }
void func_08A3229C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF66A0u); put(rt, 0x08CF66A0u, 0u); }
void func_08A330CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF66BCu); put(rt, 0x08CF66BCu, 0u); }
void func_08A340B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF66D8u); put(rt, 0x08CF66D8u, 0u); }
void func_08A34D6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF66F4u); put(rt, 0x08CF66F4u, 0u); }
void func_08A36D64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6710u); put(rt, 0x08CF6710u, 0u); }
void func_08A37620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF672Cu); put(rt, 0x08CF672Cu, 0u); }
void func_08A37D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6748u); put(rt, 0x08CF6748u, 0u); }
void func_08A38A64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6768u); put(rt, 0x08CF6768u, 0u); }
void func_08A398E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6784u); put(rt, 0x08CF6784u, 0u); }
void func_08A3A304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF67A0u); put(rt, 0x08CF67A0u, 0u); }
void func_08A3CB68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF67BCu); put(rt, 0x08CF67BCu, 0u); }
void func_08A3D704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF67DCu); put(rt, 0x08CF67DCu, 0u); }
void func_08A3E9D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6840u); put(rt, 0x08CF6840u, 0u); }
void func_08A3EA8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6828u); put(rt, 0x08CF6828u, 0u); }
void func_08A3EB44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6810u); put(rt, 0x08CF6810u, 0u); }
void func_08A3EC04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF67F8u); put(rt, 0x08CF67F8u, 0u); }
void func_08A40B14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6878u); put(rt, 0x08CF6878u, 0u); }
void func_08A40B4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6860u); put(rt, 0x08CF6860u, 0u); }
void func_08A43CC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6894u); put(rt, 0x08CF6894u, 0u); }
void func_08A44410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF68B0u); put(rt, 0x08CF68B0u, 0u); }
void func_08A51CC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6D78u); put(rt, 0x08CF6D78u, 0u); }
void func_08A52190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6D94u); put(rt, 0x08CF6D94u, 0u); }
void func_08A52654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6DB0u); put(rt, 0x08CF6DB0u, 0u); }
void func_08A530AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6DCCu); put(rt, 0x08CF6DCCu, 0u); }
void func_08A55178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6DE8u); put(rt, 0x08CF6DE8u, 0u); }
void func_08A558B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6E04u); put(rt, 0x08CF6E04u, 0u); }
void func_08A561CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6E24u); put(rt, 0x08CF6E24u, 0u); }
void func_08A58904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6E40u); put(rt, 0x08CF6E40u, 0u); }
void func_08A59198(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6E60u); put(rt, 0x08CF6E60u, 0u); }
void func_08A59668(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6E7Cu); put(rt, 0x08CF6E7Cu, 0u); }
void func_08A59B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6E98u); put(rt, 0x08CF6E98u, 0u); }
void func_08A59FF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6EB4u); put(rt, 0x08CF6EB4u, 0u); }
void func_08A5A4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF6ED0u); put(rt, 0x08CF6ED0u, 0u); }
void func_08A5CFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF17Cu); put(rt, 0x08CFF17Cu, 0u); }
void func_08A5D744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF19Cu); put(rt, 0x08CFF19Cu, 0u); }
void func_08A5F3AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF1B8u); put(rt, 0x08CFF1B8u, 0u); }
void func_08A60BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF1D4u); put(rt, 0x08CFF1D4u, 0u); }
void func_08A61608(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF1F4u); put(rt, 0x08CFF1F4u, 0u); }
void func_08A68D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF304u); put(rt, 0x08CFF304u, 0u); }
void func_08A69584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF320u); put(rt, 0x08CFF320u, 0u); }
void func_08A6ACD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF33Cu); put(rt, 0x08CFF33Cu, 0u); }
void func_08A6BF6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF360u); put(rt, 0x08CFF360u, 0u); }
void func_08A701F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF37Cu); put(rt, 0x08CFF37Cu, 0u); }
void func_08A70C7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF398u); put(rt, 0x08CFF398u, 0u); }
void func_08A719E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF3B4u); put(rt, 0x08CFF3B4u, 0u); }
void func_08A72CEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF3D8u); put(rt, 0x08CFF3D8u, 0u); }
void func_08A76B74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF40Cu); put(rt, 0x08CFF40Cu, 0u); }
void func_08A7ADC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF428u); put(rt, 0x08CFF428u, 0u); }
void func_08A7BCB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF448u); put(rt, 0x08CFF448u, 0u); }
void func_08A80400(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF490u); put(rt, 0x08CFF490u, 0u); }
void func_08A80F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF4ACu); put(rt, 0x08CFF4ACu, 0u); }
void func_08A82A94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF4C8u); put(rt, 0x08CFF4C8u, 0u); }
void func_08A844FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF4E4u); put(rt, 0x08CFF4E4u, 0u); }
void func_08A84CC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF500u); put(rt, 0x08CFF500u, 0u); }
void func_08A85480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF51Cu); put(rt, 0x08CFF51Cu, 0u); }
void func_08A86DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF53Cu); put(rt, 0x08CFF53Cu, 0u); }
void func_08A876BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF558u); put(rt, 0x08CFF558u, 0u); }
void func_08A88C34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF574u); put(rt, 0x08CFF574u, 0u); }
void func_08A89900(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF590u); put(rt, 0x08CFF590u, 0u); }
void func_08A8A1A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF5ACu); put(rt, 0x08CFF5ACu, 0u); }
void func_08A8A82C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF5C8u); put(rt, 0x08CFF5C8u, 0u); }
void func_08A8BFBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF5E4u); put(rt, 0x08CFF5E4u, 0u); }
void func_08A90394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF600u); put(rt, 0x08CFF600u, 0u); }
void func_08A921D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF628u); put(rt, 0x08CFF628u, 0u); }
void func_08A93684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF648u); put(rt, 0x08CFF648u, 0u); }
void func_08A9448C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF664u); put(rt, 0x08CFF664u, 0u); }
void func_08A95A60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF680u); put(rt, 0x08CFF680u, 0u); }
void func_08A97370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF6A4u); put(rt, 0x08CFF6A4u, 0u); }
void func_08A98368(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF6C4u); put(rt, 0x08CFF6C4u, 0u); }
void func_08A9B798(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF6E0u); put(rt, 0x08CFF6E0u, 0u); }
void func_08AABB0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF834u); put(rt, 0x08CFF834u, 0u); }
void func_08AABFD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF850u); put(rt, 0x08CFF850u, 0u); }
void func_08AAC49C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF86Cu); put(rt, 0x08CFF86Cu, 0u); }
void func_08AAF4E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF898u); put(rt, 0x08CFF898u, 0u); }
void func_08AAFBAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF8B4u); put(rt, 0x08CFF8B4u, 0u); }
void func_08AB1330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF8D0u); put(rt, 0x08CFF8D0u, 0u); }
void func_08AB2ADC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF8ECu); put(rt, 0x08CFF8ECu, 0u); }
void func_08AB3D80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF90Cu); put(rt, 0x08CFF90Cu, 0u); }
void func_08AB4A7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF928u); put(rt, 0x08CFF928u, 0u); }
void func_08AB548C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF948u); put(rt, 0x08CFF948u, 0u); }
void func_08AB5E88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CFF964u); put(rt, 0x08CFF964u, 0u); }
void func_08A38BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[4] + 0x20u); put(rt, G[4] + 0x2Cu, bits_of(ctx.fpr[0])); }
void func_08AC3280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4] + 0xCu, bits_of(ctx.fpr[12])); }
void func_08ACA300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; put(rt, G[4] + 0x220u, 0u); }
void func_08ACA3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; put(rt, G[4], G[5]); }
void func_08ACA3D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; put(rt, G[4] + 4u, 0u); }
// func_08ACA3D4 with other constants:
void func_08B3E274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; put(rt, G[4] + 40u, 0u); }
void func_08AF4E9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rt.memory().store8(G[4] + 0x425u, 0u); rt.memory().store8(G[4] + 0x424u, 0u); }
void func_08B093C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE0A24u); put(rt, 0x08CE0A24u, G[5]); }
void func_08B1BC8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 8u); put(rt, G[4] + 4u, G[2]); }
void func_08B1E2A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08D68AE0u); rt.memory().store8(0x08D68AE0u, 0u); }
void func_08B61528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rt.memory().store8(G[4] + 4u, 0u); put(rt, G[4], 0u); }
// func_08B61528 with other constants:
void func_08B487A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rt.memory().store8(G[4] + 4u, 0u); put(rt, G[4], 0u); }
void func_08B6151C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { rt.memory().store8(G[4] + 4u, 0u); put(rt, G[4], 0u); }
void func_08B6202C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE0E04u); put(rt, 0x08CE0E04u, 0u); }

// Getters and tests.
void func_088E77B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = positive(word(rt, G[4] + 0x14u)) ? 1u : 0u; }
// func_088E77B4 with other constants:
void func_08C734B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = positive(word(rt, G[4] + 0x8u)) ? 1u : 0u; }
void func_088EF918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = positive(sext(rt.memory().load8(G[4] + 0xCBu), 8u)) ? 1u : 0u; }
void func_088FDA54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = __builtin_bswap32(word(rt, G[4] + 0x10u)); }  // wsbw
void func_08910C18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDD8A0u); ctx.fpr[0] = float_at(rt, 0x08CDD8A0u); }
// func_08910C18 with other constants:
void func_088AB3A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDD110u); ctx.fpr[0] = float_at(rt, 0x08CDD110u); }
void func_088AB3B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE301Cu); ctx.fpr[0] = float_at(rt, 0x08CE301Cu); }
void func_088AB3F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDD108u); ctx.fpr[0] = float_at(rt, 0x08CDD108u); }
void func_088AB408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDD104u); ctx.fpr[0] = float_at(rt, 0x08CDD104u); }
void func_088AB420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDD100u); ctx.fpr[0] = float_at(rt, 0x08CDD100u); }
void func_088CB4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE7414u); ctx.fpr[0] = float_at(rt, 0x08CE7414u); }
void func_088CB4F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE7418u); ctx.fpr[0] = float_at(rt, 0x08CE7418u); }
void func_08949AAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDE08Cu); ctx.fpr[0] = float_at(rt, 0x08CDE08Cu); }
void func_08949AB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDE088u); ctx.fpr[0] = float_at(rt, 0x08CDE088u); }
void func_08B540F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE0DD0u); ctx.fpr[0] = float_at(rt, 0x08CE0DD0u); }
void func_08910C30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDD89Cu); ctx.fpr[0] = float_at(rt, 0x08CDD89Cu); }
void func_08910C48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDD898u); ctx.fpr[0] = float_at(rt, 0x08CDD898u); }
void func_08910C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CDD894u); ctx.fpr[0] = float_at(rt, 0x08CDD894u); }
void func_089316D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 4u); G[2] = rt.memory().load16(G[3] + 0x58u); }
// func_089316D0 with other constants:
void func_0889FFB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 12u); G[2] = rt.memory().load16(G[3] + 0xAB4u); }
void func_0889FFC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 12u); G[2] = rt.memory().load16(G[3] + 0xAB6u); }
void func_08931970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x10u); G[3] = word(rt, G[4] + 0x14u); }
// func_08931970 with other constants:
void func_08A5D920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); }
void func_08A5D944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); }
void func_08A82C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); }
void func_08A82C94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); }
void func_08A8AB78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); }
void func_08B11E78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x210u); G[3] = word(rt, G[4] + 0x214u); }
void func_08B47DCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x40u); G[3] = word(rt, G[4] + 0x44u); }
void func_08BA4C44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x8u); G[3] = word(rt, G[4] + 0xCu); }
// func_08BA4C44 with other constants:
void func_08932564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x8u); G[3] = word(rt, G[4] + 0xCu); }
void func_08A5D8E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); }
void func_08A82C38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); }
void func_08A8A9D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); }
void func_08C3CC40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x120u); G[3] = word(rt, G[4] + 0x124u); }
void func_08950770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = rt.memory().load8(G[4] + 0x13u) != 0u ? 1u : 0u; }
// func_08950770 with other constants:
void func_08A974D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = rt.memory().load8(G[4] + 0x14u) != 0u ? 1u : 0u; }
void func_08AB14A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = rt.memory().load8(G[4] + 0x14u) != 0u ? 1u : 0u; }
void func_08AD62EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = rt.memory().load8(G[4] + 0x1Du) != 0u ? 1u : 0u; }
void func_0895DC6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = high_half(0x08CDE234u); G[2] = rt.memory().load8(0x08CDE234u); }
// func_0895DC6C with other constants:
void func_08AF7F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = high_half(0x08D47214u); G[2] = rt.memory().load8(0x08D47214u); }
void func_08AF7F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = high_half(0x08D47212u); G[2] = rt.memory().load8(0x08D47212u); }
void func_08AF7FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = high_half(0x08D47259u); G[2] = rt.memory().load8(0x08D47259u); }
void func_08B1A8C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = high_half(0x08D68A24u); G[2] = rt.memory().load8(0x08D68A24u); }
// func_0895DC6C with other constants:
void func_08B10380(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = high_half(0x08D47495u); G[2] = rt.memory().load8(0x08D47495u); }
void func_0899D044(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = (word(rt, G[4] + 0x13Cu) >> 1) & 1u; }
void func_0899D3CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x13Cu) & 1u; }
// func_0899D3CC with other constants:
void func_0896615C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0xE0u) & 1u; }
// func_0896615C with other constants:
void func_08C54BF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x14u) & 1u; }
void func_08B87F7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x110u) & 1u; }
void func_08BF0B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x12Cu) & 1u; }
void func_08C02330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x14Cu) & 1u; }
void func_08C095D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x150u) & 1u; }
void func_08C13D98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x28u) & 15u; }
void func_08A76DC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
// func_08A76DC8 with other constants:
void func_08B0D088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08B0D094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08B0D0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08B0D0AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08B10548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08B10554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08BA4CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08C52374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08C52380(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08A76DEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08A76E00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = 0u; G[3] = 0u; }
void func_08AC2230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = (word(rt, G[4] + 0x20u) >> 1) & 1u; }
// func_08AC2230 with other constants:
void func_08C54C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = (word(rt, G[4] + 0x14u) >> 1) & 1u; }
// func_08AC2230 with other constants:
void func_08C02350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = (word(rt, G[4] + 0x14Cu) >> 1) & 1u; }
void func_08C095F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = (word(rt, G[4] + 0x150u) >> 1) & 1u; }
void func_08AC26BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[2] = rt.memory().load16(G[3] + 4u); }
// func_08AC26BC with other constants:
void func_08AB86F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[2] = rt.memory().load16(G[3] + 624u); }
void func_08AB8700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[2] = rt.memory().load16(G[3] + 626u); }
void func_08AB870C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[2] = rt.memory().load16(G[3] + 628u); }
void func_08B08ACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[2] = rt.memory().load16(G[3] + 420u); }
void func_08AE4BA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = G[4] != 0u ? G[4] : G[5]; }  // movn
void func_08AF7FEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = sext(rt.memory().load16(G[4] + 0xEu), 16u) >> 31; }
void func_08B1F4DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); }
void func_08B1F4E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); }
void func_08B47B48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = G[4] + 0x18u + G[5]; }
void func_08B47BB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = rt.memory().load16(G[4]) + 0x1Cu; }

#undef G

} // namespace hot_batch_167
} // namespace gt::game

#define HOT167(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_167::name, gt::ReturnKind::kind)
HOT167(0x0880456Cu, func_0880456C, Word);
HOT167(0x08B1A62Cu, func_08B1A62C, Word);
HOT167(0x08B32A1Cu, func_08B32A1C, Word);
HOT167(0x08804C00u, func_08804C00, Word);
HOT167(0x08804E40u, func_08804E40, Word);
HOT167(0x08804F94u, func_08804F94, Word);
HOT167(0x08805084u, func_08805084, Word);
HOT167(0x08805178u, func_08805178, Word);
HOT167(0x088053C8u, func_088053C8, Word);
HOT167(0x08805438u, func_08805438, Word);
HOT167(0x0880556Cu, func_0880556C, Word);
HOT167(0x0880B720u, func_0880B720, Word);
HOT167(0x08820A48u, func_08820A48, Word);
HOT167(0x0882944Cu, func_0882944C, Word);
HOT167(0x0885E3F0u, func_0885E3F0, Word);
HOT167(0x08866504u, func_08866504, Word);
HOT167(0x08866A90u, func_08866A90, Word);
HOT167(0x0886B7DCu, func_0886B7DC, Word);
HOT167(0x088B551Cu, func_088B551C, Word);
HOT167(0x088C7D38u, func_088C7D38, Word);
HOT167(0x088C98D8u, func_088C98D8, Word);
HOT167(0x088CBE54u, func_088CBE54, Word);
HOT167(0x0890B560u, func_0890B560, Word);
HOT167(0x0891152Cu, func_0891152C, Word);
HOT167(0x089162D8u, func_089162D8, Word);
HOT167(0x08929C38u, func_08929C38, Word);
HOT167(0x08929FCCu, func_08929FCC, Word);
HOT167(0x08968538u, func_08968538, Word);
HOT167(0x0897E698u, func_0897E698, Word);
HOT167(0x08993474u, func_08993474, Word);
HOT167(0x08994568u, func_08994568, Word);
HOT167(0x089961A8u, func_089961A8, Word);
HOT167(0x0899988Cu, func_0899988C, Word);
HOT167(0x089A2FC0u, func_089A2FC0, Word);
HOT167(0x089A6A28u, func_089A6A28, Word);
HOT167(0x089A9300u, func_089A9300, Word);
HOT167(0x089B88F4u, func_089B88F4, Word);
HOT167(0x089C4DCCu, func_089C4DCC, Word);
HOT167(0x089CBFC8u, func_089CBFC8, Word);
HOT167(0x089CD054u, func_089CD054, Word);
HOT167(0x089DAD90u, func_089DAD90, Word);
HOT167(0x089E0080u, func_089E0080, Word);
HOT167(0x089E5560u, func_089E5560, Word);
HOT167(0x089EDED0u, func_089EDED0, Word);
HOT167(0x08A00850u, func_08A00850, Word);
HOT167(0x08A0F7F4u, func_08A0F7F4, Word);
HOT167(0x08A1759Cu, func_08A1759C, Word);
HOT167(0x08A26E8Cu, func_08A26E8C, Word);
HOT167(0x08A29724u, func_08A29724, Word);
HOT167(0x08A3EEF8u, func_08A3EEF8, Word);
HOT167(0x08A50FC0u, func_08A50FC0, Word);
HOT167(0x08A5CB10u, func_08A5CB10, Word);
HOT167(0x08A6C328u, func_08A6C328, Word);
HOT167(0x08A7BDA4u, func_08A7BDA4, Word);
HOT167(0x08AB9E18u, func_08AB9E18, Word);
HOT167(0x08ABA24Cu, func_08ABA24C, Word);
HOT167(0x08ABA750u, func_08ABA750, Word);
HOT167(0x08ABD718u, func_08ABD718, Word);
HOT167(0x08ABDFFCu, func_08ABDFFC, Word);
HOT167(0x08AC0B14u, func_08AC0B14, Word);
HOT167(0x08AC4778u, func_08AC4778, Word);
HOT167(0x08AC6D2Cu, func_08AC6D2C, Word);
HOT167(0x08AC8A4Cu, func_08AC8A4C, Word);
HOT167(0x08AC8F68u, func_08AC8F68, Word);
HOT167(0x08ACA12Cu, func_08ACA12C, Word);
HOT167(0x08ACAA14u, func_08ACAA14, Word);
HOT167(0x08ACB300u, func_08ACB300, Word);
HOT167(0x08ACB904u, func_08ACB904, Word);
HOT167(0x08ACC44Cu, func_08ACC44C, Word);
HOT167(0x08ACF2C8u, func_08ACF2C8, Word);
HOT167(0x08AD0230u, func_08AD0230, Word);
HOT167(0x08AD35BCu, func_08AD35BC, Word);
HOT167(0x08AD5E98u, func_08AD5E98, Word);
HOT167(0x08AF4F84u, func_08AF4F84, Word);
HOT167(0x08B0ACC4u, func_08B0ACC4, Word);
HOT167(0x08B0C3D0u, func_08B0C3D0, Word);
HOT167(0x08B1179Cu, func_08B1179C, Word);
HOT167(0x08B12564u, func_08B12564, Word);
HOT167(0x08B15524u, func_08B15524, Word);
HOT167(0x08B15B8Cu, func_08B15B8C, Word);
HOT167(0x08B1772Cu, func_08B1772C, Word);
HOT167(0x08B17DB4u, func_08B17DB4, Word);
HOT167(0x08B188A4u, func_08B188A4, Word);
HOT167(0x08B1A9B8u, func_08B1A9B8, Word);
HOT167(0x08B1C3D8u, func_08B1C3D8, Word);
HOT167(0x08B1C45Cu, func_08B1C45C, Word);
HOT167(0x08B1C4F4u, func_08B1C4F4, Word);
HOT167(0x08B1D7B0u, func_08B1D7B0, Word);
HOT167(0x08B1DD20u, func_08B1DD20, Word);
HOT167(0x08B1E03Cu, func_08B1E03C, Word);
HOT167(0x08B1E510u, func_08B1E510, Word);
HOT167(0x08B213A0u, func_08B213A0, Word);
HOT167(0x08B21B80u, func_08B21B80, Word);
HOT167(0x08B22E14u, func_08B22E14, Word);
HOT167(0x08B23F88u, func_08B23F88, Word);
HOT167(0x08B2B484u, func_08B2B484, Word);
HOT167(0x08B2EA88u, func_08B2EA88, Word);
HOT167(0x08B2F170u, func_08B2F170, Word);
HOT167(0x08B32EB8u, func_08B32EB8, Word);
HOT167(0x08B331A4u, func_08B331A4, Word);
HOT167(0x08B333BCu, func_08B333BC, Word);
HOT167(0x08B3393Cu, func_08B3393C, Word);
HOT167(0x08B3558Cu, func_08B3558C, Word);
HOT167(0x08B388BCu, func_08B388BC, Word);
HOT167(0x08B49528u, func_08B49528, Word);
HOT167(0x08B49628u, func_08B49628, Word);
HOT167(0x08B518E8u, func_08B518E8, Word);
HOT167(0x08B520ECu, func_08B520EC, Word);
// HOT167(0x0880B774u, func_0880B774, Word);  // no comparable synthetic case yet
HOT167(0x0885E164u, func_0885E164, Word);
HOT167(0x08AC94B8u, func_08AC94B8, Word);
HOT167(0x08B2B06Cu, func_08B2B06C, Word);
HOT167(0x08BBC794u, func_08BBC794, Word);
HOT167(0x08BBD948u, func_08BBD948, Word);
HOT167(0x0885EC8Cu, func_0885EC8C, Word);
// HOT167(0x08869230u, func_08869230, Word);  // no comparable synthetic case yet
HOT167(0x088852C4u, func_088852C4, Word);
HOT167(0x0885E2C8u, func_0885E2C8, Word);
HOT167(0x088A1438u, func_088A1438, Word);
HOT167(0x088852D0u, func_088852D0, Word);
HOT167(0x0887AD08u, func_0887AD08, Word);
// HOT167(0x08892468u, func_08892468, Word);  // no comparable synthetic case yet
HOT167(0x088A5814u, func_088A5814, Word);
HOT167(0x088D47F4u, func_088D47F4, Word);
HOT167(0x088D4810u, func_088D4810, Word);
HOT167(0x0892A68Cu, func_0892A68C, Word);
HOT167(0x0892A7A4u, func_0892A7A4, Word);
HOT167(0x0892B74Cu, func_0892B74C, Word);
HOT167(0x089301B8u, func_089301B8, Word);
HOT167(0x0894020Cu, func_0894020C, Word);
HOT167(0x089A6A7Cu, func_089A6A7C, Word);
// HOT167(0x089B17ACu, func_089B17AC, Word);  // no comparable synthetic case yet
HOT167(0x089C1AD4u, func_089C1AD4, Word);
HOT167(0x089E0270u, func_089E0270, Word);
HOT167(0x089E027Cu, func_089E027C, Word);
HOT167(0x08A1B3B8u, func_08A1B3B8, Word);
HOT167(0x08ABF7E0u, func_08ABF7E0, Word);
HOT167(0x08AFA1FCu, func_08AFA1FC, Word);
HOT167(0x08AB3DF8u, func_08AB3DF8, Word);
HOT167(0x08ABF7D4u, func_08ABF7D4, Word);
// HOT167(0x08ABFA0Cu, func_08ABFA0C, Word);  // no comparable synthetic case yet
// HOT167(0x08ABFE64u, func_08ABFE64, Word);  // no comparable synthetic case yet
HOT167(0x08AFEA88u, func_08AFEA88, Word);
HOT167(0x08B00764u, func_08B00764, Word);
// HOT167(0x08B0DF0Cu, func_08B0DF0C, Word);  // no comparable synthetic case yet
HOT167(0x08B0F82Cu, func_08B0F82C, Word);
HOT167(0x08B2B3ECu, func_08B2B3EC, Word);
HOT167(0x08B35E30u, func_08B35E30, Word);
HOT167(0x08B35EB8u, func_08B35EB8, Word);
HOT167(0x08B48A68u, func_08B48A68, Word);
HOT167(0x08B4B858u, func_08B4B858, Word);
HOT167(0x08B59C90u, func_08B59C90, Word);
HOT167(0x08B76904u, func_08B76904, Word);
HOT167(0x08C54D74u, func_08C54D74, Word);
HOT167(0x08C54D80u, func_08C54D80, Word);
HOT167(0x08C73718u, func_08C73718, Word);
HOT167(0x08C73724u, func_08C73724, Word);
HOT167(0x08C739C4u, func_08C739C4, Word);
HOT167(0x08C73B34u, func_08C73B34, Word);
HOT167(0x08C73BF4u, func_08C73BF4, Word);
HOT167(0x08C73C98u, func_08C73C98, Word);
// HOT167(0x08C75504u, func_08C75504, Word);  // no comparable synthetic case yet
HOT167(0x08C7631Cu, func_08C7631C, Word);
HOT167(0x0885F460u, func_0885F460, Word);
HOT167(0x088E4120u, func_088E4120, Word);
HOT167(0x089178A0u, func_089178A0, Word);
HOT167(0x08B09918u, func_08B09918, Word);
HOT167(0x08893244u, func_08893244, Word);
HOT167(0x08B2933Cu, func_08B2933C, Word);
HOT167(0x0889362Cu, func_0889362C, Word);
HOT167(0x08AD0660u, func_08AD0660, Word);
HOT167(0x08B2E1ECu, func_08B2E1EC, Word);
HOT167(0x08C734C4u, func_08C734C4, Word);
HOT167(0x08918F64u, func_08918F64, Word);
HOT167(0x089E04ECu, func_089E04EC, Word);
HOT167(0x08BDCDB8u, func_08BDCDB8, Word);
HOT167(0x08BEDD00u, func_08BEDD00, Word);
HOT167(0x088CF0E0u, func_088CF0E0, Word);
HOT167(0x0891A7CCu, func_0891A7CC, Word);
HOT167(0x08BDCA1Cu, func_08BDCA1C, Word);
HOT167(0x08946710u, func_08946710, Word);
HOT167(0x0894671Cu, func_0894671C, Word);
HOT167(0x08946728u, func_08946728, Word);
HOT167(0x0894CCACu, func_0894CCAC, Word);
HOT167(0x08808550u, func_08808550, Word);
HOT167(0x088C9774u, func_088C9774, Word);
HOT167(0x08AF7EC8u, func_08AF7EC8, Word);
HOT167(0x08809B1Cu, func_08809B1C, Word);
HOT167(0x0880A524u, func_0880A524, Word);
HOT167(0x0880AA40u, func_0880AA40, Word);
HOT167(0x0880B66Cu, func_0880B66C, Word);
HOT167(0x0880D65Cu, func_0880D65C, Word);
HOT167(0x0880DB78u, func_0880DB78, Word);
HOT167(0x08817A40u, func_08817A40, Word);
HOT167(0x0881B054u, func_0881B054, Word);
HOT167(0x0882465Cu, func_0882465C, Word);
HOT167(0x08829300u, func_08829300, Word);
HOT167(0x088350D8u, func_088350D8, Word);
HOT167(0x0883596Cu, func_0883596C, Word);
HOT167(0x08837424u, func_08837424, Word);
HOT167(0x08838D94u, func_08838D94, Word);
HOT167(0x08841768u, func_08841768, Word);
HOT167(0x088433F0u, func_088433F0, Word);
HOT167(0x08844620u, func_08844620, Word);
HOT167(0x08845784u, func_08845784, Word);
HOT167(0x08846E3Cu, func_08846E3C, Word);
HOT167(0x0884C488u, func_0884C488, Word);
HOT167(0x0884D3C4u, func_0884D3C4, Word);
HOT167(0x08854664u, func_08854664, Word);
HOT167(0x088586E4u, func_088586E4, Word);
HOT167(0x08965448u, func_08965448, Word);
HOT167(0x08965BC0u, func_08965BC0, Word);
HOT167(0x08973B80u, func_08973B80, Word);
HOT167(0x089742DCu, func_089742DC, Word);
HOT167(0x089767E4u, func_089767E4, Word);
HOT167(0x08976D08u, func_08976D08, Word);
HOT167(0x0897724Cu, func_0897724C, Word);
HOT167(0x0897D6F8u, func_0897D6F8, Word);
HOT167(0x0897E2BCu, func_0897E2BC, Word);
HOT167(0x08988F10u, func_08988F10, Word);
HOT167(0x0898D848u, func_0898D848, Word);
HOT167(0x08991628u, func_08991628, Word);
HOT167(0x08991B04u, func_08991B04, Word);
HOT167(0x08992314u, func_08992314, Word);
HOT167(0x0899326Cu, func_0899326C, Word);
HOT167(0x089944C0u, func_089944C0, Word);
HOT167(0x08994FC8u, func_08994FC8, Word);
HOT167(0x08995CA4u, func_08995CA4, Word);
HOT167(0x089996ACu, func_089996AC, Word);
HOT167(0x0899A924u, func_0899A924, Word);
HOT167(0x0899B8E4u, func_0899B8E4, Word);
HOT167(0x0899C240u, func_0899C240, Word);
HOT167(0x0899D038u, func_0899D038, Word);
HOT167(0x089A0704u, func_089A0704, Word);
HOT167(0x089A251Cu, func_089A251C, Word);
HOT167(0x089A2B88u, func_089A2B88, Word);
HOT167(0x089A6958u, func_089A6958, Word);
HOT167(0x089A88E8u, func_089A88E8, Word);
HOT167(0x089B343Cu, func_089B343C, Word);
HOT167(0x089B482Cu, func_089B482C, Word);
HOT167(0x089B4FFCu, func_089B4FFC, Word);
HOT167(0x089B581Cu, func_089B581C, Word);
HOT167(0x089B92DCu, func_089B92DC, Word);
HOT167(0x089B9E90u, func_089B9E90, Word);
HOT167(0x089BA414u, func_089BA414, Word);
HOT167(0x089BE828u, func_089BE828, Word);
HOT167(0x089C1720u, func_089C1720, Word);
HOT167(0x089C3620u, func_089C3620, Word);
HOT167(0x089C40D0u, func_089C40D0, Word);
HOT167(0x089C4130u, func_089C4130, Word);
HOT167(0x089C4584u, func_089C4584, Word);
HOT167(0x089CA6F8u, func_089CA6F8, Word);
HOT167(0x089CC8C8u, func_089CC8C8, Word);
HOT167(0x089D4CD0u, func_089D4CD0, Word);
HOT167(0x089D5028u, func_089D5028, Word);
HOT167(0x089D5488u, func_089D5488, Word);
HOT167(0x089D5B60u, func_089D5B60, Word);
HOT167(0x089D83ACu, func_089D83AC, Word);
HOT167(0x089DA8E8u, func_089DA8E8, Word);
HOT167(0x089DFA1Cu, func_089DFA1C, Word);
HOT167(0x089E4D48u, func_089E4D48, Word);
HOT167(0x089ECFD4u, func_089ECFD4, Word);
HOT167(0x089ED4F8u, func_089ED4F8, Word);
HOT167(0x089EDA1Cu, func_089EDA1C, Word);
HOT167(0x089F0C20u, func_089F0C20, Word);
HOT167(0x089F1718u, func_089F1718, Word);
HOT167(0x089F546Cu, func_089F546C, Word);
HOT167(0x089F5AC0u, func_089F5AC0, Word);
HOT167(0x089F611Cu, func_089F611C, Word);
HOT167(0x089F7890u, func_089F7890, Word);
HOT167(0x089FB90Cu, func_089FB90C, Word);
HOT167(0x089FC8F4u, func_089FC8F4, Word);
HOT167(0x089FD964u, func_089FD964, Word);
HOT167(0x089FDFB0u, func_089FDFB0, Word);
HOT167(0x089FE44Cu, func_089FE44C, Word);
HOT167(0x089FEE2Cu, func_089FEE2C, Word);
HOT167(0x089FF160u, func_089FF160, Word);
HOT167(0x08A003ECu, func_08A003EC, Word);
HOT167(0x08A03594u, func_08A03594, Word);
HOT167(0x08A03AB0u, func_08A03AB0, Word);
HOT167(0x08A04C08u, func_08A04C08, Word);
HOT167(0x08A06E44u, func_08A06E44, Word);
HOT167(0x08A0B9E8u, func_08A0B9E8, Word);
HOT167(0x08A0C090u, func_08A0C090, Word);
HOT167(0x08A0C4ECu, func_08A0C4EC, Word);
HOT167(0x08A0C948u, func_08A0C948, Word);
HOT167(0x08A0CFB8u, func_08A0CFB8, Word);
HOT167(0x08A0E87Cu, func_08A0E87C, Word);
HOT167(0x08A0F074u, func_08A0F074, Word);
HOT167(0x08A1173Cu, func_08A1173C, Word);
HOT167(0x08A11E68u, func_08A11E68, Word);
HOT167(0x08A141DCu, func_08A141DC, Word);
HOT167(0x08A1B30Cu, func_08A1B30C, Word);
HOT167(0x08A1C0E8u, func_08A1C0E8, Word);
HOT167(0x08A1CB08u, func_08A1CB08, Word);
HOT167(0x08A2084Cu, func_08A2084C, Word);
HOT167(0x08A21500u, func_08A21500, Word);
HOT167(0x08A21E60u, func_08A21E60, Word);
HOT167(0x08A239A8u, func_08A239A8, Word);
HOT167(0x08A2A140u, func_08A2A140, Word);
HOT167(0x08A2D140u, func_08A2D140, Word);
HOT167(0x08A2DDD8u, func_08A2DDD8, Word);
HOT167(0x08A31628u, func_08A31628, Word);
HOT167(0x08A31CF4u, func_08A31CF4, Word);
HOT167(0x08A3229Cu, func_08A3229C, Word);
HOT167(0x08A330CCu, func_08A330CC, Word);
HOT167(0x08A340B8u, func_08A340B8, Word);
HOT167(0x08A34D6Cu, func_08A34D6C, Word);
HOT167(0x08A36D64u, func_08A36D64, Word);
HOT167(0x08A37620u, func_08A37620, Word);
HOT167(0x08A37D44u, func_08A37D44, Word);
HOT167(0x08A38A64u, func_08A38A64, Word);
HOT167(0x08A398E8u, func_08A398E8, Word);
HOT167(0x08A3A304u, func_08A3A304, Word);
HOT167(0x08A3CB68u, func_08A3CB68, Word);
HOT167(0x08A3D704u, func_08A3D704, Word);
HOT167(0x08A3E9D4u, func_08A3E9D4, Word);
HOT167(0x08A3EA8Cu, func_08A3EA8C, Word);
HOT167(0x08A3EB44u, func_08A3EB44, Word);
HOT167(0x08A3EC04u, func_08A3EC04, Word);
HOT167(0x08A40B14u, func_08A40B14, Word);
HOT167(0x08A40B4Cu, func_08A40B4C, Word);
HOT167(0x08A43CC8u, func_08A43CC8, Word);
HOT167(0x08A44410u, func_08A44410, Word);
HOT167(0x08A51CC0u, func_08A51CC0, Word);
HOT167(0x08A52190u, func_08A52190, Word);
HOT167(0x08A52654u, func_08A52654, Word);
HOT167(0x08A530ACu, func_08A530AC, Word);
HOT167(0x08A55178u, func_08A55178, Word);
HOT167(0x08A558B0u, func_08A558B0, Word);
HOT167(0x08A561CCu, func_08A561CC, Word);
HOT167(0x08A58904u, func_08A58904, Word);
HOT167(0x08A59198u, func_08A59198, Word);
HOT167(0x08A59668u, func_08A59668, Word);
HOT167(0x08A59B2Cu, func_08A59B2C, Word);
HOT167(0x08A59FF4u, func_08A59FF4, Word);
HOT167(0x08A5A4BCu, func_08A5A4BC, Word);
HOT167(0x08A5CFACu, func_08A5CFAC, Word);
HOT167(0x08A5D744u, func_08A5D744, Word);
HOT167(0x08A5F3ACu, func_08A5F3AC, Word);
HOT167(0x08A60BE0u, func_08A60BE0, Word);
HOT167(0x08A61608u, func_08A61608, Word);
HOT167(0x08A68D0Cu, func_08A68D0C, Word);
HOT167(0x08A69584u, func_08A69584, Word);
HOT167(0x08A6ACD8u, func_08A6ACD8, Word);
HOT167(0x08A6BF6Cu, func_08A6BF6C, Word);
HOT167(0x08A701F0u, func_08A701F0, Word);
HOT167(0x08A70C7Cu, func_08A70C7C, Word);
HOT167(0x08A719E4u, func_08A719E4, Word);
HOT167(0x08A72CECu, func_08A72CEC, Word);
HOT167(0x08A76B74u, func_08A76B74, Word);
HOT167(0x08A7ADC4u, func_08A7ADC4, Word);
HOT167(0x08A7BCB4u, func_08A7BCB4, Word);
HOT167(0x08A80400u, func_08A80400, Word);
HOT167(0x08A80F08u, func_08A80F08, Word);
HOT167(0x08A82A94u, func_08A82A94, Word);
HOT167(0x08A844FCu, func_08A844FC, Word);
HOT167(0x08A84CC4u, func_08A84CC4, Word);
HOT167(0x08A85480u, func_08A85480, Word);
HOT167(0x08A86DB8u, func_08A86DB8, Word);
HOT167(0x08A876BCu, func_08A876BC, Word);
HOT167(0x08A88C34u, func_08A88C34, Word);
HOT167(0x08A89900u, func_08A89900, Word);
HOT167(0x08A8A1A4u, func_08A8A1A4, Word);
HOT167(0x08A8A82Cu, func_08A8A82C, Word);
HOT167(0x08A8BFBCu, func_08A8BFBC, Word);
HOT167(0x08A90394u, func_08A90394, Word);
HOT167(0x08A921D4u, func_08A921D4, Word);
HOT167(0x08A93684u, func_08A93684, Word);
HOT167(0x08A9448Cu, func_08A9448C, Word);
HOT167(0x08A95A60u, func_08A95A60, Word);
HOT167(0x08A97370u, func_08A97370, Word);
HOT167(0x08A98368u, func_08A98368, Word);
HOT167(0x08A9B798u, func_08A9B798, Word);
HOT167(0x08AABB0Cu, func_08AABB0C, Word);
HOT167(0x08AABFD4u, func_08AABFD4, Word);
HOT167(0x08AAC49Cu, func_08AAC49C, Word);
HOT167(0x08AAF4E8u, func_08AAF4E8, Word);
HOT167(0x08AAFBACu, func_08AAFBAC, Word);
HOT167(0x08AB1330u, func_08AB1330, Word);
HOT167(0x08AB2ADCu, func_08AB2ADC, Word);
HOT167(0x08AB3D80u, func_08AB3D80, Word);
HOT167(0x08AB4A7Cu, func_08AB4A7C, Word);
HOT167(0x08AB548Cu, func_08AB548C, Word);
HOT167(0x08AB5E88u, func_08AB5E88, Word);
HOT167(0x08A38BD4u, func_08A38BD4, Word);
HOT167(0x08AC3280u, func_08AC3280, Word);
HOT167(0x08ACA300u, func_08ACA300, Word);
HOT167(0x08ACA3C8u, func_08ACA3C8, Word);
HOT167(0x08ACA3D4u, func_08ACA3D4, Word);
HOT167(0x08B3E274u, func_08B3E274, Word);
HOT167(0x08AF4E9Cu, func_08AF4E9C, Word);
HOT167(0x08B093C8u, func_08B093C8, Word);
HOT167(0x08B1BC8Cu, func_08B1BC8C, Word);
HOT167(0x08B1E2A8u, func_08B1E2A8, Word);
HOT167(0x08B61528u, func_08B61528, Word);
HOT167(0x08B487A0u, func_08B487A0, Word);
HOT167(0x08B6151Cu, func_08B6151C, Word);
HOT167(0x08B6202Cu, func_08B6202C, Word);
HOT167(0x088E77B4u, func_088E77B4, Word);
HOT167(0x08C734B0u, func_08C734B0, Word);
HOT167(0x088EF918u, func_088EF918, Word);
HOT167(0x088FDA54u, func_088FDA54, Word);
HOT167(0x08910C18u, func_08910C18, Float);
HOT167(0x088AB3A4u, func_088AB3A4, Float);
HOT167(0x088AB3B0u, func_088AB3B0, Float);
HOT167(0x088AB3F0u, func_088AB3F0, Float);
HOT167(0x088AB408u, func_088AB408, Float);
HOT167(0x088AB420u, func_088AB420, Float);
HOT167(0x088CB4D8u, func_088CB4D8, Float);
HOT167(0x088CB4F0u, func_088CB4F0, Float);
HOT167(0x08949AACu, func_08949AAC, Float);
HOT167(0x08949AB8u, func_08949AB8, Float);
HOT167(0x08B540F8u, func_08B540F8, Float);
HOT167(0x08910C30u, func_08910C30, Float);
HOT167(0x08910C48u, func_08910C48, Float);
HOT167(0x08910C60u, func_08910C60, Float);
HOT167(0x089316D0u, func_089316D0, Word);
HOT167(0x0889FFB4u, func_0889FFB4, Word);
HOT167(0x0889FFC0u, func_0889FFC0, Word);
HOT167(0x08931970u, func_08931970, DoubleWord);
HOT167(0x08A5D920u, func_08A5D920, DoubleWord);
HOT167(0x08A5D944u, func_08A5D944, DoubleWord);
HOT167(0x08A82C70u, func_08A82C70, DoubleWord);
HOT167(0x08A82C94u, func_08A82C94, DoubleWord);
HOT167(0x08A8AB78u, func_08A8AB78, DoubleWord);
HOT167(0x08B11E78u, func_08B11E78, DoubleWord);
HOT167(0x08B47DCCu, func_08B47DCC, DoubleWord);
HOT167(0x08BA4C44u, func_08BA4C44, DoubleWord);
HOT167(0x08932564u, func_08932564, DoubleWord);
HOT167(0x08A5D8E8u, func_08A5D8E8, DoubleWord);
HOT167(0x08A82C38u, func_08A82C38, DoubleWord);
HOT167(0x08A8A9D0u, func_08A8A9D0, DoubleWord);
HOT167(0x08C3CC40u, func_08C3CC40, DoubleWord);
HOT167(0x08950770u, func_08950770, Word);
HOT167(0x08A974D0u, func_08A974D0, Word);
HOT167(0x08AB14A0u, func_08AB14A0, Word);
HOT167(0x08AD62ECu, func_08AD62EC, Word);
HOT167(0x0895DC6Cu, func_0895DC6C, Word);
HOT167(0x08AF7F58u, func_08AF7F58, Word);
HOT167(0x08AF7F94u, func_08AF7F94, Word);
HOT167(0x08AF7FACu, func_08AF7FAC, Word);
HOT167(0x08B1A8C8u, func_08B1A8C8, Word);
HOT167(0x08B10380u, func_08B10380, Word);
HOT167(0x0899D044u, func_0899D044, Word);
HOT167(0x0899D3CCu, func_0899D3CC, Word);
HOT167(0x0896615Cu, func_0896615C, Word);
HOT167(0x08C54BF8u, func_08C54BF8, Word);
HOT167(0x08B87F7Cu, func_08B87F7C, Word);
HOT167(0x08BF0B50u, func_08BF0B50, Word);
HOT167(0x08C02330u, func_08C02330, Word);
HOT167(0x08C095D8u, func_08C095D8, Word);
HOT167(0x08C13D98u, func_08C13D98, Word);
HOT167(0x08A76DC8u, func_08A76DC8, DoubleWord);
HOT167(0x08B0D088u, func_08B0D088, DoubleWord);
HOT167(0x08B0D094u, func_08B0D094, DoubleWord);
HOT167(0x08B0D0A0u, func_08B0D0A0, DoubleWord);
HOT167(0x08B0D0ACu, func_08B0D0AC, DoubleWord);
HOT167(0x08B10548u, func_08B10548, DoubleWord);
HOT167(0x08B10554u, func_08B10554, DoubleWord);
HOT167(0x08BA4CE4u, func_08BA4CE4, DoubleWord);
HOT167(0x08C52374u, func_08C52374, DoubleWord);
HOT167(0x08C52380u, func_08C52380, DoubleWord);
HOT167(0x08A76DECu, func_08A76DEC, DoubleWord);
HOT167(0x08A76E00u, func_08A76E00, DoubleWord);
HOT167(0x08AC2230u, func_08AC2230, Word);
HOT167(0x08C54C04u, func_08C54C04, Word);
HOT167(0x08C02350u, func_08C02350, Word);
HOT167(0x08C095F8u, func_08C095F8, Word);
HOT167(0x08AC26BCu, func_08AC26BC, Word);
HOT167(0x08AB86F4u, func_08AB86F4, Word);
HOT167(0x08AB8700u, func_08AB8700, Word);
HOT167(0x08AB870Cu, func_08AB870C, Word);
HOT167(0x08B08ACCu, func_08B08ACC, Word);
HOT167(0x08AE4BA4u, func_08AE4BA4, Word);
HOT167(0x08AF7FECu, func_08AF7FEC, Word);
HOT167(0x08B1F4DCu, func_08B1F4DC, Word);
HOT167(0x08B1F4E8u, func_08B1F4E8, Word);
HOT167(0x08B47B48u, func_08B47B48, Word);
HOT167(0x08B47BB4u, func_08B47BB4, Word);
