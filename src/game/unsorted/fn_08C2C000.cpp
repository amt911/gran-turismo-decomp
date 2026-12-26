// Functions from 08C2C000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08C2C1FC (a0 = container, a1 = destination, a2 = source): moves the (end - source)/12 elements from source to destination
// (0x08A6A23C plus the word at +4 and, when the addresses differ, the smart pointer at +8 through 0x08A5BAD8), lets 0x08C2B500
// fix what is left, and shrinks the container's end (+4) by (source - destination) with its low two bits cleared.
// v0 = the entry destination.
GT_FUNCTION(0x08C2C1FCu, func_08C2C1FC, Void, (Game &game, u32 self, u32 entry_destination, u32 entry_source)) {
    u32 destination = entry_destination;
    u32 source = entry_source;
    Frame frame(game, 0x40u);
    const u32 scaled = static_cast<u32>(static_cast<u32>(static_cast<s32>((word(game, self + 4u) - entry_source)) >> 2)) * 0xAAAAAAABu;
    const s32 count = static_cast<s32>(scaled);
    for (s32 i = 0; i < count; ++i) {
        func_08A6A23C(game, destination, source);
        put(game, destination + 4u, word(game, source + 4u));
        if (destination + 8u != source + 8u) gt_core_holder_reset(game, destination + 8u, word(game, source + 8u));
        destination += 0xCu;
        source += 0xCu;
    }
    func_08C2B500(game, destination, word(game, self + 4u), frame.at(0u));
    put(game, self + 4u, word(game, self + 4u) - ((entry_source - entry_destination) & ~3u));
}

// 0x08C2C4E0 (a0 = first, a1 = last, a2 = source): every 0xC-byte element from first on (stopping at last) gets
// 0x08A6A23C(element, source), the source's word at +4 at +4 and — unless the element's +8 already is the source's —
// the source's word at +8 through 0x08A5BAD8(element + 8, that word). v0 is the last call's answer, or element + 8 when
// the assign was skipped (the `addiu v0` before the branch).
GT_FUNCTION(0x08C2C4E0u, func_08C2C4E0, Void, (Game &game, u32 first, u32 last, u32 source)) {
    Frame frame(game, 0x20u);
    if (first == last) return;
    u32 cursor = first;
    do {
        func_08A6A23C(game, cursor, source);
        put(game, cursor + 0x4u, word(game, source + 0x4u));
        const u32 slot = cursor + 0x8u;
        if (slot != source + 0x8u) gt_core_holder_reset(game, slot, word(game, source + 0x8u));
        cursor += 0xCu;
    } while (cursor != last);
}

