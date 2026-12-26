// Functions that share the helpers of this file.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void unlink_node_r25(Game &game, u32 node) {
    const u32 first = word(game, node);
    if (first == node) return;
    put(game, first + 4u, word(game, node + 4u));
    const u32 second = word(game, node + 4u);
    put(game, node + 4u, node);
    put(game, second, first);
    put(game, node, node);
}
static void link_node_r25(Game &game, u32 node, u32 head) {
    const u32 first = word(game, head);
    put(game, node + 4u, head);
    put(game, first + 4u, node);
    const u32 second = word(game, node + 4u);
    put(game, node, first);
    put(game, second, node);
}

} // namespace

// Takes a block descriptor for `size` bytes (for `handle` >= 0 carved from that handle, else with `spare` as the buffer or 0 to
// allocate one; `tag` goes to +0x44), links it into the ring at 0x08D40600 and answers its id at +8, or -1 on failure.
GT_FUNCTION(0x08ADA094u, func_08ADA094, Word, (Game &game, u32 handle_arg, u32 spare_arg, u32 size_arg, u32 tag_arg)) {
    const s32 handle = signed_of(handle_arg);
    u32 spare = spare_arg;
    const s32 size = signed_of(size_arg);
    const u32 tag = tag_arg;
    const u32 owner = static_cast<u32>(handle);
    const u32 bytes = static_cast<u32>(size);
    Frame frame(game, 0x30u);
    u32 filled = 0u;
    bool taken = false;
    u32 found = 0u;

    const auto unwind = [&]() -> u32 {
        if (taken && handle >= 0) func_08ADA528(game, owner);
        if (filled != 0u) func_08AD85C8(game, filled);
        if (found != 0u) {
            func_08AEB808(game);
            unlink_node_r25(game, found);
            link_node_r25(game, found, 0x08D40610u);
            func_08AEB82C(game);
        }
        return 0xFFFFFFFFu;
    };

    if (handle >= 0 && signed_of(func_08ADA718(game, owner)) < size) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90B68u, 0xB0u, 0x08C90C18u);
        return unwind();
    }
    func_08AEB808(game);
    const u32 candidate = word(game, 0x08D40614u);
    if (s32_at(game, candidate + 8u) >= 0) found = candidate;
    if (found != 0u) unlink_node_r25(game, found);
    func_08AEB82C(game);
    if (found == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 2u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C90B68u, 0xC2u, 0x08C90BFCu, spare, bytes);
        return unwind();
    }
    if (handle >= 0) {
        if (func_08ADA4D8(game, owner) == 0u) return unwind();
        const s32 state = signed_of(func_08ADAB0C(game, owner));
        taken = true;
        if (state > 0) {
            if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
                func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90B68u, 0xD7u, 0x08C90BA0u);
            return unwind();
        }
        if (signed_of(func_08ADA718(game, owner)) < size) {
            if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
                func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90B68u, 0xDFu, 0x08C90BC0u, bytes);
            return unwind();
        }
        const u32 source = func_08AD9E74(game, owner, 0u);
        const u32 available = word(game, source + 0x20u);
        const u32 length = word(game, source + 0x2Cu);
        const u32 base = word(game, source + 0x28u);
        const u32 hook = word(game, source + 0x30u);
        const u32 remaining = length - bytes;
        put(game, source + 0x20u, available - bytes);
        spare = base + remaining;
        put(game, source + 0x2Cu, remaining);
        if (hook != 0u || word(game, source + 0x34u) != 0u)
            func_08ADA644(game, owner, word(game, found + 0x30u), word(game, found + 0x34u));
    } else if (spare == 0u) {
        filled = func_08AD84B4(game, bytes, 0u);
        spare = filled;
        if (filled == 0u) {
            if ((word(game, 0x08CDFB3Cu) & 2u) != 0u)
                func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C90B68u, 0xF9u, 0x08C90BE0u, bytes);
            return unwind();
        }
    }
    put16(game, found + 0x10u, 1u);
    put16(game, found + 0x12u, owner);
    put(game, found + 0x18u, filled);
    put(game, found + 0x28u, spare);
    put(game, found + 0x2Cu, bytes);
    put(game, found + 0x44u, tag);
    put(game, found + 0x54u, 0xFFFFFFFFu);
    put(game, found + 0x0Cu, 1u);
    put8(game, found + 0x14u, 0u);
    put8(game, found + 0x15u, 0u);
    put8(game, found + 0x16u, 0u);
    put8(game, found + 0x17u, 0u);
    put(game, found + 0x1Cu, spare);
    put(game, found + 0x20u, bytes);
    put(game, found + 0x24u, bytes);
    put(game, found + 0x30u, 0u);
    put(game, found + 0x34u, 0u);
    put(game, found + 0x38u, 0u);
    put(game, found + 0x3Cu, 0u);
    put(game, found + 0x40u, 0u);
    put(game, found + 0x48u, 0u);
    put(game, found + 0x4Cu, 0u);
    put(game, found + 0x50u, 0xFFFFFFFFu);
    func_08AEB808(game);
    unlink_node_r25(game, found);
    link_node_r25(game, found, 0x08D40600u);
    func_08AEB82C(game);
    return word(game, found + 8u);
}

} // namespace gt::game
