// Structured rewrites of functions from 08A1F7C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1F7C0 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty string is left
// alone. `scratch` is the stack byte passed to the free call.
static void release_string_r07(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Reports a null object through the release-build check and returns the object.
static u32 checked_object_r07(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

// Builds a string from `chars`, assigns its holder to `out` and releases the temporaries. `stack` is the frame base:
// the string is at +4, the holder at +8, the scratch bytes at +0 and +construct_scratch. v0 ends as the release leaves it.
static void assign_string_r07(Runtime &rt, AllegrexContext &ctx, u32 out, u32 stack, u32 chars, u32 construct_scratch) {
    const u32 string = stack + 4u;
    const u32 holder = stack + 8u;
    call(rt, ctx, 0x08B85EB8u, {string, chars, stack + construct_scratch});
    call(rt, ctx, 0x08A6D2D4u, {holder, string});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, 0x08D74FD0u);  // the empty string, compared against
    release_string_r07(rt, ctx, word(rt, string), stack);
}

} // namespace

// (out, count, list): with count > 0, reads the second entry's virtual +0x3C (when count >= 2) and the first entry's
// virtual +0x40, formats them with 0x08ABE3A4 and assigns the text to `out` as a string.
void func_08A1F7C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 list = argument(ctx, 2);
    GuestFrame frame(ctx, 0xB0u);
    if (count <= 0) return;
    u32 middle = 0u;
    if (count >= 2) {
        const u32 second = checked_object_r07(rt, ctx, word(rt, list + 4u), 0x08CAA480u);
        const u32 second_table = word(rt, second);
        const u32 second_method = word(rt, second_table + 0x3Cu);
        give_pair(ctx, second_method, second_table);
        middle = call(rt, ctx, second_method, {second});
    }
    const u32 first = checked_object_r07(rt, ctx, word(rt, list), 0x08CAA480u);
    const u32 first_table = word(rt, first);
    const u32 first_method = word(rt, first_table + 0x40u);
    give_pair(ctx, first_method, first_table);
    const u32 low = call(rt, ctx, first_method, {first});
    const u32 high = given_high(ctx);
    call(rt, ctx, 0x08ABE3A4u, {low, high, 3u, middle, frame.at(0xCu), 0x80u});
    assign_string_r07(rt, ctx, out, frame.at(0u), frame.at(0xCu), 1u);
}

// (out, count, slot): with count > 0, formats the slot object's virtual +0x40 (instance of 0x08A82A5C, 0x08ABE53C) or
// +0x3C (other, 0x08ABE760) value and assigns the text to `out` as a string.
void func_08A1F8FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    if (count <= 0) return;
    const u32 value = word(rt, slot);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA480u});
    const u32 type = call(rt, ctx, 0x08A82A5Cu);
    const bool is_instance = call(rt, ctx, guest::isInstanceOf, {value, type}) != 0u;
    const u32 object = checked_object_r07(rt, ctx, word(rt, slot), 0x08CAA480u);
    const u32 table = word(rt, object);
    if (is_instance) {
        const u32 method = word(rt, table + 0x40u);
        give_pair(ctx, method, table);
        const u32 low = call(rt, ctx, method, {object});
        const u32 high = given_high(ctx);
        call(rt, ctx, 0x08ABE53Cu, {low, high, frame.at(0xCu), 0x80u});
    } else {
        const u32 method = word(rt, table + 0x3Cu);
        give_pair(ctx, method, table);
        const u32 number = call(rt, ctx, method, {object});
        call(rt, ctx, 0x08ABE760u, {number, frame.at(0xCu), 0x80u});
    }
    assign_string_r07(rt, ctx, out, frame.at(0u), frame.at(0xCu), 1u);
}

// (out, count, slot): with count > 0, formats the slot object's 64-bit virtual +0x40 value (instance of 0x08A82A5C) or
// its sign-extended +0x3C value with 0x08ABE8B8 and assigns the text to `out` as a string.
void func_08A1FBA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    if (count <= 0) return;
    const u32 value = word(rt, slot);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA480u});
    const u32 type = call(rt, ctx, 0x08A82A5Cu);
    const bool is_instance = call(rt, ctx, guest::isInstanceOf, {value, type}) != 0u;
    const u32 object = checked_object_r07(rt, ctx, word(rt, slot), 0x08CAA480u);
    const u32 table = word(rt, object);
    u32 low = 0u, high = 0u;
    if (is_instance) {
        const u32 method = word(rt, table + 0x40u);
        give_pair(ctx, method, table);
        low = call(rt, ctx, method, {object});
        high = given_high(ctx);
    } else {
        const u32 method = word(rt, table + 0x3Cu);
        give_pair(ctx, method, table);
        low = call(rt, ctx, method, {object});
        high = static_cast<u32>(signed_of(low) >> 31);
    }
    call(rt, ctx, 0x08ABE8B8u, {low, high, frame.at(0xCu), 0x80u});
    assign_string_r07(rt, ctx, out, frame.at(0u), frame.at(0xCu), 1u);
}

