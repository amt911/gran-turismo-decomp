// 0x08838380 (a0 = a Ref slot, a1 = an object, a2 = a query): fills a new Adhoc holder object, stored into the Ref a0, with
// one entry per element of a table. The object's vtable slot +0x14 (called as slot(object, query)) answers an object whose
// field +4 holds a vector of 0x10-byte elements: { u16 selector, vector of 0x1C-byte items at +4..+8 }. Each item is
// { word value, vector of 2-byte entries at +4..+8, vector of 2-byte entries at +0x10..+0x14 }.
// Per element a new holder (0x08A813F4) is made in a local Ref (sp+0x34); per item two more (sp+0x38, sp+0x3C). The holders'
// vtable slot 0xA0 (holder, key, out) is called with strings built from constants (0x08C9BB38 and 0x08C9BB40: std::string
// 0x08B85EB8 wrapped by 0x08A6D2D4 and released through 0x08B60804 / 0x08B8542C unless it is the shared empty rep 0x08D74FD0),
// from the bytes of the entries (0x08A85B1C: the high byte as the key, the low byte as the answer) and from the item's value
// (0x088374A8), then the element's selector goes to the holder in *a0. Returns a0 (v0 of the epilogue).
// A holder that is null reports the error 0x08A5BB7C and is dereferenced anyway, as the original does. Every call goes
// through call_keep (the stub 0x08A5BB7C is a `jr ra`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08838380 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kNewHolder = 0x08A813F4u;       // (Ref slot): stores a new holder object
constexpr u32 kRefRelease = 0x08A5B9ECu;
constexpr u32 kNullError = 0x08A5BB7Cu;
constexpr u32 kByteToString = 0x08A85B1Cu;    // (out Ref, value)
constexpr u32 kStringFromCString = 0x08B85EB8u;
constexpr u32 kWrapString = 0x08A6D2D4u;      // (out Ref, std::string *)
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kValueName = 0x088374A8u;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kHolderNullText = 0x08C9BB48u;
constexpr u32 kFirstConstant = 0x08C9BB38u;
constexpr u32 kSecondConstant = 0x08C9BB40u;
constexpr u32 kHolderSetSlot = 0xA0u;

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }

u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `if (!holder) error(); slot = holder->vtable[0xA0]`: the slot is read before the conversions.
u32 holder_slot(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    if (holder == 0u) call_keep(rt, ctx, kNullError, {kHolderNullText});
    const u32 table = word(rt, holder);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table + kHolderSetSlot);
    return ctx.gpr[2];
}

