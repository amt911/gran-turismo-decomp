// Structured rewrites of functions from 08B0BCBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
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

// Polls 0x08B2DE00 until it returns zero, waiting with 0x08B2E2B8(100000) between polls. The first poll takes this function's
// own a0, the later ones whatever the wait left in a0.
void func_08B33AF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    while (call(rt, ctx, 0x08B2DE00u, {argument(ctx, 0)}) != 0u) {
        call(rt, ctx, 0x08B2E2B8u, {100000u});
    }
}

} // namespace st_08B0BCBC_r2219
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0BCBC_r2219;

// Unpacks an archive (object a0, source a1) into directory a3, naming entries under a2, through a buffer of t0 bytes.
// v0 = 1 when every entry went through, 0 when the archive did not open, an entry aborted or one failed.
GT_FUNCTION(0x08B0BCBCu, func_08B0BCBC, Word, (Game &game, u32 object, u32 source, u32 prefix, u32 root, u32 buffer_size)) {
    Frame frame(game, 0x520u);
    const u32 chunk = frame.at(0x0u);
    const u32 request = frame.at(0x8u);
    const u32 path = frame.at(0x10u);
    const u32 other = frame.at(0x20u);
    const u32 status = frame.at(0x60u);
    const u32 name_buffer = frame.at(0xE0u);
    const u32 archive = frame.at(0x1E0u);
    const u32 writer = frame.at(0x2F8u);
    put(game, frame.at(0x4E0u), prefix);
    put(game, frame.at(0x4E4u), root);
    put(game, frame.at(0x4F4u), 0u);
    func_08B0CC04(game, archive);
    u32 result = 0u;
    if (func_08B0BB3C(game, object, source, archive) != 0u) {
        const u32 header = word(game, object + 4u);
        const u32 count = __builtin_bswap32(word(game, header + 0xCu));
        const u32 first_offset = __builtin_bswap32(word(game, header + 0x18u));
        result = 1u;
        put(game, frame.at(0x4DCu), count);
        put(game, frame.at(0x4D8u), first_offset);
        const u32 buffer = func_08B2B4D8(game, 0x10u, buffer_size);
        if (s32_at(game, frame.at(0x4DCu)) > 0) {
            bool aborted = false;
            put(game, frame.at(0x4D4u), 1u);
            put(game, frame.at(0x4D0u), 0u);
            do {
                func_08B0F1F4(game, word(game, frame.at(0x4E4u)));
                func_08B0CC04(game, writer);
                const u32 root_now = word(game, frame.at(0x4E4u));
                put(game, path, status);
                put(game, path + 4u, 0x80u);
                put(game, path + 8u, 0u);
                put8(game, status, 0u);
                func_08B1CBFC(game, path, root_now);
                func_08B238C0(game, path);
                func_08B0EC60(game, frame.at(0x410u), word(game, path));
                copy_record_r2219(game, other, frame.at(0x410u));

                bool abort = word(game, other) != 0u && func_08B0F06C(game, word(game, path), 1u) != 0u;
                if (!abort) {
                    func_08B0C99C(game, writer, word(game, frame.at(0x4E4u)), 1u, 1u);
                    abort = word(game, writer + 4u) != 0u;
                }
                u32 length = 0u;
                u32 data_offset = 0u;
                if (!abort) {
                    data_offset = word(game, frame.at(0x4D8u));
                    length = func_08B0B294(game, object, data_offset);
                    if (length == 0u) {
                        func_08B0C778(game, writer);
                        abort = true;
                    }
                }
                if (abort) {
                    func_08B0C808(game, writer);
                    aborted = true;
                    break;
                }

                // The entry takes a whole number of 16-byte blocks in the archive.
                const u32 padded = (length + 0xFu) & ~0xFu;
                put(game, frame.at(0x4D8u), word(game, frame.at(0x4D8u)) + padded);
                bool complete = true;
                if (signed_of(padded) > 0) {
                    u32 done = 0u;
                    do {
                        const u32 left = padded - done;
                        const u32 size = signed_of(left) < signed_of(buffer_size) ? left : buffer_size;
                        const u32 end = done + size;
                        const u32 padding = signed_of(length) < signed_of(end) ? end - length : 0u;
                        put(game, request + 4u, size);
                        put(game, request, buffer);
                        const u32 got = func_08B0C650(game, archive, request);
                        const u32 useful = got - padding;
                        done += got;
                        if (signed_of(got) < signed_of(size)) {
                            complete = false;
                            break;
                        }
                        put(game, chunk, buffer);
                        put(game, chunk + 4u, useful);
                        const u32 wrote = func_08B0C508(game, writer, chunk);
                        if (signed_of(wrote) < signed_of(useful)) {
                            complete = false;
                            break;
                        }
                    } while (signed_of(done) < signed_of(padded));
                }
                func_08B0C778(game, writer);

                const u32 name_field = word(game, frame.at(0x4D0u)) * 16u + 0x20u;
                const u32 name = __builtin_bswap32(word(game, word(game, object + 4u) + name_field));
                if (s8_at(game, name) != '.' || s8_at(game, name + 1u) != '.') {
                    const u32 prefix_now = word(game, frame.at(0x4E0u));
                    put(game, path, name_buffer);
                    put(game, path + 4u, 0x80u);
                    put(game, path + 8u, 0u);
                    put8(game, name_buffer, 0u);
                    func_08B23928(game, path, prefix_now);
                    func_08B23A70(game, path, __builtin_bswap32(word(game, word(game, object + 4u) + name_field)));
                    if (!complete) {
                        put(game, frame.at(0x4D4u), 0u);
                    } else {
                        put(game, other, frame.at(0x160u));
                        put(game, other + 4u, 0x80u);
                        put(game, other + 8u, 0u);
                        put8(game, frame.at(0x160u), 0u);
                        func_08B1CBFC(game, other, name_buffer);
                        func_08B238C0(game, other);
                        func_08B0EC60(game, frame.at(0x450u), word(game, other));
                        copy_record_r2219(game, status, frame.at(0x450u));
                        if (word(game, status) != 0u && func_08B0F06C(game, word(game, other), 1u) != 0u) {
                            put(game, frame.at(0x4D4u), 0u);
                        } else {
                            func_08B0EC60(game, frame.at(0x490u), word(game, path));
                            copy_record_r2219(game, status, frame.at(0x490u));
                            if (word(game, status) == 0u) {
                                const u32 made = func_08B0F1F4(game, word(game, path));
                                if (made != 0u && made != 9u) {
                                    put(game, frame.at(0x4D4u), 0u);
                                } else if (func_08B0EFAC(game, word(game, frame.at(0x4E4u)), word(game, path)) != 0u) {
                                    put(game, frame.at(0x4D4u), 0u);
                                }
                            } else if (func_08B0EFAC(game, word(game, frame.at(0x4E4u)), word(game, path)) != 0u) {
                                put(game, frame.at(0x4D4u), 0u);
                            }
                        }
                    }
                }
                func_08B0C808(game, writer);
                put(game, frame.at(0x4D0u), word(game, frame.at(0x4D0u)) + 1u);
            } while (word(game, frame.at(0x4DCu)) != word(game, frame.at(0x4D0u)));
            result = aborted ? 0u : word(game, frame.at(0x4D4u));
        }
        gt_libc_free(game, buffer);
        func_08B0C778(game, archive);
    }
    func_08B0C808(game, archive);
    return result;
}

