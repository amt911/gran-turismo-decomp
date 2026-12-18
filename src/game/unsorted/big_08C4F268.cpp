// Big function 0x08C4F268 (a0 = first, a1 = last, a2 = destination): the uninitialized copy of 0x10-byte records
// {buffer pointer +0, size +4, bytes +8 and +9, word +0xC}. A record whose destination is null is skipped (the destination
// still advances). Otherwise the destination's buffer is a fresh allocation of `size` bytes (0x08B6461C, only when size > 0;
// else the buffer stays null) holding a copy of the source bytes, and the two bytes and the word are copied as they are.
// Returns the destination past the last record.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C4F268 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kRecordBytes = 0x10u;
constexpr u32 kAllocate = 0x08B6461Cu;

void func_08C4F268(Runtime &rt, AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 target = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    if (source != last) {
        do {
            if (target != 0u) {
                put(rt, target + 4u, 0u);
                const u32 size = word(rt, source + 4u);
                put(rt, target, 0u);
                put(rt, target + 4u, size);
                if (static_cast<s32>(size) > 0) {
                    ctx.gpr[2] = call_guest(rt, ctx, kAllocate, {size});
                    put(rt, target, ctx.gpr[2]);
                    if (static_cast<s32>(word(rt, target + 4u)) > 0) {
                        s32 index = 0;
                        do {
                            const u32 byte = rt.memory().load8(word(rt, source) + static_cast<u32>(index));
                            rt.memory().store8(word(rt, target) + static_cast<u32>(index), static_cast<std::uint8_t>(byte));
                            ++index;
                        } while (index < static_cast<s32>(word(rt, target + 4u)));
                    }
                }
                rt.memory().store8(target + 8u, static_cast<std::uint8_t>(rt.memory().load8(source + 8u)));
                rt.memory().store8(target + 9u, static_cast<std::uint8_t>(rt.memory().load8(source + 9u)));
                put(rt, target + 0xCu, word(rt, source + 0xCu));
            }
            source += kRecordBytes;
            target += kRecordBytes;
        } while (source != last);
    }
    ctx.gpr[2] = target;
}

} // namespace
} // namespace big_08C4F268
} // namespace gt::game

GT_DECOMP(0x08C4F268u, gt::game::big_08C4F268::func_08C4F268, gt::ReturnKind::Word);
