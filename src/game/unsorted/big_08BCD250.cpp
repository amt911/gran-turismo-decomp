// 0x08BCD250 (a0 = this): a deleting destructor of a stream-like object (vtable word +0 reset to 0x08CC4310), written from
// tools.disasm. The object at +4 (a light-mutex guarded base) is locked through 0x08B34888, unlocked through 0x08B34B24 and
// its lock count released through 0x08B34B2C; the list at +0x540 is emptied by 0x08BBC0A0, the reference-counted pieces
// (+0x53C, +0x38, +0x2C, +0x1C, +0x14, +0xC; each an `ll/sc` strong count at +4 and weak count at +8 with virtual slots
// +8 / +0xC) and the owned block at +0x52C are released, the vtable words are set back, and the object at +4 is torn down
// (or its count decremented) before the memory is returned through the tail call 0x08B64654.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BCD250 {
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
// A guest call whose results stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The argument registers set like the original sets them before the jal; the ones it leaves alone keep the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A virtual call: v1 = the object's vtable, v0 = the slot's function, then jalr v0 (a callee that never writes v0 hands the
// function's address on, so both registers are set like the original sets them).
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A strong/weak reference release as the originals issue it with ll/sc: the strong count at +4 goes down by one, and only when
// it reached zero does the object tear down through its virtual slots +8 and +0xC (the second one guarded by the weak count
// at +8). Single-threaded here, so the atomic pair is a load, a subtract and a store.
void release_refcounted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 strong = word(rt, object + 4u);
    put(rt, object + 4u, strong - 1u);
    if (strong != 1u) return;
    call_virtual(rt, ctx, object, 8u, {object});
    const u32 weak = word(rt, object + 8u);
    put(rt, object + 8u, weak - 1u);
    if (weak == 1u) call_virtual(rt, ctx, object, 0xCu, {object});
}

} // namespace
} // namespace big_08BCD250
} // namespace gt::game