// (source = a0, a1 = 1, a2:a3 = two keys, t0/t1 = two flags, t2 = optional output word): 0x08B33C0C looks the source up;
// when the handle is non-negative and the keys are not both zero, 0x08B33B30 checks them and 0x08B33D3C reads on a match
// (or both keys zero); 0x08B33A24 always releases. The handle (or its release answer, or 0x80020324 on a mismatch) goes
// to the output word when given. Returns the read value when 0x08B33D3C's answer is non-negative, else 0.
GT_FUNCTION(0x08B33F44u, func_08B33F44, Word, (Game &game, u32 source, u32, u32 key_a, u32 key_b, u32 flag_t0, u32 flag_t1, u32 out)) {
    Frame frame(game, 0x30u);
    u32 result = 0u;
    const u32 handle = func_08B33C0C(game, source, 1u, 0u);
    u32 stored = handle;
    if (signed_of(handle) >= 0) {
        bool read = (key_a | key_b) == 0u;
        if (!read) {
            const u64 checked = func_08B33B30(game, handle, flag_t0, key_a, key_b, 0u);
            const u32 value = static_cast<u32>(checked);
            const u32 second = static_cast<u32>(checked >> 32);
            if (signed_of(second) < 0) {
                stored = value;
                func_08B33A24(game, handle);
            } else if (value == key_a && second == key_b) {
                read = true;
            } else {
                func_08B33A24(game, handle);
                stored = 0x80020324u;
            }
        }
        if (read) {
            const u32 answer = func_08B33D3C(game, handle, flag_t0, flag_t1);
            if (signed_of(answer) >= 0) {
                result = answer;
                stored = 0u;
            } else {
                stored = answer;
            }
            const u32 released = func_08B33A24(game, handle);
            if (stored == 0u) stored = released;
        }
    }
    if (out != 0u) put(game, out, stored);
    return result;
}

