// Structured rewrites of functions from 08B0BCBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0BCBC {

using namespace gt::game::structured;

namespace {

// `wsbw`: the two bytes of each halfword change places.
static u32 swap_half_bytes_627(u32 value) {
    return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
}

// An empty string object {data, capacity 0x80, 0} over `buffer`.
static void open_string_627(Runtime &rt, u32 string, u32 buffer) {
    put(rt, string, buffer);
    put(rt, string + 4u, 0x80u);
    put(rt, string + 8u, 0u);
    put8(rt, buffer, 0u);
}

// Copies the 0x3C-byte record that 0x08B0EC60 fills in.
static void copy_record_627(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// Unpacks an archive (object a0, source a1) into directory a3, naming entries under a2, through a buffer of t0 bytes.
// v0 = 1 when every entry went through, 0 when the archive did not open, an entry aborted or one failed.
void func_08B0BCBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 prefix = argument(ctx, 2);
    const u32 root = argument(ctx, 3);
    const u32 buffer_size = argument(ctx, 4);
    GuestFrame frame(ctx, 0x520u);
    const u32 chunk = frame.at(0x0u);
    const u32 request = frame.at(0x8u);
    const u32 path = frame.at(0x10u);
    const u32 other = frame.at(0x20u);
    const u32 archive = frame.at(0x1E0u);
    const u32 writer = frame.at(0x2F8u);

    call(rt, ctx, 0x08B0CC04u, {archive});
    u32 result = 0u;
    if (call(rt, ctx, 0x08B0BB3Cu, {object, source, archive}) != 0u) {
        const u32 header = word(rt, object + 4u);
        const u32 count = swap_half_bytes_627(word(rt, header + 0xCu));
        u32 data_offset = swap_half_bytes_627(word(rt, header + 0x18u));
        result = 1u;
        const u32 buffer = call(rt, ctx, 0x08B2B4D8u, {0x10u, buffer_size});
        if (signed_of(count) > 0) {
            u32 all_written = 1u;
            u32 index = 0u;
            do {
                call(rt, ctx, 0x08B0F1F4u, {root});
                call(rt, ctx, 0x08B0CC04u, {writer});
                open_string_627(rt, path, frame.at(0x60u));
                call(rt, ctx, 0x08B1CBFCu, {path, root});
                call(rt, ctx, 0x08B238C0u, {path});
                call(rt, ctx, 0x08B0EC60u, {frame.at(0x410u), word(rt, path)});
                copy_record_627(rt, other, frame.at(0x410u));

                bool abort = word(rt, other) != 0u && call(rt, ctx, 0x08B0F06Cu, {word(rt, path), 1u}) != 0u;
                if (!abort) {
                    call(rt, ctx, 0x08B0C99Cu, {writer, root, 1u, 1u});
                    abort = word(rt, writer + 4u) != 0u;
                }
                u32 length = 0u;
                if (!abort) {
                    length = call(rt, ctx, 0x08B0B294u, {object, data_offset});
                    if (length == 0u) {
                        call(rt, ctx, 0x08B0C778u, {writer});
                        abort = true;
                    }
                }
                if (abort) {
                    call(rt, ctx, 0x08B0C808u, {writer});
                    all_written = 0u;
                    break;
                }

                // The entry takes a whole number of 16-byte blocks in the archive.
                const u32 padded = (length + 0xFu) & ~0xFu;
                data_offset += padded;
                bool complete = true;
                if (signed_of(padded) > 0) {
                    u32 done = 0u;
                    do {
                        const u32 left = padded - done;
                        const u32 size = signed_of(left) < signed_of(buffer_size) ? left : buffer_size;
                        const u32 end = done + size;
                        const u32 padding = signed_of(length) < signed_of(end) ? end - length : 0u;
                        put(rt, request + 4u, size);
                        put(rt, request, buffer);
                        const u32 got = call(rt, ctx, 0x08B0C650u, {archive, request, size});
                        const u32 useful = got - padding;
                        done += got;
                        if (signed_of(got) < signed_of(size)) {
                            complete = false;
                            break;
                        }
                        put(rt, chunk, buffer);
                        put(rt, chunk + 4u, useful);
                        const u32 wrote = call(rt, ctx, 0x08B0C508u, {writer, chunk});
                        if (signed_of(wrote) < signed_of(useful)) {
                            complete = false;
                            break;
                        }
                    } while (signed_of(done) < signed_of(padded));
                }
                call(rt, ctx, 0x08B0C778u, {writer});

                const u32 name_field = index * 16u + 0x20u;
                const u32 name = swap_half_bytes_627(word(rt, word(rt, object + 4u) + name_field));
                if (s8_at(rt, name) != '.' || s8_at(rt, name + 1u) != '.') {
                    const u32 name_buffer = frame.at(0xE0u);
                    open_string_627(rt, path, name_buffer);
                    call(rt, ctx, 0x08B23928u, {path, prefix});
                    call(rt, ctx, 0x08B23A70u,
                         {path, swap_half_bytes_627(word(rt, word(rt, object + 4u) + name_field))});
                    if (!complete) {
                        all_written = 0u;
                    } else {
                        open_string_627(rt, other, frame.at(0x160u));
                        call(rt, ctx, 0x08B1CBFCu, {other, name_buffer});
                        call(rt, ctx, 0x08B238C0u, {other});
                        call(rt, ctx, 0x08B0EC60u, {frame.at(0x450u), word(rt, other)});
                        const u32 status = frame.at(0x60u);
                        copy_record_627(rt, status, frame.at(0x450u));
                        bool failed =
                            word(rt, status) != 0u && call(rt, ctx, 0x08B0F06Cu, {word(rt, other), 1u}) != 0u;
                        if (!failed) {
                            call(rt, ctx, 0x08B0EC60u, {frame.at(0x490u), word(rt, path)});
                            copy_record_627(rt, status, frame.at(0x490u));
                            bool rename = word(rt, status) != 0u;
                            if (!rename) {
                                const u32 made = call(rt, ctx, 0x08B0F1F4u, {word(rt, path)});
                                rename = made == 0u || made == 9u;
                                failed = !rename;
                            }
                            if (rename) failed = call(rt, ctx, 0x08B0EFACu, {root, word(rt, path)}) != 0u;
                        }
                        if (failed) all_written = 0u;
                    }
                }
                call(rt, ctx, 0x08B0C808u, {writer});
                ++index;
            } while (count != index);
            result = all_written;
        }
        call(rt, ctx, guest::free, {buffer});
        call(rt, ctx, 0x08B0C778u, {archive});
    }
    call(rt, ctx, 0x08B0C808u, {archive});
    give(ctx, result);
}

// Looks up the object for a0 (0x08B0C43C) and hands (object, a0, a1) to its method at vtable +0x98; 0 when there is none.
void func_08B0C454(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0u);
            return;
        }
        method = word(rt, word(rt, object) + 0x98u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle, value});
}

