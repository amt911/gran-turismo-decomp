// GT_LIST_LOG=FILE: one line for each list of commands that the game gives to the graphics chip, with a hash of all its words, so that two runs can be
// compared list by list (tools/both_forms.sh). GT_LIST_WORDS=N: the words of list N too, with their addresses.
// The vertices and textures that a list points at are not in it.
#pragma once

#include "psprecomp/guest_memory.hpp"

#include <cstdint>
#include <cstdio>

namespace gt {

class ListLog {
public:
    // Neither opens nor closes the file. `words`: the number of the list whose words are written; -1, none.
    ListLog(std::FILE *file, long long words) : file_(file), words_(words) {}
    void add(const psprecomp::GuestMemory &memory, std::uint32_t list, std::uint64_t vblank);

private:
    std::FILE *file_;
    long long words_;
    long long lists_ = 0;
};

// Writes the list where GT_LIST_LOG says; nothing without it.
void log_list(const psprecomp::GuestMemory &memory, std::uint32_t list, std::uint64_t vblank);

} // namespace gt
