// The host's side of drawing without lists (include/gt/render/picture.hpp): the pictures that the library has written, by the address that the game gives
// when it sends them.
#pragma once

#include "gt/render/picture.hpp"

#include <cstdint>
#include <memory>

namespace gt::draw {

void use_direct(bool on);  // before the game begins; off: the lists of the PSP
bool direct();

// What was written for the list that begins at `start`; null when the library did not write it, and then it is read from memory. It stays after another one
// takes its place, for the thread that is drawing it.
std::shared_ptr<const render::Picture> picture_of(std::uint32_t start);

}  // namespace gt::draw

namespace psprecomp { class GuestMemory; }
namespace lcs {
// As execute_ge_list_rendered (lcs_ge_exec.hpp), with the commands of a picture.
void execute_picture_rendered(psprecomp::GuestMemory &memory, const gt::render::Picture &picture);
}  // namespace lcs
