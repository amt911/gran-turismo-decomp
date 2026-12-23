// Structured rewrites of functions from 0884AC2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884AC2C {

using namespace gt::game::structured;

namespace {

// Stores `number` in *output as a new integer object, through the temporary holder at `holder`.
static void assign_integer_016(Runtime &rt, AllegrexContext &ctx, u32 output, u32 holder, u32 number) {
    call(rt, ctx, guest::new_integer_object, {holder, number});
    if (output != holder) call(rt, ctx, guest::holder_reset, {output, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Allocates a 0x28-byte object, constructs it from a2, a3, t0, t1 and hands it to 0x08A76AB4 with a0.
static void build_object_016(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 first = argument(ctx, 2), second = argument(ctx, 3);
    const u32 third = argument(ctx, 4), fourth = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x28u, 4u});
    call(rt, ctx, 0x0884C664u, {block, 4u, first, second, third, fourth});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {slot, frame.at(0u)});
}

// Looks up the object behind the temporary holder at `holder`, converts it and releases the holder.
static u32 resolve_016(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x088547C4u, {holder, argument(ctx, 1)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 converted = call(rt, ctx, 0x08854678u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    return converted;
}

// Copies `size` bytes in groups of four words, each group read whole before it is written.
static void copy_quads_016(Runtime &rt, u32 to, u32 from, u32 size) {
    for (u32 offset = 0u; offset != size; offset += 0x10u) {
        const u32 first = word(rt, from + offset);
        const u32 second = word(rt, from + offset + 4u);
        const u32 third = word(rt, from + offset + 8u);
        const u32 fourth = word(rt, from + offset + 12u);
        put(rt, to + offset, first);
        put(rt, to + offset + 4u, second);
        put(rt, to + offset + 8u, third);
        put(rt, to + offset + 12u, fourth);
    }
}

// Copies a 0x38-byte record.
static void copy_record_016(Runtime &rt, u32 to, u32 from) {
    copy_quads_016(rt, to, from, 0x30u);
    const u32 high = word(rt, from + 0x34u);
    const u32 low = word(rt, from + 0x30u);
    put(rt, to + 0x34u, high);
    put(rt, to + 0x30u, low);
}

// Registers `block` in the global list named at `list_address`, gives the handle to *output and counts the registration.
static void register_block_016(Runtime &rt, AllegrexContext &ctx, u32 output, u32 handle, u32 list_address, u32 block) {
    call(rt, ctx, 0x08A52AB8u, {handle, word(rt, list_address), block, 0xFFFFFFFFu, 0x0884F734u, 0u});
    if (output != handle) call(rt, ctx, guest::holder_reset, {output, word(rt, handle)});
    call(rt, ctx, guest::holder_destroy, {handle});
    const u32 count = word(rt, 0x08CE2CECu) + 1u;
    put(rt, 0x08CE2CECu, count);
    give(ctx, count);
}

// Drops one reference of the string whose characters are at `characters`; the shared empty string is left alone.
static void release_string_016(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 header = characters - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Attribute rolling_player_grid: with a2 > 0 sets it from the value object in *a3, else stores it in *a0 as an integer.
void func_0884AC2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(mode > 0 ? 8u : 4u);
    call(rt, ctx, 0x08847008u, {holder, argument(ctx, 1)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CBBCu});
    const u32 converted = call(rt, ctx, 0x08846E50u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    if (mode > 0) {
        const u32 subject = word(rt, source);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CB80u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        call(rt, ctx, guest::set_rolling_player_grid, {converted, value});
    } else {
        const u32 number = call(rt, ctx, guest::rolling_player_grid, {converted});
        assign_integer_016(rt, ctx, output, frame.at(0u), number);
    }
}

// Attribute packet_timeout_interval, third of its three halfwords: with a2 > 0 sets it from the value object in *a3,
// else stores it in *a0 as an integer.
void func_0884AF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08847008u, {holder, argument(ctx, 1)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CBBCu});
    const u32 converted = call(rt, ctx, 0x08846E50u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, guest::packet_timeouts, {converted, frame.at(8u), frame.at(0xAu), frame.at(0xCu)});
    if (mode > 0) {
        const u32 subject = word(rt, source);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CB80u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject}) & 0xFFFFu;
        const u32 first = u16_at(rt, frame.at(8u));
        const u32 second = u16_at(rt, frame.at(0xAu));
        put16(rt, frame.at(0xCu), value);
        call(rt, ctx, guest::set_packet_timeouts, {converted, first, second, value});
    } else {
        assign_integer_016(rt, ctx, output, frame.at(0u), u16_at(rt, frame.at(0xCu)));
    }
}

