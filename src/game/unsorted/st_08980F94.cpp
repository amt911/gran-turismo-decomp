// Structured rewrites of functions from 08980F94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08980F94 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` and frees it when none is left. The shared empty string is left alone.
static void release_string_058(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_string = 0x08D74FD0u;
    const u32 representation = text - 0xCu;
    if (representation == empty_string) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {representation, scratch});
    }
}

// Script accessor of the float at `offset` of a record. Mode 0 wraps the field in a new float object for `result`; mode 1 writes it from
// the number object held at `source_holder`.
static void float_attribute_058(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 result = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 source_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 record_holder = frame.at(4u);
        call(rt, ctx, 0x0897E844u, {record_holder});
        const u32 record = word(rt, record_holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const float value = float_at(rt, record + offset);
        const u32 boxed = frame.at(8u);
        call(rt, ctx, guest::new_float_object, {boxed}, {value});
        if (result != boxed) call(rt, ctx, guest::holder_reset, {result, word(rt, boxed)});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {record_holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 record_holder = frame.at(0u);
    call(rt, ctx, 0x0897E844u, {record_holder});
    const u32 record = word(rt, record_holder);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
    const u32 source = word(rt, source_holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3390u});
    const u32 method = word(rt, word(rt, source) + 0x54u);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {source});
    put_float(rt, record + offset, value);
    call(rt, ctx, guest::holder_destroy, {record_holder});
}

// Has `stream` deserialize one word through its virtual +8 and stores it at `offset` of `object`.
static void read_word_field_058(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(4u);
    const u32 descriptor = frame.at(8u);
    const u32 table = word(rt, stream);
    put(rt, frame.at(0xCu), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), value);
    put(rt, descriptor, 0x08CCD978u);
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, descriptor, table});
    const u32 text = word(rt, frame.at(0xCu));
    put(rt, descriptor, 0x08CCD990u);
    release_string_058(rt, ctx, text, frame.at(0u));
    const u32 loaded = word(rt, value);
    put(rt, object + offset, loaded);
    give(ctx, loaded);
}

} // namespace

