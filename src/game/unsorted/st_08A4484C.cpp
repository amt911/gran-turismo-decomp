// Structured rewrites of functions from 08A4484C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4484C {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data`, freeing it with the last one; the shared empty string
// is left alone. `scratch` is a stack byte the free routine takes.
static void release_string_091(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Stores the object held at `holder` into the table entry `entry`, then destroys the temporary holder.
static void move_into_entry_091(Runtime &rt, AllegrexContext &ctx, u32 entry, u32 holder) {
    if (entry != holder) call(rt, ctx, guest::holder_reset, {entry, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// table[key] = a new integer object with the value read from `source`; `holder` is the stack slot for the temporary.
static void put_integer_091(Runtime &rt, AllegrexContext &ctx, u32 table, u32 key, u32 source, u32 holder) {
    const u32 entry = call(rt, ctx, 0x08A6BBE8u, {table, key});
    call(rt, ctx, guest::new_integer_object, {holder, word(rt, source)});
    move_into_entry_091(rt, ctx, entry, holder);
}

// A virtual call that also tells what the callee left in a1, which the next call of the comparison receives.
static GuestResult call_method_091(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second_argument) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    give_pair(ctx, target, table);
    return call_full(rt, ctx, target, {object, second_argument});
}

// Makes a bool object in `output`: whether the two records differ (`when_different`) or are equal. They are equal when
// virtual +0xD8 gives the same size for both and the bytes at virtual +0xDC match.
static void compare_records_091(Runtime &rt, AllegrexContext &ctx, bool when_different) {
    const u32 record = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 other_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const GuestResult size = call_method_091(rt, ctx, record, 0xD8u, output);
    u32 leftover = size.a1;
    u32 other = word(rt, other_slot);
    if (other == 0u) leftover = call_full(rt, ctx, guest::null_object_check, {0x08CADDF4u, leftover}).a1;
    const GuestResult other_size = call_method_091(rt, ctx, other, 0xD8u, leftover);
    leftover = other_size.a1;

    u32 holder = frame.at(0u);
    if (size.v0 != other_size.v0) {
        call(rt, ctx, guest::new_bool_object, {holder, when_different ? 1u : 0u});
    } else {
        const GuestResult bytes = call_method_091(rt, ctx, record, 0xDCu, 0u);
        leftover = bytes.a1;
        other = word(rt, other_slot);
        if (other == 0u) leftover = call_full(rt, ctx, guest::null_object_check, {0x08CADDF4u, leftover}).a1;
        const GuestResult other_bytes = call_method_091(rt, ctx, other, 0xDCu, 0u);
        const GuestResult length = call_method_091(rt, ctx, record, 0xD8u, other_bytes.a1);
        const u32 order = call(rt, ctx, guest::memcmp, {bytes.v0, other_bytes.v0, length.v0});
        holder = frame.at(4u);
        const bool answer = when_different ? order != 0u : order == 0u;
        call(rt, ctx, guest::new_bool_object, {holder, answer ? 1u : 0u});
    }
    leftover = word(rt, holder);
    if (output != holder) leftover = call_full(rt, ctx, guest::holder_reset, {output, leftover}).a1;
    call(rt, ctx, guest::holder_destroy, {holder, leftover});
}

} // namespace

// Refreshes the object's cached copy (+0x14, key at +0x18) from the owner in *owner_slot (virtual +0xD8 gives the key),
// then copies the owner's data (virtual +0xDC) into it.
void func_08A4484C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner_slot = argument(ctx, 1);
    u32 key = 0u, data = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 owner = word(rt, owner_slot);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CADDF4u});
        key = call_virtual(rt, ctx, owner, 0xD8u, {owner});
        if (key != word(rt, object + 0x18u)) {
            if (u8_at(rt, object + 0x1Cu) != 0u && word(rt, object + 0x14u) != 0u) {
                call(rt, ctx, guest::free, {word(rt, object + 0x14u)});
            }
            put(rt, object + 0x14u, 0u);
            if (key != 0u) {
                put(rt, object + 0x14u, call(rt, ctx, 0x08B2B5E0u, {key}));
                put8(rt, object + 0x1Cu, 1u);
            }
            put(rt, object + 0x18u, key);
        }
        owner = word(rt, owner_slot);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CADDF4u});
        data = call_virtual(rt, ctx, owner, 0xDCu, {owner, 0u});
    }
    if (data != 0u && key != 0u) tail_call(ctx, guest::memcpy, {word(rt, object + 0x14u), data, key});
}