// Builds a 0x28-byte object from a2, a3, t0, t1 and passes it to 0x08A76AB4 with the slot a0.
void func_0884CC98(Runtime &rt, AllegrexContext &ctx) {
    build_object_016(rt, ctx);
}

// Builds a 0x28-byte object from a2, a3, t0, t1 and passes it to 0x08A76AB4 with the slot a0.
void func_0884CD28(Runtime &rt, AllegrexContext &ctx) {
    build_object_016(rt, ctx);
}

// Field +0x88 of a looked-up record: with a2 > 0 sets it from the value object in *a3, else stores it in *a0 as an integer.
void func_0884DEA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x0884D660u, {holder, argument(ctx, 1)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D198u});
    const u32 converted = call(rt, ctx, 0x0884D3D8u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    if (mode > 0) {
        const u32 record = call(rt, ctx, 0x08896FB0u, {converted});
        const u32 subject = word(rt, source);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D158u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put(rt, record + 0x88u, value);
    } else {
        const u32 record = call(rt, ctx, 0x08896FB0u, {converted});
        assign_integer_016(rt, ctx, output, frame.at(0u), word(rt, record + 0x88u));
    }
}

// The 8 bytes at +0x80 of a looked-up record: with a2 > 0 copies them from the string the value object in *a3 gives,
// else builds a value from them and stores it in *a0.
void func_0884EFAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x0884D660u, {holder, argument(ctx, 1)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D198u});
    const u32 converted = call(rt, ctx, 0x0884D3D8u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    if (mode > 0) {
        const u32 subject = word(rt, source);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D158u});
        const u32 text = frame.at(0x10u);
        call_virtual(rt, ctx, subject, 0xCu, {text, subject});
        const u32 record = call(rt, ctx, 0x08896FB0u, {converted});
        call(rt, ctx, 0x08B7C830u, {record + 0x80u, word(rt, text), 8u});
        release_string_016(rt, ctx, word(rt, text), frame.at(1u));
    } else {
        const u32 record = call(rt, ctx, 0x08896FB0u, {converted});
        const u32 text = frame.at(4u);
        const u32 value = frame.at(8u);
        call(rt, ctx, 0x08B85EB8u, {text, record + 0x80u, frame.at(2u)});
        call(rt, ctx, 0x08A6D2D4u, {value, text});
        if (output != value) call(rt, ctx, guest::holder_reset, {output, word(rt, value)});
        call(rt, ctx, guest::holder_destroy, {value});
        release_string_016(rt, ctx, word(rt, text), frame.at(0u));
    }
}

// Registers a copy of the first 0x38 bytes of the looked-up data and gives its handle to *a0; returns the new count.
void func_0884FE7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 converted = resolve_016(rt, ctx, frame.at(4u));
    const u32 data = call(rt, ctx, 0x088A5D0Cu, {converted});
    const u32 block = call(rt, ctx, 0x08B2B5E0u, {0x38u});
    copy_record_016(rt, block, data);
    register_block_016(rt, ctx, output, frame.at(0u), 0x08CE2D08u, block);
}

// Registers a copy of the 0x38 bytes at +0x258 of the looked-up data and gives its handle to *a0; returns the new count.
void func_08850264(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 converted = resolve_016(rt, ctx, frame.at(4u));
    const u32 data = call(rt, ctx, 0x088A5D0Cu, {converted});
    const u32 block = call(rt, ctx, 0x08B2B5E0u, {0x38u});
    copy_record_016(rt, block, data + 0x258u);
    register_block_016(rt, ctx, output, frame.at(0u), 0x08CE2CF8u, block);
}

// Registers a copy of the 0x70 bytes at +0x290 of the looked-up data and gives its handle to *a0; returns the new count.
void func_08850370(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 converted = resolve_016(rt, ctx, frame.at(4u));
    const u32 data = call(rt, ctx, 0x088A5D0Cu, {converted});
    const u32 block = call(rt, ctx, 0x08B2B5E0u, {0x70u});
    copy_quads_016(rt, block, data + 0x290u, 0x70u);
    register_block_016(rt, ctx, output, frame.at(0u), 0x08CE2CF4u, block);
}

