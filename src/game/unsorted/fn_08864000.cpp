// Functions from 08864000 on, in address order.
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088646E4u, func_088646E4, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    {
        Frame frame(game, 0x10u);
        func_08863D8C(game, word(game, self), a1, a2, a3, a4, a5);
    }
    const u32 child = word(game, self);
    func_088D8F8C(game, word(game, child + 0x5ACu), child + 0x44A0u);
}

// Scales the two strides by a1 and tail calls.
GT_FUNCTION(0x08864718u, func_08864718, Void, (Game &game, u32 self, u32 index)) {
    const u32 first = word(game, self + 0x6Cu);
    const u32 third = word(game, self + 0x7Cu);
    const u32 fourth = word(game, self + 0x80u);
    const u32 second = word(game, self + 0x70u);
    func_08863D8C(game, self, index, first * index, second, index * third, fourth);
}

GT_FUNCTION(0x08864A40u, func_08864A40, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_0886473C(game, word(game, self));
    }
    const u32 child = word(game, self);
    func_088D8F8C(game, word(game, child + 0x5ACu), child + 0x44A0u);
}

// 0x08864A74 (a0 = object): a teardown — 0x088D9B1C on the word at +0x5AC of the object's first word with a1 = 1,
// then four calls on the object, then 0x0885F428 on it (a tail call).
GT_FUNCTION(0x08864A74u, func_08864A74, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088D9B1C(game, word(game, word(game, self) + 0x5ACu), 1u);
    func_0885E4AC(game, self);
    func_08864A40(game, self);
    func_08863D58(game, self);
    func_0885F3C8(game, self);
    frame.close();
    func_0885F428(game, self);
}

GT_FUNCTION(0x088659D0u, func_088659D0, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    {
        Frame frame(game, 0x10u);
        func_08864B60(game, word(game, self), a1, a2, a3);
    }
    const u32 child = word(game, self);
    func_088D8CA8(game, word(game, child + 0x5ACu), child + 0x44DCu);
}

// 08865DB8: allocates 0x46B0 bytes, runs the initialiser on the object, stores it at self, then fills the vtable slot
// once under the guard byte at 0x08D75228. Its own body: the last `lui $v0` leaves the high half of the slot address
// (0x08D70000), not 0x000A0000, and that value is v0 on the guard-already-set exit.
GT_FUNCTION(0x08865DB8u, func_08865DB8, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    const u32 guard = 0x08D75228u;
    const u32 slot = 0x08D75260u;
    const u32 obj = static_cast<u32>(func_08B62344(game, 0x46B0u));
    func_08B907F8(game, obj);
    put(game, self, obj);
    result = 0x08D70000u;
    if (s8_at(game, guard) == 0) {
        answer = static_cast<u32>(func_08B6441C(game, guard)); result = answer;
        if (answer != 0u) {
            put(game, slot, 0x08CBF598u);
            result = static_cast<u32>(func_08B64494(game, guard));
        }
    }
    put(game, self + 4u, slot);
    return result;
}

// func_08865E94 with other constants:
GT_FUNCTION(0x08865E54u, func_08865E54, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF5D8u);
    put(game, self + 20u, 0xFFFFFFFFu);
    put8(game, self + 25u, 1u);
    put8(game, self + 36u, 0u);
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    put8(game, self + 24u, 1u);
    put(game, self + 28u, 0u);
    put(game, self + 32u, 0u);
}

// func_08865E94(this): vtable 0x08CBF5D8, +0x14 = -1, the bytes and words set to their start values.
GT_FUNCTION(0x08865E94u, func_08865E94, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF5D8u);
    put(game, self + 20u, 0xFFFFFFFFu);
    put8(game, self + 25u, 1u);
    put8(game, self + 36u, 0u);
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    put8(game, self + 24u, 1u);
    put(game, self + 28u, 0u);
    put(game, self + 32u, 0u);
}

GT_FUNCTION(0x08865ED4u, func_08865ED4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF5D8u);
    return 0x08CBF5D8u;
}

GT_FUNCTION(0x08865EE4u, func_08865EE4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF5D8u);
    return 0x08CBF5D8u;
}

