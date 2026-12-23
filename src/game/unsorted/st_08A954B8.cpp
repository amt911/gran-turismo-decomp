// Structured rewrites of functions from 08A954B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A954B8 {

using namespace gt::game::structured;

namespace {

// The object held at `operand`, asked through its virtual +0x3C; a null one is reported first.
static u32 operand_value_101(Runtime &rt, AllegrexContext &ctx, u32 operand) {
    const u32 object = word(rt, operand);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2328u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

// Copies an 8-byte value to `to`, leaving its two words in `low` and `high`.
static void copy_pair_101(Runtime &rt, u32 from, u32 to, u32 &low, u32 &high) {
    low = word(rt, from);
    high = word(rt, from + 4u);
    put(rt, to, low);
    put(rt, to + 4u, high);
}

} // namespace

// Comparison method (self, out, -, args): when both objects answer the same through virtual +0xD8, their virtual +0xDC data is compared
// over that size and `out` gets a boolean object "they differ"; when the sizes differ it gets true.
void func_08A954B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), out = argument(ctx, 1), args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 size = call_virtual(rt, ctx, self, 0xD8u, {self});
    u32 other = word(rt, args);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
    if (size != call_virtual(rt, ctx, other, 0xD8u, {other})) {
        const u32 holder = frame.at(0u);
        call(rt, ctx, guest::new_bool_object, {holder, 1u});
        if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    const u32 data = call_virtual(rt, ctx, self, 0xDCu, {self, 0u});
    other = word(rt, args);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
    const u32 other_data = call_virtual(rt, ctx, other, 0xDCu, {other, 0u});
    const u32 length = call_virtual(rt, ctx, self, 0xD8u, {self});
    const u32 order = call(rt, ctx, guest::memcmp, {data, other_data, length});
    const u32 holder = frame.at(4u);
    call(rt, ctx, guest::new_bool_object, {holder, order != 0u ? 1u : 0u});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Sets up `object`: runs its virtual +0x108 with a temporary string, stores a new weakly held handle at +0x38, then registers two
// handlers and seven named members, each given by an 8-byte value.
void func_08A957C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB21BCu, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A955F8u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A94DE0u});

    // Two members take a pair of 8-byte values each, passed by address with the two high words after them.
    u32 first_low = 0u, first_high = 0u, second_low = 0u, second_high = 0u;
    copy_pair_101(rt, 0x08C8F80Cu, frame.at(0x48u), first_low, first_high);
    copy_pair_101(rt, 0x08C8F804u, frame.at(0x40u), second_low, second_high);
    call(rt, ctx, 0x08C2CB68u, {object, 0x08CB21C8u, frame.at(0x48u), frame.at(0x40u), first_high, second_high});
    copy_pair_101(rt, 0x08C8F7FCu, frame.at(0x38u), first_low, first_high);
    copy_pair_101(rt, 0x08C8F7F4u, frame.at(0x30u), second_low, second_high);
    call(rt, ctx, 0x08C2CB68u, {object, 0x08CB21D0u, frame.at(0x38u), frame.at(0x30u), first_high, second_high});

    // The rest take one value: its address, low word and high word.
    struct Member {
        u32 source, name, slot, registrar;
    };
    static constexpr Member members[] = {
        {0x08C8F7ECu, 0x08CB21D8u, 0x28u, 0x08C2D520u},
        {0x08C8F7E4u, 0x08CB21E0u, 0x20u, 0x08C2D384u},
        {0x08C8F7DCu, 0x08CF6FD0u, 0x18u, 0x08C2D1E8u},
        {0x08C8F7D4u, 0x08CF6FC0u, 0x10u, 0x08C2D1E8u},
        {0x08C8F7CCu, 0x08CF6F9Cu, 0x8u, 0x08C2D1E8u},
    };
    for (const Member &member : members) {
        u32 low = 0u, high = 0u;
        copy_pair_101(rt, member.source, frame.at(member.slot), low, high);
        give(ctx, member.source);
        call(rt, ctx, member.registrar, {object, member.name, frame.at(member.slot), low, high});
    }
}

