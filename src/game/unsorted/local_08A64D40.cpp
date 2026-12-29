// Functions that share the helpers of this file.
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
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
GT_FUNCTION(0x08A64D40u, func_08A64D40, Word, (Game &game, u32 object)) {
    write_header(game, object, 1u, methods_08CD28B8);
    return methods_08CD28B8;
}

// Templates of their families (the members are the batch 143 rows below).
GT_FUNCTION(0x08A64D64u, func_08A64D64, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 1u, methods_08CD28B8);
}

GT_FUNCTION(0x08A64FC4u, func_08A64FC4, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<u32> source)) {
    write_header(game, self, 4u, methods_08CD2930);
    func_08A6972C(game, address_of(self->f8), source);
}

GT_FUNCTION(0x08A6553Cu, func_08A6553C, Word, (Game &game, u32 object)) {
    write_header(game, object, 8u, methods_08CD29D0);
    return methods_08CD29D0;
}

GT_FUNCTION(0x08A65560u, func_08A65560, Void, (Game &game, u32 object)) {
    write_header(game, object, 8u, methods_08CD29D0);
}

GT_FUNCTION(0x08A66018u, func_08A66018, Word, (Game &game, u32 object)) {
    write_header(game, object, 22u, methods_08CD2C00);
    return methods_08CD2C00;
}

GT_FUNCTION(0x08A6603Cu, func_08A6603C, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 22u, methods_08CD2C00);
}

GT_FUNCTION(0x08A660C8u, func_08A660C8, Word, (Game &game, u32 object)) {
    write_header(game, object, 23u, methods_08CD2C28);
    return methods_08CD2C28;
}

GT_FUNCTION(0x08A660ECu, func_08A660EC, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 23u, methods_08CD2C28);
}

GT_FUNCTION(0x08A661BCu, func_08A661BC, Word, (Game &game, u32 object)) {
    write_header(game, object, 24u, methods_08CD2C50);
    return methods_08CD2C50;
}

GT_FUNCTION(0x08A661E0u, func_08A661E0, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 24u, methods_08CD2C50);
}

GT_FUNCTION(0x08A66378u, func_08A66378, Word, (Game &game, u32 object)) {
    write_header(game, object, 26u, methods_08CD2CA0);
    return methods_08CD2CA0;
}

GT_FUNCTION(0x08A6639Cu, func_08A6639C, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 26u, methods_08CD2CA0);
}

GT_FUNCTION(0x08A6651Cu, func_08A6651C, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<u32> source)) {
    write_header(game, self, 29u, methods_08CD2D18);
    func_08B88F44(game, self + 8u, source);
}

GT_FUNCTION(0x08A667C8u, func_08A667C8, Word, (Game &game, u32 object)) {
    write_header(game, object, 31u, methods_08CD2D68);
    return methods_08CD2D68;
}

GT_FUNCTION(0x08A667ECu, func_08A667EC, Void, (Game &game, Ptr<Object_08A63714> block)) {
    write_header(game, block, 31u, methods_08CD2D68);
}

GT_FUNCTION(0x08A6696Cu, func_08A6696C, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<u32> source)) {
    write_header(game, self, 33u, methods_08CD2DB8);
    func_08A6972C(game, address_of(self->f8), source);
}

GT_FUNCTION(0x08A66C34u, func_08A66C34, Void, (Game &game, Ptr<Object_08A63714> self, u32 src)) {
    write_header(game, self, 35u, methods_08CD2E08);
    func_08A75D04(game, address_of(self->f8), src);
}

GT_FUNCTION(0x08A675B8u, func_08A675B8, Void, (Game &game, Ptr<Object_08A63714> self, u32 source)) {
    write_header(game, self, 41u, methods_08CD2EF8);
    func_08A90480(game, address_of(self->f8), source);
}

GT_FUNCTION(0x08A67898u, func_08A67898, Word, (Game &game, u32 object)) {
    write_header(game, object, 44u, methods_08CD2F70);
    return methods_08CD2F70;
}