GT_FUNCTION(0x08865EF4u, func_08865EF4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF5D8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08865F30u, func_08865F30, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0x10u, 0u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0xCu, 0u);
}

GT_FUNCTION(0x08865F44u, func_08865F44, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 24u);
}

GT_FUNCTION(0x08865F4Cu, func_08865F4C, Void, (Game &game, u32 self)) {
    put8(game, self + 24u, 0u);
}

GT_FUNCTION(0x08865F54u, func_08865F54, Void, (Game &game, u32 a0)) {
    put8(game, a0 + 24u, 1u);
}

GT_FUNCTION(0x08865F60u, func_08865F60, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 25u);
}

GT_FUNCTION(0x08865F68u, func_08865F68, Void, (Game &game, u32 self)) {
    put8(game, self + 25u, 0u);
}

GT_FUNCTION(0x08865F70u, func_08865F70, Void, (Game &game, u32 a0)) {
    put8(game, a0 + 25u, 1u);
}

// func_08866174() -> func_088666E8() + func_088A57FC() + 2 x func_088975C8(): a buffer size.
GT_FUNCTION(0x08866174u, func_08866174, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 a = func_088666E8(game);
    const u32 b = func_088A57FC(game);
    const u32 c = func_088975C8(game);
    return a + b + (c << 1);
}

// 0x088662A8 (a0 = object, a1, a2 = arguments): builds a value object at sp through func_088A79AC / func_088A6AB4, runs
// func_088975D0 twice on it under the lock 0x08CE2DCC, destroys the temporaries and returns func_088A7548's v0.
GT_FUNCTION(0x088662A8u, func_088662A8, Word, (Game &game, u32 self, u32 a1in, u32 a2in)) {
    Frame frame(game, 0x60u);
    const u32 sp = frame.at(0u);
    const u32 s2 = frame.at(8u);
    gt_libc_memset(game, self, 0u, a1in);
    gt_libc_page_heap_heap_lock(game, 0x08CE2DCCu);
    func_088666E8(game);
    const u32 obj = func_08866830(game, a2in, self);
    func_088A79AC(game, sp, 0u);
    const u32 answer = func_088A6AB4(game, sp, obj);
    u32 s1 = answer;
    func_08897B8C(game, s2);
    CarDriverParameter_set_type(game, s2, 0xFFFFFFFFu);
    for (int n = 2; n > 0; --n) s1 = func_088975D0(game, s2, s1);
    gt_libc_page_heap_heap_unlock(game, 0x08CE2DCCu);
    func_088978B4(game, s2);
    return func_088A7548(game, sp);
}

GT_FUNCTION(0x08866380u, func_08866380, Void, (Game &game, u32 self)) {
    put(game, self, 0u);
}

// func_08866388(this): +0x0 = 0. func_08865F70 / func_08865F54(this): the byte +0x19 / +0x18 = 1.
GT_FUNCTION(0x08866388u, func_08866388, Void, (Game &game, u32 a0)) {
    put(game, a0, 0u);
}

GT_FUNCTION(0x08866390u, func_08866390, Void, (Game &)) {
}

GT_FUNCTION(0x08866398u, func_08866398, Void, (Game &)) {
}

// func_088663A0(this): func_08866174(this) -> n; +0x0 = func_08B2B5E0(n << 6); the 64 words from +0x4 = -1.
GT_FUNCTION(0x088663A0u, func_088663A0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 n = func_08866174(game);
    put(game, self, func_08B2B5E0(game, n << 6));
    for (u32 k = 0u; k < 64u; ++k) put(game, self + 4u + 4u * k, 0xFFFFFFFFu);
}

GT_FUNCTION(0x088663ECu, func_088663EC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_free(game, word(game, self));
    put(game, self, 0u);
    for (u32 slot = 1u; slot <= 0x40u; ++slot) put(game, self + slot * 4u, 0xFFFFFFFFu);
}

