// The chip's own memory, in blocks of 8 KB.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/platform/threads.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08B5.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Frame 0x10: index = worker(entries..a3); the entry is entries + index * 16. Index 0xFF gives 0. Otherwise the entry's +0xC word is entry_value,
// the worker runs on (entries, entries + 0x204, 3, index) and v0 is the entry's +8 word.
u32 indexed_entry(Game &game, u32 entries, u32 a1, u32 entry_value, u32 worker) {
    GT_FRAME(0x10u);
    const u32 index = call_address(game, worker, {entries, a1, entry_value}).v0;
    const u32 entry = entries + (index << 4);
    u32 result = 0u;
    if (index != 0xFFu) {
        put(game, entry + 0xCu, entry_value);
        push_piece_back(game, entries, entries + 0x204u, 3u, index);
        result = word(game, entry + 8u);
    }
    return result;
}

s32 max_of(s32 a, s32 b) {
    return a < b ? b : a;
}

} // namespace

GT_FUNCTION(0x08B59AC8u, PspLists_take_video_memory, Word, (Game &game, u32 bytes)) {
    return allocate_video_memory(game, address_of(render_state->video_blocks), static_cast<u32>(static_cast<s32>(bytes + 8191u) >> 13));
}

// PspLists_give_video_memory(x): free_given_piece(block2, x); PspLists_take_video_memory(n): allocate_video_memory(block2, (n + 8191) >> 13).
GT_FUNCTION(0x08B59ADCu, PspLists_give_video_memory, Word, (Game &game, u32 address)) {
    return free_given_piece(game, address_of(render_state->video_blocks), address);
}

// Size of the global block in units of 8 KiB, shifted up.
GT_FUNCTION(0x08B59AECu, get_largest_free_video_bytes, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 count = free_pieces_and_get_largest(game, address_of(render_state->video_blocks));
    return count << 13;
}

GT_FUNCTION(0x08B59B10u, func_08B59B10, Void, (Game &)) {
}

GT_FUNCTION(0x08B59B18u, func_08B59B18, Word, (Game &game, u32 bytes)) {
    return PspLists_take_video_memory(game, bytes);
}

GT_FUNCTION(0x08B59B20u, func_08B59B20, Word, (Game &game)) {
    return free_kept_pieces(game, address_of(render_state->video_blocks));
}

GT_FUNCTION(0x08B59B2Cu, func_08B59B2C, Word, (Game &game)) {
    return free_kept_pieces(game, address_of(render_state->video_blocks));
}

// Pushes entry `index` to the front of the doubly linked list `ends` (byte 0 head, byte 1 tail, 0xFF none) of 16-byte
// entries (+0 value, +2 previous, +3 next). Returns the entry.
GT_FUNCTION(0x08B59B38u, push_piece_front, Void, (Game &game, Ptr<render::VideoMemory> entries, Ptr<render::PieceList> ends, u32 value, u32 index)) {
    const u32 head = ends->first;
    if (head == 0xFFu) ends->last = index;
    else entries->pieces[head].before = index;
    const Ptr<render::VideoPiece> entry = address_of(entries->pieces[index]);
    entry->after = head;
    entry->use = value;
    entry->before = 0xFFu;
    ends->first = index;
}

// Appends entry `index` to the back of the doubly linked list `ends` (byte 0 head, byte 1 tail, 0xFF none) of 16-byte
// entries (+0 value, +2 previous, +3 next). Returns the entry.
GT_FUNCTION(0x08B59B7Cu, push_piece_back, Void, (Game &game, Ptr<render::VideoMemory> entries, Ptr<render::PieceList> ends, u32 value, u32 index)) {
    const u32 tail = ends->last;
    if (tail == 0xFFu) ends->first = index;
    else entries->pieces[tail].after = index;
    const Ptr<render::VideoPiece> entry = address_of(entries->pieces[index]);
    entry->after = 0xFFu;
    entry->use = value;
    entry->before = tail;
    ends->last = index;
}

