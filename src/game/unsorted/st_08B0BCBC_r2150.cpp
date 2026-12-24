// Structured rewrites of functions from 08B0BCBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0BCBC_r2150 {

using namespace gt::game::structured;

namespace {

static void copy_record_r2150(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x40u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + offset + part * 4u, word(rt, source + offset + part * 4u));
    }
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    put(rt, destination + 0x44u, word(rt, source + 0x44u));
    put(rt, destination + 0x48u, word(rt, source + 0x48u));
}

} // namespace

// Unpacks an archive (object a0, source a1) into directory a3, naming entries under a2, through a buffer of t0 bytes.
// v0 = 1 when every entry went through, 0 when the archive did not open, an entry aborted or one failed.
void func_08B0BCBC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x520u);
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 prefix = argument(ctx, 2);
    const u32 root = argument(ctx, 3);
    const u32 buffer_size = argument(ctx, 4);
    const u32 chunk = frame.at(0x0u);
    const u32 request = frame.at(0x8u);
    const u32 path = frame.at(0x10u);
    const u32 other = frame.at(0x20u);
    const u32 status = frame.at(0x60u);
    const u32 name_buffer = frame.at(0xE0u);
    const u32 archive = frame.at(0x1E0u);
    const u32 writer = frame.at(0x2F8u);
    put(rt, frame.at(0x4E0u), prefix);
    put(rt, frame.at(0x4E4u), root);
    put(rt, frame.at(0x4F4u), 0u);
    call(rt, ctx, 0x08B0CC04u, {archive});
    u32 result = 0u;
    if (call(rt, ctx, 0x08B0BB3Cu, {object, source, archive}) != 0u) {
        const u32 header = word(rt, object + 4u);
        const u32 count = __builtin_bswap32(word(rt, header + 0xCu));
        u32 data_offset = __builtin_bswap32(word(rt, header + 0x18u));
        result = 1u;
        put(rt, frame.at(0x4DCu), count);
        put(rt, frame.at(0x4D8u), data_offset);
        const u32 buffer = call(rt, ctx, 0x08B2B4D8u, {0x10u, buffer_size});
        if (signed_of(count) > 0) {
            u32 all_written = 1u;
            u32 index = 0u;
            do {
                put(rt, frame.at(0x4D4u), all_written);
                put(rt, frame.at(0x4D0u), index);
                call(rt, ctx, 0x08B0F1F4u, {root});
                call(rt, ctx, 0x08B0CC04u, {writer});
                put(rt, path, status);
                put(rt, path + 4u, 0x80u);
                put(rt, path + 8u, 0u);
                put8(rt, status, 0u);
                call(rt, ctx, 0x08B1CBFCu, {path, root});
                call(rt, ctx, 0x08B238C0u, {path});
                call(rt, ctx, 0x08B0EC60u, {frame.at(0x410u), word(rt, path)});
                copy_record_r2150(rt, other, frame.at(0x410u));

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
                put(rt, frame.at(0x4D8u), data_offset);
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
                const u32 name = __builtin_bswap32(word(rt, word(rt, object + 4u) + name_field));
                if (s8_at(rt, name) != '.' || s8_at(rt, name + 1u) != '.') {
                    put(rt, path, name_buffer);
                    put(rt, path + 4u, 0x80u);
                    put(rt, path + 8u, 0u);
                    put8(rt, name_buffer, 0u);
                    call(rt, ctx, 0x08B23928u, {path, prefix});
                    call(rt, ctx, 0x08B23A70u,
                         {path, __builtin_bswap32(word(rt, word(rt, object + 4u) + name_field))});
                    if (!complete) {
                        put(rt, frame.at(0x4D4u), 0u);
                    } else {
                        put(rt, other, frame.at(0x160u));
                        put(rt, other + 4u, 0x80u);
                        put(rt, other + 8u, 0u);
                        put8(rt, frame.at(0x160u), 0u);
                        call(rt, ctx, 0x08B1CBFCu, {other, name_buffer});
                        call(rt, ctx, 0x08B238C0u, {other});
                        call(rt, ctx, 0x08B0EC60u, {frame.at(0x450u), word(rt, other)});
                        copy_record_r2150(rt, status, frame.at(0x450u));
                        if (word(rt, status) != 0u && call(rt, ctx, 0x08B0F06Cu, {word(rt, other), 1u}) != 0u) {
                            put(rt, frame.at(0x4D4u), 0u);
                        } else {
                            call(rt, ctx, 0x08B0EC60u, {frame.at(0x490u), word(rt, path)});
                            copy_record_r2150(rt, status, frame.at(0x490u));
                            if (word(rt, status) == 0u) {
                                const u32 made = call(rt, ctx, 0x08B0F1F4u, {word(rt, path)});
                                if (made != 0u && made != 9u) {
                                    put(rt, frame.at(0x4D4u), 0u);
                                } else if (call(rt, ctx, 0x08B0EFACu, {root, word(rt, path)}) != 0u) {
                                    put(rt, frame.at(0x4D4u), 0u);
                                }
                            } else if (call(rt, ctx, 0x08B0EFACu, {root, word(rt, path)}) != 0u) {
                                put(rt, frame.at(0x4D4u), 0u);
                            }
                        }
                    }
                }
                call(rt, ctx, 0x08B0C808u, {writer});
                const u32 next_index = index + 1u;
                put(rt, frame.at(0x4D0u), next_index);
                index = next_index;
            } while (count != index);
            all_written = word(rt, frame.at(0x4D4u));
            result = all_written;
        }
        call(rt, ctx, 0x08B35254u, {buffer});
        call(rt, ctx, 0x08B0C778u, {archive});
    }
    call(rt, ctx, 0x08B0C808u, {archive});
    give(ctx, result);  // s0, restored from 0x4D4 and cleared by every abort
}