// func_08866434(this, n) -> for n < 64 with the base +0x0 set: slot n (+0x4 + 4 n) = n, and the result is
// base + n x func_08866174(); else 0.
GT_FUNCTION(0x08866434u, func_08866434, Word, (Game &game, u32 self, u32 n)) {
    const u32 base = word(game, self);
    if (base == 0u || n >= 64u) return 0u;
    put(game, self + 4u * n + 4u, n);
    Frame frame(game, 0x10u);
    const u32 size = func_08866174(game);
    return base + n * size;
}

// func_08866654(this, const char *name): the 17-byte name field +0x22 cleared, then up to 16 characters of
// name copied in (func_08B7C830).
GT_FUNCTION(0x08866654u, func_08866654, Void, (Game &game, u32 a0, u32 name)) {
    const u32 field = a0 + 34u;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_memset(game, field, 0u, 17u);
    }
    if (name == 0u) return;
    func_08B7C830(game, field, name, 16u);
}

// func_088666B4(this, n): clears the four bytes +0x1C..+0x1F, then with n, func_08B7C830(this + 0x1C, n, 4)
// (tail call).
GT_FUNCTION(0x088666B4u, func_088666B4, Void, (Game &game, u32 self, u32 a1)) {
    for (u32 k = 0u; k < 4u; ++k) put8(game, self + 28u + k, 0u);
    if (a1 == 0u) return;
    func_08B7C830(game, self + 28u, a1, 4u);
}

GT_FUNCTION(0x088666E8u, func_088666E8, Word, (Game &)) {
    return 48u;
}

// 0x088666F0: copies the record at a1 into a0: words and bytes field by field, a 16-byte block from +0x18 to +0x22 after func_08B36018
// clears +0x22..+0x32, +0x1C..+0x1F from the word at +0x28, func_08B36018 on +0x20 (fill -1, 2 bytes), then the bytes +0x2C and +0x2D
// go to +0x20 and +0x21. Returns a1 + 0x30 (v0), with v1 the byte at +0x2C.
GT_FUNCTION(0x088666F0u, func_088666F0, Word, (Game &game, u32 dst, u32 src)) {
    Frame frame(game, 0x20u);
    put(game, dst, word(game, src));
    put(game, dst + 0x4u, word(game, src + 0x4u));
    for (u32 i = 0; i < 4u; ++i) put8(game, dst + 0x8u + i, u8_at(game, src + 0x8u + i));
    const u32 high = word(game, src + 0x10u);
    const u32 low = word(game, src + 0xCu);
    put(game, dst + 0x14u, high);
    put(game, dst + 0x10u, low);
    put(game, dst + 0x18u, word(game, src + 0x14u));
    gt_libc_memset(game, dst + 0x22u, 0u, 0x11u);
    u8 block[16];
    for (u32 i = 0; i < 16u; ++i) block[i] = u8_at(game, src + 0x18u + i);
    for (u32 i = 0; i < 16u; ++i) put8(game, dst + 0x22u + i, block[i]);
    for (u32 i = 0; i < 4u; ++i) put8(game, dst + 0x1Cu + i, 0u);
    put(game, dst + 0x1Cu, word(game, src + 0x28u));
    gt_libc_memset(game, dst + 0x20u, 0xFFFFFFFFu, 2u);
    const u32 byte2C = u8_at(game, src + 0x2Cu);
    put8(game, dst + 0x20u, byte2C);
    put8(game, dst + 0x21u, u8_at(game, src + 0x2Du));
    return src + 0x30u;
}

// Copies the record at a0 to a1: words at +0x0, +0x4, +0x10, +0x14, +0x18 (to +0x0, +0x4, +0xC, +0x10, +0x14), bytes at +0x8..+0xB,
// the 16 bytes at +0x22 to +0x18, the word at +0x1C to +0x28, and the bytes at +0x20, +0x21 to +0x2C, +0x2D. v0 = a1 + 0x30, v1 = byte +0x21.
GT_FUNCTION(0x08866830u, func_08866830, Word, (Game &game, u32 src, u32 dst)) {
    put(game, dst, word(game, src));
    put(game, dst + 4u, word(game, src + 4u));
    for (u32 i = 8u; i <= 0xBu; ++i) put8(game, dst + i, u8_at(game, src + i));
    const u32 w10 = word(game, src + 0x10u);
    const u32 w14 = word(game, src + 0x14u);
    put(game, dst + 0xCu, w10);
    put(game, dst + 0x10u, w14);
    put(game, dst + 0x14u, word(game, src + 0x18u));
    u8 block[16];
    for (u32 i = 0; i < 16u; ++i) block[i] = u8_at(game, src + 0x22u + i);
    for (u32 i = 0; i < 16u; ++i) put8(game, dst + 0x18u + i, block[i]);
    put(game, dst + 0x28u, word(game, src + 0x1Cu));
    put8(game, dst + 0x2Cu, u8_at(game, src + 0x20u));
    const u32 flag_byte = static_cast<u32>(u8_at(game, src + 0x21u));
    put8(game, dst + 0x2Du, flag_byte);
    return dst + 0x30u;
}

