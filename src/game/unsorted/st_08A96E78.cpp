// Structured rewrites of functions from 08A96E78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A96E78 {

using namespace gt::game::structured;

// Builds an integer object at a stack temporary from ~(signed byte at self+0x14); if target (arg1) is not that temporary,
// resets target to the new object; releases the temporary. Returns the release's v0.
void func_08A96E78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    const s32 byte = s8_at(rt, self + 0x14u);
    call(rt, ctx, guest::new_integer_object, {scratch, ~static_cast<u32>(byte)});
    if (target != scratch) {
        call(rt, ctx, guest::holder_reset, {target, word(rt, scratch)});
    }
    call(rt, ctx, guest::holder_destroy, {scratch});
}

// Calls 0x08B85EB8(self, text, &scratch) where text is 0x08CB22F8 if byte at arg1+0x14 is non-zero else 0x08CB2300; returns self.
void func_08A976E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = u8_at(rt, argument(ctx, 1) + 0x14u) != 0u ? 0x08CB22F8u : 0x08CB2300u;
    call(rt, ctx, 0x08B85EB8u, {self, text, frame.at(0u)});
    give(ctx, self);
}

// Calls 0x08B85EB8(self, text, &scratch) where text is 0x08CB22F8 if byte at arg1+0x14 is non-zero else 0x08CB2300; returns self.
void func_08A97728(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = u8_at(rt, argument(ctx, 1) + 0x14u) != 0u ? 0x08CB22F8u : 0x08CB2300u;
    call(rt, ctx, 0x08B85EB8u, {self, text, frame.at(0u)});
    give(ctx, self);
}

// Builds a bool object at a stack temporary with value (byte at self+0x14 == 0); if target (arg1) is not the temporary,
// resets target to it; releases the temporary.
void func_08A97F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 value = u8_at(rt, self + 0x14u) == 0u ? 1u : 0u;
    call(rt, ctx, guest::new_bool_object, {scratch, value});
    if (target != scratch) {
        call(rt, ctx, guest::holder_reset, {target, word(rt, scratch)});
    }
    call(rt, ctx, guest::holder_destroy, {scratch});
}

// Allocates a 0x14-byte object (0x08B62344), sets vtable 0x08CD1F30, base 0x08A76AA0(+4), vtable 0x08CD22B8,
// 0x08A76AAC(+8, &source), byte +0xC = 1 and word +0x10 = 0, calls 0x08A851CC(self, object); returns self.
void func_08A9846C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CD1F30u);
    call(rt, ctx, 0x08A76AA0u, {object + 4u});
    put(rt, object, 0x08CD22B8u);
    put(rt, frame.at(0u), source);
    call(rt, ctx, 0x08A76AACu, {object + 8u, frame.at(0u)});
    put8(rt, object + 0xCu, 1u);
    put(rt, object + 0x10u, 0u);
    call(rt, ctx, 0x08A851CCu, {self, object});
    give(ctx, self);
}

