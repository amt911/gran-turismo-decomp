// Structured rewrites of functions from 08C79E44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets an object's two table pointers in turn from the pairs at `source` (+0, +0xC, then +4, +8), constructing the member at
// object+4 in between. a0 = object, a1 = the source words.
GT_FUNCTION(0x08C79E44u, func_08C79E44, Word, (Game &game, Ptr<Object_08C79E44> object, Ptr<Object_08C79E44_1> source)) {
    GT_FRAME(0x10u);

    const u32 first_table = source->f0;
    const u32 first_base = source->fC;
    const u32 first_offset = word(game, first_table - 0xCu);
    object->f0 = first_table;
    put(game, object + first_offset, first_base);
    Filebuf_destroy(game, address_of(object->file_buffer));

    const u32 table = source->f4;
    const u32 base = source->f8;
    const u32 offset = word(game, table - 0xCu);
    object->f0 = table;
    put(game, object + offset, base);
    return table;
}

// Sets the tables of the object at a0 around the construction of the member at +4, then hands the part at +0xA8 to 0x08B6543C.
GT_FUNCTION(0x08C79ED8u, Ofstream_destroy, Void, (Game &game, Ptr<Object_08C79A90> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CDC374;
        object->fA8.method_table = methods_08CDC388;
        Filebuf_destroy(game, address_of(object->filebuf));

        const u32 table = g_ofstream_destroy_table;
        const u32 base = g_ofstream_destroy_base;
        const u32 offset = word(game, table - 0xCu);
        object->method_table = table;
        put(game, object + offset, base);
        object->fA8.method_table = methods_08CDB088;
    }
    destroy_callback_list_and_reference(game, address_of(object->fA8));
}

// Fills the object at a0 from the source at a1: its table and the words at source+0x20 / +0x24, the member at +0xC, and then
// 0x08C553B0 with the words from source+4.
GT_FUNCTION(0x08C7A688u, assign_file_stream_from_source, Word, (Game &game, Ptr<Object_08C553B0> object, Ptr<Object_08C7A688_1> source)) {
    GT_FRAME(0x10u);

    const u32 table = source->f0;
    const u32 field_24 = source->f24;
    const u32 base = source->f20;
    const u32 offset = word(game, table - 0xCu);
    object->method_table = table;
    put(game, object + offset, base);
    object->secondary_method_table = field_24;
    Filebuf_destroy(game, address_of(object->file_buffer));
    return install_vtable_pointers(game, object, address_of(source->f4));
}

// Sets the three tables of the object at a0, constructs the member at +0xC, runs 0x08C553B0 with the words at 0x08CDC424 and
// hands the part at +0xB0 to 0x08B6543C.
GT_FUNCTION(0x08C7A730u, Fstream_destroy, Void, (Game &game, Ptr<Object_08C553B0> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CDC454;
        object->stream_block.method_table = methods_08CDC47C;
        object->secondary_method_table = methods_08CDC468;
        Filebuf_destroy(game, address_of(object->file_buffer));
        install_vtable_pointers(game, object, &g_fstream_vtable);
        object->stream_block.method_table = methods_08CDB088;
    }
    destroy_callback_list_and_reference(game, object + 0xB0u);
}

} // namespace gt::game
