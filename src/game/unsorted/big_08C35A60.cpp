// 0x08C35A60 (a0 = first element, a1 = end): the insertion-sort pass of std::sort over 12-byte elements
// { word key (+0), smart pointer to an object (+4, use count at object + 4), byte (+8) }, ordered by the rank at
// object + 0x14 and, on equal ranks, by strcmp(key, first->key) (0x08B35FD8). Each element from first + 0xC on is copied
// into the frame (key at sp+0xC, smart pointer at sp+0x10 through 0x08AAE214, byte at sp+0x14). When its rank is below the
// first element's (or equal with a smaller key text) the elements before it move up by one (smart pointers through
// 0x08A5BAD8) and the copy becomes the first element; otherwise a second temporary {key, copy, byte} is built at sp and
// 0x08C35920(element, temporary, first->+4's object) inserts it from its own position. A null smart pointer reports
// through 0x08A5BB7C and goes on, as the original does. v0 is the last callee's (0x08A5B9EC releases the copy).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C35A60 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kAssign = 0x08A5BAD8u;     // smart pointer assignment: (slot, new object)
constexpr u32 kCopyPointer = 0x08AAE214u; // smart pointer copy-construct: (slot, source slot)
constexpr u32 kRelease = 0x08A5B9ECu;    // smart pointer release: (slot)
constexpr u32 kNullReport = 0x08A5BB7Cu; // reports a null smart pointer: (text)
constexpr u32 kNullText = 0x08CB39CCu;
constexpr u32 kStrcmp = 0x08B35FD8u;
constexpr u32 kInsertFrom = 0x08C35920u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The smart pointer at `slot` dereferenced, reporting a null one first (the original keeps going).
u32 object_of(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, kNullReport, {kNullText});
    return object;
}

void func_08C35A60(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const u32 temporary = frame.at(0x0u);
    const u32 temporary_slot = frame.at(0x4u);
    const u32 key_slot = frame.at(0xCu);
    const u32 copy = frame.at(0x10u);
    const u32 copy_byte = frame.at(0x14u);
    if (first == end) return;
    u32 element = first + 0xCu;
    ctx.gpr[2] = first + 4u;
    if (element == end) return;
    for (;;) {
        const u32 key = word(rt, element);
        put(rt, key_slot, key);
        call(rt, ctx, kCopyPointer, {copy, element + 4u});
        put8(rt, copy_byte, byte_u(rt, element + 8u));
        u32 rank = static_cast<u32>(word(rt, object_of(rt, ctx, copy) + 0x14u));
        u32 head = object_of(rt, ctx, first + 4u);
        bool to_front = static_cast<s32>(rank) < static_cast<s32>(word(rt, head + 0x14u));
        if (!to_front) {
            rank = word(rt, object_of(rt, ctx, copy) + 0x14u);
            head = object_of(rt, ctx, first + 4u);
            if (!(static_cast<s32>(word(rt, head + 0x14u)) < static_cast<s32>(rank))) {
                to_front = static_cast<s32>(call(rt, ctx, kStrcmp, {key, word(rt, first)})) < 0;
            }
        }
        if (to_front) {
            const s32 before = static_cast<s32>(static_cast<u32>(static_cast<s32>(element - first) >> 2) * 0xAAAAAAABu);
            u32 destination = element;
            u32 source = element - 12u;
            for (s32 done = 0; done < before; ++done) {
                put(rt, destination, word(rt, source));
                call(rt, ctx, kAssign, {destination + 4u, word(rt, source + 4u)});
                put8(rt, destination + 8u, byte_u(rt, source + 8u));
                source -= 12u;
                destination -= 12u;
            }
            put(rt, first, word(rt, key_slot));
            call(rt, ctx, kAssign, {first + 4u, word(rt, copy)});
            put8(rt, first + 8u, byte_u(rt, copy_byte));
        } else {
            put(rt, temporary, key);
            call(rt, ctx, kCopyPointer, {temporary_slot, copy});
            put8(rt, temporary + 8u, byte_u(rt, copy_byte));
            call(rt, ctx, kInsertFrom, {element, temporary, head});
            call(rt, ctx, kRelease, {temporary_slot});
        }
        element += 12u;
        call(rt, ctx, kRelease, {copy});
        if (element == end) return;
    }
}

} // namespace
} // namespace big_08C35A60

GT_DECOMP(0x08C35A60u, gt::game::big_08C35A60::func_08C35A60, gt::ReturnKind::Word);
} // namespace gt::game
