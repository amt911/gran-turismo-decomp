// Structured rewrites of functions from 08B0B7DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0B7DC_r410 {

using namespace gt::game::structured;

namespace {

// Copies the 0x4C-byte record at source (four 0x10-byte blocks plus three words at +0x40) to destination.
static void copy_record_627(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset != 0x40u; offset += 0x10u) {
        for (u32 i = 0u; i < 0x10u; i += 4u) put(rt, destination + offset + i, word(rt, source + offset + i));
    }
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    put(rt, destination + 0x44u, word(rt, source + 0x44u));
    put(rt, destination + 0x48u, word(rt, source + 0x48u));
}

} // namespace

// (record, callback): with a callback, calls it with each byte-swapped word at the start of the 0x10-byte entries from
// record+0x24; the count is the byte-swapped word at record+0xC. v0 is the raw count word unless a callback changes it.
void func_08B0B7DC(Runtime &rt, AllegrexContext &ctx) {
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
                        copy_record_627(rt, status, frame.at(0x450u));
                        if (word(rt, status) != 0u && call(rt, ctx, 0x08B0F06Cu, {word(rt, other), 1u}) != 0u) {
                            put(rt, frame.at(0x4D4u), 0u);
                        } else {
                            call(rt, ctx, 0x08B0EC60u, {frame.at(0x490u), word(rt, path)});
                            copy_record_627(rt, status, frame.at(0x490u));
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

// (record, a1, a2, a3 = mode byte): calls 0x08B0F840 with a2 as its third argument, a zero 2-word value as the
// fourth, `a3 & 0xFF` as t0 and no ranges.
void func_08B0F8F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{31u, 0x10u}});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08B0F840u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u), argument(ctx, 2), mode});
}

// Builds a 0x3C-byte record in the frame with 0x08B18534(second, third, flag) and copies it to target. Returns target.
void func_08B14E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B18534u, {frame.at(0u), second, third, flag});
    for (u32 i = 0u; i != 0x30u; i += 4u) put(rt, target + i, word(rt, frame.at(i)));
    const u32 tail = frame.at(0x30u);
    const u32 tail_address = target + 0x30u;
    put(rt, tail_address, word(rt, tail));
    put(rt, tail_address + 4u, word(rt, tail + 4u));
    put(rt, tail_address + 8u, word(rt, tail + 8u));
    give(ctx, target);
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xC0 when record+0x7C is 0xA else
// virtual +0xC4 (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the 0x08B17A98 result.
void func_08B16824(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    u32 second;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 handle = call_virtual(rt, ctx, self, 0xA0u, {self});
        second = call(rt, ctx, 0x08B17A98u, {handle});
        const u32 kind = word(rt, record + 0x7Cu);
        u32 answer;
        if (kind == 0xAu) {
            answer = call_virtual(rt, ctx, self, 0xC0u, {self, second, second});
        } else {
            answer = call_virtual(rt, ctx, self, 0xC4u, {self, second, second});
        }
        put(rt, record + 0xA8u, answer);
    }
    tail_call(ctx, 0x08B17AA8u, {second});
}

} // namespace st_08B0B7DC_r410
} // namespace gt::game

GT_DECOMP(0x08B0B7DCu, gt::game::st_08B0B7DC_r410::func_08B0B7DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0BCBCu, gt::game::st_08B0B7DC_r410::func_08B0BCBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F8F0u, gt::game::st_08B0B7DC_r410::func_08B0F8F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B14E34u, gt::game::st_08B0B7DC_r410::func_08B14E34, gt::ReturnKind::Word);
GT_DECOMP(0x08B16824u, gt::game::st_08B0B7DC_r410::func_08B16824, gt::ReturnKind::Word);
