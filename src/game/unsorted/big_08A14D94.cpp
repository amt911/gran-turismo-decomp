// 0x08A14D94 (a0 = an object whose +0x10D holds a name text, +0x18 a registry slot, +0x104 a thread handle): the
// start of the object's worker:
//   * the registry object 0x089C9C34 hands back is told the name (0x089C4CC4) and asked for a handle by it
//     (0x089C5D04); when it has none, a "name" text is formatted (snprintf 0x08B3767C with the text at 0x08CA9B40)
//     and added (0x089C9F24);
//   * the registry is then flushed (0x089C6370), its entry (0x089C4FD4) is asked to prepare (vtable slot 0x124), the
//     object's slot +0x18 is reset (0x08AD0018) and filled with it (0x08A1AA24);
//   * a thread is created through the thread helpers (0x08B2E314, 0x08B2E134, 0x08B2E7DC) with the entry 0x08A14D6C
//     and the object as argument; its handle is stored at +0x104 and released (0x08B2E214).
// Every std::string is the libstdc++ copy-on-write one (size at chars-0xC, count at chars-4). A null Ref sends the
// error 0x08A5BB7C. The return is the last call's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A14D94 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kStringFromCString = 0x08B85EB8u;
constexpr u32 kSnprintf = 0x08B3767Cu;
constexpr u32 kGetRegistryRef = 0x089C9C34u;
constexpr u32 kSetName = 0x089C4CC4u;
constexpr u32 kFindHandle = 0x089C5D04u;
constexpr u32 kAddHandle = 0x089C9F24u;
constexpr u32 kFlush = 0x089C6370u;
constexpr u32 kEntryOf = 0x089C4FD4u;
constexpr u32 kResetSlot = 0x08AD0018u;
constexpr u32 kFillSlot = 0x08A1AA24u;
constexpr u32 kThreadAttr = 0x08B2E314u;
constexpr u32 kThreadState = 0x08B2E134u;
constexpr u32 kThreadCreate = 0x08B2E7DCu;
constexpr u32 kThreadRelease = 0x08B2E214u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kRegistryText = 0x08CA9A60u;
constexpr u32 kEmptyText = 0x08CA9B30u;
constexpr u32 kFormatText = 0x08CA9B40u;
constexpr u32 kWorkerEntry = 0x08A14D6Cu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ~std::string: drop the rep's count and destroy it with the last reference (the shared empty rep is never counted).
void release(Runtime &rt, AllegrexContext &ctx, u32 string, u32 allocator) {
    const u32 chars = word(rt, string);
    if (chars - 0xCu == kEmptyStringRep) return;
    const s32 old = static_cast<s32>(call(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}));
    if (old <= 0) (void)call(rt, ctx, kStringRepDestroy, {chars - 0xCu, allocator});
}

u32 registry(Runtime &rt, AllegrexContext &ctx, u32 ref) {
    const u32 object = word(rt, ref);
    if (object == 0u) (void)call(rt, ctx, kNullCheck, {kRegistryText});
    return object;
}

void func_08A14D94(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xD0u);
    const u32 self = ctx.gpr[4];
    const u32 registry_ref = frame.at(0xCu);
    const u32 handle_ref = frame.at(0x10u);
    const u32 name = self + 0x10Du;
    (void)call(rt, ctx, kGetRegistryRef, {registry_ref});
    (void)call(rt, ctx, kSetName, {registry(rt, ctx, registry_ref), name});
    const u32 found_in = registry(rt, ctx, registry_ref);
    const u32 text = frame.at(8u);
    (void)call(rt, ctx, kStringFromCString, {text, kEmptyText, frame.at(3u)});
    (void)call(rt, ctx, kFindHandle, {handle_ref, found_in, text});
    release(rt, ctx, text, frame.at(1u));
    if (word(rt, handle_ref) == 0u) {
        const u32 buffer = frame.at(0x24u);
        (void)call(rt, ctx, kSnprintf, {buffer, 0x80u, kFormatText, name});
        const u32 owner = registry(rt, ctx, registry_ref);
        const u32 label = frame.at(4u);
        (void)call(rt, ctx, kStringFromCString, {label, buffer, frame.at(2u)});
        (void)call(rt, ctx, kAddHandle, {owner, handle_ref, label, 1u});
        release(rt, ctx, label, frame.at(0u));
    }
    (void)call(rt, ctx, kFlush, {registry(rt, ctx, registry_ref)});
    const u32 entry = call(rt, ctx, kEntryOf, {registry(rt, ctx, registry_ref)});
    const u32 slot_object = self + 0x18u;
    (void)call_indirect(rt, ctx, word(rt, word(rt, entry) + 0x124u), {entry});
    (void)call(rt, ctx, kResetSlot, {slot_object});
    (void)call(rt, ctx, kFillSlot, {slot_object, entry});
    put(rt, frame.at(0x18u), 0x10000u);
    put(rt, frame.at(0x20u), self);
    put(rt, frame.at(0x1Cu), kWorkerEntry);
    put(rt, frame.at(0x14u), 0u);
    const u32 attributes = call(rt, ctx, kThreadAttr, {1u, 5u});
    const u32 state = call(rt, ctx, kThreadState, {attributes});
    const u32 handle = call(rt, ctx, kThreadCreate, {frame.at(0x1Cu), frame.at(0x14u), state});
    put(rt, self + 0x104u, handle);
    (void)call(rt, ctx, kThreadRelease, {handle});
    (void)call(rt, ctx, kDestroy, {handle_ref});
    (void)call(rt, ctx, kDestroy, {registry_ref});
}

} // namespace
} // namespace big_08A14D94
} // namespace gt::game

GT_DECOMP(0x08A14D94u, gt::game::big_08A14D94::func_08A14D94, gt::ReturnKind::Word);
