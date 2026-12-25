// Structured rewrites of functions from 08989B34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08989B34 {

using namespace gt::game::structured;

namespace {

// Drops one use of the counted string whose text pointer is at `slot`; the header sits 0xC bytes before the text.
static void release_string_059(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    const u32 text = word(rt, slot);
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);  // the header of the shared empty string, which is never released
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Makes the current object in the frame and hands `setter` the string of the first argument held at `holder` (its virtual
// +0xC), or the fixed text 0x08C8C0C4 when there is no argument.
static void pass_text_059(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 holder, u32 setter) {
    const u32 work = frame.at(0x10u);
    call(rt, ctx, 0x089896CCu, {work, argument(ctx, 1)});
    u32 source = word(rt, holder);
    const u32 object = word(rt, work);
    if (source != 0u) {
        if (object == 0u) {
            call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
            source = word(rt, holder);
        }
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
        const u32 text = frame.at(0x8u);
        call_virtual(rt, ctx, source, 0xCu, {text, source});
        call(rt, ctx, setter, {object, text});
        release_string_059(rt, ctx, text, frame.at(0x1u));
    } else {
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        const u32 text = frame.at(0x4u);
        call(rt, ctx, 0x08B85EB8u, {text, 0x08C8C0C4u, frame.at(0x2u)});
        call(rt, ctx, setter, {object, text});
        release_string_059(rt, ctx, text, frame.at(0x0u));
    }
    call(rt, ctx, guest::holder_destroy, {work});
}

} // namespace

// Script-binding setup of the class object `self`: names it, stores a new weak reference at +0x38, then registers its
// members (name in rodata, handler in the code).
void func_08989B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 name_slot = frame.at(4u);
    const u32 name_method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_slot, 0x08CA39F0u, frame.at(1u)});
    call_pointer(rt, ctx, name_method, {self, name_slot});
    release_string_059(rt, ctx, name_slot, frame.at(0x0u));

    const u32 object = call(rt, ctx, 0x08965B18u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, object);

    const auto bind = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B87108u, {self, name, handler}); };
    const auto bind_pair = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B878E8u, {self, name, handler, handler}); };
    // Two 8-byte constants are copied to the frame and registered by address.
    const auto bind_values = [&](u32 function, u32 name, u32 first_source, u32 first_offset, u32 second_source,
                                 u32 second_offset) {
        const u32 first_high = word(rt, first_source + 4u);
        const u32 second_high = word(rt, second_source + 4u);
        const u32 first_low = word(rt, first_source);
        const u32 second_low = word(rt, second_source);
        const u32 first = frame.at(first_offset);
        const u32 second = frame.at(second_offset);
        put(rt, first, first_low);
        put(rt, first + 4u, first_high);
        put(rt, second, second_low);
        put(rt, second + 4u, second_high);
        call(rt, ctx, function, {self, name, first, second, first_high, second_high});
    };

    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0898D52Cu});
    bind_pair(0x08CA397Cu, 0x0898AB30u);
    bind_pair(0x08CA3990u, 0x0898ACF0u);
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA3A6Cu, 0x0898AEA8u, 0u});
    bind_pair(0x08CA3994u, 0x0898AF30u);
    bind_values(0x08BF01E0u, 0x08CA3A74u, 0x08C8C140u, 0x20u, 0x08C8C138u, 0x18u);
    bind_values(0x08BF0064u, 0x08CA3A80u, 0x08C8C130u, 0x10u, 0x08C8C128u, 0x08u);
    bind(0x08CA3A90u, 0x0898B0E0u);
    bind(0x08CA3A9Cu, 0x08989890u);
    bind(0x08CA3AA8u, 0x0898991Cu);
    bind_pair(0x08CA39A4u, 0x0898B218u);
    bind(0x08CA3AB8u, 0x08989824u);
    bind(0x08CA3AC4u, 0x089897D0u);
    bind(0x08CA3AD4u, 0x08989764u);
    bind_pair(0x08CA3ADCu, 0x0898B318u);
    bind_pair(0x08CA3AE4u, 0x0898B42Cu);
    bind_pair(0x08CA3AECu, 0x0898B53Cu);
    bind_pair(0x08CA3AF4u, 0x0898B690u);
    bind_pair(0x08CA3B04u, 0x0898B79Cu);
    bind_pair(0x08CA3B18u, 0x0898B8A4u);
    bind_pair(0x08CA3B2Cu, 0x0898B9ACu);
    bind_pair(0x08CA3B38u, 0x0898BAB4u);
    bind_pair(0x08CA3B44u, 0x0898BBBCu);
    bind_pair(0x08CA3B50u, 0x0898BCB8u);
    bind_pair(0x08CA3B58u, 0x0898BDB4u);
    bind_pair(0x08CA3B60u, 0x0898BF40u);
    bind_pair(0x08CA3B68u, 0x0898C050u);
    bind_pair(0x08CA3B7Cu, 0x0898C154u);
    bind_pair(0x08CA3B90u, 0x0898C258u);
    bind_pair(0x08CA3BA0u, 0x0898C34Cu);
    bind_pair(0x08CA3BB0u, 0x0898C440u);
    bind_pair(0x08CA3BB8u, 0x0898C538u);
    bind_pair(0x08CA3BC0u, 0x0898C630u);
    bind_pair(0x08CA3BD0u, 0x0898C724u);
    bind_pair(0x08CA3BE0u, 0x0898C848u);
    bind_pair(0x08CA3BF0u, 0x0898C948u);
    bind_pair(0x08CA3C00u, 0x0898CA3Cu);
    bind_pair(0x08CA3C10u, 0x0898CB60u);
    bind_pair(0x08CA3C20u, 0x0898CC60u);
    bind_pair(0x08CA3C2Cu, 0x0898CD54u);
    bind_pair(0x08CA3C3Cu, 0x0898CE5Cu);
    bind(0x08CA3C48u, 0x0898970Cu);
}