// Script accessor of a record's optional integer (flag byte +0x128, value +0x12C). Mode (a2) 0 returns it to the holder a0 (-1 when unset);
// mode 1 sets it from the object held at a3, a negative number clearing it.
void func_08980F94(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 source_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 record_holder = frame.at(8u);
    if (mode == 0u) {
        call(rt, ctx, 0x0897E844u, {record_holder});
        u32 record = word(rt, record_holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const u32 flag = u8_at(rt, record + 0x128u);
        give(ctx, flag);
        record = word(rt, record_holder);
        u32 boxed;
        u32 number;
        if (flag != 0u) {
            if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
            number = word(rt, record + 0x12Cu);
            boxed = frame.at(4u);
        } else {
            number = 0xFFFFFFFFu;
            boxed = frame.at(0u);
        }
        call(rt, ctx, guest::new_integer_object, {boxed, number});
        if (result != boxed) call(rt, ctx, guest::holder_reset, {result, word(rt, boxed)});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {record_holder});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 1u);
    call(rt, ctx, 0x0897E844u, {record_holder});
    const u32 source = word(rt, source_holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3390u});
    const u32 number = call_virtual(rt, ctx, source, 0x3Cu, {source});
    if (signed_of(number) < 0) {
        const u32 record = word(rt, record_holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        put8(rt, record + 0x128u, 0u);
    } else {
        u32 record = word(rt, record_holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        put8(rt, record + 0x128u, mode);
        record = word(rt, record_holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        put(rt, record + 0x12Cu, number);
    }
    call(rt, ctx, guest::holder_destroy, {record_holder});
}

// Script accessor of the float at +0x1AC of a record: a2 = 0 reads it into the holder a0, a2 = 1 sets it from the object held at a3.
void func_08981438(Runtime &rt, AllegrexContext &ctx) {
    float_attribute_058(rt, ctx, 0x1ACu);
}

// Script accessor of the float at +0x1B0 of a record: a2 = 0 reads it into the holder a0, a2 = 1 sets it from the object held at a3.
void func_0898152C(Runtime &rt, AllegrexContext &ctx) {
    float_attribute_058(rt, ctx, 0x1B0u);
}

// Script accessor of the float at +0x138 of a record: a2 = 0 reads it into the holder a0, a2 = 1 sets it from the object held at a3.
void func_08981810(Runtime &rt, AllegrexContext &ctx) {
    float_attribute_058(rt, ctx, 0x138u);
}

// Script accessor of the float at +0x160 of a record: a2 = 0 reads it into the holder a0, a2 = 1 sets it from the object held at a3.
void func_08981B28(Runtime &rt, AllegrexContext &ctx) {
    float_attribute_058(rt, ctx, 0x160u);
}

// Script accessor computed from a record's +0xF0: a2 = 0 returns 0x089833AC of it as a float object in the holder a0; a2 = 1 only calls
// virtual +0x54 of the object held at a3.
void func_08981E40(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 source_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 record_holder = frame.at(4u);
        call(rt, ctx, 0x0897E844u, {record_holder});
        const u32 record = word(rt, record_holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const float value = call_float(rt, ctx, 0x089833ACu, {record + 0xF0u});
        const u32 boxed = frame.at(8u);
        call(rt, ctx, guest::new_float_object, {boxed}, {value});
        if (result != boxed) call(rt, ctx, guest::holder_reset, {result, word(rt, boxed)});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {record_holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 record_holder = frame.at(0u);
    call(rt, ctx, 0x0897E844u, {record_holder});
    const u32 record = word(rt, record_holder);
    give(ctx, record);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
    const u32 source = word(rt, source_holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3390u});
    call_virtual(rt, ctx, source, 0x54u, {source});
    call(rt, ctx, guest::holder_destroy, {record_holder});
}

// Has the stream a1 deserialize one byte through its virtual +8, stores it at a0 + 0x34 and + 0x35 and sets the byte at +0xC4.
void func_08984AFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(1u);
    const u32 descriptor = frame.at(4u);
    const u32 table = word(rt, stream);
    put(rt, frame.at(8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), value);
    put(rt, descriptor, 0x08CCD9C0u);
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, descriptor, table});
    const u32 text = word(rt, frame.at(8u));
    put(rt, descriptor, 0x08CCD990u);
    release_string_058(rt, ctx, text, frame.at(0u));
    const u32 loaded = u8_at(rt, value);
    put8(rt, object + 0xC4u, 1u);
    put8(rt, object + 0x35u, loaded);
    put8(rt, object + 0x34u, loaded);
    give(ctx, 1u);
}

// Has the stream a1 deserialize one word and stores it at a0 + 0xC8.
void func_089857C4(Runtime &rt, AllegrexContext &ctx) {
    read_word_field_058(rt, ctx, 0xC8u);
}

// Has the stream a1 deserialize one word and stores it at a0 + 0xE0.
void func_08985C60(Runtime &rt, AllegrexContext &ctx) {
    read_word_field_058(rt, ctx, 0xE0u);
}

// Compares the string held at a1 with the object's string (built from a0 + 0x30); when equal calls the object's virtual +8 with a2 and
// returns 1, else 0.
void func_089860D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 wanted_holder = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B88F44u, {frame.at(4u), object + 0x30u});
    const u32 wanted = word(rt, wanted_holder);
    const u32 current = word(rt, frame.at(4u));
    const u32 wanted_length = word(rt, wanted - 0xCu);
    put(rt, frame.at(8u), wanted_length);
    const u32 current_length = word(rt, current - 0xCu);
    const u32 shorter_at = current_length < wanted_length ? frame.at(0xCu) : frame.at(8u);
    put(rt, frame.at(0xCu), current_length);
    s32 difference = signed_of(wanted_length - current_length);
    const s32 order = signed_of(call(rt, ctx, guest::memcmp, {wanted, current, word(rt, shorter_at), wanted_length, shorter_at}));
    if (order != 0) difference = order;
    give(ctx, 0x08D74FD0u);
    release_string_058(rt, ctx, current, frame.at(0u));
    if (difference != 0) {
        give(ctx, 0u);
        return;
    }
    call_virtual(rt, ctx, object, 8u, {object, extra});
    give(ctx, 1u);
}

