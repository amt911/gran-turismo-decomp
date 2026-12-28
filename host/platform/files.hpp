// What the rest of the host asks the files that the game has open. The game's own functions are in answers.hpp.
#pragma once

#include "gt/memory.hpp"
#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <string>

namespace gt::host {

// Before the game starts, with no file open. `runtime` knows the game's memory and where the files of its disc are, `saves` gives the folder of the
// saved games, and `disc_ready` is called when the game asks for the disc.
void start_files(psprecomp::Runtime &runtime, std::function<std::filesystem::path()> saves, std::function<void()> disc_ready);

bool is_open(s32 file);
// Opened by its place on the disc and not by its name.
bool is_disc_place(s32 file);

// The files of the disc that the game has seen in a directory, by their path here: each has the place that we gave it.
struct DiscFile {
    std::filesystem::path path;
    u32 sector{};
    std::uint64_t bytes{};
};
const std::map<std::string, DiscFile> &disc_files();

// Where the film came from whose first bytes the game read into `address`: the films are inside GT.VOL. Null when none did.
struct PlaceInFile {
    std::filesystem::path path;
    std::uint64_t offset{};
};
const PlaceInFile *film_read_into(u32 address);

}  // namespace gt::host
