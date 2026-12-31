// The differences that are known and written down (host/known_difference.hpp): only that one, only in its functions.
#include "known_difference.hpp"

#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int failures = 0;
void check(bool ok, const char *what) {
    if (!ok) std::printf("FAIL: %s\n", what), ++failures;
}
std::string error_of(const char *text) {
    try {
        (void)gt::parse_known_differences(text);
    } catch (const std::runtime_error &error) {
        return error.what();
    }
    return "";
}
std::vector<std::uint8_t> bytes(std::initializer_list<std::uint32_t> words) {
    std::vector<std::uint8_t> out(words.size() * 4u);
    std::memcpy(out.data(), std::data(words), out.size());
    return out;
}
using enum gt::KnownDifference;
} // namespace

int main() {
    const auto known = gt::parse_known_differences("# a note\n\n08B57F2C\tnan-bits\tthe order of a sum\n08B04D98\tunwritten-stack\twords 1 and 2\n");
    check(known.size() == 2u && known.at(0x08B57F2Cu) == NanBits && known.at(0x08B04D98u) == UnwrittenStack, "the list");
    check(error_of("#\n08B57F2C\tnan-bits\n").find("line 2") != std::string::npos, "no evidence");
    check(!error_of("08B57F2C\tanything\tx\n").empty(), "another kind");
    check(!error_of("8B57F2C\tnan-bits\tx\n").empty() && !error_of("08b57f2c\tnan-bits\tx\n").empty(), "another way to write the address");
    check(!error_of("08B57F2C\tnan-bits\tx\n08B57F2C\tnan-bits\tx\n").empty(), "twice");

    const auto original = bytes({0x7FC00000u, 0xFFC00001u, 0x3F800000u, 0x7F800000u, 0x7FC00000u});
    auto ours = bytes({0xFFC00000u, 0xFFC00001u, 0x3F800001u, 0xFF800000u, 0x3F800000u});
    check(gt::excuse(NanBits, original, ours) == 1u, "one NaN has other bits");
    check(ours == bytes({0x7FC00000u, 0xFFC00001u, 0x3F800001u, 0xFF800000u, 0x3F800000u}), "a number, an infinity and a NaN against a number are left");

    std::uint32_t unwritten;
    std::memcpy(&unwritten, gt::kUnwritten.data(), 4u);
    const auto kept = bytes({0x08B04EF8u, 7u, 0x12345601u, 9u});
    auto filled = bytes({unwritten, 8u, (unwritten & 0xFFFFFF00u) | 1u, unwritten ^ 0x10u});
    check(gt::excuse(UnwrittenStack, kept, filled) == 2u, "a word and three bytes that nobody wrote");
    check(filled == bytes({0x08B04EF8u, 8u, 0x12345601u, unwritten ^ 0x10u}), "what somebody wrote is left");
    auto nan = bytes({0xFFC00000u});
    check(gt::excuse(UnwrittenStack, bytes({0x7FC00000u}), nan) == 0u, "each kind excuses its own");

    if (failures == 0) std::puts("known_difference: ok");
    return failures == 0 ? 0 : 1;
}
