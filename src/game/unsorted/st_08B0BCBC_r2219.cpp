// Structured rewrites of functions from 08B0BCBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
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
static void copy_record_r2219(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x30u; offset += 16u) {
        for (u32 word_index = 0u; word_index < 4u; ++word_index)
            put(game, to + offset + word_index * 4u, word(game, from + offset + word_index * 4u));
    }
    put(game, to + 0x30u, word(game, from + 0x30u));
    put(game, to + 0x34u, word(game, from + 0x34u));
    put(game, to + 0x38u, word(game, from + 0x38u));
}

} // namespace

} // namespace st_08B0BCBC_r2219
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0BCBC_r2219;

// Unpacks an archive (object a0, source a1) into directory a3, naming entries under a2, through a buffer of t0 bytes.
// v0 = 1 when every entry went through, 0 when the archive did not open, an entry aborted or one failed.
GT_FUNCTION(0x08B0BCBCu, unpack_archive_to_directory, Word, (Game &game, Ptr<Object_08B0B294> object, u32 source, u32 prefix, u32 root, u32 buffer_size)) {
    GT_FRAME(0x520u);
    GT_LOCAL(u32[2], chunk, 0u);
    GT_LOCAL(u32[2], request, 8u);
    const u32 path = frame.at(0x10u);
    const u32 other = frame.at(0x20u);
    const u32 status = frame.at(0x60u);
    GT_LOCAL(u8, name_buffer, 0xE0u);
    const u32 archive = frame.at(0x1E0u);
    const u32 writer = frame.at(0x2F8u);
    put(game, frame.at(0x4E0u), prefix);
    put(game, frame.at(0x4E4u), root);
    put(game, frame.at(0x4F4u), 0u);
    Class_08CD7B80_construct(game, archive);
    u32 result = 0u;
    if (load_table_from_file(game, object, source, archive) != 0u) {
        const Ptr<Object_08B0B1F8> header = object->table;
        const u32 count = __builtin_bswap32(header->header[3u]);
        const u32 first_offset = __builtin_bswap32(header->header[6u]);
        result = 1u;
        put(game, frame.at(0x4DCu), count);
        put(game, frame.at(0x4D8u), first_offset);
        const u32 buffer = allocate_aligned_with_retry(game, 0x10u, buffer_size);
        if (s32_at(game, frame.at(0x4DCu)) > 0) {
            bool aborted = false;
            put(game, frame.at(0x4D4u), 1u);
            put(game, frame.at(0x4D0u), 0u);
            do {
                run_request_kind_six(game, word(game, frame.at(0x4E4u)));
                Class_08CD7B80_construct(game, writer);
                const Ptr<u8> root_now = word(game, frame.at(0x4E4u));
                put(game, path, status);
                put(game, path + 4u, 0x80u);
                put(game, path + 8u, 0u);
                put8(game, status, 0u);
                assign_bounded_string_and_terminate(game, path, root_now);
                remove_last_path_component(game, path);
                get_file_status(game, frame.at(0x410u), word(game, path));
                copy_record_r2219(game, other, frame.at(0x410u));

                bool abort = word(game, other) != 0u && run_request_eight_or_nine(game, word(game, path), 1u) != 0u;
                if (!abort) {
                    func_08B0C99C(game, writer, word(game, frame.at(0x4E4u)), 1u, 1u);
                    abort = word(game, writer + 4u) != 0u;
                }
                u32 length = 0u;
                u32 data_offset = 0u;
                if (!abort) {
                    data_offset = word(game, frame.at(0x4D8u));
                    length = find_value_by_id(game, object, data_offset);
                    if (length == 0u) {
                        close_and_release_file(game, writer);
                        abort = true;
                    }
                }
                if (abort) {
                    Class_08CD7B80_destroy(game, writer);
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
                        request[1] = size;
                        request[0] = buffer;
                        const u32 got = forward_value_with_flag(game, archive, address_of(request[0]));
                        const u32 useful = got - padding;
                        done += got;
                        if (signed_of(got) < signed_of(size)) {
                            complete = false;
                            break;
                        }
                        chunk[0] = buffer;
                        chunk[1] = useful;
                        const u32 wrote = call_handle_virtual_with_value(game, writer, address_of(chunk[0]));
                        if (signed_of(wrote) < signed_of(useful)) {
                            complete = false;
                            break;
                        }
                    } while (signed_of(done) < signed_of(padded));
                }
                close_and_release_file(game, writer);

                const u32 name_field = word(game, frame.at(0x4D0u)) * 16u + 0x20u;
                const Ptr<Object_08B0BCBC_name> name = __builtin_bswap32(word(game, object->table + name_field));
                if (name->first_char != '.' || name->f1 != '.') {
                    const Ptr<u8> prefix_now = word(game, frame.at(0x4E0u));
                    put(game, path, address_of(name_buffer));
                    put(game, path + 4u, 0x80u);
                    put(game, path + 8u, 0u);
                    name_buffer = 0u;
                    copy_normalized_path(game, path, prefix_now);
                    append_path_components(game, path, __builtin_bswap32(word(game, object->table + name_field)));
                    if (!complete) {
                        put(game, frame.at(0x4D4u), 0u);
                    } else {
                        put(game, other, frame.at(0x160u));
                        put(game, other + 4u, 0x80u);
                        put(game, other + 8u, 0u);
                        put8(game, frame.at(0x160u), 0u);
                        assign_bounded_string_and_terminate(game, other, &name_buffer);
                        remove_last_path_component(game, other);
                        get_file_status(game, frame.at(0x450u), word(game, other));
                        copy_record_r2219(game, status, frame.at(0x450u));
                        if (word(game, status) != 0u && run_request_eight_or_nine(game, word(game, other), 1u) != 0u) {
                            put(game, frame.at(0x4D4u), 0u);
                        } else {
                            get_file_status(game, frame.at(0x490u), word(game, path));
                            copy_record_r2219(game, status, frame.at(0x490u));
                            if (word(game, status) == 0u) {
                                const u32 made = run_request_kind_six(game, word(game, path));
                                if (made != 0u && made != 9u) {
                                    put(game, frame.at(0x4D4u), 0u);
                                } else if (rename_file_3(game, word(game, frame.at(0x4E4u)), word(game, path)) != 0u) {
                                    put(game, frame.at(0x4D4u), 0u);
                                }
                            } else if (rename_file_3(game, word(game, frame.at(0x4E4u)), word(game, path)) != 0u) {
                                put(game, frame.at(0x4D4u), 0u);
                            }
                        }
                    }
                }
                Class_08CD7B80_destroy(game, writer);
                put(game, frame.at(0x4D0u), word(game, frame.at(0x4D0u)) + 1u);
            } while (word(game, frame.at(0x4DCu)) != word(game, frame.at(0x4D0u)));
            result = aborted ? 0u : word(game, frame.at(0x4D4u));
        }
        gt_libc_free(game, buffer);
        close_and_release_file(game, archive);
    }
    Class_08CD7B80_destroy(game, archive);
    return result;
}