// Script accessor (destination, -, mode, holder): mode 0 stores the current object's text (0x089893DC) in the destination;
// mode 1 sets it from the holder's string (0x0898949C).
void func_0898AB30(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (mode == 0u) {
        const u32 work = frame.at(0x10u);
        call(rt, ctx, 0x089896CCu, {work, argument(ctx, 1)});
        const u32 object = word(rt, work);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        const u32 value = call(rt, ctx, 0x089893DCu, {object});
        const u32 made = frame.at(0xCu);
        call(rt, ctx, 0x08A6D2D4u, {made, value});
        if (destination != made) call(rt, ctx, guest::holder_reset, {destination, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        call(rt, ctx, guest::holder_destroy, {work});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    pass_text_059(rt, ctx, frame, holder, 0x0898949Cu);
}

// Script method (result, -, count, arguments): with no argument the result takes the current object's value (0x08989414);
// with arguments the first one's string is set on that object (0x0898A220).
void func_0898ACF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count == 0) {
        const u32 work = frame.at(0x10u);
        call(rt, ctx, 0x089896CCu, {work, argument(ctx, 1)});
        const u32 object = word(rt, work);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        const u32 value = call(rt, ctx, 0x08989414u, {object});
        const u32 made = frame.at(0xCu);
        call(rt, ctx, 0x08A6D2D4u, {made, value});
        if (result != made) call(rt, ctx, guest::holder_reset, {result, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        call(rt, ctx, guest::holder_destroy, {work});
        return;
    }
    if (count < 0) return;
    pass_text_059(rt, ctx, frame, arguments, 0x0898A220u);
}

// (output, holder): assigns the output a new object (0x08A98C1C, kind 2), then stores the record's floats +0x1EC and +0x1F0
// as elements 0 and 1 of it through its virtual +0x88.
void func_0898B0E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 work = frame.at(0xCu);
    const u32 made = frame.at(8u);
    call(rt, ctx, 0x089896CCu, {work, argument(ctx, 1)});
    const u32 record = word(rt, work);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
    const float second = float_at(rt, record + 0x1F0u);
    const float first = float_at(rt, record + 0x1ECu);
    call(rt, ctx, 0x08A98C1Cu, {made, 2u});
    if (output != made) call(rt, ctx, guest::holder_reset, {output, word(rt, made)});
    call(rt, ctx, guest::holder_destroy, {made});

    const auto set_element = [&](u32 index, float value, u32 slot) {
        const u32 object = word(rt, output);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
        const u32 method = word(rt, word(rt, object) + 0x88u);
        call(rt, ctx, guest::new_float_object, {slot}, {value});
        call(rt, ctx, method, {object, index, slot});
        call(rt, ctx, guest::holder_destroy, {slot});
    };
    set_element(0u, first, frame.at(4u));
    set_element(1u, second, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {work});
}

// Script accessor (destination, -, mode, holder) of the flag byte at +0x1E9 of the current record: mode 0 reads it as an
// integer object, mode 1 sets it (0x089892EC) from the holder's virtual +0x3C.
void func_0898B218(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 work = frame.at(4u);
        call(rt, ctx, 0x089896CCu, {work, argument(ctx, 1)});
        const u32 record = word(rt, work);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        const u32 flag = u8_at(rt, record + 0x1E9u);
        const u32 made = frame.at(8u);
        call(rt, ctx, guest::new_integer_object, {made, flag != 0u ? 1u : 0u});
        if (destination != made) call(rt, ctx, guest::holder_reset, {destination, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        call(rt, ctx, guest::holder_destroy, {work});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 work = frame.at(0u);
    call(rt, ctx, 0x089896CCu, {work, argument(ctx, 1)});
    const u32 record = word(rt, work);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
    const u32 value = call_virtual(rt, ctx, source, 0x3Cu, {source});
    call(rt, ctx, 0x089892ECu, {record, value != 0u ? 1u : 0u});
    call(rt, ctx, guest::holder_destroy, {work});
}

} // namespace st_08989B34
} // namespace gt::game

GT_DECOMP(0x08989B34u, gt::game::st_08989B34::func_08989B34, gt::ReturnKind::Word);
GT_DECOMP(0x0898AB30u, gt::game::st_08989B34::func_0898AB30, gt::ReturnKind::Word);
GT_DECOMP(0x0898ACF0u, gt::game::st_08989B34::func_0898ACF0, gt::ReturnKind::Word);
GT_DECOMP(0x0898B0E0u, gt::game::st_08989B34::func_0898B0E0, gt::ReturnKind::Word);
GT_DECOMP(0x0898B218u, gt::game::st_08989B34::func_0898B218, gt::ReturnKind::Word);