// The release of a temporary std::string whose characters pointer sits at `text`: skipped for the shared empty rep.
void release_text(Runtime &rt, AllegrexContext &ctx, u32 text, u32 flag) {
    const u32 characters = word(rt, text);
    const u32 rep = characters - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(call_keep(rt, ctx, kExchangeAndAdd, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call_keep(rt, ctx, kStringRepDestroy, {rep, flag});
}

// slot(holder, key Ref wrapping `constant`, out): a constant text key.
void set_constant(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot, u32 constant, u32 text, u32 key, u32 allocator,
                  u32 out) {
    call_keep(rt, ctx, kStringFromCString, {text, constant, allocator});
    call_keep(rt, ctx, kWrapString, {key, text});
    call_keep(rt, ctx, slot, {holder, key, out});
    call_keep(rt, ctx, kRefRelease, {key});
    release_text(rt, ctx, text, allocator - 3u);
}

// The 2-byte entries of the vector at `range` (begin at +0, end at +4, re-read each time): the high byte becomes the key string
// and the low byte the answer string handed to slot 0xA0 of the holder in `holder_ref` (read again for every entry).
void convert_entries(Runtime &rt, AllegrexContext &ctx, u32 range, u32 holder_ref, u32 high_ref, u32 low_ref) {
    u32 entry = word(rt, range);
    if (entry == word(rt, range + 4u)) return;
    do {
        const u32 holder = word(rt, holder_ref);
        const u32 high = byte_u(rt, entry + 1u);
        const u32 low = byte_u(rt, entry);
        entry += 2u;
        const u32 slot = holder_slot(rt, ctx, holder);
        call_keep(rt, ctx, kByteToString, {high_ref, high});
        call_keep(rt, ctx, kByteToString, {low_ref, low});
        call_keep(rt, ctx, slot, {holder, high_ref, low_ref});
        call_keep(rt, ctx, kRefRelease, {low_ref});
        call_keep(rt, ctx, kRefRelease, {high_ref});
    } while (entry != word(rt, range + 4u));
}

void func_08838380(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_ref = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 query = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    const u32 element_holder = frame.at(0x34u);
    const u32 first_holder = frame.at(0x38u);
    const u32 second_holder = frame.at(0x3Cu);

    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x14u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    const u32 answer = call_keep(rt, ctx, method, {object, query});
    const u32 elements = word(rt, answer + 4u);
    call_keep(rt, ctx, kNewHolder, {result_ref});
    u32 element = word(rt, elements);
    if (element == word(rt, elements + 4u)) {
        ctx.gpr[2] = result_ref;
        return;
    }
    for (;;) {
        const u32 selector = half_u(rt, element);
        call_keep(rt, ctx, kNewHolder, {element_holder});
        u32 item = word(rt, element + 4u);
        if (item != word(rt, element + 8u)) {
            for (;;) {
                const u32 value = word(rt, item);
                call_keep(rt, ctx, kNewHolder, {first_holder});
                call_keep(rt, ctx, kNewHolder, {second_holder});
                u32 holder = word(rt, first_holder);
                u32 slot = holder_slot(rt, ctx, holder);
                set_constant(rt, ctx, holder, slot, kFirstConstant, frame.at(0x2Cu), frame.at(0x30u), frame.at(5u), second_holder);
                convert_entries(rt, ctx, item + 4u, second_holder, frame.at(0x28u), frame.at(0x24u));
                call_keep(rt, ctx, kRefRelease, {second_holder});
                call_keep(rt, ctx, kNewHolder, {second_holder});
                holder = word(rt, first_holder);
                slot = holder_slot(rt, ctx, holder);
                set_constant(rt, ctx, holder, slot, kSecondConstant, frame.at(0x1Cu), frame.at(0x20u), frame.at(4u), second_holder);
                convert_entries(rt, ctx, item + 0x10u, second_holder, frame.at(0x18u), frame.at(0x14u));
                call_keep(rt, ctx, kRefRelease, {second_holder});
                const u32 name = call_keep(rt, ctx, kValueName, {value});
                holder = word(rt, element_holder);
                slot = holder_slot(rt, ctx, holder);
                call_keep(rt, ctx, kStringFromCString, {frame.at(0x0Cu), name, frame.at(3u)});
                call_keep(rt, ctx, kWrapString, {frame.at(0x10u), frame.at(0x0Cu)});
                call_keep(rt, ctx, slot, {holder, frame.at(0x10u), first_holder});
                call_keep(rt, ctx, kRefRelease, {frame.at(0x10u)});
                release_text(rt, ctx, frame.at(0x0Cu), 0u);
                call_keep(rt, ctx, kRefRelease, {first_holder});
                item += 0x1Cu;
                if (item == word(rt, element + 8u)) break;
            }
        }
        const u32 outer = word(rt, result_ref);
        const u32 outer_slot = holder_slot(rt, ctx, outer);
        call_keep(rt, ctx, kByteToString, {frame.at(0x08u), selector});
        call_keep(rt, ctx, outer_slot, {outer, frame.at(0x08u), element_holder});
        call_keep(rt, ctx, kRefRelease, {frame.at(0x08u)});
        call_keep(rt, ctx, kRefRelease, {element_holder});
        element += 0x10u;
        if (element == word(rt, elements + 4u)) break;
    }
    ctx.gpr[2] = result_ref;
}

} // namespace
} // namespace big_08838380
} // namespace gt::game

GT_DECOMP(0x08838380u, gt::game::big_08838380::func_08838380, gt::ReturnKind::Word);
