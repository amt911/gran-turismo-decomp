// Hot batch 136: more of the code only the routes from the user's save reach (car physics of the save's cars), written
// by hand from `tools.disasm`; role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_136 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3 in order): what the
// callee does not take stays as the caller had it; v0 / v1 / f0 of the callee stay in the registers.
inline GuestResult call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                            std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}


// Releases the shared string whose data pointer sits at `slot` (libstdc++ copy-on-write: rep 0xC before the data, count
// at -4): unless it is the empty rep 0x08D74FD0, func_08B60804(&count, -1) steps the count and func_08B8542C(rep, alloc)
// frees it when the old count was not positive. `alloc` is the stack byte the original passes as the allocator.
void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t alloc) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<std::int32_t>(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, alloc});
}

} // namespace

// Reads a versioned record from a stream (reached only from the save routes): version = func_08A71C1C(stream) (stored at +0x44; stream = the object at +4, which reports
// 0x08CB30B0 through func_08A5BB7C when null, each time it is fetched).
// - Below 13: func_08AA9D84(self) (below 12; the count is then +0x44) or func_08AAA2C0(self) and a count read; that many
//   pairs: a key string (func_08C33360(&key, stream)) and a number; a key the map at +8 lacks (func_08C316C8 finds its
//   end +0xC) gets a new 12-byte node (vtable 0x08CD5368, +8 the number), stored at +0x14 of the entry the hinted
//   insert func_08C335FC makes, or of the lower_bound entry (func_08C31D6C) when its key is not greater (libstdc++
//   compare: memcmp of the shorter length, then the length difference).
// - 13: func_08AAA2C0(self) and a number read and dropped.
// - 14 and up: func_08AAA2C0(self); a position func_08C31354(stream) to seek to (virtual 0x114) after saving the current
//   one (virtual 0x118); n strings read into the vector at +0x38, resized first (func_08C311E0 erases the tail,
//   func_08C30F28 appends empties); then the saved position is restored.
// Then func_08AA9B68(self, a1) and func_08AA97D4(self).
void func_08AAB0B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const auto stream = [&] {
        const std::uint32_t object = word(rt, self + 4u);
        ctx.gpr[4] = 0x08CB30B0u;
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        return object;
    };
    const auto number = [&] { return call_set(rt, ctx, 0x08A71C1Cu, {stream()}).v0; };
    const auto virtual_call = [&](std::uint32_t object, std::uint32_t slot, std::initializer_list<std::uint32_t> args) {
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
        return call_set(rt, ctx, ctx.gpr[2], args).v0;
    };
    const std::uint32_t version = number();
    put(rt, self + 0x44u, version);
    if (version < 0xDu) {
        std::uint32_t count;
        if (version < 0xCu) {
            call_set(rt, ctx, 0x08AA9D84u, {self});
            count = word(rt, self + 0x44u);
        } else {
            call_set(rt, ctx, 0x08AAA2C0u, {self});
            count = number();
        }
        const std::uint32_t map = self + 8u, end = self + 0xCu, key = frame.at(0xCu);
        for (std::uint32_t i = 0; i < count; ++i) {
            const std::uint32_t source = stream();
            call_set(rt, ctx, 0x08C33360u, {key, source});
            const std::uint32_t value = number();
            const std::uint32_t found = call_set(rt, ctx, 0x08C316C8u, {map, key}).v0;
            if (found == end) {
                const std::uint32_t node = call_set(rt, ctx, 0x08B62344u, {0xCu}).v0;
                put(rt, frame.at(0x20u), node);
                put(rt, node + 8u, value);
                put(rt, node + 4u, 0u);
                put(rt, node, 0x08CD5368u);
                const std::uint32_t position = call_set(rt, ctx, 0x08C31D6Cu, {map, key}).v0;
                std::uint32_t entry = position;
                bool insert = position == found;
                if (!insert) {
                    const std::uint32_t mine = word(rt, key);
                    const std::uint32_t theirs = word(rt, position + 0x10u);
                    const std::uint32_t my_length = word(rt, mine - 0xCu), their_length = word(rt, theirs - 0xCu);
                    put(rt, frame.at(0x10u), my_length);
                    put(rt, frame.at(0x14u), their_length);
                    const std::uint32_t shorter = their_length < my_length ? their_length : my_length;
                    const std::uint32_t compared = call_set(rt, ctx, 0x08B36170u, {mine, theirs, shorter}).v0;
                    const std::uint32_t order = compared != 0u ? compared : my_length - their_length;
                    insert = static_cast<std::int32_t>(order) < 0;
                }
                if (insert) {
                    call_set(rt, ctx, 0x08B88F44u, {frame.at(0x18u), key});
                    put(rt, frame.at(0x1Cu), 0u);
                    entry = call_set(rt, ctx, 0x08C335FCu, {map, position, frame.at(0x18u)}).v0;
                    release_string(rt, ctx, frame.at(0x18u), frame.at(3u));
                }
                put(rt, entry + 0x14u, word(rt, frame.at(0x20u)));
            }
            release_string(rt, ctx, key, frame.at(2u));
        }
    } else if (version < 0xEu) {
        call_set(rt, ctx, 0x08AAA2C0u, {self});
        number();
    } else {
        call_set(rt, ctx, 0x08AAA2C0u, {self});
        const std::uint32_t target = call_set(rt, ctx, 0x08C31354u, {stream()}).v0;
        std::uint32_t object = stream();
        const std::uint32_t saved = virtual_call(object, 0x118u, {object});
        object = stream();
        virtual_call(object, 0x114u, {object, target});
        const std::uint32_t count = number();
        const std::uint32_t vector = self + 0x38u;
        const std::uint32_t begin = word(rt, vector), size = (word(rt, vector + 4u) - begin) >> 2u;
        put(rt, frame.at(4u), 0x08D74FDCu);
        if (count < size)
            call_set(rt, ctx, 0x08C311E0u, {vector, begin + count * 4u, word(rt, self + 0x3Cu)});
        else
            call_set(rt, ctx, 0x08C30F28u, {vector, word(rt, self + 0x3Cu), count - size, frame.at(4u)});
        release_string(rt, ctx, frame.at(4u), frame.at(1u));
        for (std::uint32_t i = 0; i < count; ++i) {
            const std::uint32_t slot = word(rt, self + 0x38u) + i * 4u;
            const std::uint32_t source = stream();
            call_set(rt, ctx, 0x08C33360u, {frame.at(8u), source});
            call_set(rt, ctx, 0x08B855E0u, {slot, frame.at(8u)});
            release_string(rt, ctx, frame.at(8u), frame.at(0u));
        }
        object = stream();
        virtual_call(object, 0x114u, {object, saved});
    }
    call_set(rt, ctx, 0x08AA9B68u, {self, out});
    call_set(rt, ctx, 0x08AA97D4u, {self});
}

} // namespace hot_batch_136
} // namespace gt::game

#define HOT136(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_136::name, gt::ReturnKind::kind)
HOT136(0x08AAB0B4u, func_08AAB0B4, Word);
