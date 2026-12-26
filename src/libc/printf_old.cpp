// The printf family of the C library statically linked into GT. It is not newlib's: formatting goes
// through C++ "sink" objects (vtable at +0; the formatter at 0x08B36358 calls the sink's write for
// every run of output). Two sinks matter here:
//   string sink   +0x20 write pointer                    (sprintf: unbounded)
//   bounded sink  +0x20 write pointer, +0x24 room left   (snprintf: -1 when the output didn't fit)
// The variadic front ends spill their register arguments to the stack and pass that as the va_list.
//
// Name evidence: snprintf from its call sites ("%s/%s/rtext.rt2" into a 0x80 buffer, the catalogue
// texts "%d kg"); the others are its siblings by shape (the unbounded twin, their v- cores, the
// sinks those build on the stack).

#include "decomp_registry.hpp"
#include "guest_call.hpp"

namespace gt::libc {
namespace {

constexpr std::uint32_t kVsprintf = 0x08B373ECu;
constexpr std::uint32_t kVsnprintf = 0x08B375C8u;
// Spills the register arguments from a{first} on (up to t3) where the original puts them and
// returns the va_list pointing at the first one.
std::uint32_t spill_varargs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame,
                            unsigned first) {
    const std::uint32_t va = frame.at(0x40u - (12u - first) * 4u);
    for (unsigned reg = first; reg <= 11u; ++reg) rt.memory().store32(va + (reg - first) * 4u, ctx.gpr[reg]);
    rt.memory().store32(frame.at(0u), va);
    return va;
}

} // namespace

// sprintf(buffer, fmt, ...).
void sprintf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t va = spill_varargs(rt, ctx, frame, 6u);
    ctx.gpr[2] = call_guest(rt, ctx, kVsprintf, {ctx.gpr[4], ctx.gpr[5], va});
}

// snprintf(buffer, size, fmt, ...).
void snprintf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t va = spill_varargs(rt, ctx, frame, 7u);
    ctx.gpr[2] = call_guest(rt, ctx, kVsnprintf, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], va});
}

} // namespace gt::libc

GT_DECOMP(0x08B37640u, gt::libc::sprintf, gt::ReturnKind::Word);
GT_DECOMP(0x08B3767Cu, gt::libc::snprintf, gt::ReturnKind::Word);
// Written but not registered: 0x08B372D4 / 0x08B3744C (the other copy of each constructor) have no
// recompiled entry; other_sink_init (0x08B37710) and func_08B376B4 are never called on the routes.