GT_FUNCTION(0x088668F0u, func_088668F0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088668F8u, func_088668F8, Void, (Game &)) {
}

GT_FUNCTION(0x08866900u, func_08866900, Void, (Game &)) {
}

GT_FUNCTION(0x08866908u, func_08866908, Void, (Game &)) {
}

GT_FUNCTION(0x08866910u, func_08866910, Void, (Game &)) {
}

// func_08866918(): nothing.
GT_FUNCTION(0x08866918u, func_08866918, Void, (Game &)) {
}

// func_08866920(this): func_0888A24C(this + 0x4584), then func_08B52D90(1).
GT_FUNCTION(0x08866920u, func_08866920, Word, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        (void)func_0888A24C(game, a0 + 0x4584u);
    }
    return func_08B52D90(game, 1u);
}

GT_FUNCTION(0x08866940u, func_08866940, Void, (Game &)) {
}

GT_FUNCTION(0x08866948u, func_08866948, Void, (Game &)) {
}

GT_FUNCTION(0x08866950u, func_08866950, Void, (Game &)) {
}

GT_FUNCTION(0x08866958u, func_08866958, Void, (Game &)) {
}

GT_FUNCTION(0x08866960u, func_08866960, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08866968u, func_08866968, Void, (Game &)) {
}

GT_FUNCTION(0x08866970u, func_08866970, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 16332u);
}

GT_FUNCTION(0x08866978u, func_08866978, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 16332u, value);
}

GT_FUNCTION(0x088669D4u, func_088669D4, Word, (Game &)) {
    return 0u;
}

// 0x088669DC: v0 = func_088669D4(the word at +0).
GT_FUNCTION(0x088669DCu, func_088669DC, Word, (Game &game, u32)) {
    Frame frame(game, 0x10u);
    return func_088669D4(game);
}

GT_FUNCTION(0x08866A9Cu, func_08866A9C, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0);
    kept_v1 = word(game, answer + 0x5ACu);
    return kept_v1 != 0u ? answer + 0x45D4u : 0u;
}