// When the string at a0 + 4 equals the one at 0x08CA3960, reads from the parser a1: two tokens, and for kind 0x101 the number's float goes
// to the address held at a0 + 0xC.
void func_08988BB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 parser = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08B88F44u, {frame.at(8u), object + 4u});
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA3960u, frame.at(3u)});
    u32 name = word(rt, frame.at(8u));
    const u32 keyword = word(rt, frame.at(4u));
    const u32 name_length = word(rt, name - 0xCu);
    put(rt, frame.at(0xCu), name_length);
    const u32 keyword_length = word(rt, keyword - 0xCu);
    put(rt, frame.at(0x10u), keyword_length);
    const u32 shorter_at = keyword_length < name_length ? frame.at(0x10u) : frame.at(0xCu);
    s32 difference = signed_of(name_length - keyword_length);
    const s32 order = signed_of(call(rt, ctx, guest::memcmp, {name, keyword, word(rt, shorter_at), name_length, shorter_at}));
    if (order != 0) difference = order;
    release_string_058(rt, ctx, keyword, frame.at(2u));
    name = word(rt, frame.at(8u));
    release_string_058(rt, ctx, name, frame.at(1u));
    if (difference != 0) return;
    const u32 token = frame.at(0x14u);
    put(rt, token, 0x08D74FD0u + 0xCu);
    give(ctx, 0x08D74FD0u + 0xCu);
    call(rt, ctx, 0x08987A74u, {parser, token});
    const u32 kind = call(rt, ctx, 0x08987A74u, {parser, token});
    if (kind == 0x101u) {
        const u32 text = word(rt, token);
        const u32 destination = word(rt, object + 0xCu);
        const u64 parsed = call_wide(rt, ctx, 0x08B77BF4u, {text});
        const float number = call_float(rt, ctx, 0x08B71EC8u,
                                        {static_cast<u32>(parsed), static_cast<u32>(parsed >> 32)});
        put_float(rt, destination, number);
    }
    call(rt, ctx, 0x0898682Cu, {parser, 1u});
    release_string_058(rt, ctx, word(rt, token), frame.at(0u));
}

} // namespace st_08980F94
} // namespace gt::game

GT_DECOMP(0x08980F94u, gt::game::st_08980F94::func_08980F94, gt::ReturnKind::Word);
GT_DECOMP(0x08981438u, gt::game::st_08980F94::func_08981438, gt::ReturnKind::Word);
GT_DECOMP(0x0898152Cu, gt::game::st_08980F94::func_0898152C, gt::ReturnKind::Word);
GT_DECOMP(0x08981810u, gt::game::st_08980F94::func_08981810, gt::ReturnKind::Word);
GT_DECOMP(0x08981B28u, gt::game::st_08980F94::func_08981B28, gt::ReturnKind::Word);
GT_DECOMP(0x08981E40u, gt::game::st_08980F94::func_08981E40, gt::ReturnKind::Word);
GT_DECOMP(0x08984AFCu, gt::game::st_08980F94::func_08984AFC, gt::ReturnKind::Word);
GT_DECOMP(0x089857C4u, gt::game::st_08980F94::func_089857C4, gt::ReturnKind::Word);
GT_DECOMP(0x08985C60u, gt::game::st_08980F94::func_08985C60, gt::ReturnKind::Word);
GT_DECOMP(0x089860D4u, gt::game::st_08980F94::func_089860D4, gt::ReturnKind::Word);
GT_DECOMP(0x08988BB8u, gt::game::st_08980F94::func_08988BB8, gt::ReturnKind::Word);
