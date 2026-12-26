// Functions that share the helpers of this file.
#include "gt/functions/0889.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void descriptor_init(Runtime &rt, u32 desc, u32 vtable, u32 element) {
    put(rt, desc, vtable);
    put(rt, desc + 4u, 0x08D74FDCu);
    put(rt, desc + 8u, 0xFFFFFFFFu);
    put(rt, desc + 0xCu, element);
}

void descriptor_release(Game &game, u32 desc, u32 empty_v0, u32 frame_argument) {
    const u32 data = word(game, desc + 4u);
    put(game, desc, 0x08CCD990u);
    const u32 rep = data - 0xCu;
    if (rep == 0x08D74FD0u) {
        return;
    }
    const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
    if (signed_of(count) > 0) return;
    func_08B8542C(game, rep);
}

u32 element_count(u32 begin, u32 end, unsigned shift, bool times_inverse) {
    const u32 scaled = static_cast<u32>(signed_of(end - begin) >> shift);
    return times_inverse ? scaled * 0xAAAAAAABu : scaled;
}

u32 release_counted(Game &game, u32 counted) {
    u32 old = word(game, counted + 4u);
    put(game, counted + 4u, old - 1u);
    if (old != 1u) return 1u;
    call_pointer(game, word(game, word(game, counted) + 8u), {counted});
    old = word(game, counted + 8u);
    put(game, counted + 8u, old - 1u);
    if (old != 1u) return 1u;
    return call_pointer(game, word(game, word(game, counted) + 0xCu), {counted}).v0;
}

} // namespace

// func_0889ED00(self): a destructor. self[0] = 0x08CC2420; the object p = self[0x34], when not null, gets the slot 0 of its vtable (p, self[0x30]) and self[0x34] = self[0x30] = 0; func_0889A4F0(self + 0x28); m = self[0x24] (a mutex-like record): func_08B34888(m); m[0x2C] == 0: func_08B34B24(m), the object q = m[0x38] (when not null) gets the slot 0 (q, m[0x34]) and m[0x34] = m[0x38] = 0,
// func_08B28BE0(m), func_08B64654(m); else m[0x2C] is decremented and, when it reaches 0, a pending pair (m[0x34], m[0x38]) is taken out (both cleared) and func_08B34C1C(m) runs when the byte m[0x30] is set; func_08B34B24(m); the taken pair's slot 8 / slot 0 (when not null) run. Then the counted blocks self[0x20], self[0x18], self[0x10] and self[8] are released (release_counted), self[0] = 0x08CC24F0 and
// the tail call func_08B64654(self).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x0889ED00u, func_0889ED00, Void, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x20u);
    put(game, self, 0x08CC2420u);
    const u32 listener = word(game, self + 0x34u);
    if (listener != 0u) {
        call_pointer(game, word(game, word(game, listener) + 0u), {listener, word(game, self + 0x30u)});
        put(game, self + 0x34u, 0u);
        put(game, self + 0x30u, 0u);
    }
    func_0889A4F0(game, self + 0x28u);
    const u32 record = word(game, self + 0x24u);
    func_08B34888(game, record);
    if (word(game, record + 0x2Cu) == 0u) {
        func_08B34B24(game, record);
        const u32 pending = word(game, record + 0x38u);
        if (pending != 0u) {
            call_pointer(game, word(game, word(game, pending) + 0u), {pending, word(game, record + 0x34u)});
            put(game, record + 0x38u, 0u);
            put(game, record + 0x34u, 0u);
        }
        func_08B28BE0(game);
        func_08B64654(game, record);
    } else {
        const u32 remaining = word(game, record + 0x2Cu) - 1u;
        put(game, record + 0x2Cu, remaining);
        u32 first = 0u, second = 0u;
        if (word(game, record + 0x2Cu) == 0u) {
            const u32 pair = word(game, record + 0x34u);
            if (pair != 0u) {
                second = word(game, record + 0x38u);
                first = pair;
                put(game, record + 0x34u, 0u);
                put(game, record + 0x38u, 0u);
            }
            if (u8_at(game, record + 0x30u) != 0u) (void)func_08B34C1C(game, record);
        }
        func_08B34B24(game, record);
        if (first != 0u) (void)call_pointer(game, word(game, word(game, first) + 8u), {first});
        if (second != 0u) (void)call_pointer(game, word(game, word(game, second) + 0u), {second, first});
    }
    for (const u32 offset : {0x20u, 0x18u, 0x10u, 8u}) {
        const u32 counted = word(game, self + offset);
        if (counted != 0u) release_counted(game, counted);
    }
    put(game, self, 0x08CC24F0u);
    func_08B64654(game, self);
}