// (out, count, slot): with count > 0, formats the slot object's virtual +0x40 (instance of 0x08A82A5C) or +0x3C (other)
// value with 0x08ABE178 and assigns the text to `out` as a string.
void func_08A1FCEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    if (count <= 0) return;
    const u32 value = word(rt, slot);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA480u});
    const u32 type = call(rt, ctx, 0x08A82A5Cu);
    const bool is_instance = call(rt, ctx, guest::isInstanceOf, {value, type}) != 0u;
    const u32 object = checked_object_r07(rt, ctx, word(rt, slot), 0x08CAA480u);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + (is_instance ? 0x40u : 0x3Cu));
    give_pair(ctx, method, table);
    const u32 number = call(rt, ctx, method, {object});
    call(rt, ctx, 0x08ABE178u, {number, frame.at(0xCu), 0x80u});
    assign_string_r07(rt, ctx, out, frame.at(0u), frame.at(0xCu), 1u);
}

// (out, -, count, args): opens a block from 0x08ABC2B8 filled by 0x08ABC608. With count > 0 looks up the string of
// args[0] (virtual +0xC) with 0x08B20A54 and stores a found index in the block; else assigns the block's entry name to `out`.
void func_08A235F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 block = frame.at(0x10u);
    for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(rt, block + offset, 0u);
    const u32 handle = call(rt, ctx, 0x08ABC2B8u, {0x08CAAAC0u});
    if (handle == 0u) return;
    if (call(rt, ctx, 0x08ABC608u, {handle, block}) == 0u) return;
    const u32 index = word(rt, block);
    if (count > 0) {
        const u32 text_holder = frame.at(0xCu);
        const u32 object = checked_object_r07(rt, ctx, word(rt, args), 0x08CAAA48u);
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0xCu);
        give_pair(ctx, table, method);
        call(rt, ctx, method, {text_holder, object});
        const u32 found = call(rt, ctx, 0x08B20A54u, {0x08CF64CCu, word(rt, text_holder), 0xFFFFFFFFu});
        if (signed_of(found) >= 0) {
            put(rt, block, found);
            call(rt, ctx, 0x08ABBE30u, {handle, block});
        }
        give(ctx, 0x08D74FD0u);
        release_string_r07(rt, ctx, word(rt, text_holder), frame.at(1u));
        return;
    }
    const u32 name = call(rt, ctx, 0x08B20968u, {0x08CF64CCu, index});
    assign_string_r07(rt, ctx, out, frame.at(0u), name, 2u);
}

// (out, count, args): builds a default text, replaced by what args[0]'s virtual +0xC writes when count > 0, turns it into
// a 64-bit number (0x08B0E9B0) and assigns a new object holding it (0x08A83160) to `out`.
void func_08A4AAA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0xCu);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAEFD4u, frame.at(2u)});
    if (count > 0) {
        const u32 source = checked_object_r07(rt, ctx, word(rt, args), 0x08CAED38u);
        const u32 written = frame.at(8u);
        call_virtual(rt, ctx, source, 0xCu, {written, source});
        call(rt, ctx, 0x08B855E0u, {text, written});
        release_string_r07(rt, ctx, word(rt, written), frame.at(1u));
    }
    const u64 number = call_wide(rt, ctx, 0x08B0E9B0u, {word(rt, text)});
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08A83160u, {holder, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32)});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    release_string_r07(rt, ctx, word(rt, text), frame.at(0u));
}

} // namespace st_08A1F7C0
} // namespace gt::game

GT_DECOMP(0x08A1F7C0u, gt::game::st_08A1F7C0::func_08A1F7C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A1F8FCu, gt::game::st_08A1F7C0::func_08A1F8FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A1FBA0u, gt::game::st_08A1F7C0::func_08A1FBA0, gt::ReturnKind::Word);
GT_DECOMP(0x08A1FCECu, gt::game::st_08A1F7C0::func_08A1FCEC, gt::ReturnKind::Word);
GT_DECOMP(0x08A235F8u, gt::game::st_08A1F7C0::func_08A235F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A4AAA4u, gt::game::st_08A1F7C0::func_08A4AAA4, gt::ReturnKind::Word);
