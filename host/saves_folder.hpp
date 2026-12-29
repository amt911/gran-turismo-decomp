// The game's files on the memory stick: the folder of the saved games, and nothing outside it. Making, renaming and
// deleting are for real, so each of these first asks whether the path is inside that folder.
#pragma once

#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string_view>

namespace gt::saves {

// The errors that the PSP gives for files (PPSSPP v1.20.4, Core/HLE/ErrorCodes.h:26-48).
inline constexpr std::uint32_t kNotFound = 0x80010002u;
inline constexpr std::uint32_t kAlreadyExists = 0x80010011u;
inline constexpr std::uint32_t kNotADirectory = 0x80010014u;
inline constexpr std::uint32_t kIsDirectory = 0x80010015u;
inline constexpr std::uint32_t kReadOnly = 0x8001001Eu;
inline constexpr std::uint32_t kNotEmpty = 0x8001005Au;

// Where `path` ("ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/DATA.BIN") is on this machine, when it is something inside the folder
// of the saved games at `root`. Nothing for the folder itself, another device, another folder, or a path with "..".
std::optional<std::filesystem::path> inside(const std::filesystem::path &root, std::string_view path);

std::uint32_t make_directory(const std::filesystem::path &root, std::string_view path);
std::uint32_t remove_file(const std::filesystem::path &root, std::string_view path);
// Only an empty one, as the PSP does.
std::uint32_t remove_directory(const std::filesystem::path &root, std::string_view path);
// Only the file's name counts in `to`: the PSP leaves the file in its folder (PPSSPP, DirectoryFileSystem.cpp:563).
std::uint32_t rename(const std::filesystem::path &root, std::string_view from, std::string_view to);

// The four functions of the system. `root` gives the folder when the game first needs it.
void install(psprecomp::Runtime &runtime, std::function<std::filesystem::path()> root);

} // namespace gt::saves
