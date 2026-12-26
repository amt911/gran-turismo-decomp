// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Gives the holder's object (self+4) the pair at source: a value into +0xF0 and a shared-pointer control block into +0xF4,
// retaining the new block and releasing the old one.
GT_FUNCTION(0x0886BB40u, func_0886BB40, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 4u);
    const u32 value = word(game, source);
    const u32 current = word(game, object + 0xF4u);
    put(game, object + 0xF0u, value);
    const u32 incoming = word(game, source + 4u);
    if (incoming == current) return object;
    u32 result = object;
    if (incoming != 0u) {
        count_up(game, incoming + 4u);
        result = 1u;
    }
    const u32 old = word(game, object + 0xF4u);
    if (old != 0u) {
        result = 1u;
        if (count_down(game, old + 4u)) {
            call_virtual(game, old, 8u, {old});
            if (count_down(game, old + 8u)) result = call_virtual(game, old, 0xCu, {old}).v0;
        }
    }
    put(game, object + 0xF4u, incoming);
    return result;
}

// Passes the time base in seconds to the current object's virtual slot 0x11C (unless the flag byte is set), then to slot 0x120.
GT_FUNCTION(0x08A1AAB8u, func_08A1AAB8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A1AA6C(game, self);
    if (object == 0u) return 0u;
    if (func_08B1A844(game) != 0u) return 0x08D00000u;
    const u32 block = word(game, 0x08CFFAACu);
    const u32 skip = u8_at(game, 0x08CFFB70u);
    const float ticks = static_cast<float>(s32_at(game, block + 0xF0u));
    const float seconds = psp_mul(ticks, float_of(0x358637BDu));
    if (skip == 0u) call_virtual(game, object, 0x11Cu, {object}, {seconds});
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x120u);
    frame.close();
    low_word_before(game, table);
    return call_address(game, target, {object}, {seconds}).v0;
}

// Static constructor (construct = 1) or destructor (0) of the globals around 0x08D474C0-0x08D477F0, only when priority is 0xFFFF.
GT_FUNCTION(0x08B12490u, func_08B12490, Word, (Game &game, u32 construct, u32 priority)) {
    Frame frame(game, 0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08B28DCC(game, 0x08D477F0u);
        func_08C4C9DC(game, 0x08D477D4u, 0x08D47554u, 0x280u, 0x14u);
        func_08B84C34(game, 0x08D47540u, 0x08CB4B60u, 0x08D47500u);
        frame.close();
        return func_08B84C84(game, 0x08D474C0u, 0x08CB4B74u, 0x40u);
    }
    if (construct != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08B84D4C(game, 0x08D474C0u);
    func_08B84D5C(game, 0x08D47540u);
    func_08C4C920(game, 0x08D477D4u);
    frame.close();
    return func_08B28DC4(game, 0x08D477F0u);
}

// Closes the thread handle at self+0xC (nothing when negative) under the heap lock, allocating the 0x4C00 block at self+0x964C
// if it is still missing; the handle becomes -1.
GT_FUNCTION(0x08B30110u, func_08B30110, Void, (Game &game, u32 self)) {
    const u32 handle = word(game, self + 0xCu);
    if (static_cast<s32>(handle) < 0) return;
    Frame frame(game, 0x20u);
    call_address(game, 0x08C7AE78u, {handle});
    const u32 first = func_08B2E0B0(game);
    const u32 thread = func_08B35214(game);
    gt_libc_page_heap_heap_lock(game, thread);
    call_address(game, 0x08C7AEB8u, {word(game, self + 0xCu)});
    if (word(game, self + 0x964Cu) == 0u) {
        put(game, self + 0x964Cu, func_08B2F17C(game, 0x4C00u, 0u));
        func_08B35238(game, 0u);
    }
    gt_libc_page_heap_heap_unlock(game, thread);
    func_08B2E0A4(game, first);
    put(game, self + 0xCu, 0xFFFFFFFFu);
}

} // namespace gt::game
