// Structured rewrites of functions from 08A2AEDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2AEDC {

using namespace gt::game::structured;

namespace {

// The script object at `slot`; a null one is reported first and then used anyway.
static u32 script_object_088(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC140u});
    return object;
}

// Drops one use of a shared string (its characters at `text`, its header 0xC before); the empty string is never freed.
static void release_string_088(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Script method (result holder, argument count, arguments): runs 0x08ACBDF0 on the string of the only argument (or on null)
// and gives a bool object saying whether it succeeded; on success 0x08A2AA84 also runs on the local state.
void func_08A2AEDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 state = frame.at(0x10u);
    call(rt, ctx, 0x08ACC220u, {state});

    u32 succeeded;
    if (count == 1u && word(rt, arguments) != 0u) {
        const u32 object = word(rt, arguments);
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0xCu), object});
        succeeded = call(rt, ctx, 0x08ACBDF0u, {state, word(rt, frame.at(0xCu))});
        const u32 text = word(rt, frame.at(0xCu));
        give(ctx, 0x08D74FD0u);
        release_string_088(rt, ctx, text, frame.at(0u));
    } else {
        succeeded = call(rt, ctx, 0x08ACBDF0u, {state, 0u});
    }

    u32 value;
    if (succeeded != 0u) {
        call(rt, ctx, 0x08A2AA84u, {state});
        value = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {value, 1u});
    } else {
        value = frame.at(8u);
        call(rt, ctx, guest::new_bool_object, {value, 0u});
    }
    if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, 0x08ACC0F4u, {state});
}

// Script method (result holder, argument count, arguments): with two arguments, builds a record from the first one's string,
// sets it with the second one's float (virtual +0x54) and gives the float 0x08C1A13C reads back.
void func_08A2C754(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count < 2) return;

    const u32 text = frame.at(8u);
    const u32 source = script_object_088(rt, ctx, arguments);
    call_virtual(rt, ctx, source, 0xCu, {text, source});
    const u32 number = script_object_088(rt, ctx, arguments + 4u);
    const float amount = call_float(rt, ctx, word(rt, word(rt, number) + 0x54u), {number});

    const u32 record = frame.at(0xCu);
    call(rt, ctx, 0x08C1A1E4u, {record, word(rt, text)});
    call(rt, ctx, 0x08C1A168u, {record}, {amount});
    const float answer = call_float(rt, ctx, 0x08C1A13Cu, {record});

    const u32 value = frame.at(4u);
    call(rt, ctx, guest::new_float_object, {value}, {answer});
    if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, 0x08C1A2C4u, {record});

    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_088(rt, ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): with two arguments, builds a record from the first one's string,
// sets a flag on it from the second one (virtual +0x3C) and gives the integer 0x08C19BEC reads back.
void func_08A2C87C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count < 2) return;

    const u32 text = frame.at(8u);
    const u32 source = script_object_088(rt, ctx, arguments);
    call_virtual(rt, ctx, source, 0xCu, {text, source});
    const u32 option = script_object_088(rt, ctx, arguments + 4u);
    const u32 enabled = call_virtual(rt, ctx, option, 0x3Cu, {option});

    const u32 record = frame.at(0xCu);
    call(rt, ctx, 0x08C19C20u, {record, word(rt, text)});
    call(rt, ctx, 0x08C1A114u, {record, enabled != 0u ? 1u : 0u});
    const u32 answer = call(rt, ctx, 0x08C19BECu, {record});

    const u32 value = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {value, answer});
    if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, 0x08C19C60u, {record});

    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_088(rt, ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): feeds the strings of two arguments to a scratch object; if it
// then yields text, that text is made into an object (0x08A6D2D4) and given as the result.
void func_08A2C9A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count < 2) return;

    const u32 first_text = frame.at(0xCu);
    const u32 second_text = frame.at(0x10u);
    const u32 first = script_object_088(rt, ctx, arguments);
    call_virtual(rt, ctx, first, 0xCu, {first_text, first});
    const u32 second = script_object_088(rt, ctx, arguments + 4u);
    call_virtual(rt, ctx, second, 0xCu, {second_text, second});

    const u32 scratch = frame.at(0x14u);
    call(rt, ctx, 0x08C1A21Cu, {scratch, word(rt, first_text)});
    call(rt, ctx, 0x08C1A0F0u, {scratch, word(rt, second_text)});
    const u32 combined = call(rt, ctx, 0x08C1A0C4u, {scratch});
    if (combined != 0u) {
        const u32 text = frame.at(4u);
        const u32 value = frame.at(8u);
        call(rt, ctx, 0x08B85EB8u, {text, combined, frame.at(3u)});
        call(rt, ctx, 0x08A6D2D4u, {value, text});
        if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
        call(rt, ctx, guest::holder_destroy, {value});
        const u32 characters = word(rt, text);
        give(ctx, 0x08D70000u);
        release_string_088(rt, ctx, characters, frame.at(2u));
    } else {
        give(ctx, 0x08D70000u);
    }
    call(rt, ctx, 0x08C1A2D4u, {scratch});
    release_string_088(rt, ctx, word(rt, second_text), frame.at(1u));
    release_string_088(rt, ctx, word(rt, first_text), frame.at(0u));
}

