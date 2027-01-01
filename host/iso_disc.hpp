// The files of a disc image (ISO 9660), so that the game can be played from the player's own ISO without extracting it.
// Only what a PSP disc has: sectors of 2,048 bytes and names in capital letters; no extensions (Joliet, Rock Ridge).
#pragma once

#include <cstdint>
#include <ctime>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace gt {

class IsoDisc {
public:
    struct Entry {
        std::string name;  // without the ";1" that some discs add
        bool directory{};
        std::uint64_t start{}, bytes{};  // where it is in the image
        std::time_t written{};
    };

    // Reads all the tables at once. A std::runtime_error with the file's name says what is wrong with it.
    explicit IsoDisc(std::filesystem::path image);

    [[nodiscard]] const std::filesystem::path &image() const noexcept { return image_; }
    // "PSP_GAME/USRDIR/GT.VOL", in any letters; "" is the root. Null if it is not there.
    [[nodiscard]] const Entry *find(std::string_view inside) const;
    // What a directory has, by name; nothing for a file.
    [[nodiscard]] std::vector<const Entry *> list(std::string_view inside) const;

private:
    std::filesystem::path image_;
    std::map<std::string, Entry> entries_;  // by the whole path in capital letters
};

}  // namespace gt
