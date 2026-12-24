// Structured rewrites of functions from 08B08B60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B08B60 {

using namespace gt::game::structured;

// Copies structure a1 into a0: scalar fields, the part at +0x10 via 0x08B09298, the word +0x40, 0xA0 bytes from +0x44,
// 0xC0 bytes from +0xE4 and the word +0x1A8; returns that last word.
void func_08B08B60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 byte_8 = u8_at(rt, source + 8u);
    const u32 word_0 = word(rt, source);
    const u32 word_4 = word(rt, source + 4u);
    const u32 byte_9 = u8_at(rt, source + 9u);
    const u32 byte_a = u8_at(rt, source + 0xAu);
    const u32 word_c = word(rt, source + 0xCu);
    const u32 byte_38 = static_cast<u32>(s8_at(rt, source + 0x38u));
    const u32 byte_39 = static_cast<u32>(s8_at(rt, source + 0x39u));
    const u32 byte_3a = static_cast<u32>(s8_at(rt, source + 0x3Au));
    const u32 half_1a4 = u16_at(rt, source + 0x1A4u);
    const u32 half_3c = static_cast<u32>(s16_at(rt, source + 0x3Cu));
    put8(rt, destination + 8u, byte_8);
    put(rt, destination, word_0);
    put(rt, destination + 4u, word_4);
    put8(rt, destination + 9u, byte_9);
    put8(rt, destination + 0xAu, byte_a);
    put(rt, destination + 0xCu, word_c);
    put8(rt, destination + 0x38u, byte_38);
    put8(rt, destination + 0x39u, byte_39);
    put8(rt, destination + 0x3Au, byte_3a);
    put16(rt, destination + 0x1A4u, half_1a4);
    put16(rt, destination + 0x3Cu, half_3c);
    call(rt, ctx, 0x08B09298u, {destination + 0x10u, source + 0x10u});
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + 0x44u + offset + part * 4u, word(rt, source + 0x44u + offset + part * 4u));
    }
    for (u32 offset = 0u; offset < 0xC0u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + 0xE4u + offset + part * 4u, word(rt, source + 0xE4u + offset + part * 4u));
    }
    const u32 last = word(rt, source + 0x1A8u);
    put(rt, destination + 0x1A8u, last);
    give(ctx, last);
}

// Handles an owner record (kind at +4) for arg: kind 1 calls 0x08B0980C and, when the text at +0x14 matches 0x08B089D4, 0x08B08D30;
// kind 2 resolves arg through 0x08B0980C/0x08B08898 and posts 0x08B30660; other kinds skip straight to the post. In all cases
// 0x08B09538 is called with a 0x20-byte record on the stack. v0 is left by the last call (0 on the early exits).
void func_08B0A1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 kind = word(rt, owner + 0x4u);
    bool post = false;
    if (kind == 1u) {
        const u32 q = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 text = word(rt, owner + 0x14u);
        give(ctx, text);
        if (text != 0u) {
            const u32 expected = word(rt, owner + 0x10u);
            const u32 r = call(rt, ctx, 0x08B089D4u, {q});
            if (expected == r) {
                call(rt, ctx, 0x08B08D30u, {q, text});
                post = true;
            }
        }
    } else if (kind == 2u) {
        const u32 q = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 found = call(rt, ctx, 0x08B08898u, {q});
        if (found != 0u) {
            const u32 service = call(rt, ctx, 0x08B09A04u, {arg});
            const u32 f2 = word(rt, owner + 0x8u);
            const u32 f3 = word(rt, owner + 0xCu);
            const u32 f1 = word(rt, found);
            const u32 r = call(rt, ctx, 0x08B089D4u, {found});
            put(rt, frame.at(0x0u), 0u);
            put(rt, frame.at(0x4u), 0u);
            call(rt, ctx, 0x08B30660u, {service, arg, f2, f3, f1, r, 1u, 1u});
            post = true;
        }
    } else {
        post = true;
    }
    if (post) {
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x24u), owner);
        put(rt, frame.at(0x10u), 0x20u);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        call(rt, ctx, 0x08B09538u, {frame.at(0x10u)});
    }
}

// (self, mode, a2, a3): object = 0x08B0A5F0(self, mode ^ 2); when non-null, answers its virtual +0xF0(object, mode == 2 ? a2 : -1, a3)
// (also left in v1), else 0.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 third = argument(ctx, 3);
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    const u32 object = call(rt, ctx, 0x08B0A5F0u, {argument(ctx, 0), mode});
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    give_pair(ctx, answer, answer);
}

// (record, callback): with a callback, calls it with each byte-swapped word at the start of the 0x10-byte entries from
// record+0x24; the count is the byte-swapped word at record+0xC. v0 is the raw count word unless a callback changes it.
void func_08B0B7DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 callback = argument(ctx, 1);
    if (callback == 0u) return;
    const u32 raw = word(rt, self + 0xCu);
    const s32 count = signed_of(__builtin_bswap32(raw));
    give(ctx, raw);
    if (count <= 0) return;
    u32 entry = self + 0x24u;
    s32 index = 0;
    do {
        const u32 value = __builtin_bswap32(word(rt, entry));
        ++index;
        entry += 0x10u;
        call(rt, ctx, callback, {value});
    } while (index != count);
}

static void copy_record_627_r2090(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + offset + part * 4u, word(rt, source + offset + part * 4u));
    }
    put(rt, destination + 0x30u, word(rt, source + 0x30u));
    put(rt, destination + 0x34u, word(rt, source + 0x34u));
    put(rt, destination + 0x38u, word(rt, source + 0x38u));
}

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
                copy_record_627_r2090(rt, other, frame.at(0x410u));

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
                        copy_record_627_r2090(rt, status, frame.at(0x450u));
                        if (word(rt, status) != 0u && call(rt, ctx, 0x08B0F06Cu, {word(rt, other), 1u}) != 0u) {
                            put(rt, frame.at(0x4D4u), 0u);
                        } else {
                            call(rt, ctx, 0x08B0EC60u, {frame.at(0x490u), word(rt, path)});
                            copy_record_627_r2090(rt, status, frame.at(0x490u));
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

} // namespace st_08B08B60
} // namespace gt::game

GT_DECOMP(0x08B08B60u, gt::game::st_08B08B60::func_08B08B60, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A1F0u, gt::game::st_08B08B60::func_08B0A1F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08B08B60::func_08B0A6E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B7DCu, gt::game::st_08B08B60::func_08B0B7DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0BCBCu, gt::game::st_08B08B60::func_08B0BCBC, gt::ReturnKind::Word);
