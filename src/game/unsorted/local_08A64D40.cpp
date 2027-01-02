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

u32 write_header(Game &game, u32 self, u32 kind, u32 vtable) {
    put8(game, self + 4u, static_cast<u8>(kind));
    const u32 low = word(game, self + 4u) & 0xFFu;
    put(game, self, vtable);
    put(game, self + 4u, low);
    return low;
}

} // namespace

// Class_08CD28B8_construct_2 with other constants:
GT_FUNCTION(0x08A64D40u, Class_08CD28B8_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 1u, methods_08CD28B8);
    return methods_08CD28B8;
}

// Templates of their families (the members are the batch 143 rows below).
GT_FUNCTION(0x08A64D64u, Class_08CD28B8_construct_2, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 1u, methods_08CD28B8);
}

GT_FUNCTION(0x08A64FC4u, Class_08CD2930_construct_2, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<u32> source)) {
    write_header(game, self, 4u, methods_08CD2930);
    Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A6553Cu, Class_08CD29D0_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 8u, methods_08CD29D0);
    return methods_08CD29D0;
}

GT_FUNCTION(0x08A65560u, Class_08CD29D0_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 8u, methods_08CD29D0);
}

GT_FUNCTION(0x08A66018u, Class_08CD2C00_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 22u, methods_08CD2C00);
    return methods_08CD2C00;
}

GT_FUNCTION(0x08A6603Cu, Class_08CD2C00_construct_2, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 22u, methods_08CD2C00);
}

GT_FUNCTION(0x08A660C8u, Class_08CD2C28_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 23u, methods_08CD2C28);
    return methods_08CD2C28;
}

GT_FUNCTION(0x08A660ECu, Class_08CD2C28_construct_2, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 23u, methods_08CD2C28);
}

GT_FUNCTION(0x08A661BCu, Class_08CD2C50_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 24u, methods_08CD2C50);
    return methods_08CD2C50;
}

GT_FUNCTION(0x08A661E0u, Class_08CD2C50_construct_2, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 24u, methods_08CD2C50);
}

GT_FUNCTION(0x08A66378u, Class_08CD2CA0_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 26u, methods_08CD2CA0);
    return methods_08CD2CA0;
}

GT_FUNCTION(0x08A6639Cu, Class_08CD2CA0_construct_2, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 26u, methods_08CD2CA0);
}

GT_FUNCTION(0x08A6651Cu, Class_08CD2D18_construct_2, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<u32> source)) {
    write_header(game, self, 29u, methods_08CD2D18);
    String_copy(game, self + 8u, source);
}

GT_FUNCTION(0x08A667C8u, Class_08CD2D68_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 31u, methods_08CD2D68);
    return methods_08CD2D68;
}

GT_FUNCTION(0x08A667ECu, Class_08CD2D68_construct_2, Void, (Game &game, Ptr<Object_08A63714> block)) {
    write_header(game, block, 31u, methods_08CD2D68);
}

GT_FUNCTION(0x08A6696Cu, Class_08CD2DB8_construct_2, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<u32> source)) {
    write_header(game, self, 33u, methods_08CD2DB8);
    Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A66C34u, Class_08CD2E08_construct_2, Void, (Game &game, Ptr<Object_08A63714> self, u32 src)) {
    write_header(game, self, 35u, methods_08CD2E08);
    copy_construct_symbol_vector(game, address_of(self->symbol), src);
}

GT_FUNCTION(0x08A675B8u, Class_08CD2EF8_construct_2, Void, (Game &game, Ptr<Object_08A63714> self, u32 source)) {
    write_header(game, self, 41u, methods_08CD2EF8);
    func_08A90480(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A67898u, Class_08CD2F70_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 44u, methods_08CD2F70);
    return methods_08CD2F70;
}

GT_FUNCTION(0x08A678BCu, Class_08CD2F70_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 44u, methods_08CD2F70);
}

GT_FUNCTION(0x08A67B34u, Class_08CD2FE8_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 47u, methods_08CD2FE8);
    return methods_08CD2FE8;
}

GT_FUNCTION(0x08A67B58u, Class_08CD2FE8_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 47u, methods_08CD2FE8);
}

GT_FUNCTION(0x08A67C54u, Class_08CD3010_construct_2, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<u32> source)) {
    write_header(game, self, 48u, methods_08CD3010);
    Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A67F34u, Class_08CD3088_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 51u, methods_08CD3088);
    return methods_08CD3088;
}

GT_FUNCTION(0x08A67F58u, Class_08CD3088_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 51u, methods_08CD3088);
}

GT_FUNCTION(0x08A68028u, Class_08CD30B0_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 52u, methods_08CD30B0);
    return methods_08CD30B0;
}

GT_FUNCTION(0x08A6804Cu, Class_08CD30B0_construct_2, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 52u, methods_08CD30B0);
}

GT_FUNCTION(0x08A680D8u, Class_08CD30D8_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 53u, methods_08CD30D8);
    return methods_08CD30D8;
}

GT_FUNCTION(0x08A680FCu, Class_08CD30D8_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 53u, methods_08CD30D8);
}

GT_FUNCTION(0x08A681CCu, Class_08CD3100_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 54u, methods_08CD3100);
    return methods_08CD3100;
}

GT_FUNCTION(0x08A681F0u, Class_08CD3100_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 54u, methods_08CD3100);
}

GT_FUNCTION(0x08A68388u, Class_08CD3260_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 56u, methods_08CD3260);
    return methods_08CD3260;
}

GT_FUNCTION(0x08A683ACu, Class_08CD3260_construct_2, Void, (Game &game, Ptr<Object_08A63714> object)) {
    write_header(game, object, 56u, methods_08CD3260);
}

GT_FUNCTION(0x08A68438u, Class_08CD3288_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 57u, methods_08CD3288);
    return methods_08CD3288;
}

GT_FUNCTION(0x08A6845Cu, Class_08CD3288_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 57u, methods_08CD3288);
}

GT_FUNCTION(0x08A687B4u, Class_08CD3548_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 61u, methods_08CD3548);
    return methods_08CD3548;
}

GT_FUNCTION(0x08A687D8u, Class_08CD3548_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 61u, methods_08CD3548);
}

GT_FUNCTION(0x08A688A8u, Class_08CD3570_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 62u, methods_08CD3570);
    return methods_08CD3570;
}

GT_FUNCTION(0x08A688CCu, Class_08CD3570_construct_2, Void, (Game &game, u32 object)) {
    write_header(game, object, 62u, methods_08CD3570);
}

GT_FUNCTION(0x08A68BF4u, Class_08CD3610_construct, Word, (Game &game, u32 object)) {
    write_header(game, object, 66u, methods_08CD3610);
    return methods_08CD3610;
}

} // namespace gt::game
