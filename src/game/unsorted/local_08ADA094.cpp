// Functions that share the helpers of this file.
#include "gt/types/08AD.hpp"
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
    Ptr<Object_08ADA094_candidate> found = 0u;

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
    const Ptr<Object_08ADA094_candidate> candidate = word(game, 0x08D40614u);
    if (signed_of(candidate->f8) >= 0) found = candidate;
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
        const Ptr<Object_08ADA094_source> source = func_08AD9E74(game, owner, 0u);
        const u32 available = source->f20;
        const u32 length = source->f2C;
        const u32 base = source->f28;
        const u32 hook = source->f30;
        const u32 remaining = length - bytes;
        source->f20 = available - bytes;
        spare = base + remaining;
        source->f2C = remaining;
        if (hook != 0u || source->f34 != 0u)
            func_08ADA644(game, owner, found->f30, found->f34);
    } else if (spare == 0u) {
        filled = func_08AD84B4(game, bytes, 0u);
        spare = filled;
        if (filled == 0u) {
            if ((word(game, 0x08CDFB3Cu) & 2u) != 0u)
                func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C90B68u, 0xF9u, 0x08C90BE0u, bytes);
            return unwind();
        }
    }
    found->f10 = 1u;
    found->f12 = owner;
    found->f18 = filled;
    found->f28 = spare;
    found->f2C = bytes;
    found->f44 = tag;
    found->f54 = 0xFFFFFFFFu;
    found->fC = 1u;
    found->f14 = 0u;
    found->f15 = 0u;
    found->f16 = 0u;
    found->f17 = 0u;
    found->f1C = spare;
    found->f20 = bytes;
    found->f24 = bytes;
    found->f30 = 0u;
    found->f34 = 0u;
    found->f38 = 0u;
    found->f3C = 0u;
    found->f40 = 0u;
    found->f48 = 0u;
    found->f4C = 0u;
    found->f50 = 0xFFFFFFFFu;
    func_08AEB808(game);
    unlink_node_r25(game, found);
    link_node_r25(game, found, 0x08D40600u);
    func_08AEB82C(game);
    return found->f8;
}

} // namespace gt::game