// func_08BED9A0(self, target): n = self[8], v = self[0xC] (elements of 0x30 bytes). n > 0: a default element t (func_089D76A8(t), t[0] = 0x08CCDE00, four zero words at t + 0x20) resizes v to n (n below the count: func_08BE5A78(v, begin + 48 n, end) erases the tail; else func_08BE6708(v, end, n - count, t) appends copies), t[0] = 0x08CCDE00 and func_089D6684(t);
// then for every i below n the descriptor {0x08CCDE38, the empty string data, -1, v[0] + 48 i} goes to the slot 8 of target's vtable (target, descriptor) and is released. n <= 0: v is made one element long (count below 2: func_08BE6708(v, end, 1 - count, t); else func_08BE5A78(v, begin + 0x30, end)) and func_08975314(descriptor with v[0], target, v[0]) runs once, then the descriptor is released.
// v0 is what the last release leaves: 0x08D74FD0 (loop) / 0x08CCD990 (single) for the empty string, else the last call's.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08BED9A0u, func_08BED9A0, Void, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0xB0u);
    const u32 n = word(game, self + 8u);
    if (signed_of(n) > 0) {
        const u32 vec = word(game, self + 0xCu);
        const u32 temp = frame.at(0x44u);
        func_089D76A8(game, temp);
        put(game, temp, 0x08CCDE00u);
        put(game, frame.at(0x64u), 0u);
        put(game, frame.at(0x68u), 0u);
        put(game, frame.at(0x6Cu), 0u);
        put(game, frame.at(0x70u), 0u);
        const u32 end = word(game, vec + 4u);
        const u32 begin = word(game, vec);
        const u32 count = element_count(begin, end, 4u, true);
        if (n < count) {
            func_08BE5A78(game, vec, begin + n * 0x30u, end);
        } else {
            func_08BE6708(game, vec, end, n - count, temp);
        }
        put(game, temp, 0x08CCDE00u);
        func_089D6684(game, temp);
        const u32 desc = frame.at(4u);
        for (u32 i = 0u; i != n; ++i) {
            const u32 vtable = word(game, target);
            descriptor_init(game, desc, 0x08CCDE38u, word(game, word(game, self + 0xCu)) + 0x30u * i);
            call_pointer(game, word(game, vtable + 8u), {target, desc, vtable});
            descriptor_release(game, desc, 0x08D74FD0u, frame.at(1u));
        }
        return;
    }
    const u32 vec = word(game, self + 0xCu);
    const u32 temp = frame.at(0x14u);
    func_089D76A8(game, temp);
    put(game, temp, 0x08CCDE00u);
    put(game, frame.at(0x34u), 0u);
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x40u), 0u);
    const u32 end = word(game, vec + 4u);
    const u32 begin = word(game, vec);
    const u32 count = element_count(begin, end, 4u, true);
    if (count >= 2u) {
        func_08BE5A78(game, vec, begin + 0x30u, end);
    } else {
        func_08BE6708(game, vec, end, 1u - count, temp);
    }
    put(game, temp, 0x08CCDE00u);
    func_089D6684(game, temp);
    const u32 desc = frame.at(4u);
    const u32 first = word(game, word(game, self + 0xCu));
    descriptor_init(game, desc, 0x08CCDE38u, first);
    func_08975314(game, desc, target);
    descriptor_release(game, desc, 0x08CCD990u, frame.at(0u));
}

// func_08C0D538(self, target): the same with elements of 0x40 bytes (count = (end - begin) >> 6): the default element t has the vtable 0x08CCFC90 and two sub-objects at t + 0x20 / t + 0x30 (func_089FA09C each; destroyed after the resize by func_089F9B74 in reverse order),
// the erase is func_08BE5CB8(v, begin + 64 n, end), the append func_08BE8700(v, end, n - count, t), the descriptor vtable 0x08CCFCE0, the element pointer v[0] + 64 i, and for n <= 0 the single call is func_089F8B2C(descriptor, target, v[0]) after v is made one element long (func_08BE8700(v, end, 1 - count, t) when it had fewer than 2, else func_08BE5CB8(v, begin + 0x40, end)).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08C0D538u, func_08C0D538, Void, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0xD0u);
    const u32 n = word(game, self + 8u);
    if (signed_of(n) > 0) {
        const u32 vec = word(game, self + 0xCu);
        const u32 temp = frame.at(0x54u);
        func_089D76A8(game, temp);
        put(game, temp, 0x08CCFC90u);
        func_089FA09C(game, frame.at(0x74u));
        func_089FA09C(game, frame.at(0x84u));
        const u32 end = word(game, vec + 4u);
        const u32 begin = word(game, vec);
        const u32 count = element_count(begin, end, 6u, false);
        if (n < count) {
            func_08BE5CB8(game, vec, begin + (n << 6u), end);
        } else {
            func_08BE8700(game, vec, end, n - count, temp);
        }
        put(game, temp, 0x08CCFC90u);
        func_089F9B74(game, frame.at(0x84u));
        func_089F9B74(game, frame.at(0x74u));
        func_089D6684(game, temp);
        const u32 desc = frame.at(4u);
        for (u32 i = 0u; i != n; ++i) {
            const u32 vtable = word(game, target);
            descriptor_init(game, desc, 0x08CCFCE0u, word(game, word(game, self + 0xCu)) + (i << 6u));
            call_pointer(game, word(game, vtable + 8u), {target, desc, vtable});
            descriptor_release(game, desc, 0x08D74FD0u, frame.at(1u));
        }
        return;
    }
    const u32 vec = word(game, self + 0xCu);
    const u32 temp = frame.at(0x14u);
    func_089D76A8(game, temp);
    put(game, temp, 0x08CCFC90u);
    func_089FA09C(game, frame.at(0x34u));
    func_089FA09C(game, frame.at(0x44u));
    const u32 end = word(game, vec + 4u);
    const u32 begin = word(game, vec);
    const u32 count = element_count(begin, end, 6u, false);
    if (count >= 2u) {
        func_08BE5CB8(game, vec, begin + 0x40u, end);
    } else {
        func_08BE8700(game, vec, end, 1u - count, temp);
    }
    put(game, temp, 0x08CCFC90u);
    func_089F9B74(game, frame.at(0x44u));
    func_089F9B74(game, frame.at(0x34u));
    func_089D6684(game, temp);
    const u32 desc = frame.at(4u);
    const u32 first = word(game, word(game, self + 0xCu));
    descriptor_init(game, desc, 0x08CCFCE0u, first);
    func_089F8B2C(game, desc, target);
    descriptor_release(game, desc, 0x08CCD990u, frame.at(0u));
}

