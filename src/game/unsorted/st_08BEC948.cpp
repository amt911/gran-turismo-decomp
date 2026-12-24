// Structured rewrites of functions from 08BEC948 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BEC948 {

using namespace gt::game::structured;

namespace {

// Picks the function pointer at a pointer-to-member `adjust`/`function` applied to `object`: odd `adjust` selects a virtual
// entry from the vtable at word(object + (adjust >> 1)) offset by `function`, otherwise `function` is the plain address.
static u32 member_function_r422(Runtime &rt, u32 object, u32 adjust, u32 function) {
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    if ((adjust & 1u) != 0u) return word(rt, word(rt, target) + function);
    return function;
}

// Releases the reference-counted string whose characters start at `text`; the shared empty string (header 0x08D74FD0) is left
// alone. `scratch` is the stack slot the free routine takes.
static void release_string_r422(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Prepares through 0x08AA2A30(t0), makes two virtual calls from the self tables at +0x14/+0x18 and +0x1C/+0x20, copies the
// float pair the second returns into a stack holder, calls 0x08BE90D8(sp, sp+4), resets out from sp unless out == sp and
// destroys the stack holder.
void func_08BEC948(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 prepared = call(rt, ctx, 0x08AA2A30u, {argument(ctx, 4)});
    const u32 member = word(rt, self + 0x18u);
    const u32 object = word(rt, pointer);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    const u32 answer = call(rt, ctx, function, {target, member, adjust, function});
    const u32 second_member = word(rt, self + 0x20u);
    const u32 second_offset = word(rt, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(rt, word(rt, second_target) + second_offset) : second_offset;
    const u32 pair = call(rt, ctx, second_function, {second_target, prepared});
    put_float(rt, frame.at(4u), float_at(rt, pair));
    put_float(rt, frame.at(8u), float_at(rt, pair + 4u));
    call(rt, ctx, 0x08BE90D8u, {frame.at(0u), frame.at(4u)});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Makes a 0x2C-byte bound-call object (vtable 0x08CCE4F8) holding the three pairs of words `first`, `second` and `third`, wraps
// it in a counted pointer and hands that to 0x08A7C5C8 for `out`.
void func_08BF3EA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), out);
    const u32 record = frame.at(8u);
    const u32 first_low = word(rt, first), first_high = word(rt, first + 4u);
    const u32 second_low = word(rt, second);
    const u32 third_low = word(rt, third);
    const u32 second_high = word(rt, second + 4u);
    const u32 third_high = word(rt, third + 4u);
    call(rt, ctx, 0x08A69B3Cu, {record});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, record});
    put(rt, object, 0x08CCE4F8u);
    // Pointer-to-member first: a null low word drops the high word; otherwise both words are stored.
    const u32 first_high_stored = first_low != 0u ? first_high : 0u;
    put(rt, object + 0x18u, first_high_stored);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    put(rt, object + 0x28u, third_high);
    put(rt, object + 0x24u, third_low);
    call(rt, ctx, 0x08A69D68u, {record, first_low});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {out, frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer: a half that fits is
// parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated and each side merged by recursion.
void func_08BFA3E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const s32 len1 = signed_of(argument(ctx, 3));
    const s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const u32 size = argument(ctx, 6);
    const u32 extra = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), last);
    if (len2 < len1) {
        if (signed_of(size) < len2) {
            u32 first_cut, second_cut, new_middle;
            s32 left1, left2;
            if (len1 != 0) {
                left1 = len1 / 2;
                first_cut = first + left1 * 8u;
                second_cut = call(rt, ctx, 0x08BFA370u, {middle, last, first_cut});
                left2 = signed_of(second_cut - middle) >> 3;
            } else {
                left2 = len2 / 2;
                second_cut = middle + left2 * 8u;
                first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, second_cut});
                left1 = signed_of(first_cut - first) >> 3;
            }
            put(rt, frame.at(0u), second_cut);
            new_middle = call(rt, ctx, 0x08BFA134u,
                              {first_cut, middle, second_cut, static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
            const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                                   {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
            put(rt, frame.at(0u), second_cut);
            tail_call(ctx, 0x08BFA3E0u,
                      {moved, second_cut, last, static_cast<u32>(len1 - left1), static_cast<u32>(len2 - left2), buffer, size, moved});
            return;
        }
        u32 parked_end = buffer;
        const s32 count = signed_of(last - middle) >> 3;
        for (s32 i = 0; i < count; ++i, parked_end += 8u) {
            const u32 low = word(rt, middle + i * 8u), high = word(rt, middle + i * 8u + 4u);
            put(rt, parked_end, low);
            put(rt, parked_end + 4u, high);
        }
        tail_call(ctx, 0x08BF9C34u, {first, middle, buffer, parked_end, last, buffer, size, extra});
        return;
    }
    if (signed_of(size) >= len1) {
        u32 parked_end = buffer;
        const s32 count = signed_of(middle - first) >> 3;
        for (s32 i = 0; i < count; ++i, parked_end += 8u) {
            const u32 low = word(rt, first + i * 8u), high = word(rt, first + i * 8u + 4u);
            put(rt, parked_end, low);
            put(rt, parked_end + 4u, high);
        }
        tail_call(ctx, 0x08BF9DBCu, {buffer, parked_end, middle, last, first, buffer, size, extra});
        return;
    }
    u32 first_cut, second_cut, new_middle;
    s32 left1, left2;
    if (len1 != 0) {
        left1 = len1 / 2;
        first_cut = first + left1 * 8u;
        second_cut = call(rt, ctx, 0x08BFA370u, {middle, last, first_cut});
        left2 = signed_of(second_cut - middle) >> 3;
    } else {
        left2 = len2 / 2;
        second_cut = middle + left2 * 8u;
        first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, second_cut});
        left1 = signed_of(first_cut - first) >> 3;
    }
    put(rt, frame.at(0u), second_cut);
    new_middle = call(rt, ctx, 0x08BFA134u,
                      {first_cut, middle, second_cut, static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
    const u32 moved = call(rt, ctx, 0x08BFA3E0u,
                           {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
    put(rt, frame.at(0u), second_cut);
    tail_call(ctx, 0x08BFA3E0u,
              {moved, second_cut, last, static_cast<u32>(len1 - left1), static_cast<u32>(len2 - left2), buffer, size, moved});
}

// Evaluates two floats (0x08AA2898 on t0 and t0+4), calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1), then
// tail-calls the member at self+0x1C/+0x20 on its answer + (adjust >> 1) with (that pointer, t0, float1, float2).
// a0 = self, a1 = ? (unused), a2 = holder, t0 = source.
void func_08BFC0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 source = argument(ctx, 4);
    float first_value;
    float second_value;
    u32 target;
    u32 second;
    u32 object;
    {
        GuestFrame frame(ctx, 0x20u);
        first_value = call_float(rt, ctx, 0x08AA2898u, {source});
        second_value = call_float(rt, ctx, 0x08AA2898u, {source + 4u});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 function = word(rt, self + 0x14u);
        const u32 receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
        object = call_pointer(rt, ctx, member_function_r422(rt, receiver, adjust, function), {receiver, adjust, function});
        const u32 second_adjust = word(rt, self + 0x20u);
        const u32 second_function = word(rt, self + 0x1Cu);
        second = object + static_cast<u32>(signed_of(second_adjust) >> 1);
        target = member_function_r422(rt, second, second_adjust, second_function);
        give(ctx, target);
    }
    tail_call(ctx, target, {second, object, bits_of(first_value), bits_of(second_value)});
}

// Looks up the string at argument 1 in the tree of argument 0 (header at +4, root at +8; node key at +0x10, length at -0xC of
// the text). Returns the last node whose key is not above it, or the header if that node's key differs downwards or none is.
void func_08C00EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 header = tree + 4u;
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, tree + 8u);
    u32 best = header;
    if (node != 0u) {
        const u32 wanted = word(rt, key);
        while (node != 0u) {
            const u32 node_text = word(rt, node + 0x10u);
            const u32 node_length = word(rt, node_text - 0xCu);
            const u32 wanted_length = word(rt, wanted - 0xCu);
            put(rt, frame.at(4u), node_length);
            put(rt, frame.at(0u), wanted_length);
            const u32 common = wanted_length < node_length ? wanted_length : node_length;
            s32 order = signed_of(node_length - wanted_length);
            const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {node_text, wanted, common}));
            if (compared != 0) order = compared;
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                best = node;
                node = word(rt, node + 8u);
            }
        }
    }
    u32 result = header;
    if (best != header) {
        const u32 wanted = word(rt, key);
        const u32 wanted_length = word(rt, wanted - 0xCu);
        const u32 best_text = word(rt, best + 0x10u);
        const u32 node_length = word(rt, best_text - 0xCu);
        put(rt, frame.at(0u), wanted_length);
        put(rt, frame.at(4u), node_length);
        const u32 common = wanted_length < node_length ? wanted_length : node_length;
        s32 order = signed_of(wanted_length - node_length);
        const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {wanted, best_text, common}));
        if (compared != 0) order = compared;
        if (order >= 0) result = best;
    }
    give(ctx, result);
}

// Calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1) with (receiver, function, holder[0]), then the member at
// self+0x1C/+0x20 on its answer + (adjust >> 1) into the temporary at sp+4; builds a string from that temporary at sp+8
// (0x08BE9EEC), assigns it to `out` (holder_reset when different), destroys the string and releases the temporary.
// a0 = self, a1 = out, a2 = holder.
void func_08C05DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 function = word(rt, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(rt, ctx, member_function_r422(rt, receiver, adjust, function), {receiver, function, object});
    const u32 second_adjust = word(rt, self + 0x20u);
    const u32 second_function = word(rt, self + 0x1Cu);
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    call_pointer(rt, ctx, member_function_r422(rt, second_receiver, second_adjust, second_function),
                 {frame.at(4u), second_receiver, answer});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, guest::holder_reset, {output, word(rt, frame.at(8u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    release_string_r422(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

} // namespace st_08BEC948
} // namespace gt::game

GT_DECOMP(0x08BEC948u, gt::game::st_08BEC948::func_08BEC948, gt::ReturnKind::Word);
GT_DECOMP(0x08BF3EA4u, gt::game::st_08BEC948::func_08BF3EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA3E0u, gt::game::st_08BEC948::func_08BFA3E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BFC0C4u, gt::game::st_08BEC948::func_08BFC0C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C00EB8u, gt::game::st_08BEC948::func_08C00EB8, gt::ReturnKind::Word);
GT_DECOMP(0x08C05DACu, gt::game::st_08BEC948::func_08C05DAC, gt::ReturnKind::Word);