//REG HOT116(0x08BE8700u, func_08BE8700, Word);
// func_08C2C56C(vector, position, count, value): the libstdc++ vector<12-byte element>::insert(position, count, value) for an
// element {value object +0, word +4, value object +8}. Nothing when count == 0. With room: the value is copied to a frame
// element (func_08A6972C at frame +0xC, word +0x10, func_08A76ABC at frame +0x14); the elements after the position move up by
// count (func_08C2C46C for the tail, then func_08A6A23C + word + func_08A5BAD8 assignments backwards) or, when fewer follow,
// func_08C2C2F0 / func_08C2C36C; func_08C2C4E0 fills; both frame objects are destroyed (func_08A5B9EC, func_08A69D68). Full:
// size + max(size, count) elements (maximum 0x15555555, func_08B5ADDC(0x08CB1E84) beyond; func_08A5BC20 allocates),
// func_08C2B76C / func_08C2C3F0 / func_08C2B76C build the new range, func_08C2AE8C destroys the old one, func_08A5BC54 frees it
// and begin / end / capacity are updated.
GT_FUNCTION(0x08C2C56Cu, func_08C2C56C, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x60u);
    put(game, frame.at(0x20u), count);
    if (count == 0u) return;
    const u32 end = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> 2) * 0xAAAAAAABu;
    if (!(room < count)) {
        const u32 temp = frame.at(0xCu);
        const u32 temp_object = frame.at(0x14u);
        func_08A6972C(game, temp, value);
        put(game, frame.at(0x10u), word(game, value + 4u));
        func_08A76ABC(game, temp_object, value + 8u);
        const u32 after = static_cast<u32>(signed_of(end - position) >> 2) * 0xAAAAAAABu;
        if (count < after) {
            const u32 bytes = count * 12u;
            func_08C2C46C(game, end - bytes, end, end);
            const u32 source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 2) * 0xAAAAAAABu;
            put(game, vector + 4u, word(game, vector + 4u) + bytes);
            if (signed_of(middle) > 0) {
                u32 destination = end;
                u32 source = source_end;
                for (u32 index = 0u; index != middle; ++index) {
                    destination -= 0xCu;
                    source -= 0xCu;
                    func_08A6A23C(game, destination, source);
                    put(game, destination + 4u, word(game, source + 4u));
                    if (destination + 8u != source + 8u) gt_core_holder_reset(game, destination + 8u, word(game, source + 8u));
                }
            }
            func_08C2C4E0(game, position, position + bytes, temp);
        } else {
            const u32 before = static_cast<u32>(signed_of(end - position) >> 2);
            func_08C2C2F0(game, end, count - after, temp);
            const u32 new_end = word(game, vector + 4u) + (count - after) * 12u;
            put(game, vector + 4u, new_end);
            func_08C2C36C(game, position, end, new_end);
            put(game, vector + 4u, word(game, vector + 4u) + (before << 2));
            func_08C2C4E0(game, position, end, temp);
        }
        gt_core_holder_destroy(game, temp_object);
        func_08A69D68(game, temp);
        return;
    }
    const u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu;
    put(game, frame.at(8u), size);
    if (0x15555555u - size < count) func_08B5ADDC(game, 0x08CB1E84u);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 bytes = 0xFFFFFFFCu;
    if (!(total < size)) bytes = total * 12u;
    const u32 block = func_08A5BC20(game, bytes, 4u);
    const u32 front = func_08C2B76C(game, word(game, vector), position, block);
    func_08C2C3F0(game, front, count, value);
    const u32 back = func_08C2B76C(game, position, word(game, vector + 4u), front + count * 12u);
    func_08C2AE8C(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 old_block = word(game, vector);
    if (old_block != 0u) func_08A5BC54(game, old_block);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, back);
    put(game, vector, block);
}

GT_FUNCTION(0x08C2C8A4u, func_08C2C8A4, Word, (Game &)) {
    return 0x08C8F764u;
}

GT_FUNCTION(0x08C2C8B0u, func_08C2C8B0, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C2C8B8u, func_08C2C8B8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C2C8C0u, func_08C2C8C0, Word, (Game &game, u32 self)) {
    return word(game, self + 28u);
}

GT_FUNCTION(0x08C2C8C8u, func_08C2C8C8, Word, (Game &game, u32 self)) {
    return word(game, self + 32u);
}

GT_FUNCTION(0x08C2C8D0u, func_08C2C8D0, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 32u, value);
}

GT_FUNCTION(0x08C2C8D8u, func_08C2C8D8, Word, (Game &)) {
    return 0x08C8F790u;
}

GT_FUNCTION(0x08C2C8E4u, func_08C2C8E4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2C8ECu, func_08C2C8EC, Word, (Game &)) {
    return 0x08C8F790u;
}

GT_FUNCTION(0x08C2C8F8u, func_08C2C8F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2C900u, func_08C2C900, Word, (Game &)) {
    return 0x08C8F790u;
}

GT_FUNCTION(0x08C2C90Cu, func_08C2C90C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2C914u, func_08C2C914, Word, (Game &)) {
    return 0x08C8F790u;
}

