// Big function 0x08C4F268 (a0 = first, a1 = last, a2 = destination): the uninitialized copy of 0x10-byte records
// {buffer pointer +0, size +4, bytes +8 and +9, word +0xC}. A record whose destination is null is skipped (the destination
// still advances). Otherwise the destination's buffer is a fresh allocation of `size` bytes (0x08B6461C, only when size > 0;
// else the buffer stays null) holding a copy of the source bytes, and the two bytes and the word are copied as they are.
// Returns the destination past the last record.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C4F268 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kRecordBytes = 0x10u;
constexpr u32 kAllocate = 0x08B6461Cu;

} // namespace
} // namespace big_08C4F268
} // namespace gt::game

