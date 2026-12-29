// The walk through a list of commands (host/list_walk.hpp) and the record of every list (host/list_log.hpp).
#include "list_log.hpp"
#include "list_walk.hpp"

#include "psprecomp/guest_memory.hpp"

#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

namespace {
int failures = 0;
void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr std::uint32_t kList = 0x08900000u, kPart = 0x08901000u, kFar = 0x08902000u;
constexpr std::uint32_t kBase = 0x10080000u, kJump = 0x08000000u, kCall = 0x0A000000u, kReturn = 0x0B000000u, kFinish = 0x0F000000u, kEnd = 0x0C000000u;

void put(psprecomp::GuestMemory &memory, std::uint32_t at, std::initializer_list<std::uint32_t> words) {
    for (const std::uint32_t word : words) {
        memory.store32(at, word);
        at += 4u;
    }
}

struct Seen {
    std::vector<std::pair<std::uint32_t, std::uint32_t>> words;
    gt::ListWalk walk;
};
Seen see(const psprecomp::GuestMemory &memory, std::uint32_t list) {
    Seen seen;
    seen.walk = gt::walk_list(memory, list, [&](std::uint32_t address, std::uint32_t word) { seen.words.emplace_back(address, word); });
    return seen;
}

// A list with a jump over one word, and a part that is called.
void put_list(psprecomp::GuestMemory &memory) {
    put(memory, kList, {kBase, 0x21000001u, kCall | (kPart & 0xFFFFFFu), kJump | (kFar & 0xFFFFFFu), 0x21000000u});
    put(memory, kPart, {0xDF000032u, kReturn});
    put(memory, kFar, {0x04030003u, kFinish, kEnd, 0x21000001u});
}

std::string record(const psprecomp::GuestMemory &memory, std::initializer_list<std::pair<std::uint32_t, std::uint64_t>> lists, long long words = -1) {
    std::FILE *file = std::tmpfile();
    gt::ListLog log(file, words);
    for (const auto &[list, vblank] : lists) log.add(memory, list, vblank);
    std::string text(static_cast<std::size_t>(std::ftell(file)), '\0');
    std::rewind(file);
    text.resize(std::fread(text.data(), 1u, text.size(), file));
    std::fclose(file);
    return text;
}
} // namespace

int main() {
    psprecomp::GuestMemory memory;
    put_list(memory);

    const Seen seen = see(memory, kList);
    const std::vector<std::pair<std::uint32_t, std::uint32_t>> order = {
        {kList, kBase}, {kList + 4u, 0x21000001u}, {kList + 8u, kCall | 0x901000u}, {kPart, 0xDF000032u}, {kPart + 4u, kReturn},
        {kList + 12u, kJump | 0x902000u}, {kFar, 0x04030003u}, {kFar + 4u, kFinish}, {kFar + 8u, kEnd}};
    check(seen.words == order, "the words come in the order in which the chip reads them");
    check(seen.walk.end == gt::ListEnd::Finished && seen.walk.words == 9u && seen.walk.without_base == 0u, "it ends at END, with nine words");

    // The base stays out: the address of the jump is only its 24 bits, which is not where the list is.
    put(memory, kList + 0x100u, {kJump | 0x902000u});
    const Seen lost = see(memory, kList + 0x100u);
    check(lost.walk.without_base == 1u, "a jump before any base is counted");
    check(lost.walk.end == gt::ListEnd::OutsideMemory && lost.walk.words == 1u, "and it goes out of the memory");

    // The offset is added to the address.
    put(memory, kList + 0x200u, {0x13089000u, 0x10000000u, kJump | 0x002000u});
    check(see(memory, kList + 0x200u).walk.end == gt::ListEnd::Finished, "an offset of the addresses is added");

    put(memory, kList + 0x300u, {kBase, kJump | 0x900304u});
    check(see(memory, kList + 0x300u).walk.end == gt::ListEnd::TooLong, "a list that jumps to itself is too long");
    check(see(memory, 0x01000000u).walk.end == gt::ListEnd::OutsideMemory, "a list outside the memory");
    put(memory, kList + 0x400u, {kReturn, kEnd});
    check(see(memory, kList + 0x400u).walk.words == 2u, "a return without a call goes on, as in the renderer");

    const std::string before = record(memory, {{kList, 7u}, {kList, 8u}});
    check(before.starts_with("0 vblank 7 list 08900000 words 9 hash "), "a line for each list");
    check(before.find("\n1 vblank 8 list 08900000 words 9 hash ") != std::string::npos, "with its number");
    check(before.ends_with(" finished\n"), "and how it ended");
    const auto hash = [](const std::string &text) { return text.substr(text.find("hash ") + 5u, 16u); };
    memory.store32(kPart, 0xDF000033u);
    check(hash(record(memory, {{kList, 7u}})) != hash(before), "one bit in the part that is called changes the hash");
    memory.store32(kPart, 0xDF000032u);
    check(hash(record(memory, {{kList, 7u}})) == hash(before), "and back it is the same");
    memory.store32(kList + 16u, 0x21000001u);
    check(hash(record(memory, {{kList, 7u}})) == hash(before), "a word that the chip never reads does not count");

    // The same words from another place: the address is said apart, and the hash is of the words alone.
    put(memory, kList + 0x500u, {0x21000001u, kEnd});
    put(memory, kList + 0x600u, {0x21000001u, kEnd});
    check(hash(record(memory, {{kList + 0x500u, 1u}})) == hash(record(memory, {{kList + 0x600u, 1u}})), "the hash does not depend on where the list is");
    check(record(memory, {{kList + 0x100u, 1u}}).ends_with(" outside the memory, 1 without a base\n"), "what is wrong with a list is said");

    const std::string one = record(memory, {{kList + 0x500u, 1u}, {kList + 0x600u, 2u}, {kList + 0x500u, 3u}}, 1);
    check(one.find("\n    08900600 21000001\n    08900604 0C000000\n2 vblank 3 ") != std::string::npos, "the words of the list that was asked for");
    check(one.find("08900500 21000001") == std::string::npos, "and of no other");

    if (failures == 0) std::puts("list_log: all checks passed");
    return failures == 0 ? 0 : 1;
}
