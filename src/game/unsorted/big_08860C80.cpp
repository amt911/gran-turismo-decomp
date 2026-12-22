// Big function 0x08860C80 (a0 = the engine object, a1 = slot index, a2 = optional source, a3 = mode, -1 for the
// default one): rebuilds the slot's record (0x50 bytes at engine + 0x4120 + index * 0x50) from a freshly built request
// and registers it with the engine's two managers.
//
// A request object (0x08A79AC) and two 0x30-byte parts (0x08897B8C) live on the stack; 0x08866510 fills the request from
// the record's resource pair (+0x44, +0x48), a given source is merged in (0x088A6C18). Two bytes of the request (+0x38,
// +0x39) become the record's name bytes (+4, +5) together with a selector word (+0x24): taken from the request when the
// record's flag byte (+0x18) is set, else from the table entry (0x188 bytes each, table at engine+0x3F50) the record's
// halfword +0x1E picks (then 0x0885DD1C registers that entry and clears its +0x15). The default mode rebuilds the request
// (0x088661B8), records whether the slot is usable in byte +0x1B and, with the second manager (+0x5AC)'s
// answer, may set +0x1C; other modes clear +0x1B. The request is then given its state and flag, looked up in the first
// manager (+0x5B0) and, when found, handed to the second manager (0x088D7B04): a refusal drops the lookup (0x088A23EC),
// a success stores the request's pair at +0x30/+0x34, marks +0x1A, informs the third list (0x0888A9B8, when
// 0x088DA0BC allows it) and finishes with 0x0885FAA4. v0 is 0 or the second manager's answer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08860C80 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kRequestInit = 0x088A79ACu;
constexpr u32 kRequestExit = 0x088A7548u;
constexpr u32 kPartInit = 0x08897B8Cu;
constexpr u32 kPartExit = 0x088978B4u;
constexpr u32 kFill = 0x08866510u;
constexpr u32 kMerge = 0x088A6C18u;
constexpr u32 kRegister = 0x0885DD1Cu;
constexpr u32 kRebuild = 0x088661B8u;
constexpr u32 kUsable = 0x0885F77Cu;
constexpr u32 kRequestOk = 0x088A5928u;
constexpr u32 kSetState = 0x088A5974u;
constexpr u32 kSetFlag = 0x088A5990u;
constexpr u32 kLookup = 0x088A26E0u;
constexpr u32 kDrop = 0x088A23ECu;
constexpr u32 kHand = 0x088D7B04u;
constexpr u32 kRefused = 0x088DC858u;
constexpr u32 kPair = 0x088A5EE0u;
constexpr u32 kAllows = 0x088DA0BCu;
constexpr u32 kInform = 0x0888A9B8u;
constexpr u32 kFinish = 0x0885FAA4u;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u32 sign8(u32 value) { return static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int8_t>(value & 0xFFu))); }