// (source = a0, a1 = 1, a2:a3 = two keys, t0/t1 = two flags, t2 = optional output word): 0x08B33C0C looks the source up;
// when the handle is non-negative and the keys are not both zero, 0x08B33B30 checks them and 0x08B33D3C reads on a match
// (or both keys zero); 0x08B33A24 always releases. The handle (or its release answer, or 0x80020324 on a mismatch) goes
// to the output word when given. Returns the read value when 0x08B33D3C's answer is non-negative, else 0.
void func_08B33F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 key_a = argument(ctx, 2);
    const u32 key_b = argument(ctx, 3);
    const u32 flag_t0 = argument(ctx, 4);
    const u32 flag_t1 = argument(ctx, 5);
    const u32 out = argument(ctx, 6);
    GuestFrame frame(ctx, 0x30u);
    u32 result = 0u;
    const u32 handle = call(rt, ctx, 0x08B33C0Cu, {source, 1u, 0u, key_b});
    u32 stored = handle;
    if (signed_of(handle) >= 0) {
        bool read = (key_a | key_b) == 0u;
        if (!read) {
            const u64 checked = call_wide(rt, ctx, 0x08B33B30u, {handle, flag_t0, key_a, key_b, 0u});
            const u32 value = static_cast<u32>(checked);
            const u32 second = static_cast<u32>(checked >> 32);
            if (signed_of(second) < 0) {
                stored = call(rt, ctx, 0x08B33A24u, {handle});
            } else if (value == key_a && second == key_b) {
                read = true;
            } else {
                call(rt, ctx, 0x08B33A24u, {handle});
                stored = 0x80020324u;
            }
        }
        if (read) {
            const u32 answer = call(rt, ctx, 0x08B33D3Cu, {handle, flag_t0, flag_t1});
            if (signed_of(answer) >= 0) {
                result = answer;
                stored = 0u;
            } else {
                stored = answer;
            }
            const u32 released = call(rt, ctx, 0x08B33A24u, {handle});
            if (stored == 0u) stored = released;
        }
    }
    if (out != 0u) put(rt, out, stored);
    give(ctx, result);
}

