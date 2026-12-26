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

constexpr std::uint32_t kFormat = 0x08B36358u;            // (sink *, fmt, va_list) -> count
constexpr std::uint32_t kMemcpy = 0x08B79A88u;            // src/libc/memcpy.cpp
constexpr std::uint32_t kSinkInit = 0x08B36290u;          // sink base constructor (below)
constexpr std::uint32_t kStringSinkInit = 0x08B37314u;    // (sink *, char *buffer)
constexpr std::uint32_t kStringSinkDestroy = 0x08B37364u; // vtable reset + base destructor
constexpr std::uint32_t kBoundedSinkInit = 0x08B3749Cu;   // (sink *, char *buffer, size)
constexpr std::uint32_t kBoundedSinkDestroy = 0x08B374FCu;
constexpr std::uint32_t kVsprintf = 0x08B373ECu;
constexpr std::uint32_t kVsnprintf = 0x08B375C8u;
constexpr std::uint32_t kVprint = 0x08B3A710u;            // (fmt, va_list): the unbuffered front end's core

constexpr std::uint32_t kSinkVtable = 0x08CDA878u;
constexpr std::uint32_t kStringSinkVtable = 0x08CDA898u;
constexpr std::uint32_t kBoundedSinkVtable = 0x08CDA8B8u;
constexpr std::uint32_t kOtherSinkVtable = 0x08CDA8D8u;   // a third sink, zeroed +4..+0xC

constexpr std::uint32_t kWritePointer = 0x20u;
constexpr std::uint32_t kRoomLeft = 0x24u;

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

// other_sink_init(sink): vtable and three cleared words.
void other_sink_init(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t sink = ctx.gpr[4];
    rt.memory().store32(sink, kOtherSinkVtable);
    rt.memory().store32(sink + 0xCu, 0u);
    rt.memory().store32(sink + 0x4u, 0u);
    rt.memory().store32(sink + 0x8u, 0u);
}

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

// func_08B376B4(fmt, ...): the variadic front end of 0x08B3A710 (fmt, va_list).
void func_08B376B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t va = spill_varargs(rt, ctx, frame, 5u);
    ctx.gpr[2] = call_guest(rt, ctx, kVprint, {ctx.gpr[4], va});
}

} // namespace gt::libc

GT_DECOMP(0x08B37640u, gt::libc::sprintf, gt::ReturnKind::Word);
GT_DECOMP(0x08B3767Cu, gt::libc::snprintf, gt::ReturnKind::Word);
// Written but not registered: 0x08B372D4 / 0x08B3744C (the other copy of each constructor) have no
// recompiled entry; other_sink_init (0x08B37710) and func_08B376B4 are never called on the routes.
