#include "iso_disc.hpp"

#include <algorithm>
#include <array>
#include <fstream>
#include <optional>
#include <set>
#include <stdexcept>

namespace gt {
namespace {

constexpr std::uint64_t kSector = 2048u;
constexpr std::uint64_t kLongestTable = 4u << 20u;  // a directory of 4 MB would have more than 80,000 files
constexpr std::size_t kRecord = 33u;                // before the name

std::uint32_t number(const std::uint8_t *at) { return at[0] | at[1] << 8u | at[2] << 16u | static_cast<std::uint32_t>(at[3]) << 24u; }

// Seven bytes: years since 1900, month, day, hour, minute, second, and quarters of an hour from London.
std::time_t date(const std::uint8_t *at) {
    std::tm parts{};
    parts.tm_year = at[0], parts.tm_mon = at[1] - 1, parts.tm_mday = at[2], parts.tm_hour = at[3], parts.tm_min = at[4], parts.tm_sec = at[5];
    return timegm(&parts) - static_cast<std::int8_t>(at[6]) * 15 * 60;
}

// The path in capital letters and without empty parts; nothing if it tries to go up.
std::optional<std::string> key_of(std::string_view inside) {
    std::string key;
    while (!inside.empty()) {
        const std::string_view part = inside.substr(0, inside.find('/'));
        inside.remove_prefix(std::min(inside.size(), part.size() + 1u));
        if (part.empty() || part == ".") continue;
        if (part == "..") return std::nullopt;
        if (!key.empty()) key += '/';
        for (const char letter : part) key += letter >= 'a' && letter <= 'z' ? static_cast<char>(letter - 'a' + 'A') : letter;
    }
    return key;
}

}  // namespace

IsoDisc::IsoDisc(std::filesystem::path image) : image_(std::move(image)) {
    const auto refuse = [&](const char *why) { throw std::runtime_error(image_.string() + ": " + why); };
    std::ifstream file(image_, std::ios::binary);
    std::error_code error;
    const std::uint64_t size = std::filesystem::file_size(image_, error);
    if (!file || error) refuse("cannot be opened");
    const auto read = [&](std::uint64_t at, std::uint64_t bytes) {
        if (at > size || bytes > size - at) refuse("the disc image is not complete");
        std::vector<std::uint8_t> data(bytes);
        file.seekg(static_cast<std::streamoff>(at));
        if (!file.read(reinterpret_cast<char *>(data.data()), static_cast<std::streamsize>(bytes))) refuse("cannot be read");
        return data;
    };
    if (size < 18u * kSector) refuse("is not a disc image");
    const auto head = read(16u * kSector, kSector);
    if (!std::equal(head.begin(), head.begin() + 6, "\1CD001") || (head[128] | head[129] << 8u) != static_cast<int>(kSector)) refuse("is not a disc image of a PSP game");
    if (number(&head[80]) * kSector > size) refuse("the disc image is not complete");

    entries_.emplace("", Entry{"", true, number(&head[158]) * kSector, number(&head[166]), date(&head[174])});
    std::vector<std::string> left{""};
    std::set<std::uint64_t> seen;
    while (!left.empty()) {
        const std::string directory = std::move(left.back());
        left.pop_back();
        const Entry table = entries_.at(directory);
        if (!seen.insert(table.start).second) refuse("a directory of the disc is inside itself");
        if (table.bytes > kLongestTable) refuse("a directory of the disc is too long");
        const auto data = read(table.start, table.bytes);
        for (std::size_t at = 0u; at < data.size();) {
            const std::size_t length = data[at];
            if (length == 0u) {  // the rest of the sector is empty
                at = (at / kSector + 1u) * kSector;
                continue;
            }
            if (length <= kRecord || length > data.size() - at || kRecord + data[at + 32u] > length) refuse("a directory of the disc is damaged");
            const std::uint8_t *record = &data[at];
            at += length;
            std::string name(reinterpret_cast<const char *>(record + kRecord), record[32]);
            if (name.size() == 1u && (name[0] == '\0' || name[0] == '\1')) continue;  // itself and the one above
            name = name.substr(0, name.find(';'));
            if (name.empty() || name == "." || name == ".." || name.find('/') != std::string::npos) refuse("a directory of the disc is damaged");
            const Entry entry{name, (record[25] & 2u) != 0u, number(record + 2) * kSector, number(record + 10), date(record + 18)};
            if (entry.start > size || entry.bytes > size - entry.start) refuse("the disc image is not complete");
            const std::string key = *key_of(directory + "/" + name);
            if (entries_.emplace(key, entry).second && entry.directory) left.push_back(key);
        }
    }
}

const IsoDisc::Entry *IsoDisc::find(std::string_view inside) const {
    const auto key = key_of(inside);
    const auto found = key ? entries_.find(*key) : entries_.end();
    return found != entries_.end() ? &found->second : nullptr;
}

std::vector<const IsoDisc::Entry *> IsoDisc::list(std::string_view inside) const {
    std::vector<const Entry *> found;
    const auto key = key_of(inside);
    if (!key) return found;
    const std::string start = key->empty() ? "" : *key + "/";
    for (auto entry = entries_.lower_bound(start); entry != entries_.end() && entry->first.starts_with(start); ++entry)
        if (!entry->first.empty() && entry->first.find('/', start.size()) == std::string::npos) found.push_back(&entry->second);
    return found;
}

}  // namespace gt
