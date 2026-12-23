// Structured rewrites of functions from 08978E78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08978E78 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` (the count is 4 bytes before them) and frees it on the
// last one; the shared empty string is left alone. `scratch` is a stack slot the deallocation receives.
static void release_string_056(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 empty_header = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Script accessor of the float at +0x170 of the object 0x08978000 finds. a0 = result holder, a2 = argument count: 0 returns the
// value in a new float object, 1 sets it from the script value whose holder a3 points at.
void func_08978E78(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 lookup = frame.at(4u);
    if (count == 0u) {
        call(rt, ctx, 0x08978000u, {lookup});
        const u32 object = word(rt, lookup);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
        const u32 holder = frame.at(0u);
        call(rt, ctx, guest::new_float_object, {holder}, {float_at(rt, object + 0x170u)});
        const u32 created = word(rt, holder);
        if (result != holder) call(rt, ctx, guest::holder_reset, {result, created});
        call(rt, ctx, guest::holder_destroy, {holder});
        call(rt, ctx, guest::holder_destroy, {lookup});
    } else if (count == 1u) {
        call(rt, ctx, 0x08978000u, {lookup});
        const u32 object = word(rt, lookup);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
        const u32 value = word(rt, arguments);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
        const u32 to_float = word(rt, word(rt, value) + 0x54u);
        give(ctx, to_float);
        put_float(rt, object + 0x170u, call_float(rt, ctx, to_float, {value}));
        call(rt, ctx, guest::holder_destroy, {lookup});
    } else {
        give(ctx, 1u);
    }
}

// Script class setup of the object in a0: asks it (virtual +0x108) for the class of a given name, keeps a weak reference to it
// at +0x38 and registers the class's attributes and methods by name.
void func_08979D50(Runtime &rt, AllegrexContext &ctx) {
    struct Binding {
        u32 name;
        u32 handler;
    };
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);

    const u32 name_text = frame.at(4u);
    const u32 lookup_method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_text, 0x08CA2F94u, frame.at(1u)});
    call(rt, ctx, lookup_method, {self, name_text});
    release_string_056(rt, ctx, word(rt, name_text), frame.at(0u));

    const u32 found = call(rt, ctx, 0x08A76A94u);
    if (found != 0u) call(rt, ctx, guest::object_retain_weak, {found});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, found);

    static const Binding attributes[] = {
        {0x08CA2FE8u, 0x08978E78u}, {0x08CA2FFCu, 0x08978F6Cu}, {0x08CA300Cu, 0x08979060u}};
    for (const Binding &attribute : attributes) {
        call(rt, ctx, 0x08B878E8u, {self, attribute.name, attribute.handler, attribute.handler});
    }
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA301Cu, 0x08979154u, 0u});

    static const Binding first_methods[] = {
        {0x08CA3024u, 0x08979174u}, {0x08CA3038u, 0x08979240u}, {0x08CA3050u, 0x0897930Cu}, {0x08CA3064u, 0x08979410u},
        {0x08CA307Cu, 0x0897AFF0u}, {0x08CA3090u, 0x089772B8u}, {0x08CA30A4u, 0x08979514u}};
    for (const Binding &method : first_methods) call(rt, ctx, 0x08B87108u, {self, method.name, method.handler});

    const u32 pair_low = word(rt, 0x08C8BE28u), pair_high = word(rt, 0x08C8BE2Cu);
    put(rt, frame.at(0x38u), pair_low);
    put(rt, frame.at(0x3Cu), pair_high);
    call(rt, ctx, 0x08BEE500u, {self, 0x08CA30B8u, frame.at(0x38u), pair_low, pair_high});

    static const Binding middle_methods[] = {
        {0x08CA30CCu, 0x0897BFECu}, {0x08CA30DCu, 0x089786D0u}, {0x08CA30ECu, 0x0897AEE4u}, {0x08CA30F8u, 0x0897AD70u},
        {0x08CA3108u, 0x0897ABF8u}, {0x08CA3118u, 0x0897AAB4u}, {0x08CA3120u, 0x0897A9C4u}, {0x08CA3130u, 0x0897A8BCu},
        {0x08CA3140u, 0x0897A7BCu}, {0x08CA3150u, 0x0897A588u}, {0x08CA315Cu, 0x0897A244u}, {0x08CA3168u, 0x089780E0u},
        {0x08CA317Cu, 0x08978248u}, {0x08CA3190u, 0x089795ACu}};
    for (const Binding &method : middle_methods) call(rt, ctx, 0x08B87108u, {self, method.name, method.handler});

    call(rt, ctx, 0x08B86FB0u, {self, 0x08CA31A4u, 0x08978080u});

    static const Binding last_methods[] = {
        {0x08CA31ACu, 0x089772D0u}, {0x08CA31C4u, 0x089772D8u}, {0x08CA31DCu, 0x08979820u}, {0x08CA31ECu, 0x08979910u},
        {0x08CA3200u, 0x08979738u}, {0x08CA3218u, 0x08979A20u}, {0x08CA322Cu, 0x0897837Cu}};
    for (const Binding &method : last_methods) call(rt, ctx, 0x08B87108u, {self, method.name, method.handler});

    // Each of these takes two 64-bit values, copied to the stack from the constants.
    const auto bind_ranges = [&](u32 name, u32 first_source, u32 first_slot, u32 second_source, u32 second_slot) {
        const u32 first_high = word(rt, first_source + 4u), second_high = word(rt, second_source + 4u);
        const u32 first_low = word(rt, first_source), second_low = word(rt, second_source);
        put(rt, frame.at(first_slot), first_low);
        put(rt, frame.at(first_slot + 4u), first_high);
        put(rt, frame.at(second_slot), second_low);
        put(rt, frame.at(second_slot + 4u), second_high);
        give(ctx, first_low);
        call(rt, ctx, 0x08BEE39Cu, {self, name, frame.at(first_slot), frame.at(second_slot), first_high, second_high});
    };
    bind_ranges(0x08CA3238u, 0x08C8BE20u, 0x30u, 0x08C8BE18u, 0x28u);
    bind_ranges(0x08CA3244u, 0x08C8BE10u, 0x20u, 0x08C8BE08u, 0x18u);
    bind_ranges(0x08CA324Cu, 0x08C8BE00u, 0x10u, 0x08C8BDF8u, 0x08u);
}