// (record, result holder, -, slot of the other record): makes a bool object, true when the two records are equal.
void func_08A44E1C(Runtime &rt, AllegrexContext &ctx) {
    compare_records_091(rt, ctx, false);
}

// (record, result holder, -, slot of the other record): makes a bool object, true when the two records differ.
void func_08A44F5C(Runtime &rt, AllegrexContext &ctx) {
    compare_records_091(rt, ctx, true);
}

// Builds a list with one object per string that 0x08B36284 lists (0x08B36278 gives their number) and stores it in the
// holder `output`.
void func_08A4A960(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 scratch = frame.at(0u), parser_scratch = frame.at(1u), text = frame.at(4u);
    const u32 item = frame.at(8u), list = frame.at(0xCu);
    const u32 count = call(rt, ctx, 0x08B36278u);
    const u32 names = call(rt, ctx, 0x08B36284u);
    call(rt, ctx, 0x08A98C1Cu, {list, count});
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 elements = word(rt, word(rt, list) + 0x14u);
            const u32 name = word(rt, names + index * 4u);
            const u32 destination = elements + index * 4u;
            call(rt, ctx, 0x08B85EB8u, {text, name, parser_scratch});
            call(rt, ctx, 0x08A6D2D4u, {item, text});
            ++index;
            if (destination != item) call(rt, ctx, guest::holder_reset, {destination, word(rt, item)});
            call(rt, ctx, guest::holder_destroy, {item});
            release_string_091(rt, ctx, word(rt, text), scratch);
        } while (count != index);
    }
    give(ctx, output);
    if (output != list) call(rt, ctx, guest::holder_reset, {output, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

// (output holder, argument count, arguments): parses the first argument's string into a 0x3C-byte record and stores a
// table of six of its values (five from the record and a zero).
void func_08A4ABE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0xD0u);
    if (count <= 0) return;
    const u32 source = word(rt, arguments);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    const u32 text = frame.at(0x20u), parsed = frame.at(0x70u), record = frame.at(0x28u);
    call_virtual(rt, ctx, source, 0xCu, {text, source});
    call(rt, ctx, 0x08B0EC60u, {parsed, word(rt, text)});
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, record + offset, word(rt, parsed + offset));
    const u32 table = frame.at(0x24u);
    call(rt, ctx, 0x08A6BA44u, {table});
    put_integer_091(rt, ctx, table, 0x08CAEFD8u, record, frame.at(0x1Cu));
    put_integer_091(rt, ctx, table, 0x08CAEFE0u, record + 4u, frame.at(0x18u));
    put_integer_091(rt, ctx, table, 0x08CAEFE8u, record + 8u, frame.at(0x14u));
    put_integer_091(rt, ctx, table, 0x08CAEFF4u, record + 0x18u, frame.at(0x10u));

    const u32 long_entry = call(rt, ctx, 0x08A6BBE8u, {table, 0x08CAF004u});
    const u32 long_holder = frame.at(0xCu);
    call(rt, ctx, guest::new_long_object,
         {long_holder, 0u, word(rt, record + 0x10u), word(rt, record + 0x14u)});
    move_into_entry_091(rt, ctx, long_entry, long_holder);

    const u32 zero_entry = call(rt, ctx, 0x08A6BBE8u, {table, 0x08CAF00Cu});
    const u32 zero_holder = frame.at(8u);
    call(rt, ctx, guest::new_integer_object, {zero_holder, 0u});
    move_into_entry_091(rt, ctx, zero_entry, zero_holder);

    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08A76ABCu, {holder, table});
    if (output != holder) call(rt, ctx, guest::holder_reset, {output, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, guest::holder_destroy, {table});
    const u32 data = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_091(rt, ctx, data, frame.at(0u));
}

