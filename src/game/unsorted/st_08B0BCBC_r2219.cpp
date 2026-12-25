// Structured rewrites of functions from 08B0BCBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0BCBC_r2219 {

using namespace gt::game::structured;

namespace {

// Copies the 0x3C-byte record at `from` to `to`.
static void copy_record_r2219(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x30u; offset += 16u) {
        for (u32 word_index = 0u; word_index < 4u; ++word_index)
            put(rt, to + offset + word_index * 4u, word(rt, from + offset + word_index * 4u));
    }
    put(rt, to + 0x30u, word(rt, from + 0x30u));
    put(rt, to + 0x34u, word(rt, from + 0x34u));
    put(rt, to + 0x38u, word(rt, from + 0x38u));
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
        const u32 first_offset = __builtin_bswap32(word(rt, header + 0x18u));
        result = 1u;
        put(rt, frame.at(0x4DCu), count);
        put(rt, frame.at(0x4D8u), first_offset);
        const u32 buffer = call(rt, ctx, 0x08B2B4D8u, {0x10u, buffer_size});
        if (s32_at(rt, frame.at(0x4DCu)) > 0) {
            bool aborted = false;
            put(rt, frame.at(0x4D4u), 1u);
            put(rt, frame.at(0x4D0u), 0u);
            do {
                call(rt, ctx, 0x08B0F1F4u, {word(rt, frame.at(0x4E4u))});
                call(rt, ctx, 0x08B0CC04u, {writer});
                const u32 root_now = word(rt, frame.at(0x4E4u));
                put(rt, path, status);
                put(rt, path + 4u, 0x80u);
                put(rt, path + 8u, 0u);
                put8(rt, status, 0u);
                call(rt, ctx, 0x08B1CBFCu, {path, root_now});
                call(rt, ctx, 0x08B238C0u, {path});
                call(rt, ctx, 0x08B0EC60u, {frame.at(0x410u), word(rt, path)});
                copy_record_r2219(rt, other, frame.at(0x410u));

                bool abort = word(rt, other) != 0u && call(rt, ctx, 0x08B0F06Cu, {word(rt, path), 1u}) != 0u;
                if (!abort) {
                    call(rt, ctx, 0x08B0C99Cu, {writer, word(rt, frame.at(0x4E4u)), 1u, 1u});
                    abort = word(rt, writer + 4u) != 0u;
                }
                u32 length = 0u;
                u32 data_offset = 0u;
                if (!abort) {
                    data_offset = word(rt, frame.at(0x4D8u));
                    length = call(rt, ctx, 0x08B0B294u, {object, data_offset});
                    if (length == 0u) {
                        call(rt, ctx, 0x08B0C778u, {writer});
                        abort = true;
                    }
                }
                if (abort) {
                    call(rt, ctx, 0x08B0C808u, {writer});
                    aborted = true;
                    break;
                }

                // The entry takes a whole number of 16-byte blocks in the archive.
                const u32 padded = (length + 0xFu) & ~0xFu;
                put(rt, frame.at(0x4D8u), word(rt, frame.at(0x4D8u)) + padded);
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

                const u32 name_field = word(rt, frame.at(0x4D0u)) * 16u + 0x20u;
                const u32 name = __builtin_bswap32(word(rt, word(rt, object + 4u) + name_field));
                if (s8_at(rt, name) != '.' || s8_at(rt, name + 1u) != '.') {
                    const u32 prefix_now = word(rt, frame.at(0x4E0u));
                    put(rt, path, name_buffer);
                    put(rt, path + 4u, 0x80u);
                    put(rt, path + 8u, 0u);
                    put8(rt, name_buffer, 0u);
                    call(rt, ctx, 0x08B23928u, {path, prefix_now});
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
                        copy_record_r2219(rt, status, frame.at(0x450u));
                        if (word(rt, status) != 0u && call(rt, ctx, 0x08B0F06Cu, {word(rt, other), 1u}) != 0u) {
                            put(rt, frame.at(0x4D4u), 0u);
                        } else {
                            call(rt, ctx, 0x08B0EC60u, {frame.at(0x490u), word(rt, path)});
                            copy_record_r2219(rt, status, frame.at(0x490u));
                            if (word(rt, status) == 0u) {
                                const u32 made = call(rt, ctx, 0x08B0F1F4u, {word(rt, path)});
                                if (made != 0u && made != 9u) {
                                    put(rt, frame.at(0x4D4u), 0u);
                                } else if (call(rt, ctx, 0x08B0EFACu, {word(rt, frame.at(0x4E4u)), word(rt, path)}) != 0u) {
                                    put(rt, frame.at(0x4D4u), 0u);
                                }
                            } else if (call(rt, ctx, 0x08B0EFACu, {word(rt, frame.at(0x4E4u)), word(rt, path)}) != 0u) {
                                put(rt, frame.at(0x4D4u), 0u);
                            }
                        }
                    }
                }
                call(rt, ctx, 0x08B0C808u, {writer});
                put(rt, frame.at(0x4D0u), word(rt, frame.at(0x4D0u)) + 1u);
            } while (word(rt, frame.at(0x4DCu)) != word(rt, frame.at(0x4D0u)));
            result = aborted ? 0u : word(rt, frame.at(0x4D4u));
        }
        call(rt, ctx, 0x08B35254u, {buffer});
        call(rt, ctx, 0x08B0C778u, {archive});
    }
    call(rt, ctx, 0x08B0C808u, {archive});
    give(ctx, result);
}