// 0x08866AB0 (a0, a1, a2): first = 0x08866A9C(a0, a1, a2); 0 returns 0. second = slot 0x1C of first's vtable (first, a2);
// 0 returns 0. Then slot 0x10 of second's vtable (second, a1); v0 = 1.
GT_FUNCTION(0x08866AB0u, func_08866AB0, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 first = func_08866A9C(game, self);
    if (first == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 second = call_address(game, word(game, word(game, first) + 0x1Cu), {first, a2}).v0;
    if (second == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    call_address(game, word(game, word(game, second) + 0x10u), {second, a1});
    return 1u;
}

// 0x08866B24: v0 = func_08866960(the word at +0).
GT_FUNCTION(0x08866B24u, func_08866B24, Word, (Game &game, u32)) {
    Frame frame(game, 0x10u);
    return func_08866960(game);
}

// Address 0x1C into the nested object, 0 without one.
GT_FUNCTION(0x08866CB0u, func_08866CB0, Word, (Game &game, u32 a0)) {
    u32 object = word(game, word(game, a0) + 0x5ACu);
    u32 result = 0u;
    if (object != 0u) result = word(game, object + 0x5C8u) + 0x1Cu;
    return result;
}

// 0x08866DF8 (a0 = the object, f12 = the scale; v0 from the last call, unchanged without the +0x5AC child): the child's record (+0x5C8, holding an object at +0x1C and a name area at +0x1C
// of itself) is shown: unless the child's byte +0x5B7 is set the area is registered first (0x088FBB70 / 0x08867DE8). A parameter block on the frame (the three tables
// at +0x44A0 / +0x44DC / +0x44BC, the 0x088FC1B4 value, zeros and the scale at +0x24) is put through 0x08889D90 / 0x08889E74; with a pending request word +0x3F98 (none: end) its
// owner +0x3F9C (when set) gets 0x0890FDA4 with the scale. The record's object is asked virtual +8 (the area): when it holds, virtual +0xC (area, 0, 0) gives a second object whose
// virtual +8 decides whether its virtual +0xC(0) result (else 0) goes as the last argument of 0x0888A058(list, frame, 0x45D4 area, result).
GT_FUNCTION(0x08866DF8u, func_08866DF8, Void, (Game &game, u32 object, float scale)) {
    Frame frame(game, 0x60u);
    const u32 child = word(game, object + 0x5ACu);
    if (child == 0u) return;
    const u32 record = word(game, child + 0x5C8u);
    const u32 area = object + 0x45D4u;
    const u32 source = object + 0x458Cu;
    const u32 name = record + 0x1Cu;
    if (u8_at(game, child + 0x5B7u) == 0u) {
        const u32 value = func_088FBB70(game, source);
        func_08867DE8(game, object, area, name, value);
    }
    const u32 list = object + 0x4584u;
    const u32 level = func_088FC1B4(game, source);
    const u32 block = frame.at(8u);
    put(game, frame.at(0x14u), level);
    put(game, frame.at(8u), object + 0x44A0u);
    put(game, frame.at(0xCu), object + 0x44DCu);
    put(game, frame.at(0x10u), object + 0x44BCu);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put_float(game, frame.at(0x24u), scale);
    put(game, frame.at(0x28u), 0u);
    put8(game, frame.at(0x2Cu), 0u);
    put8(game, frame.at(0x2Du), 0u);
    func_08889D90(game, list, block, area);
    func_08889E74(game, list, block, area);
    u32 request = word(game, object + 0x3F98u);
    if (request == 0u) return;
    const u32 owner = word(game, object + 0x3F9Cu);
    if (owner != 0u) {
        func_0890FDA4(game, owner, request, area, name, scale);
        request = word(game, object + 0x3F98u);
    }
    put(game, frame.at(0u), request);
    put(game, frame.at(4u), name);
    u32 last = 0u;
    const u32 holder = word(game, record + 0x1Cu);
    if (call_pointer(game, word(game, holder + 8u), {name}).v0 != 0u) {
        const u32 second = call_pointer(game, word(game, word(game, record + 0x1Cu) + 0xCu), {name, 0u, 0u}).v0;
        if (second != 0u) {
            if (call_pointer(game, word(game, word(game, second) + 8u), {second}).v0 != 0u) {
                last = call_pointer(game, word(game, word(game, second) + 0xCu), {second, 0u}).v0;
            }
        }
    }
    func_0888A058(game, list, frame.at(0u), area, last);
}

// func_08866FBC(this, float dt): one frame of the race screen — the race (+0x5AC) steps (func_088D776C), the
// frame step (1/60 unless paused or func_08866960 holds; doubled at a 222 MHz CPU clock, which
// func_08B2DC70 = scePowerGetCpuClockFrequencyInt reports) goes to the global 0x08CFFAAC and the race input
// (func_08860890, func_088E1C04), then the screen updates (func_088616A8, +0x90's virtuals +0x30 / +0x14,
// func_08865FF4, func_08866DF8) and the fade +0x3FC4 moves by dt (direction +0x3FB9) within 0..1, passed to
// +0x3F98 (func_08AB86B8).
GT_FUNCTION(0x08866FBCu, func_08866FBC, Void, (Game &game, u32 self, float dt)) {
    Frame frame(game, 0x50u);
    (void)func_088D776C(game, word(game, self + 1452u), 0u);
    float step = 0.0f;
    if (u8_at(game, word(game, self + 1452u) + 1462u) == 0u)
        step = func_08866960(game) != 0u ? 0.0f : std::bit_cast<float>(0x3C88AB86u);
    const bool slow = func_08B2DC70(game) == 222u;
    const u32 factor = slow ? 2u : 1u;
    const u32 input = frame.at(0u);
    put(game, word(game, 0x08CFFAACu) + 24u, factor);
    put_float(game, input, hot::psp_mul(step, slow ? 2.0f : 1.0f));
    put(game, input + 12u, factor);
    put(game, input + 4u, 0u);
    put(game, input + 8u, 0u);
    put8(game, input + 16u, 0u);
    (void)func_08860890(game, self);
    (void)func_088E1C04(game, word(game, self + 1452u), input);
    (void)func_088616A8(game, self);
    const u32 view = word(game, self + 144u);
    put(game, frame.at(24u), frame.at(0u));
    put(game, frame.at(20u), word(game, self + 16280u));
    put(game, frame.at(28u), 0u);
    (void)call_address(game, word(game, word(game, view) + 48u), {view, frame.at(20u), view});
    const u32 again = word(game, self + 144u);
    (void)call_address(game, word(game, word(game, again) + 20u), {again});
    (void)func_08865FF4(game, self + 16216u);
    (void)func_08866DF8(game, self, dt);
    float speed = float_at(game, self + 16316u);
    if (u8_at(game, self + 16313u) == 0u) speed = -speed;
    float fade = float_at(game, self + 16324u) + hot::psp_mul(speed, dt);
    if (fade < 0.0f) fade = 0.0f;
    else if (!(fade < 1.0f)) fade = 1.0f;
    put_float(game, self + 16320u, fade);
    put_float(game, self + 16324u, fade);
    const u32 target = word(game, self + 16280u);
    if (target != 0u) (void)func_08AB86B8(game, target, dt);
}

// Releases or rebuilds the owner's shared 0x42000-byte block (record 0x08CE2E0C), then sets up the owner's
// frame objects and counters and calls the work routine; `self` is the object owning the state at +0x98 and +0x5AC.
GT_FUNCTION(0x08867268u, func_08867268, Void, (Game &game, u32 self)) {
    const u32 owner = word(game, self + 0x5ACu);
    if (owner == 0u) return;
    Frame frame(game, 0x170u);
    constexpr u32 kRecord = 0x08CE2E0Cu;
    func_088DB4F8(game, owner);
    const u32 source = self + 0x45D4u;
    bool work = false;
    if (u8_at(game, self + 0x9Cu) != 0u) work = func_088CE914(game, source) != 0u;
    if (!work) {
        const u32 current = word(game, self + 0x98u);
        if (current != 0u) func_0890B5F0(game, current);
        if (word(game, kRecord + 4u) == 0u) return;
        func_08B59ADC(game, word(game, kRecord));
        put(game, kRecord + 4u, 0u);
        put(game, kRecord, 0u);
        func_08B52D70(game, 0u, 0u, 0x10u);
        return;
    }
    if (word(game, kRecord + 4u) != 0x42000u) {
        func_08B59ADC(game, word(game, kRecord));
        put(game, kRecord + 4u, 0u);
        put(game, kRecord, 0u);
        const u32 block = func_08B59AC8(game, 0x42000u);
        put(game, kRecord + 4u, 0x42000u);
        put(game, kRecord, block);
        func_08B52D70(game, block, 0x42000u, 0x10u);
    }
    const u32 record = frame.at(0x44);
    func_0890B4FC(game);
    const u32 seed = func_08AFAA04(game);
    func_08AF4DF4(game, frame.at(0xF0), seed, 0u);
    for (u32 index = 0u; index != 13u; ++index) put(game, record + index * 4u, word(game, frame.at(0xF0) + index * 4u));
    const float scale_factor = func_08ACF14C(game);
    const u32 counter = word(game, self + 0x400Cu);
    const u32 extra = u8_at(game, self + 0x3FCCu);
    if (static_cast<s32>(counter) <= 0) {
        put8(game, frame.at(0), 0u);
        func_08B8E4E0(game, self + 0x4014u + counter, self + 0x4015u, frame.at(0));
    }
    const u32 incremented = word(game, self + 0x4010u) + 1u;
    put(game, self + 0x4010u, static_cast<s32>(incremented) < 0 ? incremented : 0u);
    put(game, self + 0x400Cu, 1u);
    put(game, word(game, self + 0x98u) + 0xE0u, 0u);
    if (extra != 0u) {
        const u32 current = word(game, self + 0x98u);
        func_08AF26C0(game, word(game, current), float_at(game, 0x08CE2E00u));
    }
    const u32 owner_object = word(game, word(game, self + 0x5ACu) + 0x5C8u);
    const u32 found = call_virtual(game, owner_object + 0x1Cu, 0xCu, {owner_object + 0x1Cu, 0u, 0u}).v0;
    if (found == 0u) return;
    if (call_virtual(game, found, 8u, {found}).v0 == 0u) return;
    const u32 item = call_virtual(game, found, 0xCu, {found, 0u}).v0;
    if (item == 0u) return;
    put(game, frame.at(0xC), 0x08CC58A8u);
    put(game, frame.at(0x28), 0x08CD7168u);
    put_float(game, frame.at(0x3C), 52.0f);
    put(game, frame.at(0x10), item);
    put(game, frame.at(0x2C), 0u);
    put(game, frame.at(0x30), 0u);
    put(game, frame.at(0x34), 0u);
    const float one = 1.0f;
    put_float(game, frame.at(0x38), one);
    put(game, frame.at(0x40), 0u);
    float x_value;
    float y_value;
    float a_value;
    float b_value;
    float extra_value;
    if (extra != 0u) {
        extra_value = float_at(game, 0x08CE2E04u);
        x_value = float_at(game, 0x08CE2DF4u);
        y_value = float_at(game, 0x08CE2DF8u);
        a_value = float_at(game, 0x08CE2DFCu);
        b_value = float_at(game, 0x08CE2E00u);
    } else {
        y_value = 0.0f;
        b_value = one;
        a_value = one;
        x_value = y_value;
        extra_value = one;
    }
    float ratio = psp_mul(a_value, scale_factor);
    ratio = ratio / b_value;
    const u32 object_a = frame.at(0x14);
    put_float(game, frame.at(0x24), extra_value);
    u32 active_object = 0u;
    put(game, frame.at(0x18), 0u);
    put(game, frame.at(0x1C), 0u);
    put(game, object_a, 0x08CD7200u);
    put_float(game, frame.at(0x20), ratio);
    if (!(scale_factor == 0.0f)) {
        call_pointer(game, word(game, 0x08CD722Cu), {object_a, 0u});
        active_object = object_a;
    }
    func_08AFD0EC(game, frame.at(0x78), word(game, frame.at(0x44)), word(game, frame.at(0x48)), 0u, 0u,
                  x_value, y_value, a_value, b_value, one, one);
    const u32 object_b = frame.at(0xC);
    put(game, frame.at(4), item);
    put(game, frame.at(8), object_b);
    func_08866B40(game, self, frame.at(4));
    func_0890B92C(game, word(game, self + 0x98u), record, active_object);
    put(game, word(game, self + 0x98u) + 0x30u, 0u);
    func_08B4E734(game, self + 0x4290u, word(game, self + 0x98u) + 0x60u);
    func_08B4E734(game, self + 0x4390u, word(game, self + 0x98u) + 0xA0u);
    func_08867D0C(game, self, source);
    if (func_088D9CCC(game, word(game, self + 0x5ACu)) == 0u) func_08B2DBE0(game);
    func_08AFD06C(game, frame.at(0xD0));
    func_08AFD06C(game, frame.at(0xB4));
    func_08AFD06C(game, frame.at(0x98));
    func_08AFD06C(game, frame.at(0x7C));
    constexpr u32 kVtable = 0x08CD7310u;
    put(game, object_a, kVtable);
    func_08AF484C(game, object_a);
    put(game, frame.at(0x28), kVtable);
    func_08AF484C(game, frame.at(0x28));
    put(game, object_b, kVtable);
    func_08AF484C(game, object_b);
}

} // namespace gt::game
