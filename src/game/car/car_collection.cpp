// CarCollection: the engine side of MCarCollection, the player's garage — how many cars and car types they
// own, whether they own a given car, the favourites (layout and evidence:
// include/gt/game/car_collection.hpp; names from GT's registration, config/symbol_addrs.txt).
//
// Engine functions take the CarCollectionData in a0 (the script object's engine object); the natives are
// `MCarCollection_<method>`. Engine functions with no script name keep func_XXXXXXXX. Registered
// functions replace the recompiled originals; the ones commented out at the end are never compared on
// their own by the pad routes (nested in decompiled callers they ran as originals until nested verification; see their registrations), so the gate can't verify them.
//
// Modding: the garage limits and the ownership queries come out of here (getOneCarMax is the constant 10,
// the favourites are 30 slots); a mod that wants a bigger garage changes them. Keep the original
// behaviour for the differential gate and make such changes opt-in.
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/car_collection.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using ::gt::guest::View;
using namespace gt::game::natives;

// self as the collection into the holder, then its engine object; the holder is dropped before returning.
u32 collection_core(Game &game, u32 self, u32 holder) {
    mCarCollection_holder_from(game, holder, self);
    const u32 target = word(game, holder);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 core = func_0881B068(game, target);
    gt_core_holder_destroy(game, holder);
    return core;
}

// Calls list(holder, core) to fill the holder, then hands it back to result and destroys it.
template <typename List>
void return_list(Game &game, u32 result, u32 holder, List list, u32 core) {
    list(game, holder, core);
    hand_back(game, result, holder);
}

// Calls list(holder, core, extra) to fill the holder, then hands it back to result and destroys it.
template <typename List>
void return_list(Game &game, u32 result, u32 holder, List list, u32 core, u32 extra) {
    list(game, holder, core, extra);
    hand_back(game, result, holder);
}

} // namespace

// The record of the car with the code (a2:a3) in the collection a0 (34 bytes each, from CarCollectionData::unk_30).
GT_FUNCTION(0x0881A840u, get_car_record, Word, (Game &game, u32 collection, u32, u32 code_low, u32 code_high)) {
    const View<CarCollectionData> data(game.rt.memory(), collection);
    GT_FRAME(0x10u);
    const u32 index = find_name_index_in_first_table(game, code_low, code_high);
    return data.unk_30() + index * 34u;
}

// Sums, over the car's colours, the low nibble of the record's byte (colour + 2): how many of the car the
// player owns (hasCar and getCarCount, for a car given by its code alone).
GT_FUNCTION(0x0881A8F0u, get_owned_car_count, Word, (Game &game, u32 collection, u32 second, u32 code_low, u32 code_high)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0881A8F0_record> record = get_car_record(game, collection, second, code_low, code_high);
    const s32 colors = static_cast<s32>(get_car_entry_count(game, code_low, code_high));
    u32 total = 0u;
    for (s32 i = 0; i < colors; ++i) total += record->color_counts[i] & 0xFu;
    return total;
}

// hasFavorite:  -> 1 when CarCollection_get_index_favorite(...) isn't negative, else 0.
GT_FUNCTION(0x0881AEA4u, CarCollection_has_favorite, Word, (Game &game, Ptr<Object_0881A880> collection, u32 second, u32 key1, u32 key2, u32 value)) {
    GT_FRAME(0x10u);
    return (~CarCollection_get_index_favorite(game, collection, second, key1, key2, value)) >> 31;
}

// insert_ridden_car_entry(this) -> insert_keyed_entry(this, this + 0x34).
GT_FUNCTION(0x0881AC68u, insert_ridden_car_entry, Void, (Game &game, Ptr<Object_0881A774> self, u32, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x10u);
    insert_keyed_entry(game, self, address_of(self->keyed_entries), second, third, fourth);
}

// insert_added_car_entry(this) -> insert_keyed_entry(this, this + 0x1C4).
GT_FUNCTION(0x0881AC84u, insert_added_car_entry, Void, (Game &game, Ptr<Object_0881A880> self, u32, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x10u);
    insert_keyed_entry(game, self, self + 452u, second, third, fourth);
}

// The address of entry a1 in the second list at +0x1C4 of the collection a0.
GT_FUNCTION(0x0881ACB0u, func_0881ACB0, Word, (Game &game, Ptr<Object_0881ACB0> collection, u32 index)) {
    return (index << 2) + collection + 0x1C4u;
}

// compute_data_size(this) -> 34 * the word +0x0 + 48 + compute_scaled_count_size(this).
GT_FUNCTION(0x0881AA44u, compute_data_size, Word, (Game &game, Ptr<Object_0881AA44> self)) {
    const u32 base = View<CarCollectionData>(game.rt.memory(), self).unk_00() * 34u + 48u;
    GT_FRAME(0x10u);
    return base + compute_scaled_count_size(game);
}