// Looks up the object for a0 and hands (object, a0) to its method at vtable +0x94; -1 when there is none.
void func_08B0C4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        method = word(rt, word(rt, object) + 0x94u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle});
}

// Looks up the object for a0 and hands (object, a0, a1) to its method at vtable +0x90; -1 when there is none.
void func_08B0C508(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        method = word(rt, word(rt, object) + 0x90u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle, value});
}

// Looks up the object for a0 and hands (object, a0) to its method at vtable +0x8C (64-bit result); -1 when there is none.
void func_08B0C56C(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    u32 object;
    u32 table;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
            return;
        }
        table = word(rt, object);
        method = word(rt, table + 0x8Cu);
    }
    give_pair(ctx, method, table);
    tail_call(ctx, method, {object, handle});
}

// Looks up the object for a0 and hands (object, a0, a1, 1) to its method at vtable +0x84; -1 when there is none.
void func_08B0C650(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        method = word(rt, word(rt, object) + 0x84u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle, value, 1u});
}

// Looks up the object for a0 and hands (object, a0, a1) to its method at vtable +0x80; -1 when there is none.
void func_08B0C6B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        method = word(rt, word(rt, object) + 0x80u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle, value});
}

// Destructor of the object at a0: installs its vtable, closes it, destroys the member at +0x20 and the base parts.
void func_08B0C7C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD7B80u);
        give(ctx, 0x08CD7B80u);
        call(rt, ctx, 0x08B0C778u, {object});
        call(rt, ctx, 0x08B0DDF0u, {object + 0x20u});
        call(rt, ctx, 0x08B0C1D8u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Opens the object at a0 on a block taken from its pool at +0x20 (a1), with settings a2, a3 and t0.
// v0 = the status of 0x08B0C880, or -1 when no block was given.
void func_08B0C8D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 field_7c = argument(ctx, 3);
    const u32 field_94 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B0C778u, {object, name, mode, field_7c, field_94});
    const u32 block = call(rt, ctx, 0x08B0EA48u, {object + 0x20u, name});
    put(rt, object + 8u, block);
    if (block == 0u) {
        put(rt, object + 4u, 2u);
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    put(rt, block + 0x54u, object);
    call(rt, ctx, 0x08B0DE84u, {word(rt, object + 8u), mode});
    put(rt, word(rt, object + 8u) + 0x7Cu, field_7c);
    put(rt, word(rt, object + 8u) + 0x94u, field_94);
    call(rt, ctx, 0x08B0DF0Cu, {word(rt, object + 8u)});
    const u32 status = call(rt, ctx, 0x08B0C880u, {object});
    if (signed_of(status) < 0) call(rt, ctx, 0x08B0C358u, {object});
    give(ctx, status);
}

