// The malloc front ends of the C library statically linked into GT (newlib-style: each function has
// a reentrant _r twin that ignores its struct _reent argument). All of them end in the allocator core
// at 0x08B35840 (memalign(alignment, size), src/libc/memalign.cpp).
//
// Runtime addresses: malloc 0x08B35DA0, _malloc_r 0x08B35DAC. Name evidence: memalign with the
// default alignment 4, and the _r twin's argument shift. calloc (0x08B35DDC) and realloc (0x08B35E3C)
// sit right after, by shape (malloc + memset 0; malloc + memcpy + free).
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// malloc(size): memalign with the default alignment of 4.
GT_FUNCTION(0x08B35DA0u, gt_libc_malloc, DoubleWord, (Game &game, u32 size)) {
    return gt_libc_memalign(game, 4u, size);
}

// malloc variant: memalign with a page alignment of 4096.
GT_FUNCTION(0x08B35D94u, func_08B35D94, Word, (Game &game, u32 size)) {
    return static_cast<u32>(gt_libc_memalign(game, 0x1000u, size));
}

// malloc_r(reent, size): the reentrant twin ignores its reent argument and calls malloc(size).
GT_FUNCTION(0x08B35DACu, gt_libc_malloc_r, Word, (Game &game, u32, u32 size)) {
    return static_cast<u32>(gt_libc_malloc(game, size));
}

} // namespace gt::game
