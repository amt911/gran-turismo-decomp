// Structured rewrites of functions from 08B0A1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0A1F0 {

using namespace gt::game::structured;

namespace {

// Copies a 0x24-byte record (four 16-byte blocks plus the trailing 8 bytes, as the unrolled loops do).
static void copy_record_r2180(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x30u; offset += 16u) {
        for (u32 word_index = 0u; word_index < 4u; ++word_index)
            put(rt, to + offset + word_index * 4u, word(rt, from + offset + word_index * 4u));
    }
    put(rt, to + 0x30u, word(rt, from + 0x30u));
    put(rt, to + 0x34u, word(rt, from + 0x34u));
    put(rt, to + 0x38u, word(rt, from + 0x38u));
}

} // namespace

// Handles an owner record (kind at +4) for arg: kind 1 calls 0x08B0980C and, when the text at +0x14 matches 0x08B089D4, 0x08B08D30;
// kind 2 resolves arg through 0x08B0980C/0x08B08898 and posts 0x08B30660; other kinds skip straight to the post. In all cases
// 0x08B09538 is called with a 0x20-byte record on the stack. v0 is left by the last call (or by the 0x14 load on a mismatch).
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
                copy_record_r2180(rt, other, frame.at(0x410u));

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
                        copy_record_r2180(rt, status, frame.at(0x450u));
                        if (word(rt, status) != 0u && call(rt, ctx, 0x08B0F06Cu, {word(rt, other), 1u}) != 0u) {
                            put(rt, frame.at(0x4D4u), 0u);
                        } else {
                            call(rt, ctx, 0x08B0EC60u, {frame.at(0x490u), word(rt, path)});
                            copy_record_r2180(rt, status, frame.at(0x490u));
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

// Polls 0x08B2DE00 with a0 = 100000 until it returns zero, waiting with 0x08B2E2B8 between polls; returns that zero.
void func_08B33AF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    for (;;) {
        const u32 busy = call(rt, ctx, 0x08B2DE00u, {100000u});
        if (busy == 0u) return;
        call(rt, ctx, 0x08B2E2B8u, {100000u});
    }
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
        if (!(index < count)) {
            give(ctx, 0u);
            return;
        }
    }
}

} // namespace st_08B0A1F0
} // namespace gt::game

GT_DECOMP(0x08B0A1F0u, gt::game::st_08B0A1F0::func_08B0A1F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08B0A1F0::func_08B0A6E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0BCBCu, gt::game::st_08B0A1F0::func_08B0BCBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B33AF4u, gt::game::st_08B0A1F0::func_08B33AF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B33F44u, gt::game::st_08B0A1F0::func_08B33F44, gt::ReturnKind::Word);
GT_DECOMP(0x08B37D8Cu, gt::game::st_08B0A1F0::func_08B37D8C, gt::ReturnKind::Word);