// Allocates a 0x18-byte object, constructs it from the signed byte in a1 and hands it to `self` (a0) through 0x08A76AB4.
void func_08A96060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 number = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A95AACu, {block, number});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// Method (self, out, -, args): passes self's signed byte at +0x14 and the number args[0] answers (virtual +0x34) to 0x08B67720,
// and gives `out` an integer object with the truncated result.
void func_08A9661C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), out = argument(ctx, 1), args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float number = static_cast<float>(s8_at(rt, self + 0x14u));
    const u32 other = word(rt, args);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB21E8u});
    const s32 other_number = signed_of(call_virtual(rt, ctx, other, 0x34u, {other}));
    const float answer = call_float(rt, ctx, 0x08B67720u, {}, {number, static_cast<float>(other_number)});
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {holder, static_cast<u32>(gt::trunc_word(answer))});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Method (result, -, args): makes a boolean object from what args[0] answers through virtual +0x30, hands it to `result`
// and returns `result`.
void func_08A97ACC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0), args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, args);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2298u});
    const u32 answer = call_virtual(rt, ctx, object, 0x30u, {object});
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {holder, answer});
    call(rt, ctx, 0x08A76ABCu, {result, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, result);
}

// Sets up `object`: runs its virtual +0x108 with a temporary string, stores a new weakly held handle at +0x38, registers three
// handlers and then each entry of a constant table of 0xC-byte entries, up to the sentinel. Returns the sentinel.
void func_08A97FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB2310u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A97C30u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A978D4u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB2318u, 0x08A974C8u, 0x08A974C8u});

    const u32 table = frame.at(8u);
    for (u32 offset = 0u; offset < 0x60u; offset += 4u) put(rt, table + offset, word(rt, 0x08C8F98Cu + offset));
    for (u32 entry = table; word(rt, word(rt, entry)) != word(rt, 0x08CF6FDCu); entry += 0xCu) {
        call(rt, ctx, 0x08C2DB60u, {object, word(rt, entry), entry + 4u});
    }
    give(ctx, word(rt, 0x08CF6FDCu));
}

// Binary search over the items at table+0x14, indices [t0, t1), for the 64-bit key a3:a2 that each item answers through
// virtual +0x50. Returns the index, or -1.
void func_08A986F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 key_low = argument(ctx, 2), key_high = argument(ctx, 3);
    u32 first = argument(ctx, 4), last = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    while (first != last) {
        const u32 middle = first + static_cast<u32>(signed_of(last - first) / 2);
        const u32 item = word(rt, word(rt, table + 0x14u) + middle * 4u);
        if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2328u});
        const u32 low = call_virtual(rt, ctx, item, 0x50u, {item});
        const u32 high = given_high(ctx);
        if (low == key_low && high == key_high) {
            give(ctx, middle);
            return;
        }
        if (key_high < high || (key_high == high && key_low < low)) {
            last = middle;
        } else {
            first = middle + 1u;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Method (out, -, mode, args): calls 0x08A99CB0 on a temporary object with up to two numbers taken from args[1] and args[2]
// as `mode` (1-3) says, and gives `out` an integer object with the result (-1 for any other mode).
void func_08A99E1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), mode = argument(ctx, 2), args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    u32 value = 0xFFFFFFFFu;
    if (mode == 2u) {
        const u32 source = frame.at(8u);
        call(rt, ctx, 0x08A98674u, {source});
        const u32 target = word(rt, source);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB23CCu});
        const u32 first = operand_value_101(rt, ctx, args + 4u);
        value = call(rt, ctx, 0x08A99CB0u, {target, args, first, 0xFFFFFFFFu});
        call(rt, ctx, guest::holder_destroy, {source});
    } else if (mode == 3u) {
        const u32 source = frame.at(4u);
        call(rt, ctx, 0x08A98674u, {source});
        const u32 target = word(rt, source);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB23CCu});
        const u32 first = operand_value_101(rt, ctx, args + 4u);
        const u32 second = operand_value_101(rt, ctx, args + 8u);
        value = call(rt, ctx, 0x08A99CB0u, {target, args, first, second});
        call(rt, ctx, guest::holder_destroy, {source});
    } else if (mode == 1u) {
        const u32 source = frame.at(0xCu);
        call(rt, ctx, 0x08A98674u, {source});
        const u32 target = word(rt, source);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB23CCu});
        value = call(rt, ctx, 0x08A99CB0u, {target, args, 0u, 0xFFFFFFFFu});
        call(rt, ctx, guest::holder_destroy, {source});
    }
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {holder, value});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Refills the vector of smart pointers at self+0x14 from the object at *a1: resizes it to the count of virtual +0x7C, then
// sets each element to what virtual +0x84 makes for its index.
void func_08A9ACC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2328u});
    const u32 count = call_virtual(rt, ctx, object, 0x7Cu, {object});
    const u32 elements = self + 0x14u;
    const u32 blank = frame.at(0u);
    call(rt, ctx, 0x08A76AA0u, {blank});
    const u32 begin = word(rt, elements);
    const u32 end = word(rt, elements + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (count < size) {
        call(rt, ctx, 0x08B85798u, {elements, begin + count * 4u, end});
    } else {
        call(rt, ctx, 0x08B85F30u, {elements, end, count - size, blank});
    }
    call(rt, ctx, guest::holder_destroy, {blank});

    const u32 item = frame.at(4u);
    for (u32 index = 0u; index != count; ++index) {
        object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2328u});
        call_virtual(rt, ctx, object, 0x84u, {item, object, index});
        const u32 element = word(rt, elements) + index * 4u;
        give(ctx, element);
        if (element != item) call(rt, ctx, guest::holder_reset, {element, word(rt, item)});
        call(rt, ctx, guest::holder_destroy, {item});
    }
}

