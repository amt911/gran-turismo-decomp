// A block of memory shared out in pieces (host/draw/memory_blocks.hpp): what the textures of a track take theirs from.
#include "draw/memory_blocks.hpp"

#include <cstdio>
#include <map>
#include <random>

using gt::draw::SharedBlock;

namespace {

int failures = 0;
void check(bool good, const char *what) {
    if (good) return;
    std::printf("FAILED: %s\n", what);
    ++failures;
}

} // namespace

int main() {
    SharedBlock block(1024u);
    check(block.empty(), "a new block has nothing taken");
    check(block.take(100u, 1u) == 0u, "the first piece is at the start");
    check(block.take(10u, 256u) == 256u, "a piece begins where its alignment allows");
    check(block.take(100u, 4u) == 100u, "the hole that an alignment leaves is used");
    check(!block.take(900u, 1u), "what does not fit is refused");
    check(!block.take(0u, 1u), "a piece of nothing is refused");
    check(!block.take(~std::uint64_t{0} - 4u, 16u), "a size near the end of the numbers does not go round");
    block.give(0u);
    block.give(256u);
    check(!block.empty(), "a piece is still taken");
    block.give(100u);
    check(block.empty(), "everything is back");
    check(block.take(1024u, 1u) == 0u, "the pieces given back are one again");
    block.give(0u);

    // Against a plain map: no two pieces share a byte, all are inside and aligned, and the free bytes add up.
    std::mt19937 random(7u);
    SharedBlock big(1u << 20u);
    std::map<std::uint64_t, std::uint64_t> taken;
    std::uint64_t used = 0u;
    for (int step = 0; step < 60000; ++step) {
        if (taken.empty() || random() % 5u < 3u) {
            const std::uint64_t size = 1u + random() % 9000u, alignment = std::uint64_t{1} << (random() % 13u);
            const auto at = big.take(size, alignment);
            if (!at) continue;
            check(*at % alignment == 0u && *at + size <= (1u << 20u), "inside and aligned");
            const auto next = taken.lower_bound(*at);
            check(next == taken.end() || *at + size <= next->first, "does not reach the next piece");
            check(next == taken.begin() || std::prev(next)->first + std::prev(next)->second <= *at, "is after the piece before");
            taken[*at] = size;
            used += size;
        } else {
            auto piece = std::next(taken.begin(), static_cast<long>(random() % taken.size()));
            big.give(piece->first);
            used -= piece->second;
            taken.erase(piece);
        }
        check(big.used() == used, "the bytes taken add up");
    }
    for (const auto &[at, size] : taken) big.give(at);
    check(big.empty() && big.take(1u << 20u, 1u) == 0u, "after sixty thousand steps the block is whole");
    std::printf("memory_blocks: %s\n", failures == 0 ? "good" : "BAD");
    return failures == 0 ? 0 : 1;
}