GT_FUNCTION(0x08C2C920u, func_08C2C920, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C2C9C0u, func_08C2C9C0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A983E8(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08C2CA00u, func_08C2CA00, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C2D08Cu, func_08C2D08C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C2D09Cu, func_08C2D09C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2D0D8u, func_08C2D0D8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D0E8u, func_08C2D0E8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2D1E8u, func_08C2D1E8, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8F7B4u + 4u), static_lo = word(game, 0x08C8F7B4u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C2D124(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2D230u, func_08C2D230, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D240u, func_08C2D240, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2D384u, func_08C2D384, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8F7BCu + 4u), static_lo = word(game, 0x08C8F7BCu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2D27C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2D3CCu, func_08C2D3CC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D3DCu, func_08C2D3DC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2D520u, func_08C2D520, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8F7C4u + 4u), static_lo = word(game, 0x08C8F7C4u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2D418(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2D568u, func_08C2D568, Word, (Game &)) {
    return 0x08C8F814u;
}

GT_FUNCTION(0x08C2D574u, func_08C2D574, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2D640u, func_08C2D640, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D650u, func_08C2D650, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2D750u, func_08C2D750, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8F828u + 4u), static_lo = word(game, 0x08C8F828u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2D68C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2D798u, func_08C2D798, Word, (Game &)) {
    return 0x08C8F968u;
}

GT_FUNCTION(0x08C2D7A4u, func_08C2D7A4, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2D7ACu, func_08C2D7AC, Word, (Game &)) {
    return 0x08C8F968u;
}

GT_FUNCTION(0x08C2D7B8u, func_08C2D7B8, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C2D7C0u, func_08C2D7C0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D7D0u, func_08C2D7D0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

// func_XXXXXXXX (vtable_dtor_free): see vtable_dtor_free (vtable, callee, size).
GT_FUNCTION(0x08C2D80Cu, func_08C2D80C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2D848u, func_08C2D848, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D858u, func_08C2D858, Word, (Game &)) {
    return 0x08C8F96Cu;
}

GT_FUNCTION(0x08C2D864u, func_08C2D864, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2D86Cu, func_08C2D86C, Word, (Game &)) {
    return 0x08C8F96Cu;
}

GT_FUNCTION(0x08C2D878u, func_08C2D878, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2D880u, func_08C2D880, Word, (Game &)) {
    return 0x08C8F96Cu;
}

GT_FUNCTION(0x08C2D88Cu, func_08C2D88C, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C2D894u, func_08C2D894, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4610u);
    return func_08A86D24(game, self);
}

GT_FUNCTION(0x08C2D8A4u, func_08C2D8A4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4610u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A86D24u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2D91Cu, func_08C2D91C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4610u);
    return func_08A86D24(game, self);
}

GT_FUNCTION(0x08C2D92Cu, func_08C2D92C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4610u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A86D24u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2D968u, func_08C2D968, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4610u);
    return func_08A86D24(game, self);
}

GT_FUNCTION(0x08C2D978u, func_08C2D978, Word, (Game &)) {
    return 0x08C8F970u;
}

GT_FUNCTION(0x08C2D984u, func_08C2D984, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DA50u, func_08C2DA50, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2DA60u, func_08C2DA60, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2DB60u, func_08C2DB60, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8F984u + 4u), static_lo = word(game, 0x08C8F984u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2DA9C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2DBA8u, func_08C2DBA8, Word, (Game &)) {
    return 0x08C8F9ECu;
}

GT_FUNCTION(0x08C2DBB4u, func_08C2DBB4, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2DBBCu, func_08C2DBBC, Word, (Game &)) {
    return 0x08C8F9F0u;
}

GT_FUNCTION(0x08C2DBC8u, func_08C2DBC8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DBD0u, func_08C2DBD0, Word, (Game &)) {
    return 0x08C8F9F0u;
}

GT_FUNCTION(0x08C2DBDCu, func_08C2DBDC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DBE4u, func_08C2DBE4, Word, (Game &)) {
    return 0x08C8F9F0u;
}

GT_FUNCTION(0x08C2DBF0u, func_08C2DBF0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DBF8u, func_08C2DBF8, Word, (Game &)) {
    return 0x08C8F9F0u;
}

GT_FUNCTION(0x08C2DC04u, func_08C2DC04, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DC0Cu, func_08C2DC0C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A94CD4(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08C2DCB0u, func_08C2DCB0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

// func_08A64ED0 with other constants:
GT_FUNCTION(0x08C2DE50u, func_08C2DE50, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD48A8u);
    gt_core_holder_destroy(game, self + 0x4u);
    put(game, self, 0x08CBE7C8u);
    return 0x08CBE7C8u;
}

GT_FUNCTION(0x08C2DED4u, func_08C2DED4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE7C8u);
    return 0x08CBE7C8u;
}

GT_FUNCTION(0x08C2DEE4u, func_08C2DEE4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE7C8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C2DEF4u, func_08C2DEF4, Void, (Game &game, u32 self)) {
    // Empties the vector at +0x14 and releases its old storage.
    Frame frame(game, 0x20);
    const u32 end = word(game, self + 0x18);
    const u32 first = word(game, self + 0x14);
    const u32 capacity = word(game, self + 0x1C);
    put(game, self + 0x1C, 0);
    put(game, self + 0x14, 0);
    put(game, self + 0x18, 0);
    put(game, frame.at(0xC), capacity);
    put(game, frame.at(0x4), first);
    put(game, frame.at(0x8), end);
    func_08B856B0(game, first, end, frame.at(0));
    const u32 storage = word(game, frame.at(0x4));
    if (storage != 0) func_08A5BC54(game, storage);
}

// 0x08C2E1DC (a0 = this, a1/a2 = two holders): three word slots on the stack are cleared (0x08A76AA0), a1's value is
// copied into the first and a2's into the second (0x08A5BAD8, skipped when the holder is the slot), the third is cleared,
// and word(this + 4)'s +0xCC virtual (third slot, 2, first slot) fills the third; its +0x30 virtual answers v0, after
// which the third, second and first slots are released.
GT_FUNCTION(0x08C2E1DCu, func_08C2E1DC, Word, (Game &game, u32 self, u32 first_holder, u32 second_holder)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(0x4u);
    const u32 second = frame.at(0x8u);
    func_08A76AA0(game, first);
    func_08A76AA0(game, second);
    if (first_holder != first) gt_core_holder_reset(game, first, word(game, first_holder));
    if (second != second_holder) gt_core_holder_reset(game, second, word(game, second_holder));
    func_08A76AA0(game, frame.at(0u));
    const u32 object = word(game, self + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCCu, {object, frame.at(0u), 2u, first});
    const u32 produced = word(game, frame.at(0u));
    if (produced == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, produced, 0x30u, {produced}).v0;
    gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, second);
    gt_core_holder_destroy(game, first);
    return result;
}