// MCarCollection.hasCar(car...) -> boolean: the arguments name a car (its code, plus an index for
// kind 2); no car (code -1) gives false, otherwise whether the collection holds at least one.
GT_FUNCTION(0x0881D538u, MCarCollection_hasCar, Void, (Game &game, u32 result, u32 self, u32 argc, u32 argv)) {
    if (static_cast<s32>(argc) <= 0) return;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<s32> core = collection_core(game, self, address_of(local_8));
    GT_LOCAL(Object_0881BF5C_4, index, 0xCu);
    GT_LOCAL(Object_0881BF5C_3, code, 0x10u);
    const u32 kind = parse_car_argument(game, core, argc, argv, &code, &index);
    const u32 low = code.code_low;
    const u32 high = code.code_high;
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        return_bool(game, result, frame.at(0x4u), 0u);
        return;
    }
    u32 has = 0u;
    if (kind == 1u) {
        has = static_cast<s32>(get_owned_car_count(game, core, 0u, low, high)) > 0 ? 1u : 0u;
    } else if (kind == 2u) {
        has = static_cast<s32>(get_color_owned_count(game, core, 0u, low, high, index.index)) > 0 ? 1u : 0u;
    }
    return_bool(game, result, frame.at(0x0u), has);
}

// MCarCollection.hasFavorite(car...) -> boolean (false for no car).
GT_FUNCTION(0x0881E6C0u, MCarCollection_hasFavorite, Void, (Game &game, u32 result, u32 self, u32 argc, u32 argv)) {
    if (static_cast<s32>(argc) <= 0) return;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_0881A880> core = collection_core(game, self, address_of(local_8));
    GT_LOCAL(Object_0881BF5C_4, index, 0xCu);
    GT_LOCAL(Object_0881BF5C_3, code, 0x10u);
    const u32 kind = parse_car_argument(game, address_of(core->row_count), argc, argv, &code, &index);
    const u32 low = code.code_low;
    const u32 high = code.code_high;
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        return_bool(game, result, frame.at(0x4u), 0u);
        return;
    }
    const u32 favorite = CarCollection_has_favorite(game, core, kind, low, high, index.index);
    return_bool(game, result, frame.at(0x0u), favorite);
}

// getOneCarMax() -> 10.
GT_FUNCTION(0x0881D7ACu, MCarCollection_getOneCarMax, Void, (Game &game, u32 result)) {
    GT_FRAME(0x20u);
    return_integer(game, result, frame.at(0u), 10u);
}

// getMyAllCarCount() -> how many cars the player owns.
GT_FUNCTION(0x0881D7F0u, MCarCollection_getMyAllCarCount, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 core = collection_core(game, self, address_of(local_4));
    const View<CarCollectionData> collection(game.rt.memory(), core);
    return_integer(game, result, frame.at(0x0u), static_cast<u32>(collection.my_all_car_count().value()));
}

// getCarCount(car...) -> how many of the car the player owns: the arguments name a car (its code, plus an
// index for kind 2); no car gives 0.
GT_FUNCTION(0x0881D674u, MCarCollection_getCarCount, Void, (Game &game, u32 result, u32 self, u32 argc, u32 argv)) {
    if (static_cast<s32>(argc) <= 0) return;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<s32> core = collection_core(game, self, address_of(local_8));
    GT_LOCAL(Object_0881BF5C_4, index, 0xCu);
    GT_LOCAL(Object_0881BF5C_3, code, 0x10u);
    const u32 kind = parse_car_argument(game, core, argc, argv, &code, &index);
    const u32 low = code.code_low;
    const u32 high = code.code_high;
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        return_integer(game, result, frame.at(0x4u), 0u);
        return;
    }
    u32 count = 0u;
    if (kind == 1u) count = get_owned_car_count(game, core, 0u, low, high);
    else if (kind == 2u) count = get_color_owned_count(game, core, 0u, low, high, index.index);
    return_integer(game, result, frame.at(0x0u), count);
}

// getRecentlyRodeCars() -> the recently driven cars (populate_recently_rode_cars_list).
GT_FUNCTION(0x0881DAD8u, MCarCollection_getRecentlyRodeCars, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 core = collection_core(game, self, address_of(local_4));
    return_list(game, result, frame.at(0x0u), with_words<populate_recently_rode_cars_list>, core);
}

// getMyCarTypeCountEachMaker() -> the owned car types per maker (count_cars_per_maker(out, core, 1)).
GT_FUNCTION(0x0881EFB8u, MCarCollection_getMyCarTypeCountEachMaker, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 core = collection_core(game, self, address_of(local_4));
    return_list(game, result, frame.at(0x0u), with_words<count_cars_per_maker>, core, 1u);
}

// listupFavorite([flag]) -> the favourites (list_favorite_cars(out, core, flag)); flag = argv[0].toBool(), 1 without
// arguments. A null argument is reported (0x08C98EFC) and used anyway.
GT_FUNCTION(0x0881EBE0u, MCarCollection_listupFavorite, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_0881EBE0_3> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 core = collection_core(game, self, address_of(local_8));
    if (static_cast<s32>(argc) <= 0) {
        return_list(game, result, frame.at(0x0u), with_words<list_favorite_cars>, core, 1u);
        return;
    }
    const u32 argument = argv->f0;
    if (argument == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, argument, kToBool, {argument}).v0;
    return_list(game, result, frame.at(0x4u), with_words<list_favorite_cars>, core, flag);
}

} // namespace gt::game