// (source = a0, a1 = 1, a2:a3 = two keys, t0/t1 = two flags, t2 = optional output word): 0x08B33C0C looks the source up;
// when the handle is non-negative and the keys are not both zero, 0x08B33B30 checks them and 0x08B33D3C reads on a match
// (or both keys zero); 0x08B33A24 always releases. The handle (or its release answer, or 0x80020324 on a mismatch) goes
// to the output word when given. Returns the read value when 0x08B33D3C's answer is non-negative, else 0.
GT_FUNCTION(0x08B33F44u, read_file_at_offset, Word, (Game &game, Ptr<u8> source, u32, u32 key_a, u32 key_b, u32 flag_t0, u32 flag_t1, Ptr<Object_08B33F44_6> out)) {
    GT_FRAME(0x30u);
    u32 result = 0u;
    const u32 handle = open_tracked_file(game, source, 1u, 0u);
    u32 stored = handle;
    if (signed_of(handle) >= 0) {
        bool read = (key_a | key_b) == 0u;
        if (!read) {
            const u64 checked = seek_file_with_retry(game, handle, flag_t0, key_a, key_b, 0u);
            const u32 value = static_cast<u32>(checked);
            const u32 second = static_cast<u32>(checked >> 32);
            if (signed_of(second) < 0) {
                stored = value;
                close_handle_with_retry(game, handle);
            } else if (value == key_a && second == key_b) {
                read = true;
            } else {
                close_handle_with_retry(game, handle);
                stored = 0x80020324u;
            }
        }
        if (read) {
            const u32 answer = read_file_3(game, handle, flag_t0, flag_t1);
            if (signed_of(answer) >= 0) {
                result = answer;
                stored = 0u;
            } else {
                stored = answer;
            }
            const u32 released = close_handle_with_retry(game, handle);
            if (stored == 0u) stored = released;
        }
    }
    if (out != 0u) out->f0 = stored;
    return result;
}

