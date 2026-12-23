// Structured rewrites of functions from 08A32678 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A32678 {

using namespace gt::game::structured;

namespace {

// The float that an object's virtual +0x54 answers (v0 holds the method while it runs).
static float float_method_089(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    return call_float(rt, ctx, method, {object});
}

} // namespace

// Script method with (-, source, argument count, argument array): builds a target from source and passes it two values read from
// args[0] (virtuals +0xDC and +0xD8) and a flag, which is 0 only when a second argument exists and its integer is not 1.
void func_08A32678(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    give(ctx, count < 2 ? 1u : 0u);
    u32 flag = 1u;
    if (count >= 2) {
        call(rt, ctx, 0x08A85940u, {frame.at(4u), args + 4u});
        const u32 entry = word(rt, frame.at(4u));
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CACBA0u});
        const u32 number = call(rt, ctx, 0x08A855E8u, {entry});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        flag = number == 1u ? 1u : 0u;
    }
    call(rt, ctx, 0x08A32598u, {frame.at(0u), source});
    const u32 target = word(rt, frame.at(0u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CACBA8u});
    u32 object = word(rt, args);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CACB6Cu});
    const u32 first = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    object = word(rt, args);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CACB6Cu});
    const u32 second = call_virtual(rt, ctx, object, 0xD8u, {object});
    call(rt, ctx, 0x08A32350u, {target, first, second, flag});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Initialiser of a script class (self): calls its virtual +0x108 with a temporary name, stores a weakly held object at +0x38
// and registers its members.
void func_08A32BF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CACBA8u, frame.at(1u)});
    call_pointer(rt, ctx, method, {self, frame.at(4u)});
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {  // not the shared empty string
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 object = call(rt, ctx, 0x08A76A94u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 previous = word(rt, self + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, object);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A32AE4u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CACC0Cu, 0x08A32678u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CACC14u, 0x08A327A4u, 0u});
}

// Adder (destination holder, source): adds the 64-bit values of the source's two operands and puts a new object holding the
// sum into the destination.
void func_08A3397C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u64 left = call_wide(rt, ctx, 0x08B2DFB4u, {destination, source});
    call(rt, ctx, 0x08A33604u, {frame.at(0u), source});
    const u32 operand = word(rt, frame.at(0u));
    if (operand == 0u) call(rt, ctx, guest::null_object_check, {0x08CACCECu});
    const u64 right = call_wide(rt, ctx, 0x08B1B668u, {operand + 0x14u});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, 0x08A337A8u, {frame.at(4u)});
    const u32 result = word(rt, frame.at(4u));
    if (result == 0u) call(rt, ctx, guest::null_object_check, {0x08CACCECu});
    const u64 total = left + right;
    const u64 value = call_wide(rt, ctx, 0x08B1B740u, {static_cast<u32>(total), static_cast<u32>(total >> 32)});
    const u32 low = static_cast<u32>(value), high = static_cast<u32>(value >> 32);
    put(rt, result + 0x18u, high);
    put(rt, result + 0x14u, low);
    give_pair(ctx, low >> 16, high >> 16);
    if (destination != frame.at(4u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Script method (-, self, argument count, argument array): calls 08A34FB8 on self's object with the value made from args[0] and
// a float taken from args[1] (1.0 when absent).
void func_08A36240(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    give(ctx, count < 2 ? 1u : 0u);
    float amount = 1.0f;
    if (count >= 2) {
        const u32 object = word(rt, args + 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEB8u});
        amount = float_method_089(rt, ctx, object);
    }
    const u32 object = word(rt, args);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEB8u});
    call_virtual(rt, ctx, object, 0xCu, {frame.at(8u), object});
    call(rt, ctx, 0x08A354ECu, {frame.at(4u), self});
    const u32 target = word(rt, frame.at(4u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CACF04u});
    call(rt, ctx, 0x08A34FB8u, {target, word(rt, frame.at(8u))}, {amount});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    const u32 text = word(rt, frame.at(8u));
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);  // the shared empty string
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// Constructor (self): base constructor, vtable 0x08CD17F0, a new block at +0x14 and at +0x18 the descriptor 0x08D77168, which
// is set up once (guard byte 0x08D77160).
void func_08A37B88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD17F0u);
    put(rt, self + 0x14u, call(rt, ctx, 0x08B62344u, {1u}));
    const u32 guard = 0x08D77160u;
    const u32 descriptor = 0x08D77168u;
    const bool ready = s8_at(rt, guard) != 0;
    give(ctx, 0x08D70000u);
    if (!ready && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, descriptor, 0x08CD1E30u);
        give(ctx, 0x08CD1E30u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, self + 0x18u, descriptor);
}

