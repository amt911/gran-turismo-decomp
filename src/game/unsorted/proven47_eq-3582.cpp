// Main-session batch 3582: functions no route reaches, drafted for the formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3582_p47 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A jal with the argument registers set as the original sets them; v0 / v1 / f0 stay as the callee left them.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) ctx.gpr[reg++] = argument;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `v1 = object[0]; v0 = v1[slot]; jalr v0` with a0 = object.
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    call(rt, ctx, function, {object});
}

// The `ll/sc` steps of a reference count (single-threaded here): v1 = the word's address, v0 = the successful `sc`.
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}

// One use of a shared object goes away: use count (+4), at zero slot 8, then the weak count (+8), at zero slot 0xC.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_slot(rt, ctx, object, 8u);
    if (!count_down(rt, ctx, object + 8u)) return;
    call_slot(rt, ctx, object, 0xCu);
}

// func_088FED3C(this = a0): func_088FE308(this), then func_08963418(&result, &{0x03200000, 0x05A00000}) answers two
// (value, shared object) pairs that are assigned to the holders at this[0] + 0x10 and + 0x18; the temporaries are
// released and the byte this + 0xB is set. v0 = 1.

// func_08B30660(this = a0, a1, offset = a2:a3, data = t0, size = t1, t2, flag = t3; stack: byte, byte pointer):
// a read-or-write request. With the stack byte set it goes straight to func_08B30538; otherwise func_08B2F704 is asked
// first, and then a message built on the stack is sent through the import 0x08C7AEC0 on the handle this[3]; on success
// the offset is noted in the first free of 16 slots at this + 0x95B8. v0 = v1 = the answer.
void func_08B30660(Runtime &rt, AllegrexContext &ctx) {
    const u32 incoming = ctx.gpr[29];
    GuestFrame frame(ctx, 0x60u);
    const u32 fp = frame.at(0u);
    put(rt, fp + 0x4Cu, ctx.gpr[30]);
    ctx.gpr[30] = fp;
    for (unsigned i = 0; i < 7u; ++i) put(rt, fp + 0x30u + 4u * i, ctx.gpr[16u + i]);
    put(rt, fp + 0x50u, ctx.gpr[31]);

    const u32 self = ctx.gpr[4];
    const u32 low = ctx.gpr[6];
    const u32 high = ctx.gpr[7];
    const u32 data = ctx.gpr[8];
    const u32 size = ctx.gpr[9];
    const u32 extra = ctx.gpr[10];
    u32 flag = ctx.gpr[11] & 0xFFu;
    ctx.gpr[21] = data;
    ctx.gpr[20] = size;
    ctx.gpr[19] = flag;
    ctx.gpr[18] = self;

    const auto request = [&]() -> u32 {
        const u32 handle = word(rt, self + 0xCu);
        const u32 done = word(rt, incoming + 4u);
        ctx.gpr[22] = done;
        put(rt, fp + 0x18u, extra);
        put(rt, fp + 0x10u, low);
        put(rt, fp + 0x14u, high);
        const u32 direct = rt.memory().load8(incoming);
        ctx.gpr[8] = direct;
        ctx.gpr[2] = handle;
        if (static_cast<s32>(handle) < 0) return 0u;

        u32 second = 0u;
        put(rt, fp + 8u, 0u);
        put(rt, fp + 0xCu, 0u);
        if ((low & 1u) != 0u) {
            second = 0xFFFFFFFFu;
            ctx.gpr[2] = low & ~1u;
            put(rt, fp + 8u, 0xFFFFFFFFu);
            put(rt, fp + 0xCu, 0xFFFFFFFFu);
            put(rt, fp + 0x10u, low & ~1u);
            put(rt, fp + 0x14u, high);
        } else {
            const u32 raw = rt.memory().load8(self + 5u);
            ctx.gpr[2] = raw;
            if (raw == 0u) {
                const u32 base_low = word(rt, self + 0xA8u);
                const u32 base_high = word(rt, self + 0xACu);
                put(rt, fp + 8u, low);
                put(rt, fp + 0xCu, high);
                put(rt, fp + 0x10u, base_low);
                put(rt, fp + 0x14u, base_high);
            }
        }
        ctx.gpr[5] = second;
        const u32 position = word(rt, fp + 0x10u);
        ctx.gpr[16] = position;
        const u32 fits = static_cast<s32>(size) < 0x401 ? 1u : 0u;

        if (direct != 0u) {
            ctx.gpr[2] = fits;
            if (fits == 0u) return 0u;
            const u32 position_low = word(rt, fp + 0x10u);
            const u32 position_high = word(rt, fp + 0x14u);
            const u32 mode = word(rt, fp + 0x18u);
            return call(rt, ctx, 0x08B30538u, {self, second, position_low, position_high, data, size, mode}).v0;
        }

        const u32 position_high = word(rt, fp + 0x14u);
        ctx.gpr[17] = position_high;
        if (flag != 0u) flag = fits;
        ctx.gpr[19] = flag;
        ctx.gpr[2] = fits;
        const GuestResult cached = call(rt, ctx, 0x08B2F704u, {self, second, position, position_high});
        const u32 mode = word(rt, fp + 0x18u);
        ctx.gpr[3] = mode;
        if (cached.v0 != 0u) {
            if (flag == 0u) return 0u;
            return call(rt, ctx, 0x08B30538u, {self, cached.a1, position, position_high, data, size, mode}).v0;
        }

        const u32 room = (size + 0x2Au) & ~15u;
        const u32 message = fp - room;
        ctx.gpr[29] = message;
        const u32 key_low = word(rt, fp + 8u);
        put(rt, message, mode);
        const u32 key_high = word(rt, fp + 0xCu);
        put(rt, message + 4u, key_low);
        put(rt, message + 8u, key_high);
        const u32 length = size + 0xCu;
        ctx.gpr[17] = length;
        const u32 header = word(rt, fp + 0x10u);
        const u32 header_high = rt.memory().load16(fp + 0x14u);
        put(rt, fp, header);
        rt.memory().store16(fp + 4u, static_cast<std::uint16_t>(header_high));
        ctx.gpr[2] = header_high;
        ctx.gpr[3] = header;
        ctx.gpr[8] = key_low;
        call(rt, ctx, 0x08B79A88u, {message + 0xCu, data, size, key_high});

        const GuestResult sent = call(rt, ctx, 0x08C7AEC0u, {word(rt, self + 0xCu), fp, length, message});
        if (static_cast<s32>(sent.v0) < 0) {
            ctx.gpr[2] = 0x80410818u;
            ctx.gpr[3] = 0u;
            if (sent.v0 != 0x80410818u) return 0u;
            const u32 position_low = word(rt, fp + 0x10u);
            if (flag != 0u) {
                const u32 again_high = word(rt, fp + 0x14u);
                const u32 again_mode = word(rt, fp + 0x18u);
                return call(rt, ctx, 0x08B30538u, {self, sent.a1, position_low, again_high, data, size, again_mode}).v0;
            }
            ctx.gpr[6] = position_low;
            if (done != 0u) {
                ctx.gpr[2] = 1u;
                rt.memory().store8(done, 1u);
            }
            return 0u;
        }

        ctx.gpr[3] = sent.v0;
        ctx.gpr[2] = 0x95B8u;
        if (flag != 0u) call(rt, ctx, 0x08B344E0u, {self + 0x8FCu});
        u32 slot = self + 0x95B8u;
        for (u32 index = 0u; index != 0x10u; ++index) {
            const u32 used_low = word(rt, slot);
            const u32 used_high = word(rt, slot + 4u);
            slot += 8u;
            if ((used_low | used_high) == 0u) {
                const u32 note_low = word(rt, fp + 0x10u);
                const u32 note_high = word(rt, fp + 0x14u);
                const u32 at = (index << 3) + self + 0x10000u;
                put(rt, at - 0x6A48u, note_low);
                put(rt, at - 0x6A44u, note_high);
                break;
            }
        }
        ctx.gpr[3] = 1u;
        if (flag != 0u) call(rt, ctx, 0x08B3457Cu, {self + 0x8FCu});
        return 1u;
    };

    const u32 answer = request();
    ctx.gpr[29] = fp;
    ctx.gpr[2] = answer;
    ctx.gpr[3] = answer;
    ctx.gpr[31] = word(rt, fp + 0x50u);
    ctx.gpr[30] = word(rt, fp + 0x4Cu);
    for (unsigned i = 0; i < 7u; ++i) ctx.gpr[16u + i] = word(rt, fp + 0x30u + 4u * i);
}

} // namespace
} // namespace new_batch_main_3582_p47
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3582_p47::name, gt::ReturnKind::kind)
NEWM(0x08B30660u, func_08B30660, Word);