// func_08C11D08(self, target): the same with elements of 0x60 bytes (count = ((end - begin) >> 5) * 0xAAAAAAAB): the default element t has the vtable 0x08CCFF88, t[0x30] = t[0x50] = -1 and 1.0f at t + 0x20 / 0x24 / 0x28 / 0x2C / 0x40 / 0x44 / 0x48 / 0x4C, the erase is func_08BE6244(v, begin + 96 n, end), the append func_08BE7DCC(v, end, n - count, t),
// the descriptor vtable 0x08CCFFC0 with element v[0] + 96 i, and for n <= 0 the single call is func_08A05D3C(descriptor, target, v[0]).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08C11D08u, func_08C11D08, Void, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x110u);
    const auto fill_default = [&](u32 temp) {
        func_089D76A8(game, temp);
        put_float(game, temp + 0x40u, 1.0f);
        put(game, temp, 0x08CCFF88u);
        put(game, temp + 0x50u, 0xFFFFFFFFu);
        put(game, temp + 0x30u, 0xFFFFFFFFu);
        put_float(game, temp + 0x2Cu, 1.0f);
        put_float(game, temp + 0x28u, 1.0f);
        put_float(game, temp + 0x24u, 1.0f);
        put_float(game, temp + 0x20u, 1.0f);
        put_float(game, temp + 0x4Cu, 1.0f);
        put_float(game, temp + 0x48u, 1.0f);
        put_float(game, temp + 0x44u, 1.0f);
    };
    const u32 n = word(game, self + 8u);
    if (signed_of(n) > 0) {
        const u32 vec = word(game, self + 0xCu);
        const u32 temp = frame.at(0x80u);
        fill_default(temp);
        const u32 end = word(game, vec + 4u);
        const u32 begin = word(game, vec);
        const u32 count = element_count(begin, end, 5u, true);
        if (n < count) {
            func_08BE6244(game, vec, begin + n * 0x60u, end);
        } else {
            func_08BE7DCC(game, vec, end, n - count, temp);
        }
        put(game, temp, 0x08CCFF88u);
        func_089D6684(game, temp);
        const u32 desc = frame.at(4u);
        for (u32 i = 0u; i != n; ++i) {
            const u32 vtable = word(game, target);
            descriptor_init(game, desc, 0x08CCFFC0u, word(game, word(game, self + 0xCu)) + 0x60u * i);
            call_pointer(game, word(game, vtable + 8u), {target, desc, vtable});
            descriptor_release(game, desc, 0x08D74FD0u, frame.at(1u));
        }
        return;
    }
    const u32 vec = word(game, self + 0xCu);
    const u32 temp = frame.at(0x20u);
    fill_default(temp);
    const u32 end = word(game, vec + 4u);
    const u32 begin = word(game, vec);
    const u32 count = element_count(begin, end, 5u, true);
    if (count >= 2u) {
        func_08BE6244(game, vec, begin + 0x60u, end);
    } else {
        func_08BE7DCC(game, vec, end, 1u - count, temp);
    }
    put(game, temp, 0x08CCFF88u);
    func_089D6684(game, temp);
    const u32 desc = frame.at(4u);
    const u32 first = word(game, word(game, self + 0xCu));
    descriptor_init(game, desc, 0x08CCFFC0u, first);
    func_08A05D3C(game, desc, target);
    descriptor_release(game, desc, 0x08CCD990u, frame.at(0u));
}

} // namespace gt::game