void func_08860C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 engine = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 mode = ctx.gpr[7];
    GuestFrame frame(ctx, 0xE0u);
    const u32 record = engine + index * 0x50u + 0x4120u;
    const u32 request = frame.at(0u);
    const u32 pair = frame.at(0x18u);
    const u32 parts = frame.at(0x50u);

    call_set(rt, ctx, kRequestInit, {request, 0u});
    for (u32 part = parts; part != parts + 0x60u; part += 0x30u) call_set(rt, ctx, kPartInit, {part});

    put(rt, request + 8u, 0u);
    put(rt, request + 0xCu, 0u);
    rt.memory().store8(request + 0x10u, 0u);
    rt.memory().store8(request + 0x11u, 0u);
    call_set(rt, ctx, kFill, {word(rt, record + 0x44u), word(rt, record + 0x48u), pair, request, parts});
    if (source != 0u) call_set(rt, ctx, kMerge, {request, source});

    if (rt.memory().load8(record + 0x18u) != 0u) {
        put(rt, record + 0x24u, sign8(rt.memory().load8(request + 0x23u)));
        for (u32 k = 0u; k < 2u; ++k) rt.memory().store8(record + 4u + k, rt.memory().load8(request + 0x38u + k));
    } else {
        const std::int32_t entry_index = static_cast<std::int16_t>(rt.memory().load32(record + 0x1Cu) >> 16);
        rt.memory().store8(request + 0x23u, word(rt, record + 0x24u) & 0xFFu);
        const u32 entry = word(rt, word(rt, engine + 0x3F50u)) + static_cast<u32>(entry_index) * 0x188u;
        for (u32 k = 0u; k < 2u; ++k) {
            const u32 value = rt.memory().load8(entry + 0x44u + k * 4u);
            rt.memory().store8(pair + 0x20u + k, value);
            rt.memory().store8(record + 4u + k, value);
        }
        call_set(rt, ctx, kRegister, {entry, request});
        rt.memory().store8(entry + 0x15u, 0u);
    }
    rt.memory().store8(request + 0x20u, 1u);
    put(rt, request + 0x1Cu, 0u);

    if (mode == 0xFFFFFFFFu) {
        call_set(rt, ctx, kRebuild, {word(rt, record + 0x44u), word(rt, record + 0x48u), pair, request,
                                     sign8(rt.memory().load8(request + 0x22u)), parts});
        const u32 usable = call_set(rt, ctx, kUsable, {engine, index});
        rt.memory().store8(record + 0x1Bu, usable);
        const u32 ok = call_set(rt, ctx, kRequestOk, {request});
        u32 gate = 0u;
        if (ok != 0u) {
            const u32 flags = word(rt, word(rt, engine + 0x5ACu) + 0x638u);
            gate = (static_cast<std::int8_t>((flags << 7) & 0xFFu) >= 0) ? 1u : 0u;
        }
        rt.memory().store8(record + 0x1Bu, usable & gate);  // s0 = usable (delay slot of the kRequestOk call)
    } else {
        rt.memory().store8(record + 0x1Bu, 0u);
    }

    const u32 usable_byte = rt.memory().load8(record + 0x1Bu);
    put(rt, request + 8u, word(rt, record + 0x28u));  // sits in the delay slot of the call below
    call_set(rt, ctx, kSetState, {request, usable_byte == 0u ? 0u : 2u});
    call_set(rt, ctx, kSetFlag, {request, rt.memory().load8(record + 0x18u)});

    u32 result = 0u;
    put(rt, request + 0xCu, request);  // delay slot of the lookup call
    const u32 found = call_set(rt, ctx, kLookup, {word(rt, engine + 0x5B0u), index, request + 8u});
    if (found != 0u) {
        const u32 manager = word(rt, engine + 0x5ACu);
        const u32 request_ok = call_set(rt, ctx, kRequestOk, {request});  // a3 keeps this value from here on
        const u32 handed = call_set(rt, ctx, kHand, {manager, index, found, request_ok});
        if (handed == 0u) {
            call_set(rt, ctx, kDrop, {word(rt, engine + 0x5B0u), index});
        } else {
            if (call_set(rt, ctx, kRequestOk, {request}) != 0u) {
                const u32 refused = call_set(rt, ctx, kRefused, {word(rt, engine + 0x5ACu), index});
                if (refused == 0u && mode == 0xFFFFFFFFu) rt.memory().store8(record + 0x1Cu, 1u);
            }
            const u32 first = call_set(rt, ctx, kPair, {request});
            put(rt, record + 0x30u, first);
            put(rt, record + 0x34u, ctx.gpr[3]);
            rt.memory().store8(record + 0x1Au, 1u);
            if (call_set(rt, ctx, kAllows, {word(rt, engine + 0x5ACu)}) != 0u) {
                const u32 table = word(rt, engine + 0x3E78u) * 0x1C38u + engine + 0x608u;
                ctx.gpr[7] = request_ok;
                ctx.gpr[8] = word(rt, record + 0x30u);
                ctx.gpr[9] = word(rt, record + 0x34u);
                ctx.gpr[10] = 0u;
                call_set(rt, ctx, kInform, {table, index, record + 6u, request_ok, word(rt, record + 0x30u),
                                            word(rt, record + 0x34u), 0u});
            }
            call_set(rt, ctx, kFinish, {engine, index, mode});
            result = handed;
        }
    }

    for (u32 part = parts + 0x60u - 0x30u;; part -= 0x30u) {
        call_set(rt, ctx, kPartExit, {part});
        if (part == parts) break;
    }
    call_set(rt, ctx, kRequestExit, {request});
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_08860C80
} // namespace gt::game

#define BIG08860C80(address, name, kind) GT_DECOMP(address, gt::game::big_08860C80::name, gt::ReturnKind::kind)
BIG08860C80(0x08860C80u, func_08860C80, Word);
