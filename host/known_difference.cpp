#include "known_difference.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <string>

namespace gt {
namespace {

bool not_a_number(const std::uint8_t *bytes) {
    std::uint32_t word;
    std::memcpy(&word, bytes, sizeof word);
    return (word & 0x7FFFFFFFu) > 0x7F800000u;
}

bool excused(KnownDifference known, const std::uint8_t *original, const std::uint8_t *decompiled) {
    if (known == KnownDifference::NanBits) return not_a_number(original) && not_a_number(decompiled);
    for (std::size_t i = 0u; i < 4u; ++i)
        if (original[i] != decompiled[i] && decompiled[i] != kUnwritten[i]) return false;
    return true;
}

} // namespace

std::unordered_map<std::uint32_t, KnownDifference> parse_known_differences(std::string_view text) {
    std::unordered_map<std::uint32_t, KnownDifference> known;
    for (unsigned number = 1u; !text.empty(); ++number) {
        const std::size_t end = std::min(text.find('\n'), text.size());
        const std::string line(text.substr(0u, end));
        text.remove_prefix(std::min(end + 1u, text.size()));
        if (line.empty() || line.front() == '#') continue;
        const auto bad = [&](const char *why) { throw std::runtime_error("known differences, line " + std::to_string(number) + ": " + why); };
        const std::size_t first = line.find('\t'), second = first == std::string::npos ? first : line.find('\t', first + 1u);
        if (second == std::string::npos || second + 1u == line.size()) bad("ADDRESS, KIND and EVIDENCE are needed");
        if (first != 8u || line.find_first_not_of("0123456789ABCDEF") != 8u) bad("the address has eight hexadecimal digits");
        const std::string kind = line.substr(first + 1u, second - first - 1u);
        if (kind != "nan-bits" && kind != "unwritten-stack") bad("the kind is nan-bits or unwritten-stack");
        const auto address = static_cast<std::uint32_t>(std::stoul(line.substr(0u, 8u), nullptr, 16));
        if (!known.emplace(address, kind == "nan-bits" ? KnownDifference::NanBits : KnownDifference::UnwrittenStack).second) bad("the address is there already");
    }
    return known;
}

unsigned excuse(KnownDifference known, std::span<const std::uint8_t> original, std::span<std::uint8_t> decompiled) {
    unsigned words = 0u;
    for (std::size_t at = 0u; at + 4u <= std::min(original.size(), decompiled.size()); at += 4u) {
        if (std::memcmp(&original[at], &decompiled[at], 4u) == 0 || !excused(known, &original[at], &decompiled[at])) continue;
        std::memcpy(&decompiled[at], &original[at], 4u);
        ++words;
    }
    return words;
}

} // namespace gt
