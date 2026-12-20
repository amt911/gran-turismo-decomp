// 0x0881C89C (a0 = result holder, a1 = a table record set, a2 = "stop at the first set slot" flag):
// an Adhoc helper that builds, per record of the table, a count of the set nibbles in its 0x20 flag
// bytes and stores it in the object the holder gets from 0x08A813F4:
//   * a1+0x0 is the record count, a1+0x30 the records (0x22 bytes each: a halfword key, then 0x20 flag bytes
//     at +2 whose low nibble is the weight);
//   * a record with no weight is skipped; with the flag set the count is 1 at the first weighted byte;
//   * the key is looked up (0x08930EBC), turned into a std::string (0x08B85EB8 from the text 0x0892C8B8
//     gives), and into an Adhoc string object; the holder's object (vtable +0x98) says whether it holds
//     the key (+0x9C reads its current value, +0x3C its number, which is added), and the new count is
//     stored back (+0xA0) as a new Int object (0x08A85B1C).
// Returns a0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0881C89C {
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
constexpr u32 kNewStringObject = 0x08A6D2D4u;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kNewIntObject = 0x08A85B1Cu;
constexpr u32 kConstruct = 0x08A813F4u;
constexpr u32 kLookup = 0x08930EBCu;
constexpr u32 kKeyText = 0x0892C8B8u;
constexpr u32 kHolderText = 0x08C99200u;
constexpr u32 kValueText = 0x08C98EFCu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The object behind the holder, with the original's null check before its vtable is read.
u32 holder_object(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 text) {
    const u32 object = word(rt, holder);
    if (object == 0u) (void)call(rt, ctx, kNullCheck, {text});
    return object;
}

void func_0881C89C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 self = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    const bool first_only = (ctx.gpr[6] & 0xFFu) != 0u;
    const u32 key_slot = frame.at(0x18u);
    const u32 text_slot = frame.at(0xCu);
    const s32 count = static_cast<s32>(word(rt, table));
    (void)call(rt, ctx, kConstruct, {self});
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const u32 records = word(rt, table + 0x30u);
            const u32 record = records + 0x22u * static_cast<u32>(index);
            u32 weight = 0u;
            bool any = false;
            for (u32 byte = 0u; byte != 0x20u; ++byte) {
                const u32 nibble = rt.memory().load8(record + byte + 2u) & 0xFu;
                if (static_cast<s32>(nibble) > 0) {
                    weight += nibble;
                    any = true;
                    if (first_only) {
                        weight = 1u;
                        break;
                    }
                }
            }
            if (!any) continue;
            (void)call(rt, ctx, kLookup, {rt.memory().load16(record), 0u, frame.at(0x10u), frame.at(0x14u)});
            const u32 text = call(rt, ctx, kKeyText, {word(rt, frame.at(0x14u))});
            (void)call(rt, ctx, kStringFromCString, {text_slot, text, frame.at(1u)});
            (void)call(rt, ctx, kNewStringObject, {key_slot, text_slot});
            // ~std::string of the key text.
            const u32 chars = word(rt, text_slot);
            if (chars - 0xCu != kEmptyStringRep) {
                const s32 old = static_cast<s32>(call(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}));
                if (old <= 0) (void)call(rt, ctx, kStringRepDestroy, {chars - 0xCu, frame.at(0u)});
            }
            u32 object = holder_object(rt, ctx, self, kHolderText);
            u32 table_of = word(rt, object);
            if (call_indirect(rt, ctx, word(rt, table_of + 0x98u), {object, key_slot}) != 0u) {
                object = holder_object(rt, ctx, self, kHolderText);
                table_of = word(rt, object);
                (void)call_indirect(rt, ctx, word(rt, table_of + 0x9Cu), {frame.at(8u), object, key_slot});
                const u32 value = holder_object(rt, ctx, frame.at(8u), kValueText);
                const u32 value_number = call_indirect(rt, ctx, word(rt, word(rt, value) + 0x3Cu), {value});
                (void)call(rt, ctx, kHolderDestroy, {frame.at(8u)});
                weight += value_number;
            }
            object = holder_object(rt, ctx, self, kHolderText);
            const u32 store = word(rt, word(rt, object) + 0xA0u);
            (void)call(rt, ctx, kNewIntObject, {frame.at(4u), weight});
            (void)call_indirect(rt, ctx, store, {object, key_slot, frame.at(4u)});
            (void)call(rt, ctx, kHolderDestroy, {frame.at(4u)});
            (void)call(rt, ctx, kHolderDestroy, {key_slot});
        }
    }
    ctx.gpr[2] = self;
}

} // namespace
} // namespace big_0881C89C
} // namespace gt::game

GT_DECOMP(0x0881C89Cu, gt::game::big_0881C89C::func_0881C89C, gt::ReturnKind::Word);