// Parses with 0x08B38A84 / 0x08B38A14 from the reader a0 into the out-words a1 and a2, cleared first. Without a comma token
// the first out-word is copied to the second and passed on to 0x08B388FC. Returns 5 for a closing 0x7D token, else 0xE.
GT_FUNCTION(0x08B38B40u, func_08B38B40, Word, (Game &game, u32 reader, u32 first_out, u32 second_out)) {
    Frame frame(game, 0x10u);
    put(game, first_out, 0u);
    put(game, second_out, 0u);
    u32 status = 0xEu;
    if (func_08B38A84(game, reader, first_out) != 0u) {
        const u32 token = func_08B38A14(game, reader);
        if (token != 0xFFFFFFFFu) {
            bool proceed = true;
            if (token == 0x2Cu) {
                proceed = func_08B38A84(game, reader, second_out) != 0u;
            } else {
                put(game, second_out, word(game, first_out));
                func_08B388FC(game, reader);
            }
            if (proceed && func_08B38A14(game, reader) == 0x7Du) status = 5u;
        }
    }
    return status;
}

// Rotates the four-float vector at a2 by the matrix of the quaternion at a0 into a1; the fourth float is copied. The input is
// read again for every row, so a1 may overlap it.
GT_FUNCTION(0x08B4B4A0u, func_08B4B4A0, Void, (Game &game, u32 quaternion, u32 out, u32 input)) {
    const float qy = float_at(game, quaternion + 4u);
    const float qx = float_at(game, quaternion);
    const float qz = float_at(game, quaternion + 8u);
    const float qw = float_at(game, quaternion + 0xCu);
    const float yy = psp_mul(qy, qy);
    const float xy = psp_mul(qx, qy);
    const float zw = psp_mul(qz, qw);
    const float zz = psp_mul(qz, qz);
    const float yw = psp_mul(qy, qw);
    const float xz = psp_mul(qx, qz);

    const float m00 = (0.5f - yy) - zz;
    const float m01 = xy - zw;
    const float m02 = xz + yw;
    float ix = float_at(game, input);
    float iy = float_at(game, input + 4u);
    float iz = float_at(game, input + 8u);
    const float row0 = (psp_mul(m00, ix) + psp_mul(m01, iy)) + psp_mul(m02, iz);

    const float xx = psp_mul(qx, qx);
    const float yz = psp_mul(qy, qz);
    const float xw = psp_mul(qx, qw);
    const float m10 = xy + zw;
    const float m11 = (0.5f - zz) - xx;
    const float m12 = yz - xw;
    const float m21 = xw + yz;
    const float m20 = xz - yw;
    put_float(game, out, row0 + row0);
    const float m22 = (0.5f - xx) - yy;

    ix = float_at(game, input);
    iy = float_at(game, input + 4u);
    iz = float_at(game, input + 8u);
    const float row1 = (psp_mul(m10, ix) + psp_mul(m11, iy)) + psp_mul(m12, iz);
    put_float(game, out + 4u, row1 + row1);

    ix = float_at(game, input);
    iy = float_at(game, input + 4u);
    iz = float_at(game, input + 8u);
    const float row2 = (psp_mul(m20, ix) + psp_mul(m21, iy)) + psp_mul(m22, iz);
    put_float(game, out + 8u, row2 + row2);
    put_float(game, out + 0xCu, float_at(game, input + 0xCu));
}

} // namespace gt::game

GT_DECOMP(0x08B33AF4u, gt::game::st_08B0BCBC_r2219::func_08B33AF4, gt::ReturnKind::Word);
