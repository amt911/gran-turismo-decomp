// Functions that share the helpers of this file.
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 write_header(Runtime &rt, u32 self, u32 kind, u32 vtable) {
    put8(rt, self + 4u, static_cast<u8>(kind));
    const u32 low = word(rt, self + 4u) & 0xFFu;
    put(rt, self, vtable);
    put(rt, self + 4u, low);
    return low;
}

} // namespace

// func_08A64D64 with other constants:
GT_FUNCTION(0x08A64D40u, func_08A64D40, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 1u, 0x08CD28B8u);
    return 0x08CD28B8u;
}

// Templates of their families (the members are the batch 143 rows below).
GT_FUNCTION(0x08A64D64u, func_08A64D64, Void, (Game &game, Ptr<Object_08A63714> a0)) {
    write_header(game, a0, 1u, 0x08CD28B8u);
}

GT_FUNCTION(0x08A64FC4u, func_08A64FC4, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<Object_08808608> a1)) {
    write_header(game, self, 4u, 0x08CD2930u);
    func_08A6972C(game, address_of(self->f8), a1);
}

GT_FUNCTION(0x08A6553Cu, func_08A6553C, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 8u, 0x08CD29D0u);
    return 0x08CD29D0u;
}

GT_FUNCTION(0x08A65560u, func_08A65560, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 8u, 0x08CD29D0u);
}

GT_FUNCTION(0x08A66018u, func_08A66018, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 22u, 0x08CD2C00u);
    return 0x08CD2C00u;
}

GT_FUNCTION(0x08A6603Cu, func_08A6603C, Void, (Game &game, Ptr<Object_08A63714> a0)) {
    write_header(game, a0, 22u, 0x08CD2C00u);
}

GT_FUNCTION(0x08A660C8u, func_08A660C8, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 23u, 0x08CD2C28u);
    return 0x08CD2C28u;
}

GT_FUNCTION(0x08A660ECu, func_08A660EC, Void, (Game &game, Ptr<Object_08A63714> a0)) {
    write_header(game, a0, 23u, 0x08CD2C28u);
}

GT_FUNCTION(0x08A661BCu, func_08A661BC, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 24u, 0x08CD2C50u);
    return 0x08CD2C50u;
}

GT_FUNCTION(0x08A661E0u, func_08A661E0, Void, (Game &game, Ptr<Object_08A63714> a0)) {
    write_header(game, a0, 24u, 0x08CD2C50u);
}

GT_FUNCTION(0x08A66378u, func_08A66378, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 26u, 0x08CD2CA0u);
    return 0x08CD2CA0u;
}

GT_FUNCTION(0x08A6639Cu, func_08A6639C, Void, (Game &game, Ptr<Object_08A63714> a0)) {
    write_header(game, a0, 26u, 0x08CD2CA0u);
}

GT_FUNCTION(0x08A6651Cu, func_08A6651C, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<Object_08808608> a1)) {
    write_header(game, self, 29u, 0x08CD2D18u);
    func_08B88F44(game, self + 8u, a1);
}

GT_FUNCTION(0x08A667C8u, func_08A667C8, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 31u, 0x08CD2D68u);
    return 0x08CD2D68u;
}

GT_FUNCTION(0x08A667ECu, func_08A667EC, Void, (Game &game, Ptr<Object_08A63714> a0)) {
    write_header(game, a0, 31u, 0x08CD2D68u);
}

GT_FUNCTION(0x08A6696Cu, func_08A6696C, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<Object_08808608> a1)) {
    write_header(game, self, 33u, 0x08CD2DB8u);
    func_08A6972C(game, address_of(self->f8), a1);
}

GT_FUNCTION(0x08A66C34u, func_08A66C34, Void, (Game &game, Ptr<Object_08A63714> self, u32 a1)) {
    write_header(game, self, 35u, 0x08CD2E08u);
    func_08A75D04(game, address_of(self->f8), a1);
}

GT_FUNCTION(0x08A675B8u, func_08A675B8, Void, (Game &game, Ptr<Object_08A63714> self, u32 a1)) {
    write_header(game, self, 41u, 0x08CD2EF8u);
    func_08A90480(game, address_of(self->f8), a1);
}

GT_FUNCTION(0x08A67898u, func_08A67898, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 44u, 0x08CD2F70u);
    return 0x08CD2F70u;
}

GT_FUNCTION(0x08A678BCu, func_08A678BC, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 44u, 0x08CD2F70u);
}

GT_FUNCTION(0x08A67B34u, func_08A67B34, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 47u, 0x08CD2FE8u);
    return 0x08CD2FE8u;
}

GT_FUNCTION(0x08A67B58u, func_08A67B58, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 47u, 0x08CD2FE8u);
}

GT_FUNCTION(0x08A67C54u, func_08A67C54, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<Object_08808608> a1)) {
    write_header(game, self, 48u, 0x08CD3010u);
    func_08A6972C(game, address_of(self->f8), a1);
}

GT_FUNCTION(0x08A67F34u, func_08A67F34, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 51u, 0x08CD3088u);
    return 0x08CD3088u;
}

GT_FUNCTION(0x08A67F58u, func_08A67F58, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 51u, 0x08CD3088u);
}

GT_FUNCTION(0x08A68028u, func_08A68028, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 52u, 0x08CD30B0u);
    return 0x08CD30B0u;
}

GT_FUNCTION(0x08A6804Cu, func_08A6804C, Void, (Game &game, Ptr<Object_08A63714> a0)) {
    write_header(game, a0, 52u, 0x08CD30B0u);
}

GT_FUNCTION(0x08A680D8u, func_08A680D8, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 53u, 0x08CD30D8u);
    return 0x08CD30D8u;
}

GT_FUNCTION(0x08A680FCu, func_08A680FC, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 53u, 0x08CD30D8u);
}

GT_FUNCTION(0x08A681CCu, func_08A681CC, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 54u, 0x08CD3100u);
    return 0x08CD3100u;
}

GT_FUNCTION(0x08A681F0u, func_08A681F0, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 54u, 0x08CD3100u);
}

GT_FUNCTION(0x08A68388u, func_08A68388, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 56u, 0x08CD3260u);
    return 0x08CD3260u;
}

GT_FUNCTION(0x08A683ACu, func_08A683AC, Void, (Game &game, Ptr<Object_08A63714> a0)) {
    write_header(game, a0, 56u, 0x08CD3260u);
}

GT_FUNCTION(0x08A68438u, func_08A68438, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 57u, 0x08CD3288u);
    return 0x08CD3288u;
}

GT_FUNCTION(0x08A6845Cu, func_08A6845C, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 57u, 0x08CD3288u);
}

GT_FUNCTION(0x08A687B4u, func_08A687B4, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 61u, 0x08CD3548u);
    return 0x08CD3548u;
}

GT_FUNCTION(0x08A687D8u, func_08A687D8, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 61u, 0x08CD3548u);
}

GT_FUNCTION(0x08A688A8u, func_08A688A8, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 62u, 0x08CD3570u);
    return 0x08CD3570u;
}

GT_FUNCTION(0x08A688CCu, func_08A688CC, Void, (Game &game, u32 a0)) {
    write_header(game, a0, 62u, 0x08CD3570u);
}

GT_FUNCTION(0x08A68BF4u, func_08A68BF4, Word, (Game &game, u32 a0)) {
    write_header(game, a0, 66u, 0x08CD3610u);
    return 0x08CD3610u;
}

} // namespace gt::game