// Script method: a0 = result holder, a2 = argument count, a3 = arguments. With an argument, converts it (virtual +0xC) to a
// string, runs 0x089C677C on it with the object of 0x089C9C34 and returns the answer as a new integer object.
void func_0897A8BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) <= 0) return;

    const u32 lookup = frame.at(8u);
    call(rt, ctx, 0x089C9C34u, {lookup});
    const u32 target = word(rt, lookup);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3268u});
    const u32 value = word(rt, arguments);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});

    const u32 text = frame.at(4u);
    const u32 table = word(rt, value);
    give(ctx, table);
    call(rt, ctx, word(rt, table + 0xCu), {text, value});

    const u32 answer = call(rt, ctx, 0x089C677Cu, {target, text});
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, guest::new_integer_object, {holder, answer});
    const u32 created = word(rt, holder);
    if (result != holder) call(rt, ctx, guest::holder_reset, {result, created});
    call(rt, ctx, guest::holder_destroy, {holder});

    release_string_056(rt, ctx, word(rt, text), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {lookup});
}

// Script method: a0 = result holder, a2 = argument count, a3 = arguments. With two or more, converts the first (virtual +0xC) to
// a string, calls 0x089C4BA8 with it and two fields of the object from the second, and returns the answer as an integer object.
void func_0897ABF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) < 2) return;

    const u32 second_lookup = frame.at(0x10u);
    call(rt, ctx, 0x08A449B8u, {second_lookup, arguments + 4u, 0u});
    const u32 lookup = frame.at(0xCu);
    call(rt, ctx, 0x089C9C34u, {lookup});
    const u32 target = word(rt, lookup);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3268u});
    const u32 value = word(rt, arguments);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});

    const u32 text = frame.at(8u);
    call_virtual(rt, ctx, value, 0xCu, {text, value});

    const u32 first_read = word(rt, second_lookup);
    u32 object = first_read;
    if (first_read == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CA3274u});
        object = word(rt, second_lookup);
    }
    const u32 field_14 = word(rt, first_read + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3274u});
    const u32 answer = call(rt, ctx, 0x089C4BA8u, {target, text, field_14, word(rt, object + 0x18u)});

    release_string_056(rt, ctx, word(rt, text), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {lookup});

    const u32 holder = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {holder, answer});
    const u32 created = word(rt, holder);
    if (result != holder) call(rt, ctx, guest::holder_reset, {result, created});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, guest::holder_destroy, {second_lookup});
}

// Script method taking one argument (a2 = count, a3 = arguments, a0 = result holder): converts it (virtual +0x3C), passes it to
// virtual +0x108 of the object 0x08978000 finds, which fills a string, and returns that string through 0x08A6D2D4.
void func_0897AFF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count != 1u) {
        give(ctx, 1u);
        return;
    }

    const u32 lookup = frame.at(0xCu);
    call(rt, ctx, 0x08978000u, {lookup});
    const u32 object = word(rt, lookup);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    const u32 table = word(rt, object);
    const u32 value = word(rt, arguments);
    const u32 method = word(rt, table + 0x108u);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});

    const u32 converted = call_virtual(rt, ctx, value, 0x3Cu, {value});
    const u32 text = frame.at(4u);
    call(rt, ctx, method, {text, object, converted});
    const u32 holder = frame.at(8u);
    call(rt, ctx, 0x08A6D2D4u, {holder, text});
    const u32 created = word(rt, holder);
    if (result != holder) call(rt, ctx, guest::holder_reset, {result, created});
    call(rt, ctx, guest::holder_destroy, {holder});

    release_string_056(rt, ctx, word(rt, text), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {lookup});
}

