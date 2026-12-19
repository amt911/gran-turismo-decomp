// Big function 0x088D63E8 (written by hand from the asm).
//
// a0 = a holder {pointer, handle} to fill, a1 = a pointer to a pointer to a 0x116-byte record. It allocates 0x118
// bytes (operator new 0x08B62344), runs 0x088EF524 on the field at +0x82, stores the new record in word 0 of the
// holder, and stores in word 1 the address of a function-local static (0x08D75FE0, guarded by the byte at
// 0x08D75FD8; its first use writes the vtable 0x08CC36F8 into it, between __cxa_guard_acquire 0x08B6441C and
// __cxa_guard_release 0x08B64494). Then the source record is copied into the new one by the compiler's inline
// struct copy: 0x60 bytes of words, 0x20 bytes at +0x60 as words when both addresses are word aligned and as
// halfwords otherwise, the halfword at +0x80, 0x90 bytes at +0x82 (words when aligned, else halfwords) and the last
// four bytes at +0x112 (a word when aligned, else two halfwords).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088D63E8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kOperatorNew = 0x08B62344u;
constexpr u32 kInitField = 0x088EF524u;
constexpr u32 kGuardAcquire = 0x08B6441Cu;
constexpr u32 kGuardRelease = 0x08B64494u;
constexpr u32 kGuard = 0x08D75FD8u;
constexpr u32 kStatic = 0x08D75FE0u;
constexpr u32 kStaticVtable = 0x08CC36F8u;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void copy_words(Runtime &rt, u32 source, u32 destination, u32 bytes) {
    for (u32 at = 0u; at != bytes; at += 4u) put(rt, destination + at, word(rt, source + at));
}

void copy_halves(Runtime &rt, u32 source, u32 destination, u32 bytes) {
    for (u32 at = 0u; at != bytes; at += 2u)
        rt.memory().store16(destination + at, rt.memory().load16(source + at));
}

void copy_record(Runtime &rt, u32 holder, u32 source_slot) {
    copy_words(rt, word(rt, source_slot), word(rt, holder), 0x60u);

    u32 source = word(rt, source_slot) + 0x60u;
    u32 destination = word(rt, holder) + 0x60u;
    if (((source | destination) & 3u) == 0u) copy_words(rt, source, destination, 0x20u);
    else copy_halves(rt, source, destination, 0x20u);
    rt.memory().store16(destination + 0x20u, rt.memory().load16(source + 0x20u));

    source = word(rt, source_slot) + 0x82u;
    destination = word(rt, holder) + 0x82u;
    if (((source | destination) & 3u) == 0u) {
        copy_words(rt, source, destination, 0x90u);
        put(rt, destination + 0x90u, word(rt, source + 0x90u));
    } else {
        copy_halves(rt, source, destination, 0x90u);
        // The last four bytes: the halfword at +2 is read and written before the one at +0.
        rt.memory().store16(destination + 0x92u, rt.memory().load16(source + 0x92u));
        rt.memory().store16(destination + 0x90u, rt.memory().load16(source + 0x90u));
    }
}

} // namespace

void func_088D63E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 source_slot = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);

    const u32 record = call_set(rt, ctx, kOperatorNew, {0x118u}).v0;
    (void)call_set(rt, ctx, kInitField, {record + 0x82u});
    put(rt, holder, record);
    // The function-local static: constructed on first use.
    if (static_cast<std::int8_t>(rt.memory().load8(kGuard)) == 0) {
        if (call_set(rt, ctx, kGuardAcquire, {kGuard}).v0 != 0u) {
            put(rt, kStatic, kStaticVtable);
            (void)call_set(rt, ctx, kGuardRelease, {kGuard});
        }
    }
    put(rt, holder + 4u, kStatic);
    copy_record(rt, holder, source_slot);
}

} // namespace big_088D63E8
} // namespace gt::game

GT_DECOMP(0x088D63E8u, gt::game::big_088D63E8::func_088D63E8, gt::ReturnKind::Void);
