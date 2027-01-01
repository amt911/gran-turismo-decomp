// The start with the player's own image of the disc: is it the game that we know, and its executable without the PSP's cipher.
// Both are done once and remembered in the player's data folder (docs/superpowers/specs/2026-11-11-standalone-app-design.md, section 2).
#pragma once

#include "iso_disc.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <istream>
#include <string>

namespace gt::first_start {

using Progress = std::function<void(std::uint64_t done, std::uint64_t all)>;  // bytes of the image

struct Hashes {  // SHA1, config/checksums.sha1
    std::string image = "c84473375e3cd000d8f14c5905e6514389fd6a40";
    std::string elf = "8746583fa8298f6447132988a01b236a8c5994b0";
};

// The rest of `data`, in small letters.
[[nodiscard]] std::string sha1_of(std::istream &data, const std::function<void(std::uint64_t)> &progress = {});

// $XDG_DATA_HOME/turismo-pc, or ~/.local/share/turismo-pc.
[[nodiscard]] std::filesystem::path data_folder();

// The game's executable, ready to be loaded, in `data`. `decrypter` is pspdecrypt: a program apart, because of its licence (GPL-3.0).
// A std::runtime_error has a text for the player.
[[nodiscard]] std::filesystem::path ready(const IsoDisc &disc, const std::filesystem::path &data, const std::filesystem::path &decrypter, const Progress &progress,
                                          const Hashes &hashes = {});

// The image of the last good start, also if it is no longer there; empty if there was none.
[[nodiscard]] std::filesystem::path remembered_disc(const std::filesystem::path &data);
// The image of the last good start, if it is still there; empty if not.
[[nodiscard]] std::filesystem::path last_disc(const std::filesystem::path &data);

}  // namespace gt::first_start