// Script method (result holder, argument count, arguments): converts the strings of two arguments to values and, if the first
// value is not zero, gives what 0x08A44D9C builds from the two.
void func_08A2CB48(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    if (count < 2) return;

    const u32 first_text = frame.at(8u);
    const u32 first_object = script_object_088(rt, ctx, arguments);
    call_virtual(rt, ctx, first_object, 0xCu, {first_text, first_object});
    const u32 first_parser = frame.at(0x28u);
    call(rt, ctx, 0x08C1A254u, {first_parser, word(rt, first_text)});
    const u32 first = call(rt, ctx, 0x08C1A18Cu, {first_parser});
    call(rt, ctx, 0x08C1A2E4u, {first_parser});

    const u32 second_text = frame.at(0xCu);
    const u32 second_object = script_object_088(rt, ctx, arguments + 4u);
    call_virtual(rt, ctx, second_object, 0xCu, {second_text, second_object});
    const u32 second_parser = frame.at(0x10u);
    call(rt, ctx, 0x08C1A28Cu, {second_parser, word(rt, second_text)});
    const u32 second = call(rt, ctx, 0x08C1A1B8u, {second_parser});
    call(rt, ctx, 0x08C1A2F4u, {second_parser});

    if (first != 0u) {
        const u32 value = frame.at(4u);
        call(rt, ctx, 0x08A44D9Cu, {value, first, second, 0u});
        if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
        call(rt, ctx, guest::holder_destroy, {value});
    }

    const u32 second_characters = word(rt, second_text);
    give(ctx, 0x08D70000u);
    release_string_088(rt, ctx, second_characters, frame.at(1u));
    release_string_088(rt, ctx, word(rt, first_text), frame.at(0u));
}

// Script method (result holder, argument count, arguments): builds a record from the first argument's string and a float (the
// second argument's virtual +0x54, or 0) and gives the float 0x08C1A13C reads from it.
void func_08A2CCC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    if (count <= 0) return;

    const u32 text = frame.at(8u);
    const u32 source = script_object_088(rt, ctx, arguments);
    call_virtual(rt, ctx, source, 0xCu, {text, source});
    float amount = 0.0f;
    if (count >= 2) {
        const u32 number = script_object_088(rt, ctx, arguments + 4u);
        amount = call_float(rt, ctx, word(rt, word(rt, number) + 0x54u), {number});
    }

    const u32 record = frame.at(0xCu);
    call(rt, ctx, 0x08C1A4B8u, {record, word(rt, text)}, {amount});
    const float answer = call_float(rt, ctx, 0x08C1A13Cu, {record});
    call(rt, ctx, 0x08C1A39Cu, {record});

    const u32 value = frame.at(4u);
    call(rt, ctx, guest::new_float_object, {value}, {answer});
    if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});

    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_088(rt, ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): builds a record from the first argument's string and a flag (the
// second argument's virtual +0x3C, off when the count is 1) and gives the integer 0x08C19BEC reads from it.
void func_08A2CDFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count <= 0) return;

    const u32 text = frame.at(8u);
    const u32 source = script_object_088(rt, ctx, arguments);
    call_virtual(rt, ctx, source, 0xCu, {text, source});
    u32 enabled = 0u;
    if (count != 1) {
        const u32 option = script_object_088(rt, ctx, arguments + 4u);
        enabled = call_virtual(rt, ctx, option, 0x3Cu, {option}) != 0u ? 1u : 0u;
    }

    const u32 record = frame.at(0xCu);
    call(rt, ctx, 0x08C1A538u, {record, word(rt, text), enabled});
    const u32 answer = call(rt, ctx, 0x08C19BECu, {record});
    call(rt, ctx, 0x08C1A348u, {record});

    const u32 value = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {value, answer});
    if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});

    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_088(rt, ctx, characters, frame.at(0u));
}