// 0x08C2E3D8 (a0 = a member-pointer holder, a1 = an output string, a2 = an argument block, a3 and t0 = more): the
// pointer-to-member at holder + 0x18 is resolved (a virtual when bit 0 is set, else a plain offset into word(a2)) and
// called with 0x08AA27A4(sp + 0xC, t0) as its argument; the one at holder + 0x20 is resolved the same way and called with
// the answer. Then 0x08C2DC0C(sp + 8, sp + 4) converts, the output string is replaced (0x08A5BAD8), sp + 8 and sp + 4 are
// released and the string at sp + 0xC is released (0x08B60804 + maybe 0x08B8542C).
GT_FUNCTION(0x08C2E3D8u, func_08C2E3D8, Void, (Game &game, u32 holder, u32 output, u32 argument_value, u32, u32 a4)) {
    Frame frame(game, 0x30u);
    func_08AA27A4(game, frame.at(0xCu), a4);
    const u32 block = word(game, argument_value);
    // `sra` in the asm is arithmetic: the offsets are the signed halves of the stored words.
    const u32 first_step = word(game, holder + 0x18u);
    const u32 first_offset = static_cast<u32>(static_cast<s32>(first_step) >> 1);
    const u32 first_adjust = word(game, holder + 0x14u);
    u32 first_target;
    if ((first_step & 1u) != 0u) {
        first_target = word(game, word(game, block + first_offset) + first_adjust);
    } else {
        // asm: `j` delay slot `addu $v0, $a1, $zero`, so the call goes through the adjustment word itself.
        first_target = first_adjust;
    }
    const u32 answer = call_pointer(game, first_target, {block + first_offset, first_adjust}).v0;
    const u32 second_step = word(game, holder + 0x20u);
    const u32 second_offset = static_cast<u32>(static_cast<s32>(second_step) >> 1);
    u32 second_target;
    if ((second_step & 1u) != 0u) {
        second_target = word(game, word(game, answer + second_offset) + word(game, holder + 0x1Cu));
    } else {
        second_target = word(game, holder + 0x1Cu);
    }
    call_pointer(game, second_target, {frame.at(4u), answer + second_offset, frame.at(0xCu)});
    func_08C2DC0C(game, frame.at(8u), frame.at(4u));
    // The `beq` delay slot loads a1 on both paths: the next call sees it when the replace is skipped.
    const u32 next_a1 = word(game, frame.at(8u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, next_a1);
    gt_core_holder_destroy(game, frame.at(8u));
    gt_core_holder_destroy(game, frame.at(4u));
    const u32 text = word(game, frame.at(0xCu));
    if (text - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, text - 0xCu);
    }
}