// (destination, owner, target*, source*, three more): if the object at target's +0x30 has a non-empty list, links the two objects
// and has 0x08A64008 build a result that is assigned to `destination`, which is returned.
void func_08A9C1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0), owner = argument(ctx, 1);
    const u32 target = argument(ctx, 2), source = argument(ctx, 3);
    const u32 first_extra = argument(ctx, 4), second_extra = argument(ctx, 5), third_extra = argument(ctx, 6);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08A76AA0u, {destination});
    u32 receiver = word(rt, target);
    if (receiver == 0u) {
        give(ctx, destination);
        return;
    }
    const u32 list_owner = word(rt, receiver + 0x30u);
    if (list_owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2580u});
    const u32 list_begin = word(rt, list_owner + 0x1Cu);
    const u32 list_end = word(rt, list_owner + 0x20u);
    if ((signed_of(list_end - list_begin) >> 2) == 0) {
        give(ctx, destination);
        return;
    }
    u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2570u});
    if (call(rt, ctx, 0x08A7BDBCu, {object}) == 0u) {
        object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2570u});
        call(rt, ctx, 0x08A7BE18u, {object, word(rt, owner + 0x34u)});
    }
    receiver = word(rt, target);
    if (receiver == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2588u});
    call(rt, ctx, 0x08A90BF4u, {receiver, word(rt, source)});

    const u32 context = frame.at(4u);
    call(rt, ctx, 0x08A62AB8u, {context});
    const u32 block = word(rt, context);
    if (block == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2590u});
    const u32 built = frame.at(0u);
    call(rt, ctx, 0x08A64008u, {built, block, target, first_extra, second_extra, third_extra});
    if (destination != built) call(rt, ctx, guest::holder_reset, {destination, word(rt, built)});
    call(rt, ctx, guest::holder_destroy, {built});
    call(rt, ctx, guest::holder_destroy, {context});
    give(ctx, destination);
}

} // namespace st_08A954B8
} // namespace gt::game

GT_DECOMP(0x08A954B8u, gt::game::st_08A954B8::func_08A954B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A957C4u, gt::game::st_08A954B8::func_08A957C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A96060u, gt::game::st_08A954B8::func_08A96060, gt::ReturnKind::Word);
GT_DECOMP(0x08A9661Cu, gt::game::st_08A954B8::func_08A9661C, gt::ReturnKind::Word);
GT_DECOMP(0x08A97ACCu, gt::game::st_08A954B8::func_08A97ACC, gt::ReturnKind::Word);
GT_DECOMP(0x08A97FF8u, gt::game::st_08A954B8::func_08A97FF8, gt::ReturnKind::Word);
GT_DECOMP(0x08A986F4u, gt::game::st_08A954B8::func_08A986F4, gt::ReturnKind::Word);
GT_DECOMP(0x08A99E1Cu, gt::game::st_08A954B8::func_08A99E1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A9ACC8u, gt::game::st_08A954B8::func_08A9ACC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A9C1C0u, gt::game::st_08A954B8::func_08A9C1C0, gt::ReturnKind::Word);