// Script method (result holder, argument count, arguments): passes the first argument's string through a scratch object; if it
// yields text, that text is made into an object (0x08A6D2D4) and given as the result.
void func_08A2CF30(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;

    const u32 input = frame.at(0xCu);
    const u32 source = script_object_088(rt, ctx, arguments);
    call_virtual(rt, ctx, source, 0xCu, {input, source});

    const u32 scratch = frame.at(0x10u);
    call(rt, ctx, 0x08C1A21Cu, {scratch, word(rt, input)});
    const u32 converted = call(rt, ctx, 0x08C1A0C4u, {scratch});
    call(rt, ctx, 0x08C1A2D4u, {scratch});
    if (converted != 0u) {
        const u32 text = frame.at(4u);
        const u32 value = frame.at(8u);
        call(rt, ctx, 0x08B85EB8u, {text, converted, frame.at(2u)});
        call(rt, ctx, 0x08A6D2D4u, {value, text});
        if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
        call(rt, ctx, guest::holder_destroy, {value});
        const u32 characters = word(rt, text);
        give(ctx, 0x08D70000u);
        release_string_088(rt, ctx, characters, frame.at(1u));
    } else {
        give(ctx, 0x08D70000u);
    }
    release_string_088(rt, ctx, word(rt, input), frame.at(0u));
}

// Script method (result holder, -, argument count, arguments): with two or more, calls 0x08B31000 on a service with one value
// from the first argument (virtual +0x3C) and two from the object built at arguments + 4, and gives its answer as a bool.
void func_08A30468(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 2) return;

    const u32 target = frame.at(4u);
    call(rt, ctx, 0x08A94DA0u, {target, arguments + 4u, 0u});
    const u32 service = call(rt, ctx, 0x08B09A04u, {word(rt, 0x08CF6648u)});

    const u32 first = word(rt, arguments);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC378u});
    const u32 key = call_virtual(rt, ctx, first, 0x3Cu, {first});

    u32 object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC7E0u});
    const u32 field_dc = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});

    object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC7E0u});
    const u32 field_d8 = call_virtual(rt, ctx, object, 0xD8u, {object});

    const u32 answer = call(rt, ctx, 0x08B31000u, {service, key, field_dc, field_d8});
    const u32 value = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {value, answer});
    if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {target});
}

// Appends `length` bytes of `source` to a fixed text buffer (enabled byte at +0, used size at +4, characters at +8) and
// terminates it. Returns 0 when it fills up (the last byte, +0x407, is zeroed), otherwise 1.
void func_08A322A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 length = signed_of(argument(ctx, 2));
    if (u8_at(rt, buffer) == 0u) {
        give(ctx, 1u);
        return;
    }

    u32 used = word(rt, buffer + 4u);
    if (length > 0) {
        s32 index = 0;
        do {
            if (signed_of(used) >= 0x3FF) {
                put8(rt, buffer + 0x407u, 0u);
                give(ctx, 0u);
                return;
            }
            put8(rt, buffer + 8u + used, u8_at(rt, source + static_cast<u32>(index)));
            ++index;
            ++used;
            put(rt, buffer + 4u, used);
        } while (index != length);
    }
    put8(rt, buffer + 8u + used, 0u);
    give(ctx, 1u);
}

} // namespace st_08A2AEDC
} // namespace gt::game

GT_DECOMP(0x08A2AEDCu, gt::game::st_08A2AEDC::func_08A2AEDC, gt::ReturnKind::Word);
GT_DECOMP(0x08A2C754u, gt::game::st_08A2AEDC::func_08A2C754, gt::ReturnKind::Word);
GT_DECOMP(0x08A2C87Cu, gt::game::st_08A2AEDC::func_08A2C87C, gt::ReturnKind::Word);
GT_DECOMP(0x08A2C9A4u, gt::game::st_08A2AEDC::func_08A2C9A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A2CB48u, gt::game::st_08A2AEDC::func_08A2CB48, gt::ReturnKind::Word);
GT_DECOMP(0x08A2CCC8u, gt::game::st_08A2AEDC::func_08A2CCC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A2CDFCu, gt::game::st_08A2AEDC::func_08A2CDFC, gt::ReturnKind::Word);
GT_DECOMP(0x08A2CF30u, gt::game::st_08A2AEDC::func_08A2CF30, gt::ReturnKind::Word);
GT_DECOMP(0x08A30468u, gt::game::st_08A2AEDC::func_08A30468, gt::ReturnKind::Word);
GT_DECOMP(0x08A322A8u, gt::game::st_08A2AEDC::func_08A322A8, gt::ReturnKind::Word);