// 0x08C2E724 (a0 = first, a1 = end, a2 = object): walk the slots from first-4 downward while the object's +8 virtual
// (object, end, slot) answers non-zero, copying each accepted slot into the previous one (0x08A5BAD8). On a zero answer
// return when the hole is at the end, else tail-call 0x08A5BAD8 to copy the end slot into it.
GT_FUNCTION(0x08C2E724u, func_08C2E724, Void, (Game &game, u32 first, u32 end, u32 object)) {
    Frame frame(game, 0x20u);
    u32 hole = first;       // s1
    u32 slot = first - 4u;  // s0
    for (;;) {
        const u32 table = word(game, object);
        const u32 method = word(game, table + 8u);
        if (call_pointer(game, method, {object, end, slot}).v0 == 0u) break;
        if (hole != slot) gt_core_holder_reset(game, hole, word(game, slot));
        hole = slot;
        slot -= 4u;
    }
    if (hole != end) { frame.close(); gt_core_holder_reset(game, hole, word(game, end)); }
}

// 0x08C2E994 (a0 = first, a1 = last, a2 = the second predicate argument, a3 = the predicate object): step first forward
// while the predicate (its virtual at +8) holds (first, a2), then last back while it holds (a2, last); overlapping, v0 =
// first; else the pair is swapped around the temporary at sp. Loops until first >= last.
GT_FUNCTION(0x08C2E994u, func_08C2E994, Word, (Game &game, u32 position, u32 end, u32 owner, u32 predicate)) {
    Frame frame(game, 0x30u);
    for (;;) {
        for (;;) {
            if (call_pointer(game, word(game, word(game, predicate) + 8u), {predicate, position, owner}).v0 == 0u) break;
            position += 4u;
        }
        for (;;) {
            end -= 4u;
            if (call_pointer(game, word(game, word(game, predicate) + 8u), {predicate, owner, end}).v0 == 0u) break;
        }
        if (position >= end) {
            return position;
        }
        func_08A76ABC(game, frame.at(0u), position);
        if (end != position) gt_core_holder_reset(game, position, word(game, end));
        if (end != frame.at(0u)) gt_core_holder_reset(game, end, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
        position += 4u;
    }
}

// Introsort of the words in [begin, end): partitions around a median of three while more than 16 remain, recursing on the upper part.
// After `depth` partitions it hands the range to func_08C2EDC4. The comparator object is asked through slot +8 of its table.
GT_FUNCTION(0x08C2EF40u, func_08C2EF40, Void, (Game &game, u32 begin, u32 end, u32 depth, u32 comparator)) {
    Frame frame(game, 0x50u);
    const auto less = [&](u32 left, u32 right) {
        return call_virtual(game, comparator, 8u, {comparator, left, right}).v0 != 0u;
    };
    s32 count = static_cast<s32>(end - begin) >> 2;
    put(game, frame.at(0x10u), begin);
    if (count < 17) return;
    u32 remaining = depth;
    for (u32 passed = 0u; passed != depth; ++passed) {
        const u32 middle = begin + 4u * static_cast<u32>(count / 2);
        const u32 last = end - 4u;
        u32 position = begin;
        remaining -= 1u;
        if (less(begin, middle)) {
            if (less(middle, last)) {
                position = middle;
            } else if (less(begin, last)) {
                position = last;
            }
        } else if (!less(begin, last)) {
            position = less(middle, last) ? last : middle;
        }
        func_08A76ABC(game, frame.at(0x00u), position);
        const u32 pivot = func_08C2E994(game, begin, end, frame.at(0x00u), comparator);
        gt_core_holder_destroy(game, frame.at(0x00u));
        func_08C2EF40(game, pivot, end, remaining, comparator);
        count = static_cast<s32>(pivot - word(game, frame.at(0x10u))) >> 2;
        end = pivot;
        if (count < 17) return;
    }
    func_08C2EDC4(game, begin, end, end, comparator);
}

// 0x08C2F130 (a0 = this vector of strings, a1 = other): the vector copy assignment of 0x08C252FC for string elements: elements are
// assigned with 0x08A5BAD8(dest, source word) (skipped when both are the same address); the new block is filled by 0x08C2DC4C, the old
// range destroyed by 0x08B856B0 and the surplus by 0x08B85754. v0 = this.
GT_FUNCTION(0x08C2F130u, func_08C2F130, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x30u);
    if (other == self) return;
    u32 source = word(game, other);
    const u32 source_end = word(game, other + 4u);
    const u32 count = static_cast<u32>(static_cast<s32>(source_end - source) >> 2);
    const u32 room = static_cast<u32>(static_cast<s32>(word(game, self + 8u) - word(game, self)) >> 2);
    u32 bytes;
    if (room < count) {
        bytes = count << 2;
        const u32 block = func_08A5BC20(game, bytes, 4u);
        func_08C2DC4C(game, source, source_end, block);
        func_08B856B0(game, word(game, self), word(game, self + 4u), frame.at(3u));
        const u32 old = word(game, self);
        if (old != 0u) func_08A5BC54(game, old);
        put(game, self + 8u, block + bytes);
        put(game, self, block);
    } else {
        const u32 size = static_cast<u32>(static_cast<s32>(word(game, self + 4u) - word(game, self)) >> 2);
        if (size >= count) {
            u32 destination = word(game, self);
            if (static_cast<s32>(count) > 0) {
                u32 index = 0u;
                do {
                    ++index;
                    if (source != destination) gt_core_holder_reset(game, destination, word(game, source));
                    source += 4u;
                    destination += 4u;
                } while (count != index);
            }
            func_08B85754(game, destination, word(game, self + 4u), frame.at(2u));
        } else {
            u32 destination = word(game, self);
            if (static_cast<s32>(size) > 0) {
                u32 index = 0u;
                do {
                    ++index;
                    if (source != destination) gt_core_holder_reset(game, destination, word(game, source));
                    source += 4u;
                    destination += 4u;
                } while (size != index);
                source = word(game, other);
            }
            const u32 rest = (word(game, self + 4u) - word(game, self)) & ~3u;
            func_08C2DC4C(game, source + rest, word(game, other + 4u), word(game, self + 4u));
        }
        bytes = count << 2;
    }
    put(game, self + 4u, word(game, self) + bytes);
}

GT_FUNCTION(0x08C2F364u, func_08C2F364, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2F374u, func_08C2F374, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2F4B8u, func_08C2F4B8, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8FA24u + 4u), static_lo = word(game, 0x08C8FA24u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C2F3B0(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2F500u, func_08C2F500, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2F510u, func_08C2F510, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2F610u, func_08C2F610, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8FA2Cu + 4u), static_lo = word(game, 0x08C8FA2Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2F54C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2F658u, func_08C2F658, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2F668u, func_08C2F668, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2F7ACu, func_08C2F7AC, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8FA34u + 4u), static_lo = word(game, 0x08C8FA34u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2F6A4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2F7F4u, func_08C2F7F4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2F804u, func_08C2F804, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2F948u, func_08C2F948, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8FA3Cu + 4u), static_lo = word(game, 0x08C8FA3Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2F840(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2F990u, func_08C2F990, Word, (Game &)) {
    return 0x08C8FA68u;
}

GT_FUNCTION(0x08C2F99Cu, func_08C2F99C, Word, (Game &)) {
    return 128u;
}

} // namespace gt::game
