// Fuzz-found draft, fixed against the asm and verified by synthetic cases (hand-built layouts, config/synth_corpus/08B6300C.txt).
//
// 0x08B6300C is the __vmi_class_type_info::__do_dyncast of the C++ runtime (libstdc++ tinfo.cc): `this` (a0) is the
// type_info of a class with several bases (its base array starts at +0x14, one {type_info *, offset_flags} pair of
// 8 bytes each, the count at +0xC and its flags at +8), a1 = src2dst, a2 = access_path, a3 = dst_type, t0 = obj_ptr,
// t1 = src_type, t2 = src_ptr and t3 = the result record (+0 dst_ptr, +4 whole2dst, +8 whole2src, +0xC dst2src,
// +0x10 whole_details). It walks the bases from the last to the first, asking each base type through vtable slot 0x1C
// (__do_dyncast of the base) with a zeroed record on the frame, and merges the base's answer into the result.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B6300C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


} // namespace
} // namespace big_08B6300C
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_08B6300C::name, gt::ReturnKind::kind)