// The record r = a0 + 16*index holds two link bytes, first = r[2] and second = r[3] (0xFF = none). second goes to a1 (+0) when
// first is 0xFF, else to +3 of record `first`; first goes to a1+1 when second is 0xFF, else to +2 of record `second`; then
// r[0] = 0. v0 = r, v1 = second << 4.
GT_FUNCTION(0x08B59BC0u, unlink_piece, Void, (Game &game, Ptr<render::VideoMemory> table, Ptr<render::PieceList> out, u32 index)) {
    const Ptr<render::VideoPiece> record = address_of(table->pieces[index]);
    const u32 first = record->before;
    const u32 second = record->after;
    if (first == 0xFFu) out->first = second;
    else table->pieces[first].after = second;
    if (second == 0xFFu) out->last = first;
    else table->pieces[second].before = first;
    record->use = 0u;
}

// object (a0): clears the 30 16-byte slots from the object (byte +0x13 = 2..0x1F, byte +0x10 = 0), then sets the fixed
// bytes and halfwords from the words at +0x20C and +0x210.
GT_FUNCTION(0x08B59C14u, reset_pieces, Void, (Game &game, Ptr<render::VideoMemory> object)) {
    for (u32 index = 1u; index < 31u; ++index) {
        object->pieces[index].after = index + 1u;
        object->pieces[index].use = 0u;
    }
    const u32 blocks = object->blocks;
    const u32 start = object->start;
    object->kept.first = 0xFFu;
    object->pieces[0u].place = start;
    object->unused = 1u;
    object->largest = blocks;
    object->pieces[31u].use = 0u;
    object->pieces[31u].after = 0xFFu;
    object->pieces[0u].use = 1u;
    object->pieces[0u].before = 0xFFu;
    object->pieces[0u].after = 0xFFu;
    object->pieces[0u].next = 0xFFu;
    object->pieces[0u].previous = 0xFFu;
    object->pieces[0u].blocks = blocks;
    object->free.last = 0u;
    object->free.first = 0u;
    object->given.last = 0xFFu;
    object->given.first = 0xFFu;
    object->kept.last = 0xFFu;
}

GT_FUNCTION(0x08B59C90u, func_08B59C90, Void, (Game &game, Ptr<render::VideoMemory> memory, u32 start, u32 blocks)) {
    memory->blocks = blocks;
    memory->start = start;
    reset_pieces(game, memory);
}

GT_FUNCTION(0x08B59C9Cu, func_08B59C9C, Void, (Game &)) {
}

// find_piece_place_by_key (200 bytes): walks the 16-byte record chain at +0x0..+0x205 of the object (a0) for key a1.
// Returns the record's word at +8 when found at the current index or after the chain; else 0.
// When the match is a different index than the current one, two helpers reconcile it first.
GT_FUNCTION(0x08B59CA4u, find_piece_place_by_key, Word, (Game &game, Ptr<render::VideoMemory> base, u32 key)) {
    GT_FRAME(0x20u);
    const u32 cur = base->kept.last;
    if (cur == 0xFFu) {
        return 0u;
    }
    const Ptr<render::VideoPiece> first = address_of(base->pieces[cur]);
    if (first->key == key) {
        return first->place;
    }
    u32 index = first->before;
    for (;;) {
        if (index == 0xFFu) {
            return 0u;
        }
        const Ptr<render::VideoPiece> node = address_of(base->pieces[index]);
        if (node->key == key) break;
        index = node->before;
    }
    if (cur == index) {
        return base->pieces[index].place;
    }
    const Ptr<render::PieceList> list = address_of(base->kept);
    unlink_piece(game, base, list, index);
    push_piece_back(game, base, list, 3u, index);
    return base->pieces[index].place;
}

