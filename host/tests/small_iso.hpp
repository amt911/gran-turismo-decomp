// A small ISO 9660 of a test's own, written from a list of files: no data of the game.
#pragma once

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace gt::test {

struct SmallIso {
    static constexpr std::uint32_t kSector = 2048u;
    std::map<std::string, std::string> files;  // "PSP_GAME/USRDIR/GT.VOL" -> what it has inside
    std::string after_name;                    // ";1" on the discs of a computer

    std::vector<std::uint8_t> bytes() const {
        std::map<std::string, std::uint32_t> place{{"", 0u}}, length;  // directories, "" is the root
        for (const auto &[name, inside] : files)
            for (std::size_t slash = name.find('/'); slash != std::string::npos; slash = name.find('/', slash + 1u)) place[name.substr(0, slash)] = 0u;
        for (auto &[directory, at] : place) length[directory] = static_cast<std::uint32_t>(table(directory, place, length, {}).size());
        std::uint32_t next = 18u;
        for (auto &[directory, at] : place) at = next, next += length[directory] / kSector;
        std::map<std::string, std::uint32_t> starts;
        for (const auto &[name, inside] : files) starts[name] = next, next += sectors(inside.size());
        std::vector<std::uint8_t> disc(std::size_t{next} * kSector);
        std::uint8_t *head = disc.data() + 16u * kSector;
        std::copy_n("\1CD001\1", 7, head);
        number(head + 80, next), number16(head + 128, kSector);
        const auto root = record(std::string(1, '\0'), place[""], length[""], true);
        std::copy(root.begin(), root.end(), head + 156);
        std::copy_n("\377CD001\1", 7, disc.data() + 17u * kSector);
        for (const auto &[directory, at] : place) {
            const auto made = table(directory, place, length, starts);
            std::copy(made.begin(), made.end(), disc.begin() + std::size_t{at} * kSector);
        }
        for (const auto &[name, inside] : files) std::copy(inside.begin(), inside.end(), disc.begin() + std::size_t{starts[name]} * kSector);
        return disc;
    }
    void write(const std::filesystem::path &path) const { write(path, bytes()); }
    static void write(const std::filesystem::path &path, const std::vector<std::uint8_t> &disc) {
        std::ofstream(path, std::ios::binary).write(reinterpret_cast<const char *>(disc.data()), static_cast<std::streamsize>(disc.size()));
    }

    static void number16(std::uint8_t *to, std::uint32_t value) { to[0] = to[3] = static_cast<std::uint8_t>(value), to[1] = to[2] = static_cast<std::uint8_t>(value >> 8u); }
    static void number(std::uint8_t *to, std::uint32_t value) {
        for (unsigned i = 0u; i < 4u; ++i) to[i] = to[7u - i] = static_cast<std::uint8_t>(value >> (8u * i));
    }

private:
    static std::uint32_t sectors(std::size_t size) { return static_cast<std::uint32_t>((size + kSector - 1u) / kSector); }
    static std::vector<std::uint8_t> record(const std::string &name, std::uint32_t at, std::uint32_t size, bool directory) {
        std::vector<std::uint8_t> made((33u + name.size() + 1u) & ~std::size_t{1u});
        made[0] = static_cast<std::uint8_t>(made.size());
        number(made.data() + 2, at), number(made.data() + 10, size);
        const std::uint8_t date[7] = {109, 9, 14, 14, 46, 38, 36};  // 2009-09-14 14:46:38 in Japan: 05:46:38 UTC
        std::copy_n(date, 7, made.data() + 18);
        made[25] = directory ? 2u : 0u, made[32] = static_cast<std::uint8_t>(name.size());
        std::copy(name.begin(), name.end(), made.begin() + 33);
        return made;
    }
    std::vector<std::uint8_t> table(const std::string &directory, const std::map<std::string, std::uint32_t> &place, const std::map<std::string, std::uint32_t> &length,
                                    const std::map<std::string, std::uint32_t> &starts) const {
        std::vector<std::uint8_t> made;
        const auto add = [&](const std::vector<std::uint8_t> &one) {
            if (made.size() % kSector + one.size() > kSector) made.resize(std::size_t{sectors(made.size())} * kSector);  // a record does not cross a sector
            made.insert(made.end(), one.begin(), one.end());
        };
        const auto value = [](const auto &of, const std::string &name) { return of.contains(name) ? of.at(name) : 0u; };
        const auto inside = [&](const std::string &name) {  // its own name here, or nothing
            if (name.empty() || (!directory.empty() && !name.starts_with(directory + "/"))) return std::string();
            const std::string rest = directory.empty() ? name : name.substr(directory.size() + 1u);
            return rest.find('/') == std::string::npos ? rest : std::string();
        };
        const std::string above = directory.find('/') == std::string::npos ? "" : directory.substr(0, directory.rfind('/'));
        add(record(std::string(1, '\0'), value(place, directory), value(length, directory), true));
        add(record(std::string(1, '\1'), value(place, above), value(length, above), true));
        for (const auto &[name, at] : place)
            if (const std::string own = inside(name); !own.empty()) add(record(own, at, value(length, name), true));
        for (const auto &[name, text] : files)
            if (const std::string own = inside(name); !own.empty()) add(record(own + after_name, value(starts, name), static_cast<std::uint32_t>(text.size()), false));
        made.resize(std::size_t{sectors(made.size())} * kSector);
        return made;
    }
};

}  // namespace gt::test