GT_FUNCTION(0x08A678BCu, func_08A678BC, Void, (Game &game, u32 object)) {
    write_header(game, object, 44u, methods_08CD2F70);
}

GT_FUNCTION(0x08A67B34u, func_08A67B34, Word, (Game &game, u32 object)) {
    write_header(game, object, 47u, methods_08CD2FE8);
    return methods_08CD2FE8;
}

GT_FUNCTION(0x08A67B58u, func_08A67B58, Void, (Game &game, u32 object)) {
    write_header(game, object, 47u, methods_08CD2FE8);
}

GT_FUNCTION(0x08A67C54u, func_08A67C54, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<u32> source)) {
    write_header(game, self, 48u, methods_08CD3010);
    func_08A6972C(game, address_of(self->f8), source);
}

GT_FUNCTION(0x08A67F34u, func_08A67F34, Word, (Game &game, u32 object)) {
    write_header(game, object, 51u, methods_08CD3088);
    return methods_08CD3088;
}

GT_FUNCTION(0x08A67F58u, func_08A67F58, Void, (Game &game, u32 object)) {
    write_header(game, object, 51u, methods_08CD3088);
}

GT_FUNCTION(0x08A68028u, func_08A68028, Word, (Game &game, u32 object)) {
    write_header(game, object, 52u, methods_08CD30B0);
    return methods_08CD30B0;
}

GT_FUNCTION(0x08A6804Cu, func_08A6804C, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 52u, methods_08CD30B0);
}

GT_FUNCTION(0x08A680D8u, func_08A680D8, Word, (Game &game, u32 object)) {
    write_header(game, object, 53u, methods_08CD30D8);
    return methods_08CD30D8;
}

GT_FUNCTION(0x08A680FCu, func_08A680FC, Void, (Game &game, u32 object)) {
    write_header(game, object, 53u, methods_08CD30D8);
}

GT_FUNCTION(0x08A681CCu, func_08A681CC, Word, (Game &game, u32 object)) {
    write_header(game, object, 54u, methods_08CD3100);
    return methods_08CD3100;
}

GT_FUNCTION(0x08A681F0u, func_08A681F0, Void, (Game &game, u32 object)) {
    write_header(game, object, 54u, methods_08CD3100);
}

GT_FUNCTION(0x08A68388u, func_08A68388, Word, (Game &game, u32 object)) {
    write_header(game, object, 56u, methods_08CD3260);
    return methods_08CD3260;
}

GT_FUNCTION(0x08A683ACu, func_08A683AC, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 56u, methods_08CD3260);
}

GT_FUNCTION(0x08A68438u, func_08A68438, Word, (Game &game, u32 object)) {
    write_header(game, object, 57u, methods_08CD3288);
    return methods_08CD3288;
}

GT_FUNCTION(0x08A6845Cu, func_08A6845C, Void, (Game &game, u32 object)) {
    write_header(game, object, 57u, methods_08CD3288);
}

GT_FUNCTION(0x08A687B4u, func_08A687B4, Word, (Game &game, u32 object)) {
    write_header(game, object, 61u, methods_08CD3548);
    return methods_08CD3548;
}

GT_FUNCTION(0x08A687D8u, func_08A687D8, Void, (Game &game, u32 object)) {
    write_header(game, object, 61u, methods_08CD3548);
}

GT_FUNCTION(0x08A688A8u, func_08A688A8, Word, (Game &game, u32 object)) {
    write_header(game, object, 62u, methods_08CD3570);
    return methods_08CD3570;
}

GT_FUNCTION(0x08A688CCu, func_08A688CC, Void, (Game &game, u32 object)) {
    write_header(game, object, 62u, methods_08CD3570);
}

GT_FUNCTION(0x08A68BF4u, func_08A68BF4, Word, (Game &game, u32 object)) {
    write_header(game, object, 66u, methods_08CD3610);
    return methods_08CD3610;
}

} // namespace gt::game