// 0x08B59D6C (a0 = table, a1 = record index; 16-byte records at table + 16 * index: byte +4 = next index, +5 = previous index, 0xFF = none;
// the list head index at table + 0x206, a 16-bit maximum at table + 0x208): moves record a1 to the head, adds its 16-bit count (+6) into its
// neighbour's, calls 0x08B59BC0 or 0x08B59B7C where the asm does, and v0 = the larger of the table maximum and the moved neighbour's count.
GT_FUNCTION(0x08B59D6Cu, free_and_merge_piece, Word, (Game &game, Ptr<render::VideoMemory> self, u32 k)) {
    GT_FRAME(0x20u);
    u32 index = k;
    const Ptr<render::VideoPiece> record = address_of(self->pieces[k]);
    u32 next = record->next;
    const u32 previous = record->previous;
    if (next != 0xFFu) {
        const Ptr<render::VideoPiece> other = address_of(self->pieces[next]);
        if (other->use == 1u) {  // the free one after it takes it in
            other->blocks += record->blocks;
            other->previous = previous;
            if (previous != 0xFFu) self->pieces[previous].next = next;
            record->after = self->unused;
            self->unused = index;
            index = next;
            next = other->next;
        }
    }
    if (previous != 0xFFu) {
        const Ptr<render::VideoPiece> other = address_of(self->pieces[previous]);
        if (other->use == 1u) {  // the free one before it takes in both
            const Ptr<render::VideoPiece> piece = address_of(self->pieces[index]);
            other->blocks += piece->blocks;
            other->place = piece->place;
            other->next = next;
            if (next != 0xFFu) self->pieces[next].previous = previous;
            if (piece->use == 1u) unlink_piece(game, self, address_of(self->free), index);
            piece->after = self->unused;
            self->unused = index;
            index = previous;
        }
    }
    const Ptr<render::VideoPiece> piece = address_of(self->pieces[index]);
    if (piece->use != 1u) push_piece_back(game, self, address_of(self->free), 1u, index);
    const u32 current = self->largest;
    const u32 here = piece->blocks;
    const u32 largest = current > here ? current : here;
    self->largest = largest;
    return largest;
}

// object (a0): while the byte at object + 0x204 is not 0xFF, runs 0x08B59BC0(object, &byte, byte) then 0x08B59D6C(object, byte)
// and re-reads the byte. Returns 0xFF when the loop never runs, else the last call's v0.
GT_FUNCTION(0x08B59ED0u, free_kept_pieces, Word, (Game &game, Ptr<render::VideoMemory> object)) {
    u32 result = 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<render::PieceList> kept = address_of(object->kept);
    u32 index = kept->first;
    while (index != 0xFFu) {
        unlink_piece(game, object, kept, index);
        result = free_and_merge_piece(game, object, index);
        index = kept->first;
    }
    return result;
}

GT_FUNCTION(0x08B59F44u, free_pieces_and_get_largest, Word, (Game &game, Ptr<render::VideoMemory> self)) {
    GT_FRAME(0x10u);
    free_kept_pieces(game, self);
    return self->largest;
}

// 0x08B59F6C (a0 = a table, a1 = the wanted word): a hash probe. The index at +0x202 (0xFF ends it) picks a
// 0x10-byte slot; its word at +8 is compared with the wanted one and the next index is the slot's byte at +3. A match
// runs unlink_piece(a0, +0x202, index) and free_and_merge_piece(a0, index), and answers 1; no match (or a null wanted
// word) answers 0.
GT_FUNCTION(0x08B59F6Cu, free_given_piece, Word, (Game &game, Ptr<render::VideoMemory> self, u32 wanted)) {
    GT_FRAME(0x10u);
    if (wanted == 0u) {
        return 1u;
    }
    u32 index = self->given.first;
    while (index != 0xFFu) {
        const Ptr<render::VideoPiece> slot = address_of(self->pieces[index]);
        if (slot->place == wanted) {
            unlink_piece(game, self, address_of(self->given), index);
            free_and_merge_piece(game, self, index);
            return 1u;
        }
        index = slot->after;
    }
    return 0u;
}