// Script method (destination holder, -, argument count, argument array) with two or more arguments: makes the integer
// first + f(second - first), where f is 0x08B1ECFC, and stores it in the destination.
void func_08A38304(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 2) return;
    call(rt, ctx, 0x08A85940u, {frame.at(8u), args});
    u32 object = word(rt, frame.at(8u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD294u});
    const u32 first = call(rt, ctx, 0x08A855E8u, {object});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, 0x08A85940u, {frame.at(4u), args + 4u});
    object = word(rt, frame.at(4u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD294u});
    const u32 span = call(rt, ctx, 0x08A855E8u, {object}) - first;
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    const float offset = call_float(rt, ctx, 0x08B1ECFCu, {}, {static_cast<float>(signed_of(span))});
    const float sum = offset + static_cast<float>(signed_of(first));
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), static_cast<u32>(gt::trunc_word(sum))});
    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Script method (destination holder, source, argument count, argument array): evaluates the source's curve (08B1EFBC) between
// two floats, args[0] and args[1] when given, else 0 and 1, and stores the answer as a float object in the destination.
void func_08A386E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    if (count >= 2) {
        call(rt, ctx, 0x08A87CD8u, {frame.at(0x14u), args});
        u32 object = word(rt, frame.at(0x14u));
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD2A4u});
        const float from = float_method_089(rt, ctx, object);
        call(rt, ctx, guest::holder_destroy, {frame.at(0x14u)});
        call(rt, ctx, 0x08A87CD8u, {frame.at(0x10u), args + 4u});
        object = word(rt, frame.at(0x10u));
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD2A4u});
        const float to = float_method_089(rt, ctx, object);
        call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
        call(rt, ctx, 0x08A38038u, {frame.at(8u), source});
        const u32 curve = word(rt, frame.at(8u));
        if (curve == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        const float answer = call_float(rt, ctx, 0x08B1EFBCu, {curve + 0x14u}, {from, to});
        call(rt, ctx, guest::new_float_object, {frame.at(0xCu)}, {answer});
        if (destination != frame.at(0xCu)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0xCu))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    } else {
        call(rt, ctx, 0x08A38038u, {frame.at(0u), source});
        const u32 curve = word(rt, frame.at(0u));
        if (curve == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        const float answer = call_float(rt, ctx, 0x08B1EFBCu, {curve + 0x14u}, {0.0f, 1.0f});
        call(rt, ctx, guest::new_float_object, {frame.at(4u)}, {answer});
        if (destination != frame.at(4u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(4u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// Script method (-, self, argument count, argument array): calls 08A38F98 on self's object with two floats: (0, 1) by default,
// (0, args[0]) with one argument, (args[0], args[1]) with two or more.
void func_08A392C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    float from = 0.0f;
    float to = 1.0f;
    if (count == 1) {
        const u32 object = word(rt, args);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD34Cu});
        to = float_method_089(rt, ctx, object);
    } else if (count >= 2) {
        u32 object = word(rt, args);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD34Cu});
        from = float_method_089(rt, ctx, object);
        object = word(rt, args + 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD34Cu});
        to = float_method_089(rt, ctx, object);
    }
    call(rt, ctx, 0x08A391F0u, {frame.at(0u), self});
    const u32 target = word(rt, frame.at(0u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD378u});
    call(rt, ctx, 0x08A38F98u, {target}, {from, to});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Writes the string (a1) into the object's (a0) 0x100-byte buffer at +0x14 (used count at +0x20, lock at +0x124), in pieces
