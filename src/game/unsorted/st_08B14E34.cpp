// Structured rewrites of functions from 08B14E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B14E34 {

using namespace gt::game::structured;

// Builds a 0x3C-byte record in the frame with 0x08B18534(target, second, third, flag) and copies it to target. Returns target.
void func_08B14E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B18534u, {frame.at(0u), second, third, flag});
    for (u32 i = 0u; i != 0x30u; i += 4u) put(rt, target + i, word(rt, frame.at(i)));
    const u32 tail = frame.at(0x30u);
    const u32 tail_address = target + 0x30u;
    put(rt, tail_address, word(rt, tail));
    put(rt, tail_address + 4u, word(rt, tail + 4u));
    put(rt, tail_address + 8u, word(rt, tail + 8u));
    give(ctx, target);
}

// Rounds size up to 64 bytes and tail-calls the aligned allocator (0x08B2B4D8 when the flag byte is set, 0x08B35840 otherwise) for 64 bytes.
void func_08B15490(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = (argument(ctx, 0) + 63u) & ~63u;
    const u32 allocator = (argument(ctx, 1) & 0xFFu) != 0u ? 0x08B2B4D8u : 0x08B35840u;
    tail_call(ctx, allocator, {64u, size});
}

// Runs 0x08B0CE58 and 0x08B15C84 on the frame temporary at sp, then 0x08B0EA48(frame, source). If a record comes back, it fills
// the temporary from the pair (a2), 0x08B0DE3C(record), copies the 0x3C bytes of record + 0xA8 into the object, and 0x08B0EA58(record).
// 0x08B159F4 runs on the temporary last; returns the object.
void func_08B15CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    GuestFrame frame(ctx, 0x150u);
    call(rt, ctx, 0x08B0CE58u);
    call(rt, ctx, 0x08B15C84u, {frame.at(0u)});
    const u32 record = call(rt, ctx, 0x08B0EA48u, {frame.at(0u), source});
    if (record != 0u) {
        put(rt, frame.at(0x120u), word(rt, pair));
        put(rt, frame.at(0x124u), word(rt, pair + 4u));
        put8(rt, frame.at(0x10Cu), 1u);
        put8(rt, frame.at(0x128u), 0u);
        put(rt, record + 0x7Cu, 0u);
        call(rt, ctx, 0x08B0DE3Cu, {record});
        u32 from = record + 0xA8u;
        u32 to = object;
        const u32 end = record + 0xD8u;
        do {
            put(rt, to, word(rt, from));
            put(rt, to + 4u, word(rt, from + 4u));
            put(rt, to + 8u, word(rt, from + 8u));
            put(rt, to + 0xCu, word(rt, from + 0xCu));
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        put(rt, to, word(rt, from));
        put(rt, to + 4u, word(rt, from + 4u));
        put(rt, to + 8u, word(rt, from + 8u));
        call(rt, ctx, 0x08B0EA58u, {record});
    }
    call(rt, ctx, 0x08B159F4u, {frame.at(0u)});
    give(ctx, object);
}

// Stores a record into target + 0xA8: when target + 0x7C is 1, 0x08B0CE58 builds it in the frame with words +0x10 = -1 and +0x14 = 0
// and the whole record is copied. Otherwise the provider's virtual +0xAC builds it at frame + 0x40 for (provider, target) and it is
// copied to the frame: a non-zero first word is stored alone, a zero one copies the whole record. Returns 1 when the whole record
// was stored, 0 when only the first word was.
void func_08B16ECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 provider = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);
    const auto copy_record = [&](u32 from, u32 to) {
        for (u32 i = 0u; i < 0x30u; i += 4u) put(rt, to + i, word(rt, from + i));
        put(rt, to + 0x30u, word(rt, from + 0x30u));
        put(rt, to + 0x34u, word(rt, from + 0x34u));
        put(rt, to + 0x38u, word(rt, from + 0x38u));
    };
    if (word(rt, target + 0x7Cu) == 1u) {
        call(rt, ctx, 0x08B0CE58u, {frame.at(0u)});
        put(rt, frame.at(0x10u), 0xFFFFFFFFu);
        put(rt, frame.at(0x14u), 0u);
        copy_record(frame.at(0u), target + 0xA8u);
        give(ctx, 1u);
        return;
    }
    const u32 vtable = word(rt, provider);
    call_pointer(rt, ctx, word(rt, vtable + 0xACu), {frame.at(0x40u), provider, target});
    copy_record(frame.at(0x40u), frame.at(0u));
    const u32 first = word(rt, frame.at(0u));
    if (first != 0u) {
        put(rt, target + 0xA8u, first);
        give(ctx, 0u);
        return;
    }
    copy_record(frame.at(0u), target + 0xA8u);
    give(ctx, 1u);
}

// Sets the object's vtable to 0x08CD91A0, initialises the six sub-objects at +0x18D4..+0x19B0 with 0x08B28BE0, then tail-calls
// 0x08B17FD8(object).
void func_08B17118(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD91A0u);
        call(rt, ctx, 0x08B28BE0u, {self + 0x19B0u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x1984u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x1958u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x192Cu});
        call(rt, ctx, 0x08B28BE0u, {self + 0x1900u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x18D4u});
    }
    tail_call(ctx, 0x08B17FD8u, {self});
}

