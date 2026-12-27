#pragma once
// What kinds of objects a function gets while the game runs (docs/superpowers/specs/2026-12-27-typed-memory-design.md, "Evidence from a
// running game"): an object with virtual functions starts with the address of its method table. With GT_TYPE_NOTES=FILE every compared
// function notes, for each integer parameter, the table of the object it points to. tools.types checks its structs against the file.
#include <array>
#include <cstdint>
#include <iosfwd>

#include "psprecomp/guest_memory.hpp"

namespace gt::type_notes {

// The read-only data of the game, where the method tables are (docs/FACTS.md, sections; load base 0x08804000).
inline constexpr std::uint32_t kTablesStart = 0x08C7A7DCu, kTablesEnd = 0x08CDC500u;

bool enabled();
void note(const psprecomp::GuestMemory &memory, std::uint32_t function, const std::array<std::uint32_t, 8> &arguments);
void write(std::ostream &out);  // one line per different one: `address parameter table count`
void save();                    // to GT_TYPE_NOTES, when it is set

} // namespace gt::type_notes