// If the byte at +0x300 of the looked-up data is set, registers a copy of the six words there and gives its handle to *a0.
// Returns the new count, or 0 when nothing is registered.
void func_0885046C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 converted = resolve_016(rt, ctx, frame.at(4u));
    const u32 data = call(rt, ctx, 0x088A5D0Cu, {converted});
    if (u8_at(rt, data + 0x300u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 block = call(rt, ctx, 0x08B2B5E0u, {0x18u});
    const u32 source = data + 0x300u;
    // All six words are read before the first store.
    const u32 word_0 = word(rt, source);
    const u32 word_8 = word(rt, source + 8u);
    const u32 word_c = word(rt, source + 0xCu);
    const u32 word_14 = word(rt, source + 0x14u);
    const u32 word_4 = word(rt, source + 4u);
    const u32 word_10 = word(rt, source + 0x10u);
    put(rt, block, word_0);
    put(rt, block + 0xCu, word_c);
    put(rt, block + 4u, word_4);
    put(rt, block + 8u, word_8);
    put(rt, block + 0x10u, word_10);
    put(rt, block + 0x14u, word_14);
    register_block_016(rt, ctx, output, frame.at(0u), 0x08CE2CF0u, block);
}

// With a2 > 0 passes the number of the value object in *a3 to 0x088A5D30, else stores what 0x088A5D24 answers in *a0.
void func_08850574(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode > 0) {
        const u32 converted = resolve_016(rt, ctx, frame.at(8u));
        const u32 subject = word(rt, source);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        call(rt, ctx, 0x088A5D30u, {converted, value});
    } else {
        const u32 converted = resolve_016(rt, ctx, frame.at(4u));
        const u32 number = call(rt, ctx, 0x088A5D24u, {converted});
        assign_integer_016(rt, ctx, output, frame.at(0u), number);
    }
}

// With a2 > 0 combines two numbers of the value object in *a3 (virtual +0xDC and +0xD8) with the looked-up data through
// 0x088A7628 and stores the result in *a0 as an integer; otherwise does nothing.
void func_08850750(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode <= 0) return;
    const u32 converted = resolve_016(rt, ctx, frame.at(4u));
    const u32 subject = word(rt, source);
    if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
    const u32 field_dc = call_virtual(rt, ctx, subject, 0xDCu, {subject, 0u});
    const u32 again = word(rt, source);
    if (again == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
    const u32 field_d8 = call_virtual(rt, ctx, again, 0xD8u, {again});
    const u32 number = call(rt, ctx, 0x088A7628u, {converted, field_dc, field_d8});
    assign_integer_016(rt, ctx, output, frame.at(0u), number);
}

} // namespace st_0884AC2C
} // namespace gt::game

GT_DECOMP(0x0884AC2Cu, gt::game::st_0884AC2C::func_0884AC2C, gt::ReturnKind::Word);
GT_DECOMP(0x0884AF5Cu, gt::game::st_0884AC2C::func_0884AF5C, gt::ReturnKind::Word);
GT_DECOMP(0x0884CC98u, gt::game::st_0884AC2C::func_0884CC98, gt::ReturnKind::Word);
GT_DECOMP(0x0884CD28u, gt::game::st_0884AC2C::func_0884CD28, gt::ReturnKind::Word);
GT_DECOMP(0x0884DEA0u, gt::game::st_0884AC2C::func_0884DEA0, gt::ReturnKind::Word);
GT_DECOMP(0x0884EFACu, gt::game::st_0884AC2C::func_0884EFAC, gt::ReturnKind::Word);
GT_DECOMP(0x0884FE7Cu, gt::game::st_0884AC2C::func_0884FE7C, gt::ReturnKind::Word);
GT_DECOMP(0x08850264u, gt::game::st_0884AC2C::func_08850264, gt::ReturnKind::Word);
GT_DECOMP(0x08850370u, gt::game::st_0884AC2C::func_08850370, gt::ReturnKind::Word);
GT_DECOMP(0x0885046Cu, gt::game::st_0884AC2C::func_0885046C, gt::ReturnKind::Word);
GT_DECOMP(0x08850574u, gt::game::st_0884AC2C::func_08850574, gt::ReturnKind::Word);
GT_DECOMP(0x08850750u, gt::game::st_0884AC2C::func_08850750, gt::ReturnKind::Word);
