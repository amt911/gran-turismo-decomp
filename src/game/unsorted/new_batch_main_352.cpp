// New batch main 352 (draft, unverified). Structured C written by hand from `tools.disasm 08BCE37C`.
//
// func_08BCE37C (a0 = a serialized value stream, a1 = the value object to fill): reads one value off the stream and
// hands it to a1 through the type's slot 0x20. v0 = the stream position after what it read.
//
// The stream is the file format of the script layer, little-endian throughout:
//   * "SDEF" (0x53 0x44 0x45 0x46), a 32-bit version (into the table's status word), a length-prefixed name string and
//     a 32-bit count of 0x14-byte type records: each record is { name, fields begin, fields end, capacity, index } and
//     each 0x10-byte field is { name, type, element type, fixed count }; a field whose type is 2 is an array and its
//     two remaining words (element type, count) come off the stream here. Strings are the copy-on-write kind: a data
//     pointer whose rep sits 0xC bytes before it (0x08D752A4 is the shared empty one's data pointer).
//   * then one value: a 32-bit type tag and its payload. 0 answers nothing, 1 a class number then a value of it, 2 is
//     invalid, 3 a string, 4-6 a byte, 7 a signed byte, 8/9 a 16-bit value, 10-12 a 32-bit value (one type function
//     each), 13/14 a 64-bit value and 15 a 64-bit integer turned into a float. A typed scalar is stored through the
//     value object's slot 0x20 only when the object's type token is the one its type function returns.
//     Types 0x10000 + n of a value refer to record n's name, tags below 16 to the table at 0x08CE1248.
//
// The sibling 0x08BC65F4 (src/game/unsorted/hot_batch_131.cpp) is the recursive reader of the *inside* of a value:
// the type table is its a0, so this function's frame at +0x98 (status, name, begin, end, capacity) is that argument.
//
// Branches the gate cannot reach with generated inputs (read against the asm by hand): the whole "SDEF" header and
// the value dispatch behind it need a 32-bit magic in the stream, which a synthetic case cannot write (a shape sets a
// word to a pointer or a small integer, not 0x46454453). Every generated case takes the magic mismatch path: a0 is
// only read as bytes 0-3 there and the status (0x98) is -1, so the function releases the empty type table and
// returns the position it stopped at (a0 + 1..4, whichever magic byte did not match). The header, the record and
// field loops and the value cases below are therefore written from the asm only.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_352 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// The shared empty string's data pointer (0x08D75298 is the 0xC-byte rep behind it) and the wide one's rep.
constexpr u32 kEmptyText = 0x08D752A4u;
constexpr u32 kEmptyRep = 0x08D75298u;
constexpr u32 kEmptyWideRep = 0x08D77498u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A virtual call. `lw v1, 0(object); lw v0, slot(v1); jalr v0` (the store slots) leaves v0 = the call's own address
// and v1 = the vtable; `lw v0, 0(object); lw v1, slot(v0); jalr v1` the other way round. Both shapes appear below.
u32 call_slot_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call(rt, ctx, ctx.gpr[2], arguments);
}
u32 call_slot_v1(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call(rt, ctx, ctx.gpr[3], arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// A little-endian 32-bit word of the stream.
u32 stream_word(Runtime &rt, u32 at) {
    return byte_u(rt, at) | byte_u(rt, at + 1u) << 8 | byte_u(rt, at + 2u) << 16 | byte_u(rt, at + 3u) << 24;
}
// (end - begin) / 0x14: the asm's `subu; sra 2; mult 0xCCCCCCCD; mflo` (0xCCCCCCCD is 5's inverse mod 2^32).
u32 record_count(u32 begin, u32 end) { return static_cast<u32>(signed_of(end - begin) >> 2) * 0xCCCCCCCDu; }

// Releases the shared string whose data pointer sits at `slot` (the copy-on-write layout: rep 0xC bytes before the
// data, its count at -4): unless it is the empty rep, func_08B60804(&count, -1) steps the count and `release`(rep,
// scratch) frees it when the old count was not positive.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 empty, u32 release, u32 scratch) {
    const u32 text = word(rt, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, release, {rep, scratch});
}

// 0x08BCE37C (a0 = stream, a1 = value object): the value deserializer. See the top of the file.
void func_08BCE37C(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0xF0u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    // The type table: status (+0), name (+4), records begin (+8), end (+0xC), capacity (+0x10). func_08BC65F4 takes
    // its address as the reader's type table.
    const u32 types = sp(0x98u);
    // The stream position, in memory because func_08BC65F4 advances it.
    const u32 position_at = sp(0x38u);

    put(rt, types, 0xFFFFFFFFu);  // status: negative = no header read
    put(rt, types + 4u, kEmptyText);
    put(rt, types + 8u, 0u);
    put(rt, types + 0xCu, 0u);
    put(rt, types + 0x10u, 0u);

    // Releases the type table: the records, their storage, and the name.
    const auto release_types = [&]() {
        call(rt, ctx, 0x08BBF734u, {word(rt, types + 8u), word(rt, types + 0xCu), sp(1u)});
        if (word(rt, types + 8u) != 0u) call(rt, ctx, 0x08B35254u, {word(rt, types + 8u)});
        release_string(rt, ctx, types + 4u, kEmptyRep, 0x08B93554u, sp(0u));
    };

    // The value tagged by the stream, filled in by the cases below.
    u32 position = stream + 1u;  // the position a failed magic check leaves: past the byte that did not match

    if (byte_u(rt, stream) == 0x53u) {  // 'S'
        position = stream + 2u;
        if (byte_u(rt, stream + 1u) == 0x44u) {  // 'D'
            position = stream + 3u;
            if (byte_u(rt, stream + 2u) == 0x45u) {  // 'E'
                position = stream + 4u;
                if (byte_u(rt, stream + 3u) == 0x46u) {  // 'F'
                    // ---- 0x08BCF484: the header
                    put(rt, types, stream_word(rt, stream + 4u));  // the version
                    const u32 name_length = stream_word(rt, stream + 8u);
                    u32 header = stream + 0xCu;
                    // The file name: a shared string of name_length bytes copied off the stream.
                    call(rt, ctx, 0x08BBD380u, {sp(0x34u), name_length, 0u, sp(0x11u)});
                    for (u32 index = 0u; signed_of(name_length) > 0 && index != name_length; ++index) {
                        u32 text = word(rt, sp(0x34u));
                        if (signed_of(word(rt, text - 4u)) >= 0) call(rt, ctx, 0x08BAFF30u, {sp(0x34u)});
                        text = word(rt, sp(0x34u));
                        put8(rt, text + index, byte_u(rt, header));
                        header += 1u;
                    }
                    call(rt, ctx, 0x08B957D8u, {types + 4u, sp(0x34u)});  // the type table's name
                    release_string(rt, ctx, sp(0x34u), kEmptyRep, 0x08B93554u, sp(0x10u));

                    // ---- 0x08BCE4AC: the 0x14-byte type records
                    const u32 wanted = stream_word(rt, header);
                    header += 4u;
                    const u32 records = types + 8u;
                    const u32 have = record_count(word(rt, records), word(rt, records + 4u));
                    // A default record for the insert, released right after: { name, fields begin, end, capacity }.
                    put(rt, sp(0x84u), kEmptyText);
                    put(rt, sp(0x88u), 0u);
                    put(rt, sp(0x8Cu), 0u);
                    put(rt, sp(0x90u), 0u);
                    if (wanted < have) {
                        call(rt, ctx, 0x08BBF46Cu,
                             {records, word(rt, records) + wanted * 0x14u, word(rt, records + 4u)});
                    } else {
                        call(rt, ctx, 0x08BBFAACu,
                             {records, word(rt, records + 4u), wanted - have, sp(0x84u)});
                    }
                    call(rt, ctx, 0x08BBEBE4u, {word(rt, sp(0x88u)), word(rt, sp(0x8Cu)), sp(0xFu)});
                    if (word(rt, sp(0x88u)) != 0u) call(rt, ctx, 0x08B35254u, {word(rt, sp(0x88u))});
                    release_string(rt, ctx, sp(0x84u), kEmptyRep, 0x08B93554u, sp(0xEu));

                    // ---- 0x08BCE5AC: one record at a time: its name, then its 0x10-byte fields
                    if (word(rt, records + 4u) != word(rt, records)) {
                        u32 record_index = 1u;
                        for (u32 record = word(rt, records); record != word(rt, records + 4u); record += 0x14u) {
                            const u32 length = stream_word(rt, header);
                            header += 4u;
                            call(rt, ctx, 0x08BBD380u, {sp(0x30u), length, 0u, sp(0xDu)});
                            for (u32 index = 0u; signed_of(length) > 0 && index != length; ++index) {
                                u32 text = word(rt, sp(0x30u));
                                if (signed_of(word(rt, text - 4u)) >= 0) call(rt, ctx, 0x08BAFF30u, {sp(0x30u)});
                                text = word(rt, sp(0x30u));
                                put8(rt, text + index, byte_u(rt, header));
                                header += 1u;
                            }
                            call(rt, ctx, 0x08B957D8u, {record, sp(0x30u)});  // the record's name
                            release_string(rt, ctx, sp(0x30u), kEmptyRep, 0x08B93554u, sp(0xCu));
                            put(rt, record + 0x10u, record_index);
                            record_index += 1u;

                            // ---- 0x08BCE6A0: the record's fields
                            const u32 wanted_fields = stream_word(rt, header);
                            header += 4u;
                            const u32 fields = record + 4u;
                            const u32 have_fields =
                                static_cast<u32>(signed_of(word(rt, fields + 4u) - word(rt, fields)) >> 4);
                            put(rt, sp(0x74u), kEmptyText);
                            put(rt, sp(0x78u), 0u);
                            put(rt, sp(0x7Cu), 0u);
                            put(rt, sp(0x80u), 0u);
                            if (wanted_fields < have_fields) {
                                call(rt, ctx, 0x08BBE774u,
                                     {fields, word(rt, fields) + wanted_fields * 0x10u, word(rt, fields + 4u)});
                            } else {
                                call(rt, ctx, 0x08BBF0D0u,
                                     {fields, word(rt, fields + 4u), wanted_fields - have_fields, sp(0x74u)});
                            }
                            // The default field's name is released here; its (empty) fields are not.
                            release_string(rt, ctx, sp(0x74u), kEmptyRep, 0x08B93554u, sp(0xBu));

                            for (u32 field = word(rt, fields); field != word(rt, fields + 4u); field += 0x10u) {
                                const u32 field_length = stream_word(rt, header);
                                header += 4u;
                                call(rt, ctx, 0x08BBD380u, {sp(0x2Cu), field_length, 0u, sp(0xAu)});
                                for (u32 index = 0u; signed_of(field_length) > 0 && index != field_length;
                                     ++index) {
                                    u32 text = word(rt, sp(0x2Cu));
                                    if (signed_of(word(rt, text - 4u)) >= 0)
                                        call(rt, ctx, 0x08BAFF30u, {sp(0x2Cu)});
                                    text = word(rt, sp(0x2Cu));
                                    put8(rt, text + index, byte_u(rt, header));
                                    header += 1u;
                                }
                                call(rt, ctx, 0x08B957D8u, {field, sp(0x2Cu)});  // the field's name
                                release_string(rt, ctx, sp(0x2Cu), kEmptyRep, 0x08B93554u, sp(0x9u));
                                const u32 kind = stream_word(rt, header);
                                header += 4u;
                                put(rt, field + 4u, kind);
                                if (kind == 2u) {  // an array: its element type, then a fixed count or 0 for the stream
                                    put(rt, field + 8u, stream_word(rt, header));
                                    header += 4u;
                                    put(rt, field + 0xCu, stream_word(rt, header));
                                    header += 4u;
                                }
                            }
                        }
                    }
                    position = header;  // 0x08BCE8E4: the body starts after the types
                }
            }
        }
    }

    u32 cursor = position;
    put(rt, position_at, cursor);
    if (signed_of(word(rt, types)) < 0) {  // 0x08BCE8E8: no header, nothing to read
        release_types();
        ctx.gpr[2] = cursor;
        return;
    }

    // A little-endian value off the stream; the position is kept in memory because func_08BC65F4 advances it.
    const auto read = [&](u32 bytes) {
        u64 result = 0u;
        for (u32 index = 0u; index < bytes; ++index)
            result |= static_cast<u64>(byte_u(rt, cursor + index)) << (8u * index);
        cursor += bytes;
        put(rt, position_at, cursor);
        return result;
    };
    // func_08BC65F4(type table, &position, holder, type): the recursive reader of a value's contents.
    const auto recurse = [&](u32 holder, u32 type) {
        call(rt, ctx, 0x08BC65F4u, {types, position_at, holder, type});
        cursor = word(rt, position_at);
    };
    // `if (value's type is `type_of`) value->slot 0x20(value, value->+4, at)`: the typed scalar store.
    const auto store = [&](u32 type_of, u32 at) {
        const u32 token = word(rt, value);
        if (token != call(rt, ctx, type_of, {})) return;
        const u32 object = word(rt, value);
        call_slot_v0(rt, ctx, object, 0x20u, {object, word(rt, value + 4u), at});
    };
    const auto leave = [&](bool failed) {
        if (failed) put(rt, types, 0xFFFFFFFFu);
        release_types();
        ctx.gpr[2] = cursor;
    };
    // A record reference (0x10000 + n) resolves to the record's name; below 16 the table at 0x08CE1248 answers.
    const auto resolve = [&](u32 tag) {
        u32 found = 0u;
        if (signed_of(tag) > 0xFFFF) {
            const u32 index = tag - 0x10000u;
            if (signed_of(index) < 0) return found;
            if (!(signed_of(index) < signed_of(record_count(word(rt, types + 8u), word(rt, types + 0xCu)))))
                return found;
            const u32 record = word(rt, types + 8u) + index * 0x14u;
            if (record != 0u) found = word(rt, record);
        } else if (tag < 0x10u) {
            found = call(rt, ctx, 0x08BBC044u, {tag});
        }
        return found;
    };

    // ---- 0x08BCE8F4: the type tag, then the value object gets an object to write through
    const u32 tag = static_cast<u32>(read(4u));
    const u32 found = resolve(tag);
    if (word(rt, value) == 0u) {  // 0x08BCE9AC: a value object without a type takes the default one
        const u32 made = call(rt, ctx, 0x08B19030u, {found});
        if (made == 0u) {  // 0x08BCE9F0
            leave(true);
            return;
        }
        call_slot_v1(rt, ctx, made, 0x08u, {sp(0x5Cu), made});
        call(rt, ctx, 0x08B18B18u, {value, sp(0x5Cu)});
        call(rt, ctx, 0x08B18A98u, {sp(0x5Cu)});
    }

    if (signed_of(tag) > 0xFFFF) {
        // ---- 0x08BCF284: a reference to a type record: read every field of it, arrays element by element
        const u32 index = tag - 0x10000u;
        if (signed_of(index) < 0) {
            leave(true);
            return;
        }
        if (!(signed_of(index) < signed_of(record_count(word(rt, types + 8u), word(rt, types + 0xCu))))) {
            leave(true);
            return;
        }
        const u32 record = word(rt, types + 8u) + index * 0x14u;
        if (record == 0u) {
            leave(true);
            return;
        }
        const u32 fields = record + 4u;
        u32 field = word(rt, fields);
        if (field == word(rt, fields + 4u)) {  // 0x08BCF2C8
            leave(false);
            return;
        }
        for (; field != word(rt, fields + 4u); field += 0x10u) {
            if (word(rt, field + 4u) != 2u) {  // 0x08BCF3B0: a single value of the field's type
                call(rt, ctx, 0x08B19590u, {sp(0x68u), value, word(rt, field), 0u});
                recurse(sp(0x68u), word(rt, field + 4u));
                call(rt, ctx, 0x08B18A98u, {sp(0x68u)});
                continue;
            }
            // An array: a fixed count from the header, or a 32-bit count off the stream.
            u32 items = word(rt, field + 0xCu);
            if (items == 0u) {  // 0x08BCF2F4
                items = static_cast<u32>(read(4u));
                if (word(rt, value) != 0u) call(rt, ctx, 0x08B19390u, {value, word(rt, field), items});
            }
            for (u32 item = 0u; signed_of(items) > 0 && item != items; ++item) {  // 0x08BCF370
                call(rt, ctx, 0x08B19590u, {sp(0x68u), value, word(rt, field), item});
                recurse(sp(0x68u), word(rt, field + 8u));
                call(rt, ctx, 0x08B18A98u, {sp(0x68u)});
            }
        }
        leave(false);  // 0x08BCF3E4
        return;
    }

    if (tag >= 0x10u) {  // 0x08BCF404
        leave(true);
        return;
    }

    switch (tag) {
    case 0u:  // 0x08BCF598: nothing
        leave(false);
        return;
    case 1u: {  // 0x08BCEA38: a class number, then a value of that class
        const u32 class_tag = static_cast<u32>(read(4u));
        if (class_tag == 0u) {  // 0x08BCF3F4
            leave(true);
            return;
        }
        const u32 class_found = resolve(class_tag);
        const u32 made = call(rt, ctx, 0x08B19030u, {class_found});
        // The delay slot of the second call moves the first call's result into $s2: `made` is 0x08B19030's answer.
        const u32 token = word(rt, value);
        u32 holder = 0u;
        if (token == call(rt, ctx, 0x08BC4EB4u, {})) holder = word(rt, value + 4u);
        if (made != 0u && holder != 0u) {
            call_slot_v1(rt, ctx, made, 0x08u, {sp(0x50u), made});
            call(rt, ctx, 0x08B18C3Cu, {sp(0x50u), holder});
            call(rt, ctx, 0x08B18A98u, {sp(0x50u)});
            call_slot_v0(rt, ctx, made, 0x0Cu, {sp(0x68u), made, holder});
        } else {  // 0x08BCEBA0 / 0x08BCEBA4: an empty holder
            put(rt, sp(0x68u), 0u);
            put(rt, sp(0x6Cu), 0u);
            put8(rt, sp(0x70u), 0u);
        }
        recurse(sp(0x68u), class_tag);
        call(rt, ctx, 0x08B18A98u, {sp(0x68u)});
        leave(true);  // 0x08BCEB98
        return;
    }
    case 2u:  // 0x08BCF400: invalid
        leave(true);
        return;
    case 3u: {  // 0x08BCEBD8: a string of a 32-bit length
        const u32 length = static_cast<u32>(read(4u));
        call(rt, ctx, 0x08BBD380u, {sp(0x68u), length, 0u, sp(0x4u)});
        for (u32 index = 0u; signed_of(length) > 0 && index != length; ++index) {
            u32 text = word(rt, sp(0x68u));
            if (signed_of(word(rt, text - 4u)) >= 0) call(rt, ctx, 0x08BAFF30u, {sp(0x68u)});
            text = word(rt, sp(0x68u));
            put8(rt, text + index, byte_u(rt, cursor));
            cursor += 1u;
            put(rt, position_at, cursor);
        }
        const u32 token = word(rt, value);
        if (token == call(rt, ctx, 0x08BC4D2Cu, {})) {
            const u32 object = word(rt, value);
            call_slot_v0(rt, ctx, object, 0x20u, {object, word(rt, value + 4u), sp(0x68u)});
        } else {  // 0x08BCF570: the wide form of the same text
            const u32 wide = sp(0x28u);
            call(rt, ctx, 0x08C74A68u, {wide, word(rt, sp(0x68u)), sp(0x8u)});
            const u32 object = word(rt, value);
            if (object == call(rt, ctx, 0x08BC4BA4u, {}))
                call_slot_v0(rt, ctx, object, 0x20u, {object, word(rt, value + 4u), wide});
            release_string(rt, ctx, wide, kEmptyWideRep, 0x08C74884u, sp(0x3u));
        }
        release_string(rt, ctx, sp(0x68u), kEmptyRep, 0x08B93554u, sp(0x2u));
        leave(false);
        return;
    }
    case 4u:  // 0x08BCED44: a byte
        put8(rt, sp(0x7u), byte_u(rt, cursor));
        cursor += 1u;
        put(rt, position_at, cursor);
        store(0x08BC4A2Cu, sp(0x7u));
        leave(false);
        return;
    case 5u:  // 0x08BCED78
        put8(rt, sp(0x6u), byte_u(rt, cursor));
        cursor += 1u;
        put(rt, position_at, cursor);
        store(0x08BC48B4u, sp(0x6u));
        leave(false);
        return;
    case 6u:  // 0x08BCEDC4
        put8(rt, sp(0x5u), byte_u(rt, cursor));
        cursor += 1u;
        put(rt, position_at, cursor);
        store(0x08BC473Cu, sp(0x5u));
        leave(false);
        return;
    case 7u:  // 0x08BCEDF8: a signed byte, handed over as an argument
        call(rt, ctx, 0x08B19E84u, {value, sext8(byte_u(rt, cursor))});
        cursor += 1u;
        put(rt, position_at, cursor);
        leave(false);
        return;
    case 8u:  // 0x08BCEE20: a 16-bit value
        put16(rt, sp(0x14u), static_cast<u32>(read(2u)));
        store(0x08BC45C4u, sp(0x14u));
        leave(false);
        return;
    case 9u:  // 0x08BCEE6C
        put16(rt, sp(0x12u), static_cast<u32>(read(2u)));
        store(0x08BC444Cu, sp(0x12u));
        leave(false);
        return;
    case 10u:  // 0x08BCEEB4: a 32-bit value
        put(rt, sp(0x24u), static_cast<u32>(read(4u)));
        store(0x08BC42D4u, sp(0x24u));
        leave(false);
        return;
    case 11u:  // 0x08BCEF28
        put(rt, sp(0x20u), static_cast<u32>(read(4u)));
        store(0x08B9E8D4u, sp(0x20u));
        leave(false);
        return;
    case 12u:  // 0x08BCF13C: a 32-bit value
        put(rt, sp(0x1Cu), static_cast<u32>(read(4u)));
        store(0x08B9DDB0u, sp(0x1Cu));
        leave(false);
        return;
    case 13u: {  // 0x08BCEF98: a 64-bit value
        const u64 wide = read(8u);
        put(rt, sp(0x48u), static_cast<u32>(wide));
        put(rt, sp(0x4Cu), static_cast<u32>(wide >> 32));
        store(0x08BC415Cu, sp(0x48u));
        leave(false);
        return;
    }
    case 14u: {  // 0x08BCF06C
        const u64 wide = read(8u);
        put(rt, sp(0x40u), static_cast<u32>(wide));
        put(rt, sp(0x44u), static_cast<u32>(wide >> 32));
        store(0x08BC3FE4u, sp(0x40u));
        leave(false);
        return;
    }
    default: {  // 15, 0x08BCF1AC: a 64-bit integer turned into a float by func_08B71EC8
        const u64 wide = read(8u);
        const GuestResult converted = call_guest(
            rt, ctx, 0x08B71EC8u, {static_cast<u32>(wide), static_cast<u32>(wide >> 32)}, {});
        ctx.gpr[2] = converted.v0;
        ctx.gpr[3] = converted.v1;
        ctx.fpr[0] = converted.f0;
        put_float(rt, sp(0x18u), converted.f0);
        store(0x08B9DDB0u, sp(0x18u));
        leave(false);
        return;
    }
    }
}

} // namespace
} // namespace new_batch_main_352
} // namespace gt::game

#define NEW_MAIN_352(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_352::name, gt::ReturnKind::kind)
NEW_MAIN_352(0x08BCE37Cu, func_08BCE37C, Word);
