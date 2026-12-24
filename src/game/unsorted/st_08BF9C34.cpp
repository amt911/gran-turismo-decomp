// Structured rewrites of functions from 08BF9C34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF9C34 {

using namespace gt::game::structured;

namespace {

// Copies `count` 8-byte elements backward from `end` to `out` (out - 8*(count-1) ... out); returns the lowest address written.
static u32 copy_backward_664(Runtime &rt, u32 end, u32 out, s32 count) {
    for (s32 index = 0; index < count; ++index) {
        out -= 8u;
        end -= 8u;
        const u32 low = word(rt, end), high = word(rt, end + 4u);
        put(rt, out, low);
        put(rt, out + 4u, high);
    }
    return out;
}

// Picks the function pointer at a pointer-to-member `adjust`/`function` applied to `object`: odd `adjust` selects a virtual
// entry from the vtable at word(object + (adjust >> 1)) offset by `function`, otherwise `function` is the plain address.
static u32 member_function_664(Runtime &rt, u32 object, u32 adjust, u32 function) {
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    if ((adjust & 1u) != 0u) return word(rt, word(rt, target) + function);
    return function;
}

// Releases the reference-counted string whose characters start at `text`; the shared empty string (header 0x08D74FD0) is left
// alone. `scratch` is the stack slot the free routine takes.
static void release_string_664(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Merges two sorted ranges of 8-byte elements (a pointer and a word) into `out` (t0) from the back: the element with the
// larger object key (+0x134) goes last, equal keys compare the second word (signed). a0/a1 first range, a2/a3 second, t0 out;
// returns the start of the output.
void func_08BF9C34(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_begin = argument(ctx, 0);
    const u32 first_end = argument(ctx, 1);
    const u32 second_begin = argument(ctx, 2);
    const u32 second_end = argument(ctx, 3);
    u32 destination = argument(ctx, 4);
    if (first_begin == first_end) {
        give(ctx, copy_backward_664(rt, second_end, destination, static_cast<s32>(second_end - second_begin) >> 3));
        return;
    }
    if (second_begin == second_end) {
        give(ctx, copy_backward_664(rt, first_end, destination, static_cast<s32>(first_end - first_begin) >> 3));
        return;
    }
    u32 first_last = first_end - 8u;
    u32 second_last = second_end - 8u;
    for (;;) {
        const u32 second_object = word(rt, second_last);
        const u32 first_object = word(rt, first_last);
        const s32 second_key = signed_of(word(rt, second_object + 0x134u));
        const s32 first_key = signed_of(word(rt, first_object + 0x134u));
        bool take_first;
        if (second_key < first_key) {
            take_first = true;
        } else if (first_key < second_key) {
            take_first = false;
        } else {
            take_first = signed_of(word(rt, second_last + 4u)) < signed_of(word(rt, first_last + 4u));
        }
        if (take_first) {
            const u32 low = word(rt, first_last), high = word(rt, first_last + 4u);
            destination -= 8u;
            put(rt, destination, low);
            put(rt, destination + 4u, high);
            if (first_last == first_begin) {
                const u32 rest_end = second_last + 8u;
                give(ctx, copy_backward_664(rt, rest_end, destination, static_cast<s32>(rest_end - second_begin) >> 3));
                return;
            }
            first_last -= 8u;
        } else {
            const u32 low = word(rt, second_last), high = word(rt, second_last + 4u);
            destination -= 8u;
            put(rt, destination, low);
            put(rt, destination + 4u, high);
            if (second_last == second_begin) {
                const u32 rest_end = first_last + 8u;
                give(ctx, copy_backward_664(rt, rest_end, destination, static_cast<s32>(rest_end - first_begin) >> 3));
                return;
            }
            second_last -= 8u;
        }
    }
}

// Merges two sorted ranges of 8-byte elements forward into `out` (t0): the element with the smaller object key (+0x134)
// goes first, equal keys compare the second word (signed). a0/a1 first range, a2/a3 second, t0 out; returns the end of the
// output.
void func_08BF9DBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_end = argument(ctx, 1);
    const u32 second_end = argument(ctx, 3);
    u32 first = argument(ctx, 0);
    u32 second = argument(ctx, 2);
    u32 out = argument(ctx, 4);
    while (first != first_end && second != second_end) {
        const u32 second_object = word(rt, second);
        const u32 first_object = word(rt, first);
        const s32 second_key = signed_of(word(rt, second_object + 0x134u));
        const s32 first_key = signed_of(word(rt, first_object + 0x134u));
        bool take_second;
        if (second_key < first_key) {
            take_second = true;
        } else if (first_key < second_key) {
            take_second = false;
        } else {
            take_second = signed_of(word(rt, second + 4u)) < signed_of(word(rt, first + 4u));
        }
        if (take_second) {
            put(rt, out, second_object);
            put(rt, out + 4u, word(rt, second + 4u));
            second += 8u;
        } else {
            put(rt, out, first_object);
            put(rt, out + 4u, word(rt, first + 4u));
            first += 8u;
        }
        out += 8u;
    }
    for (s32 count = static_cast<s32>(first_end - first) >> 3; count > 0; --count) {
        const u32 low = word(rt, first), high = word(rt, first + 4u);
        put(rt, out, low);
        put(rt, out + 4u, high);
        first += 8u;
        out += 8u;
    }
    for (s32 count = static_cast<s32>(second_end - second) >> 3; count > 0; --count) {
        const u32 low = word(rt, second), high = word(rt, second + 4u);
        put(rt, out, low);
        put(rt, out + 4u, high);
        second += 8u;
        out += 8u;
    }
    give(ctx, out);
}

// Tail-calls virtual slot +0x38 of the object at a0.
void func_08BFD3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x38u);
    give(ctx, table);
    tail_call(ctx, target, {});
}

} // namespace st_08BF9C34
} // namespace gt::game

GT_DECOMP(0x08BF9C34u, gt::game::st_08BF9C34::func_08BF9C34, gt::ReturnKind::Word);
GT_DECOMP(0x08BF9DBCu, gt::game::st_08BF9C34::func_08BF9DBC, gt::ReturnKind::Word);
GT_DECOMP(0x08BFD3F0u, gt::game::st_08BF9C34::func_08BFD3F0, gt::ReturnKind::Word);
