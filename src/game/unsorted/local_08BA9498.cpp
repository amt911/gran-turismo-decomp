// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 add_word(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

u32 copy_record(Game &game, u32 cur, u32 d, u32 sp) {
    put(game, d, word(game, cur));
    const u32 begin1_src = word(game, cur + 4u);
    const u32 end1_src = word(game, cur + 8u);
    put(game, d + 4u, 0u);
    put(game, d + 8u, 0u);
    put(game, d + 12u, 0u);
    const s32 half1 = static_cast<s32>(end1_src - begin1_src) >> 1;
    u32 size1 = 0u;
    u32 block1 = 0u;
    if (half1 != 0) {
        size1 = static_cast<u32>(half1) << 1;
        block1 = static_cast<u32>(gt_libc_malloc(game, size1));
    }
    put(game, d + 8u, block1);
    put(game, d + 4u, block1);
    const u32 end1 = block1 + size1;
    const u32 from1 = word(game, cur + 4u);
    const u32 to1 = word(game, cur + 8u);
    put(game, d + 12u, end1);
    const u32 ret1 = copy_first_pair_vector(game, from1, to1, block1);
    put(game, d + 8u, ret1);

    const u32 begin2_src = word(game, cur + 0x10u);
    const u32 end2_src = word(game, cur + 0x14u);
    put(game, d + 0x10u, 0u);
    const s32 half2 = static_cast<s32>(end2_src - begin2_src) >> 1;
    put(game, d + 0x14u, 0u);
    put(game, d + 0x18u, 0u);
    u32 size2 = 0u;
    u32 block2 = 0u;
    if (half2 != 0) {
        size2 = static_cast<u32>(half2) << 1;
        block2 = static_cast<u32>(gt_libc_malloc(game, size2));
    }
    put(game, d + 0x14u, block2);
    const u32 end2 = block2 + size2;
    put(game, d + 0x10u, block2);
    const u32 from2 = word(game, cur + 0x14u);
    const u32 at2 = word(game, cur + 0x10u);
    put(game, d + 0x18u, end2);
    const u32 ret2 = copy_second_pair_vector(game, at2, from2, block2);
    put(game, d + 0x14u, ret2);
    return ret2;
}

u32 relocate_records(Game &game, u32 first, u32 end, u32 out) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0u);
    if (first == end) {
        return out;
    }
    put(game, sp + 0x10u, end);
    u32 cur = first;
    do {
        if (out != 0u) copy_record(game, cur, out, sp);
        cur += 0x1Cu;
        out += 0x1Cu;
    } while (cur != word(game, sp + 0x10u));
    return out;
}

void relocate_records_void(Game &game, u32 first, u32 end, u32 out) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0u);
    if (first == end) {
        return;
    }
    put(game, sp + 0x10u, end);
    u32 cur = first;
    do {
        if (out != 0u) copy_record(game, cur, out, sp);
        cur += 0x1Cu;
        out += 0x1Cu;
    } while (cur != word(game, sp + 0x10u));
}

// retained, the old one released, and freed through its vtable when the last reference goes) from src to dst, then call
// `finish(dst, container end, sp)` and move the container's end back by the bytes not used.
u32 copy_counted(Game &game, u32 container, u32 dst_begin, u32 src_begin, u32 finish) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0u);
    const s32 count = static_cast<s32>(word(game, container + 4u) - src_begin) >> 3;
    put(game, sp + 0x10u, src_begin);
    u32 dst = dst_begin;
    u32 src = src_begin;
    for (s32 i = 0; i < count; ++i) {
        const u32 first = word(game, src);
        const u32 old_second = word(game, dst + 4u);
        put(game, dst, first);
        const u32 second = word(game, src + 4u);
        if (second != old_second) {
            if (second != 0u) add_word(game, second + 4u, 1u);
            const u32 slot = word(game, dst + 4u);
            if (slot != 0u) {
                if (add_word(game, slot + 4u, 0xFFFFFFFFu) == 1u) {
                    call_pointer(game, word(game, word(game, slot) + 8u), {slot});
                    if (add_word(game, slot + 8u, 0xFFFFFFFFu) == 1u) call_pointer(game, word(game, word(game, slot) + 0xCu), {slot});
                }
            }
            put(game, dst + 4u, second);
        }
        dst += 8u;
        src += 8u;
    }
    call_address(game, finish, {dst, word(game, container + 4u), sp});
    const u32 used = (word(game, sp + 0x10u) - dst_begin) & ~7u;
    put(game, container + 4u, word(game, container + 4u) - used);
    return dst_begin;
}

// retained, the old one released, and freed through its vtable when the last reference goes) from src to dst, then call
// `finish(dst, container end, sp)` and move the container's end back by the bytes not used.
void copy_counted_void(Game &game, u32 container, u32 dst_begin, u32 src_begin, u32 finish) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0u);
    const s32 count = static_cast<s32>(word(game, container + 4u) - src_begin) >> 3;
    put(game, sp + 0x10u, src_begin);
    u32 dst = dst_begin;
    u32 src = src_begin;
    for (s32 i = 0; i < count; ++i) {
        const u32 first = word(game, src);
        const u32 old_second = word(game, dst + 4u);
        put(game, dst, first);
        const u32 second = word(game, src + 4u);
        if (second != old_second) {
            if (second != 0u) add_word(game, second + 4u, 1u);
            const u32 slot = word(game, dst + 4u);
            if (slot != 0u) {
                if (add_word(game, slot + 4u, 0xFFFFFFFFu) == 1u) {
                    call_pointer(game, word(game, word(game, slot) + 8u), {slot});
                    if (add_word(game, slot + 8u, 0xFFFFFFFFu) == 1u) call_pointer(game, word(game, word(game, slot) + 0xCu), {slot});
                }
            }
            put(game, dst + 4u, second);
        }
        dst += 8u;
        src += 8u;
    }
    call_address(game, finish, {dst, word(game, container + 4u), sp});
    const u32 used = (word(game, sp + 0x10u) - dst_begin) & ~7u;
    put(game, container + 4u, word(game, container + 4u) - used);
}

} // namespace

GT_FUNCTION(0x08BA9498u, erase_vector_range, Void, (Game &game, Ptr<Object_08B8EA8C> container, Ptr<Object_08BA9498_1> dst_begin, Ptr<Object_08BA9498_2> src_begin)) {
    copy_counted_void(game, container, dst_begin, src_begin, 0x08BA8F6Cu);
}

GT_FUNCTION(0x08BDC6ECu, copy_counted_range, Word, (Game &game, Ptr<Object_08BDC6EC> container, Ptr<Object_08BDC6EC_1> dst_begin, Ptr<Object_08BDC6EC_2> src_begin)) {
    return copy_counted(game, container, dst_begin, src_begin, 0x08BDC0D0u);
}

GT_FUNCTION(0x08BDE18Cu, relocate_records_2, Word, (Game &game, u32 first, u32 end, Ptr<Object_08BDE18C_2> out)) {
    return relocate_records(game, first, end, out);
}

GT_FUNCTION(0x08BDE44Cu, relocate_records_3, Void, (Game &game, Ptr<Object_08BDE44C> first, u32 end, Ptr<Object_08BDE44C_2> out)) {
    relocate_records_void(game, first, end, out);
}

GT_FUNCTION(0x08BDEAD8u, relocate_records_4, Word, (Game &game, u32 first, u32 end, u32 out)) {
    return relocate_records(game, first, end, out);
}

} // namespace gt::game