// Script method (a2 = argument count, a3 = arguments): with an argument, hands a value made from 0x089788A8 of the found object
// to virtual +0xC4 of the argument's object; then always runs 0x0897BC08 on the found object.
void func_0897BFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 lookup = frame.at(8u);
    call(rt, ctx, 0x08978000u, {lookup});

    if (signed_of(count) > 0) {
        const u32 argument_lookup = frame.at(4u);
        call(rt, ctx, 0x08A5D2D4u, {argument_lookup, arguments});
        const u32 receiver = word(rt, argument_lookup);
        if (receiver == 0u) call(rt, ctx, guest::null_object_check, {0x08CA32CCu});
        const u32 table = word(rt, receiver);
        const u32 object = word(rt, lookup);
        const u32 method = word(rt, table + 0xC4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});

        const u32 number = call(rt, ctx, 0x089788A8u, {object});
        const u32 holder = frame.at(0u);
        call(rt, ctx, guest::new_integer_object, {holder, number});
        call(rt, ctx, method, {receiver, holder});
        call(rt, ctx, guest::holder_destroy, {holder});
        call(rt, ctx, guest::holder_destroy, {argument_lookup});
    }

    const u32 object = word(rt, lookup);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    call(rt, ctx, 0x0897BC08u, {object});
    call(rt, ctx, guest::holder_destroy, {lookup});
}

// Resets a timer of the object in a0: +0x238 gets a duration chosen by the mode at 0x08D69524, scaled by half the float at +0x200.
// Also clears +0x205 and +0x234, and sets the byte at +0x206 to 20 when the state at +0x1EC is 3.
void func_0897E2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put8(rt, self + 0x205u, 0u);
    float duration;
    switch (s32_at(rt, 0x08D69524u)) {
    case 10: duration = 6.0f; break;
    case 0: duration = 7.0f; break;
    case 11:
    case 12: duration = 5.0f; break;
    default: duration = 11.25f; break;
    }
    put_float(rt, self + 0x238u, duration);
    const float half_rate = float_at(rt, self + 0x200u) * 0.5f;
    const float base = float_at(rt, self + 0x238u);
    const u32 state = word(rt, self + 0x1ECu);
    put(rt, self + 0x234u, 0u);
    put_float(rt, self + 0x238u, base * half_rate);
    if (state == 3u) {
        put8(rt, self + 0x206u, 20u);
        give(ctx, 20u);
    } else {
        put8(rt, self + 0x206u, 0u);
        give(ctx, 3u);
    }
}

// Static constructor / destructor of the globals at 0x08CF40C4..0x08CF4100: a0 = 1 constructs, a0 = 0 destroys, both only when
// the priority a1 is 0xFFFF.
void func_0897E594(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        if (construct == 1u) {
            give(ctx, 0xFFFFu);
            if (priority != 0xFFFFu) return;
            call(rt, ctx, 0x08B28DCCu, {0x08CF4100u});
            call(rt, ctx, 0x08A92114u, {0x08CF40D4u, 0x08CA33B8u, 0x240u, 0x0897E298u, 0x0897F128u, 0x0897E2BCu});
            call(rt, ctx, 0x0897D534u, {0x08CF40C4u, 0x08CA33B8u, 0x0897FCCCu, 0x0897FC88u});
            const u32 pair_high = word(rt, 0x08C8BF1Cu);
            const u32 pair_low = word(rt, 0x08C8BF18u);
            put(rt, frame.at(0u), pair_low);
            put(rt, frame.at(4u), pair_high);
            give(ctx, 0x08C8BF18u);
            call(rt, ctx, 0x08BEEA60u,
                 {0x08CF40F0u, 0x08CA33C8u, frame.at(0u), 0x08CF40C4u, pair_low, pair_high});
            return;
        }
        if (construct != 0u) {
            give(ctx, 1u);
            return;
        }
        give(ctx, 0xFFFFu);
        if (priority != 0xFFFFu) return;
    }
    tail_call(ctx, 0x08B28DC4u, {0x08CF4100u, priority});
}

} // namespace st_08978E78
} // namespace gt::game

GT_DECOMP(0x08978E78u, gt::game::st_08978E78::func_08978E78, gt::ReturnKind::Word);
GT_DECOMP(0x08979D50u, gt::game::st_08978E78::func_08979D50, gt::ReturnKind::Word);
GT_DECOMP(0x0897A8BCu, gt::game::st_08978E78::func_0897A8BC, gt::ReturnKind::Word);
GT_DECOMP(0x0897ABF8u, gt::game::st_08978E78::func_0897ABF8, gt::ReturnKind::Word);
GT_DECOMP(0x0897AFF0u, gt::game::st_08978E78::func_0897AFF0, gt::ReturnKind::Word);
GT_DECOMP(0x0897BFECu, gt::game::st_08978E78::func_0897BFEC, gt::ReturnKind::Word);
GT_DECOMP(0x0897E2E0u, gt::game::st_08978E78::func_0897E2E0, gt::ReturnKind::Word);
GT_DECOMP(0x0897E594u, gt::game::st_08978E78::func_0897E594, gt::ReturnKind::Word);