// 0x08B0C8D8 with mode 0: (a0, a1, 0, a2, a3).
void func_08B0C99C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    tail_call(ctx, 0x08B0C8D8u, {argument(ctx, 0), argument(ctx, 1), 0u, argument(ctx, 2), argument(ctx, 3)});
}

// Constructor of the object at a0: the base one (0x08B0CBCC), then its vtable, the function at +0x18 and empty fields.
void func_08B0CD6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B0CBCCu, {object});
    put(rt, object + 0x18u, 0x08B0C9B8u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object, 0x08CD7B68u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put8(rt, object + 0x30u, 0u);
    put(rt, object + 0x1Cu, 0u);
    give(ctx, 0x08CD7B68u);
}

// Calls the method at vtable +0x3C of the object at a0; a zero answer falls through to the method at +0x60.
void func_08B0D01C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 table;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u) return;
        table = word(rt, object);
        method = word(rt, table + 0x60u);
    }
    give(ctx, table);
    tail_call(ctx, method, {object});
}

} // namespace st_08B0BCBC
} // namespace gt::game

GT_DECOMP(0x08B0BCBCu, gt::game::st_08B0BCBC::func_08B0BCBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C454u, gt::game::st_08B0BCBC::func_08B0C454, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C4B8u, gt::game::st_08B0BCBC::func_08B0C4B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C508u, gt::game::st_08B0BCBC::func_08B0C508, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C56Cu, gt::game::st_08B0BCBC::func_08B0C56C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B0C650u, gt::game::st_08B0BCBC::func_08B0C650, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C6B8u, gt::game::st_08B0BCBC::func_08B0C6B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C7C4u, gt::game::st_08B0BCBC::func_08B0C7C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C8D8u, gt::game::st_08B0BCBC::func_08B0C8D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C99Cu, gt::game::st_08B0BCBC::func_08B0C99C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0CD6Cu, gt::game::st_08B0BCBC::func_08B0CD6C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0D01Cu, gt::game::st_08B0BCBC::func_08B0D01C, gt::ReturnKind::Word);