// (output holder, argument count, arguments): reads the descriptor of the path given by the first argument and stores a
// table of its fields (four integers, a string and a zero).
void func_08A4AFB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x110u);
    if (count <= 0) return;
    const u32 source = word(rt, arguments);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    const u32 path = frame.at(0x1Cu), descriptor = frame.at(0x70u), copy = frame.at(0x30u), filled = frame.at(0xB0u);
    call_virtual(rt, ctx, source, 0xCu, {path, source});
    const u32 characters = word(rt, path);
    call(rt, ctx, 0x08B0CE58u, {descriptor});
    call(rt, ctx, 0x08B10204u, {filled, characters, 1u});
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, copy + offset, word(rt, filled + offset));
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, descriptor + offset, word(rt, copy + offset));
    const u32 name = frame.at(0x20u);
    call(rt, ctx, 0x08A76AACu, {name, 0x08CF6ED8u, word(rt, copy + 0x34u)});
    if (word(rt, descriptor) == 0u) {
        const u32 temporary = frame.at(0x28u);
        call(rt, ctx, 0x08A44D9Cu, {temporary, word(rt, descriptor + 0x20u), word(rt, descriptor + 0x10u), 1u});
        call(rt, ctx, guest::holder_reset, {name, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
    }
    const u32 table = frame.at(0x24u);
    call(rt, ctx, 0x08A6BA44u, {table});
    put_integer_091(rt, ctx, table, 0x08CAEFD8u, descriptor, frame.at(0x18u));
    put_integer_091(rt, ctx, table, 0x08CAEFE0u, descriptor + 4u, frame.at(0x14u));
    put_integer_091(rt, ctx, table, 0x08CAEFE8u, descriptor + 8u, frame.at(0x10u));
    put_integer_091(rt, ctx, table, 0x08CAEFF4u, descriptor + 0x18u, frame.at(0xCu));

    const u32 name_entry = call(rt, ctx, 0x08A6BBE8u, {table, 0x08CAF014u});
    if (name_entry != name) call(rt, ctx, guest::holder_reset, {name_entry, word(rt, name)});

    const u32 zero_entry = call(rt, ctx, 0x08A6BBE8u, {table, 0x08CAF00Cu});
    const u32 zero_holder = frame.at(8u);
    call(rt, ctx, guest::new_integer_object, {zero_holder, 0u});
    move_into_entry_091(rt, ctx, zero_entry, zero_holder);

    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08A76ABCu, {holder, table});
    if (output != holder) call(rt, ctx, guest::holder_reset, {output, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, guest::holder_destroy, {table});
    call(rt, ctx, guest::holder_destroy, {name});
    const u32 data = word(rt, path);
    give(ctx, 0x08D74FD0u);
    release_string_091(rt, ctx, data, frame.at(0u));
}

} // namespace st_08A4484C
} // namespace gt::game

GT_DECOMP(0x08A4484Cu, gt::game::st_08A4484C::func_08A4484C, gt::ReturnKind::Word);
GT_DECOMP(0x08A44E1Cu, gt::game::st_08A4484C::func_08A44E1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A44F5Cu, gt::game::st_08A4484C::func_08A44F5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4A960u, gt::game::st_08A4484C::func_08A4A960, gt::ReturnKind::Word);
GT_DECOMP(0x08A4ABE4u, gt::game::st_08A4484C::func_08A4ABE4, gt::ReturnKind::Word);
GT_DECOMP(0x08A4AFB4u, gt::game::st_08A4484C::func_08A4AFB4, gt::ReturnKind::Void);