// ---- 0x08B5A018 ----
GT_FUNCTION(0x08B5A018u, allocate_blocks_2, Word, (Game &game, Ptr<render::VideoMemory> self, u32 wanted)) {
    GT_FRAME(0x20u);
    u32 index;
    if (static_cast<s32>(u32(self->largest)) < static_cast<s32>(wanted)) {
        index = self->kept.first;
        if (index == 0xFFu) {
            return 0xFFu;
        }
        for (;;) {
            unlink_piece(game, self, address_of(self->kept), index);
            free_and_merge_piece(game, self, index);
            if (!(static_cast<s32>(u32(self->largest)) < static_cast<s32>(wanted))) break;
            index = self->kept.first;
            if (index == 0xFFu) {
                return 0xFFu;
            }
        }
    }
    index = self->free.first;

    // Walk past the free pieces that are too small; `longest` ends as the most blocks seen in one.
    s32 longest = 0;
    if (index != 0xFFu) {
        u32 blocks = self->pieces[index].blocks;
        s32 over = static_cast<s32>(blocks - wanted);
        while (over < 0) {
            index = self->pieces[index].after;
            longest = max_of(longest, static_cast<s32>(blocks));
            if (index == 0xFFu) break;
            blocks = self->pieces[index].blocks;
            over = static_cast<s32>(blocks - wanted);
        }
        if (over >= 0) longest = (longest < over ? over : longest);
    }
    // When none fits, `index` is 0xFF and the original goes on with what is 0xFF0 bytes after the first piece.
    const Ptr<render::VideoPiece> entry = address_of(self->pieces[0u]) + (index << 4);
    for (u32 next = entry->after; next != 0xFFu;) {
        const Ptr<render::VideoPiece> node = address_of(self->pieces[next]);
        const u32 blocks = node->blocks;
        next = node->after;
        longest = max_of(longest, static_cast<s32>(blocks));
    }
    self->largest = static_cast<u32>(longest);

    if (wanted == entry->blocks) {
        unlink_piece(game, self, address_of(self->free), index);
        return index;
    }
    const s32 free_index = static_cast<s8>(self->unused);
    if (free_index == 0xFF) {
        return 0xFFu;
    }
    const Ptr<render::VideoPiece> split = address_of(self->pieces[free_index]);
    const u32 split_byte = static_cast<u32>(free_index) & 0xFFu;
    self->unused = split->after;
    const u32 previous = entry->next;
    const u32 value = entry->place;
    split->previous = index;
    split->next = previous;
    const u32 link = entry->next;
    split->place = value;
    split->blocks = wanted;
    if (link != 0u) self->pieces[link].previous = split_byte;
    const u32 rest = u32(entry->blocks) - wanted;
    const u32 moved = entry->place + (wanted << 13);
    entry->place = moved;
    entry->next = split_byte;
    entry->blocks = rest;
    return static_cast<u32>(free_index);
}

GT_FUNCTION(0x08B5A204u, get_indexed_video_memory_entry, Word, (Game &game, Ptr<render::VideoMemory> entries, u32 a1, u32 entry_value)) {
    return indexed_entry(game, entries, a1, entry_value, 0x08B5A018u);
}

// Looks up the slot of value wanted in the table a0; unless it is 0xFF, prepares that record and returns its word at
// table + slot * 16 + 8. Returns 0 for slot 0xFF.
GT_FUNCTION(0x08B5A270u, allocate_video_memory, Word, (Game &game, Ptr<render::VideoMemory> table, u32 wanted)) {
    GT_FRAME(0x10u);
    const u32 slot = allocate_blocks_2(game, table, wanted);
    u32 result = 0u;
    if (slot != 0xFFu) {
        push_piece_front(game, table, address_of(table->given), 2u, slot);
        result = table->pieces[slot].place;
    }
    return result;
}

// PspLists_lock(): the import platform::lock_lw_mutex_cb(state, 1, 0) (tail call).
GT_FUNCTION(0x08B5A2D4u, PspLists_lock, Void, (Game &game)) {
    platform::lock_lw_mutex_cb(game, &render_state, 1, 0u);
}

// Runs the helper on the graphics state with 1.
GT_FUNCTION(0x08B5A2E8u, PspLists_unlock, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return platform::unlock_lw_mutex(game, &render_state, 0x1);
}

// If the callback at object + 0x12E0 is set, tail-calls it with the same a0 and object = a2.
GT_FUNCTION(0x08B5A2F8u, call_first_callback, Void, (Game &game, u32 a0, Ptr<Object_08B5A2F8_1> object, u32 a2)) {
    const u32 callback = object->first_callback;
    if (callback != 0u) call_address(game, callback, {a0, a2, a2});
}

// If the callback at object + 0x12E4 is set, tail-calls it with the same a0 and object = a2.
GT_FUNCTION(0x08B5A314u, call_second_callback, Void, (Game &game, u32 a0, Ptr<Object_08B5A314_1> object, u32 a2)) {
    const u32 callback = object->f12E4;
    if (callback != 0u) call_address(game, callback, {a0, a2, a2});
}

// Increments the counter at a1+0x20.
GT_FUNCTION(0x08B5A330u, func_08B5A330, Word, (Game &game, u32, Ptr<Object_08B5A330_1> target)) {
    const u32 count = target->f20 + 0x1u;
    target->f20 = count;
    return count;
}

} // namespace gt::game