// Polls 0x08B2DE00 until it returns zero, waiting with 0x08B2E2B8(100000) between polls. The first poll takes this function's
// own a0, the later ones whatever the wait left in a0.
void func_08B33AF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    while (call(rt, ctx, 0x08B2DE00u, {argument(ctx, 0)}) != 0u) {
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
                stored = value;
                call(rt, ctx, 0x08B33A24u, {handle});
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

// Parses with 0x08B38A84 / 0x08B38A14 from the reader a0 into the out-words a1 and a2, cleared first. Without a comma token
// the first out-word is copied to the second and passed on to 0x08B388FC. Returns 5 for a closing 0x7D token, else 0xE.
void func_08B38B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    const u32 first_out = argument(ctx, 1);
    const u32 second_out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put(rt, first_out, 0u);
    put(rt, second_out, 0u);
    u32 status = 0xEu;
    if (call(rt, ctx, 0x08B38A84u, {reader, first_out, second_out}) != 0u) {
        const u32 token = call(rt, ctx, 0x08B38A14u, {reader});
        if (token != 0xFFFFFFFFu) {
            bool proceed = true;
            if (token == 0x2Cu) {
                proceed = call(rt, ctx, 0x08B38A84u, {reader, second_out}) != 0u;
            } else {
                put(rt, second_out, word(rt, first_out));
                call(rt, ctx, 0x08B388FCu, {reader, second_out});
            }
            if (proceed && call(rt, ctx, 0x08B38A14u, {reader}) == 0x7Du) status = 5u;
        }
    }
    give(ctx, status);
}

// Rotates the four-float vector at a2 by the matrix of the quaternion at a0 into a1; the fourth float is copied. The input is
// read again for every row, so a1 may overlap it.
void func_08B4B4A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    const float qy = float_at(rt, quaternion + 4u);
    const float qx = float_at(rt, quaternion);
    const float qz = float_at(rt, quaternion + 8u);
    const float qw = float_at(rt, quaternion + 0xCu);
    const float yy = psp_mul(qy, qy);
    const float xy = psp_mul(qx, qy);
    const float zw = psp_mul(qz, qw);
    const float zz = psp_mul(qz, qz);
    const float yw = psp_mul(qy, qw);
    const float xz = psp_mul(qx, qz);

    const float m00 = (0.5f - yy) - zz;
    const float m01 = xy - zw;
    const float m02 = xz + yw;
    float ix = float_at(rt, input);
    float iy = float_at(rt, input + 4u);
    float iz = float_at(rt, input + 8u);
    const float row0 = (psp_mul(m00, ix) + psp_mul(m01, iy)) + psp_mul(m02, iz);

    const float xx = psp_mul(qx, qx);
    const float yz = psp_mul(qy, qz);
    const float xw = psp_mul(qx, qw);
    const float m10 = xy + zw;
    const float m11 = (0.5f - zz) - xx;
    const float m12 = yz - xw;
    const float m21 = xw + yz;
    const float m20 = xz - yw;
    put_float(rt, out, row0 + row0);
    const float m22 = (0.5f - xx) - yy;

    ix = float_at(rt, input);
    iy = float_at(rt, input + 4u);
    iz = float_at(rt, input + 8u);
    const float row1 = (psp_mul(m10, ix) + psp_mul(m11, iy)) + psp_mul(m12, iz);
    put_float(rt, out + 4u, row1 + row1);

    ix = float_at(rt, input);
    iy = float_at(rt, input + 4u);
    iz = float_at(rt, input + 8u);
    const float row2 = (psp_mul(m20, ix) + psp_mul(m21, iy)) + psp_mul(m22, iz);
    put_float(rt, out + 8u, row2 + row2);
    put_float(rt, out + 0xCu, float_at(rt, input + 0xCu));
}

} // namespace st_08B0BCBC_r2219
} // namespace gt::game

GT_DECOMP(0x08B0BCBCu, gt::game::st_08B0BCBC_r2219::func_08B0BCBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B33AF4u, gt::game::st_08B0BCBC_r2219::func_08B33AF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B33F44u, gt::game::st_08B0BCBC_r2219::func_08B33F44, gt::ReturnKind::Word);
GT_DECOMP(0x08B38B40u, gt::game::st_08B0BCBC_r2219::func_08B38B40, gt::ReturnKind::Word);
GT_DECOMP(0x08B4B4A0u, gt::game::st_08B0BCBC_r2219::func_08B4B4A0, gt::ReturnKind::Word);