// Parses with 0x08B38A84 / 0x08B38A14 from the reader a0 into the out-words a1 and a2, cleared first. Without a comma token
// the first out-word is copied to the second and passed on to 0x08B388FC. Returns 5 for a closing 0x7D token, else 0xE.
GT_FUNCTION(0x08B38B40u, parse_repeat_bounds, Word, (Game &game, Ptr<Object_08B388FC> reader, Ptr<Object_08B38B40_1> first_out, Ptr<Object_08B38B40_2> second_out)) {
    GT_FRAME(0x10u);
    first_out->f0 = 0u;
    second_out->count = 0u;
    u32 status = 0xEu;
    if (read_optional_number(game, reader, pointer_cast<Object_08B38A84_1>(first_out)) != 0u) {
        const u32 token = read_next_non_space_char(game, reader);
        if (token != 0xFFFFFFFFu) {
            bool proceed = true;
            if (token == 0x2Cu) {
                proceed = read_optional_number(game, reader, pointer_cast<Object_08B38A84_1>(second_out)) != 0u;
            } else {
                second_out->count = first_out->f0;
                step_back_utf8_char(game, reader);
            }
            if (proceed && read_next_non_space_char(game, reader) == 0x7Du) status = 5u;
        }
    }
    return status;
}

// Rotates the four-float vector at a2 by the matrix of the quaternion at a0 into a1; the fourth float is copied. The input is
// read again for every row, so a1 may overlap it.
GT_FUNCTION(0x08B4B4A0u, rotate_vector4_by_quaternion, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<Vector4> out, Ptr<Vector4> input)) {
    const float qy = quaternion->y;
    const float qx = quaternion->x;
    const float qz = quaternion->z;
    const float qw = quaternion->w;
    const float yy = psp_mul(qy, qy);
    const float xy = psp_mul(qx, qy);
    const float zw = psp_mul(qz, qw);
    const float zz = psp_mul(qz, qz);
    const float yw = psp_mul(qy, qw);
    const float xz = psp_mul(qx, qz);

    const float m00 = (0.5f - yy) - zz;
    const float m01 = xy - zw;
    const float m02 = xz + yw;
    float ix = input->x;
    float iy = input->y;
    float iz = input->z;
    const float row0 = (psp_mul(m00, ix) + psp_mul(m01, iy)) + psp_mul(m02, iz);

    const float xx = psp_mul(qx, qx);
    const float yz = psp_mul(qy, qz);
    const float xw = psp_mul(qx, qw);
    const float m10 = xy + zw;
    const float m11 = (0.5f - zz) - xx;
    const float m12 = yz - xw;
    const float m21 = xw + yz;
    const float m20 = xz - yw;
    out->x = row0 + row0;
    const float m22 = (0.5f - xx) - yy;

    ix = input->x;
    iy = input->y;
    iz = input->z;
    const float row1 = (psp_mul(m10, ix) + psp_mul(m11, iy)) + psp_mul(m12, iz);
    out->y = row1 + row1;

    ix = input->x;
    iy = input->y;
    iz = input->z;
    const float row2 = (psp_mul(m20, ix) + psp_mul(m21, iy)) + psp_mul(m22, iz);
    out->z = row2 + row2;
    out->w = input->w;
}

} // namespace gt::game

