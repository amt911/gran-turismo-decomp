// bsearch from the C library statically linked into GT's executable.
//
// Runtime 0x08B77C14 (ELF vaddr 0x373C14). Name evidence: behaviour — bsearch(key, base, count, size,
// compare) with the comparator as the fifth (EABI t0) argument: halves [0, count) calling
// compare(key, base + size * mid) and returns the matching element or NULL. GT's busiest SDK function
// on the way to a race (1.6 million calls).

#include "decomp_registry.hpp"
#include "guest_call.hpp"

namespace gt::libc {

} // namespace gt::libc

