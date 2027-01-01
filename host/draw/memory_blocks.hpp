// One block of memory shared out in pieces. To ask the graphics card's driver for memory costs 0.1-0.4 ms each time, and a track's next section
// brings hundreds of textures in one picture (Seoul: 359, a stop of 70 ms on a fast computer): they take a piece of a block instead.
#pragma once

#include <cstdint>
#include <iterator>
#include <map>
#include <optional>

namespace gt::draw {

class SharedBlock {
public:
    explicit SharedBlock(std::uint64_t bytes) { free_.emplace(0u, bytes); }

    // Where a piece of `bytes` begins (a multiple of `alignment`, a power of two); nothing when there is no room for it. The lowest place that fits.
    std::optional<std::uint64_t> take(std::uint64_t bytes, std::uint64_t alignment) {
        if (bytes == 0u) return std::nullopt;
        for (auto hole = free_.begin(); hole != free_.end(); ++hole) {
            const auto [begin, size] = *hole;
            const std::uint64_t at = (begin + alignment - 1u) & ~(alignment - 1u), before = at - begin;
            if (before > size || size - before < bytes) continue;
            free_.erase(hole);
            if (before != 0u) free_.emplace(begin, before);
            if (const std::uint64_t after = size - before - bytes; after != 0u) free_.emplace(at + bytes, after);
            taken_.emplace(at, bytes);
            used_ += bytes;
            return at;
        }
        return std::nullopt;
    }

    // Gives back the piece that begins at `at`, and joins it with the holes beside it.
    void give(std::uint64_t at) {
        const auto piece = taken_.find(at);
        if (piece == taken_.end()) return;
        std::uint64_t begin = at, size = piece->second;
        used_ -= size;
        taken_.erase(piece);
        auto next = free_.lower_bound(begin);
        if (next != free_.end() && next->first == begin + size) {
            size += next->second;
            next = free_.erase(next);
        }
        if (next != free_.begin())
            if (const auto before = std::prev(next); before->first + before->second == begin) {
                before->second += size;
                return;
            }
        free_.emplace(begin, size);
    }

    std::uint64_t used() const { return used_; }
    bool empty() const { return taken_.empty(); }

private:
    std::map<std::uint64_t, std::uint64_t> free_, taken_;  // where each begins, and its bytes
    std::uint64_t used_ = 0u;
};

} // namespace gt::draw