// as room appears, sleeping between attempts; gives up after ten rounds.
void func_08A39E64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 text = argument(ctx, 1);
    const u32 lock = self + 0x124u;
    {
        GuestFrame frame(ctx, 0x30u);
        s32 remaining = signed_of(call(rt, ctx, guest::strlen, {text}));
        bool finished = false;
        for (u32 round = 0u; round < 10u && !finished; ++round) {
            const s32 room = signed_of(0x100u - word(rt, self + 0x20u));
            give(ctx, room < remaining ? 1u : 0u);
            if (room > 0) {
                if (room >= remaining) {
                    call(rt, ctx, guest::heap_lock, {lock});
                    call(rt, ctx, 0x08C1B60Cu, {self + 0x14u, text, static_cast<u32>(remaining)});
                    call(rt, ctx, guest::heap_unlock, {lock});
                    finished = true;
                    continue;
                }
                remaining -= room;
                const u32 size = static_cast<u32>(room);
                const u32 copy = call(rt, ctx, guest::malloc, {size});
                call(rt, ctx, 0x08B7C830u, {copy, text, size});
                call(rt, ctx, guest::heap_lock, {lock});
                call(rt, ctx, 0x08C1B60Cu, {self + 0x14u, copy, size});
                call(rt, ctx, guest::heap_unlock, {lock});
                call(rt, ctx, guest::free, {copy});
                text += size;
            }
            call(rt, ctx, 0x08B2E2B8u, {0x4E20u});
        }
        if (!finished) return;
    }
    tail_call(ctx, 0x08B2E2B8u, {0x4E20u});
}

// Script method (-, self, argument count, argument array): calls 08A3A4CC on self's object with the float of args[0]
// (0.0 without arguments).
void func_08A3AC40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    float amount = 0.0f;
    if (count > 0) {
        const u32 object = word(rt, args);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        amount = float_method_089(rt, ctx, object);
    }
    call(rt, ctx, 0x08A3A9D0u, {frame.at(0u), self});
    const u32 target = word(rt, frame.at(0u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    call(rt, ctx, 0x08A3A4CCu, {target}, {amount});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// (object, count, data, first holder, second holder): with count 0 resets the holders at +0x30 / +0x34 and returns 1; else,
// if the link at +0x18 exists, assigns the two holders, passes count and data to the link and returns 1; else returns 0.
void func_08A3B330(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 data = argument(ctx, 2);
    const u32 first_source = argument(ctx, 3);
    const u32 second_source = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 first_slot = object + 0x30u;
    const u32 second_slot = object + 0x34u;
    if (count == 0u) {
        call(rt, ctx, 0x08A76AACu, {frame.at(4u), 0x08CF6ED8u});
        if (first_slot != frame.at(4u)) call(rt, ctx, guest::holder_reset, {first_slot, word(rt, frame.at(4u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        call(rt, ctx, 0x08A76AACu, {frame.at(0u), 0x08CF6ED8u});
        if (second_slot != frame.at(0u)) call(rt, ctx, guest::holder_reset, {second_slot, word(rt, frame.at(0u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    } else {
        const u32 link = word(rt, object + 0x18u);
        give(ctx, 0u);
        if (link == 0u) return;
        if (first_slot != first_source) call(rt, ctx, guest::holder_reset, {first_slot, word(rt, first_source)});
        if (second_slot != second_source) call(rt, ctx, guest::holder_reset, {second_slot, word(rt, second_source)});
        call(rt, ctx, 0x08ABCBB4u, {link, count, data});
    }
    give(ctx, 1u);
}

} // namespace st_08A32678
} // namespace gt::game

GT_DECOMP(0x08A32678u, gt::game::st_08A32678::func_08A32678, gt::ReturnKind::Word);
GT_DECOMP(0x08A32BF4u, gt::game::st_08A32678::func_08A32BF4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3397Cu, gt::game::st_08A32678::func_08A3397C, gt::ReturnKind::Word);
GT_DECOMP(0x08A36240u, gt::game::st_08A32678::func_08A36240, gt::ReturnKind::Word);
GT_DECOMP(0x08A37B88u, gt::game::st_08A32678::func_08A37B88, gt::ReturnKind::Word);
GT_DECOMP(0x08A38304u, gt::game::st_08A32678::func_08A38304, gt::ReturnKind::Word);
GT_DECOMP(0x08A386E8u, gt::game::st_08A32678::func_08A386E8, gt::ReturnKind::Word);
GT_DECOMP(0x08A392C8u, gt::game::st_08A32678::func_08A392C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A39E64u, gt::game::st_08A32678::func_08A39E64, gt::ReturnKind::Word);
GT_DECOMP(0x08A3AC40u, gt::game::st_08A32678::func_08A3AC40, gt::ReturnKind::Word);
GT_DECOMP(0x08A3B330u, gt::game::st_08A32678::func_08A3B330, gt::ReturnKind::Word);