// For each index below the count at object+0x10 (re-read after every call), tests the bit `index` in the
// bitmap at *bits and calls 0x08B37C24(object, bits, index) when it is set. Leaves (index < count) in v0 at the end.
void func_08B37D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 bits = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 count = static_cast<s32>(word(rt, object + 0x10u));
    if (count <= 0) return;
    s32 index = 0;
    while (true) {
        const s32 adjust = index < 0 ? 7 : 0;
        const s32 byte_offset = (index + adjust) >> 3;
        const u32 byte = u8_at(rt, word(rt, bits) + static_cast<u32>(byte_offset));
        const s32 shift = ((index + adjust) & 7) - adjust;
        const bool set = ((static_cast<s32>(byte) >> (shift & 31)) & 1) != 0;
        ++index;
        if (set) {
            call(rt, ctx, 0x08B37C24u, {object, bits, static_cast<u32>(index - 1)});
            count = static_cast<s32>(word(rt, object + 0x10u));
        }
        give(ctx, static_cast<u32>(index) < static_cast<u32>(count) ? 1u : 0u);
        if (!(index < count)) return;
    }
}

// Parses a value through 0x08B38A84/0x08B38A14 into the out-word at a1, cleared along with a2 first; returns 5 for a
// closing 0x7D token, 0xE otherwise.
void func_08B38B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out_a = argument(ctx, 1);
    const u32 out_b = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out_a, 0u);
    put(rt, out_b, 0u);
    if (call(rt, ctx, 0x08B38A84u, {self}) == 0u) {
        give(ctx, 0xEu);
        return;
    }
    const u32 token = call(rt, ctx, 0x08B38A14u, {self});
    if (token == 0xFFFFFFFFu) {
        give(ctx, 0xEu);
        return;
    }
    if (token == 0x2Cu) {
        if (call(rt, ctx, 0x08B38A84u, {self}) == 0u) {
            give(ctx, 0xEu);
            return;
        }
    } else {
        const u32 value = word(rt, out_a);
        call(rt, ctx, 0x08B388FCu, {self, value, out_b});
    }
    const u32 kind = call(rt, ctx, 0x08B38A14u, {self});
    if (kind == 0xFFFFFFFFu) {
        give(ctx, 0xEu);
        return;
    }
    give(ctx, kind == 0x7Du ? 5u : 0xEu);
}

// Initialises the object at a0: writes vtable 0x08CDA928, table 0x08CDA908, zero fields; +0x10 takes the word at
// a1+4 (retained when non-null), then vtable 0x08CDA8E8 and table 0x08CDA908 into +0xC/+0x14/+0x1C. Returns 0x08CDA8E8.
void func_08B39424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    put16(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    const u32 member = word(rt, source + 4u);
    put(rt, self + 0x10u, member);
    if (member != 0u) retain_block(rt, ctx, member);
    put(rt, self + 0x1Cu, 0x08CDA908u);
    put(rt, self + 0xCu, 0x08CDA8E8u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, 0x08CDA908u);
    put(rt, self + 0x20u, 0u);
    give(ctx, 0x08CDA8E8u);
}

// Same initialisation as 0x08B39424 for the object at a0: vtables 0x08CDA928 then 0x08CDA8E8, table 0x08CDA908, zero
// fields; +0x10 takes the word at a1+4 (retained when non-null). Returns 0x08CDA8E8.
void func_08B39484(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    put16(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    const u32 member = word(rt, source + 4u);
    put(rt, self + 0x10u, member);
    if (member != 0u) retain_block(rt, ctx, member);
    put(rt, self + 0x1Cu, 0x08CDA908u);
    put(rt, self + 0xCu, 0x08CDA8E8u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, 0x08CDA908u);
    put(rt, self + 0x20u, 0u);
    give(ctx, 0x08CDA8E8u);
}

} // namespace st_08B0BCBC_r2150
} // namespace gt::game

GT_DECOMP(0x08B0BCBCu, gt::game::st_08B0BCBC_r2150::func_08B0BCBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B33F44u, gt::game::st_08B0BCBC_r2150::func_08B33F44, gt::ReturnKind::Word);
GT_DECOMP(0x08B37D8Cu, gt::game::st_08B0BCBC_r2150::func_08B37D8C, gt::ReturnKind::Word);
GT_DECOMP(0x08B38B40u, gt::game::st_08B0BCBC_r2150::func_08B38B40, gt::ReturnKind::Word);
GT_DECOMP(0x08B39424u, gt::game::st_08B0BCBC_r2150::func_08B39424, gt::ReturnKind::Word);
GT_DECOMP(0x08B39484u, gt::game::st_08B0BCBC_r2150::func_08B39484, gt::ReturnKind::Word);