// a0 = self, a1 = a list header (begin at +0x14, end at +0x18). If begin == end calls 0x08A76AA0(self, begin); else
// 0x08A76ABC(&frame, begin), 0x08C2E0AC(header+0x14, header->begin), 0x08A76ABC(self, &frame), destroy frame. Returns self.
void func_08A99050(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 header = argument(ctx, 1);
    const u32 record = header + 0x14u;
    GuestFrame frame(ctx, 0x20u);
    const u32 begin = word(rt, record);
    const u32 end = word(rt, record + 4u);
    if (begin != end) {
        call(rt, ctx, 0x08A76ABCu, {frame.at(0u), begin});
        call(rt, ctx, 0x08C2E0ACu, {record, word(rt, record)});
        call(rt, ctx, 0x08A76ABCu, {self, frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    } else {
        call(rt, ctx, 0x08A76AA0u, {self, begin});
    }
    give(ctx, self);
}

// For the list [self+0x14, self+0x18) (4-byte stride), for each cursor after the first: asks 0x08B7AD4C for a value,
// takes index value % ((cursor-begin)/4 + 1), copies element at that index into a frame slot (0x08A76ABC), resets the old
// cursor element (0x08A5BAD8) if it is not the element, resets the element if not the slot, and destroys the slot.
void func_08A990D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(0u);
    const u32 end = word(rt, self + 0x18u);
    const u32 begin = word(rt, self + 0x14u);
    u32 cursor = begin + 4u;
    if (begin != end && end != cursor) {
        s32 stride = signed_of(cursor - begin);
        do {
            const u32 value = call(rt, ctx, 0x08B7AD4Cu);
            const s32 divisor = (stride >> 2) + 1;
            const u32 index_offset = static_cast<u32>(remainder(signed_of(value), divisor)) * 4u;
            const u32 element = begin + index_offset;
            stride += 4;
            call(rt, ctx, 0x08A76ABCu, {slot, cursor, index_offset});
            if (element != cursor) {
                call(rt, ctx, guest::holder_reset, {cursor, word(rt, element)});
            }
            cursor += 4u;
            if (element != slot) {
                call(rt, ctx, guest::holder_reset, {element, word(rt, slot)});
            }
            call(rt, ctx, guest::holder_destroy, {slot});
        } while (end != cursor);
    }
}

// a0 = out, a2 = flag. When flag is 0: 0x08A98674(&temp) fills temp; a zero temp[0] logs 0x08CB23CC; 0x08A9846C(&temp[1], temp[0]);
// if out != &temp[1] resets out to temp[1]; destroys temp[1] and temp[0]. Non-zero flag returns at once, v0 untouched.
void func_08A9932C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    if (argument(ctx, 2) != 0u) return;
    call(rt, ctx, 0x08A98674u, {scratch});
    const u32 owner = word(rt, scratch);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB23CCu});
    call(rt, ctx, 0x08A9846Cu, {frame.at(4u), owner});
    if (out != frame.at(4u)) {
        call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(4u))});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {scratch});
}

// a2 = mode, a3 = holder. Mode 0: 0x08A98674(&scratch); item = scratch[0] (logged if zero); 0x08A997D0(item, &frame) with
// frame = 0x08CD4890; holder_destroy(scratch) with scratch = 0x08CBE7C8. Mode 1: same with holder copied by
// 0x08A76ABC(&slot, holder) and frame = 0x08CD48A8, then holder_destroy(slot) and holder_destroy(scratch). Other: v0 = 1.
void func_08A99864(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(4u);
    if (mode == 0u) {
        call(rt, ctx, 0x08A98674u, {scratch});
        const u32 item = word(rt, scratch);
        if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CB23CCu});
        put(rt, frame.at(0u), 0x08CD4890u);
        call(rt, ctx, 0x08A997D0u, {item, frame.at(0u)});
        put(rt, frame.at(0u), 0x08CBE7C8u);
        call(rt, ctx, guest::holder_destroy, {scratch});
    } else if (mode == 1u) {
        const u32 slot = frame.at(0xCu);
        call(rt, ctx, 0x08A98674u, {scratch});
        const u32 item = word(rt, scratch);
        if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CB23CCu});
        put(rt, frame.at(8u), 0x08CD48A8u);
        call(rt, ctx, 0x08A76ABCu, {slot, holder});
        call(rt, ctx, 0x08A997D0u, {item, frame.at(8u)});
        put(rt, frame.at(8u), 0x08CD48A8u);
        call(rt, ctx, guest::holder_destroy, {slot});
        put(rt, frame.at(8u), 0x08CBE7C8u);
        call(rt, ctx, guest::holder_destroy, {scratch});
    } else {
        give(ctx, 1u);
    }
}

} // namespace st_08A96E78
} // namespace gt::game

GT_DECOMP(0x08A96E78u, gt::game::st_08A96E78::func_08A96E78, gt::ReturnKind::Word);
GT_DECOMP(0x08A976E0u, gt::game::st_08A96E78::func_08A976E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A97728u, gt::game::st_08A96E78::func_08A97728, gt::ReturnKind::Word);
GT_DECOMP(0x08A97F54u, gt::game::st_08A96E78::func_08A97F54, gt::ReturnKind::Word);
GT_DECOMP(0x08A9846Cu, gt::game::st_08A96E78::func_08A9846C, gt::ReturnKind::Word);
GT_DECOMP(0x08A99050u, gt::game::st_08A96E78::func_08A99050, gt::ReturnKind::Word);
GT_DECOMP(0x08A990D4u, gt::game::st_08A96E78::func_08A990D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A9932Cu, gt::game::st_08A96E78::func_08A9932C, gt::ReturnKind::Word);
GT_DECOMP(0x08A99864u, gt::game::st_08A96E78::func_08A99864, gt::ReturnKind::Word);