// Same as 0x08B17118: sets the vtable 0x08CD91A0, initialises the six sub-objects at +0x18D4..+0x19B0 with 0x08B28BE0, then
// tail-calls 0x08B17FD8(object).
void func_08B17178(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD91A0u);
        call(rt, ctx, 0x08B28BE0u, {self + 0x19B0u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x1984u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x1958u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x192Cu});
        call(rt, ctx, 0x08B28BE0u, {self + 0x1900u});
        call(rt, ctx, 0x08B28BE0u, {self + 0x18D4u});
    }
    tail_call(ctx, 0x08B17FD8u, {self});
}

// Locks 0x08D61100, stores 0x08D51100 at object + 0x10 and calls 0x08B181E0(object), then tail-calls the unlock 0x08B34B24.
void func_08B17240(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {0x08D61100u});
        put(rt, self + 0x10u, 0x08D51100u);
        call(rt, ctx, 0x08B181E0u, {self});
    }
    tail_call(ctx, 0x08B34B24u, {0x08D61100u});
}

// Installs the vtables 0x08CD91C8 at +0 and 0x08CD7C98 at +0xA0, calls 0x08B1FD74(self + 0xA0), then tail-calls 0x08B11918(self).
void func_08B17CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD91C8u);
        put(rt, self + 0xA0u, 0x08CD7C98u);
        call(rt, ctx, 0x08B1FD74u, {self + 0xA0u});
    }
    tail_call(ctx, 0x08B11918u, {self});
}

// Calls the virtual at vtable +0x1C (this, 0), hands the pair at this + 0x1860 + index * 8 (index at +0x1874) to 0x08B24D84(this, low, high),
// flips the index between 0 and 1, and tail-calls the virtual at vtable +0x18 (this).
void func_08B180F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 vtable = word(rt, self);
    call_pointer(rt, ctx, word(rt, vtable + 0x1Cu), {self, 0u});
    const u32 record = self + word(rt, self + 0x1874u) * 8u + 0x1860u;
    call(rt, ctx, 0x08B24D84u, {self, word(rt, record + 4u), word(rt, record + 8u)});
    put(rt, self + 0x1874u, word(rt, self + 0x1874u) ^ 1u);
    const u32 vtable_after = word(rt, self);
    tail_call(ctx, word(rt, vtable_after + 0x18u), {self});
}

// Copies the pair source[0], source[4] and the byte source[8] to out; when the byte is set, tail-calls the virtual +0x18 of the
// object at source[0] with (object, source[4]); otherwise returns out.
void func_08B18A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 object = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 flag = u8_at(rt, source + 8u);
    put8(rt, out + 8u, flag);
    put(rt, out, object);
    put(rt, out + 4u, second);
    if (flag == 0u) {
        give(ctx, out);
        return;
    }
    const u32 vtable = word(rt, object);
    tail_call(ctx, word(rt, vtable + 0x18u), {object, second});
}

// Returns the position after the first ':' in text (0x08B7C9E4(text, 0x3A)), or text itself when there is none.
void func_08B18AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08B7C9E4u, {text, 0x3Au});
    give(ctx, found != 0u ? found + 1u : text);
}

// When a1 (the object) is non-null, tail-calls its virtual +0x1C with (object, word(a0 + 4)); otherwise returns with v0 untouched.
void func_08B18BCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    tail_call(ctx, word(rt, word(rt, object) + 0x1Cu), {object, word(rt, holder + 4u)});
}

} // namespace st_08B14E34
} // namespace gt::game

GT_DECOMP(0x08B14E34u, gt::game::st_08B14E34::func_08B14E34, gt::ReturnKind::Word);
GT_DECOMP(0x08B15490u, gt::game::st_08B14E34::func_08B15490, gt::ReturnKind::Word);
GT_DECOMP(0x08B15CB8u, gt::game::st_08B14E34::func_08B15CB8, gt::ReturnKind::Word);
GT_DECOMP(0x08B16ECCu, gt::game::st_08B14E34::func_08B16ECC, gt::ReturnKind::Word);
GT_DECOMP(0x08B17118u, gt::game::st_08B14E34::func_08B17118, gt::ReturnKind::Word);
GT_DECOMP(0x08B17178u, gt::game::st_08B14E34::func_08B17178, gt::ReturnKind::Word);
GT_DECOMP(0x08B17240u, gt::game::st_08B14E34::func_08B17240, gt::ReturnKind::Word);
GT_DECOMP(0x08B17CBCu, gt::game::st_08B14E34::func_08B17CBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B180F4u, gt::game::st_08B14E34::func_08B180F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B18A58u, gt::game::st_08B14E34::func_08B18A58, gt::ReturnKind::Word);
GT_DECOMP(0x08B18AE4u, gt::game::st_08B14E34::func_08B18AE4, gt::ReturnKind::Word);
GT_DECOMP(0x08B18BCCu, gt::game::st_08B14E34::func_08B18BCC, gt::ReturnKind::Word);
