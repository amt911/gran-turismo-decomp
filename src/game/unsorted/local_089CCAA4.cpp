// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct ScriptEntry {
    u32 name;
    u32 data;
    u32 label;
};

constexpr ScriptEntry kScriptEntries1[] = {
    {data_08CF50F4, method_08C8CD90, text_08CA67CC},
    {data_08CF50E4, method_08C8CD88, text_08CA67D8},
    {data_08CF50D4, method_08C8CD80, text_08CA67E4},
    {data_08CF50C4, method_08C8CD78, text_08CA67F8},
    {data_08CF50B4, method_08C8CD70, text_08CA6804},
    {data_08CF50A4, method_08C8CD68, text_08CA6810},
    {data_08CF5094, method_08C8CD60, text_08CA6820},
    {data_08CF5084, method_08C8CD58, text_08CA682C},
    {data_08CF5074, method_08C8CD50, text_08CA6838},
    {data_08CF5064, method_08C8CD48, text_08CA6848},
    {data_08CF5054, method_08C8CD40, text_08CA6850},
    {data_08CF5044, method_08C8CD38, text_08CA6858},
    {data_08CF5034, method_08C8CD30, text_08CA686C},
    {data_08CF5024, method_08C8CD28, text_08CA687C},
    {data_08CF5014, method_08C8CD20, text_08CA6890},
    {data_08CF5004, method_08C8CD18, text_08CA68A4},
    {data_08CF4FF4, method_08C8CD10, text_08CA68B4},
    {data_08CF4FE4, method_08C8CD08, text_08CA68C4},
    {data_08CF4FD4, method_08C8CD00, text_08CA68D0},
    {data_08CF4FC4, method_08C8CCF8, text_08CA68DC},
    {data_08CF4FB4, method_08C8CCF0, text_08CA68EC},
    {data_08CF4FA4, method_08C8CCE8, text_08CA68FC},
    {data_08CF4F94, method_08C8CCE0, text_08CA690C},
};

constexpr ScriptEntry kScriptEntries2[] = {
    {data_08CF55DC, method_08C8D4F8, text_08CA761C},
    {data_08CF55CC, method_08C8D4F0, text_08CA7628},
    {data_08CF55BC, method_08C8D4E8, text_08CA7644},
    {data_08CF55AC, method_08C8D4E0, text_08CA765C},
    {data_08CF559C, method_08C8D4D8, text_08CA7664},
    {data_08CF558C, method_08C8D4D0, text_08CA766C},
    {data_08CF557C, method_08C8D4C8, text_08CA7678},
    {data_08CF556C, method_08C8D4C0, text_08CA7688},
    {data_08CF555C, method_08C8D4B8, text_08CA7694},
    {data_08CF554C, method_08C8D4B0, text_08CA76A8},
    {data_08CF553C, method_08C8D4A8, text_08CA76BC},
    {data_08CF552C, method_08C8D4A0, text_08CA76CC},
    {data_08CF551C, method_08C8D498, text_08CA76DC},
    {data_08CF550C, method_08C8D490, text_08CA76EC},
    {data_08CF54FC, method_08C8D488, text_08CA76FC},
    {data_08CF54EC, method_08C8D480, text_08CA7708},
    {data_08CF54DC, method_08C8D478, text_08CA7714},
    {data_08CF54CC, method_08C8D470, text_08CA771C},
    {data_08CF54BC, method_08C8D468, text_08CA7724},
    {data_08CF54AC, method_08C8D460, text_08CA7734},
    {data_08CF549C, method_08C8D458, text_08CA7744},
    {data_08CF548C, method_08C8D450, text_08CA7750},
    {data_08CF547C, method_08C8D448, text_08CA7760},
};

u32 registration_mode(u32 mode, u32 tag, bool &unregistering) {
    unregistering = false;
    if (mode == 1u) {
        if (tag == 0xFFFFu) return 1u;
    } else if (mode == 0u) {
        if (tag == 0xFFFFu) {
            unregistering = true;
            return 1u;
        }
    }
    return 0xFFFFu;
}

u32 register_scripts(Game &game, Frame &frame, u32 (*registrar)(Game &, u32, u32, u32), u32 first_slot,
                     const ScriptEntry *entries, unsigned count) {
    u32 last = 0u;
    for (unsigned i = 0u; i < count; ++i) {
        const u32 descriptor = frame.at(first_slot - 8u * i);
        const u32 low = word(game, entries[i].data);
        const u32 high = word(game, entries[i].data + 4u);
        put(game, descriptor, low);
        put(game, descriptor + 4u, high);
        last = registrar(game, entries[i].name, entries[i].label, descriptor);
    }
    return last;
}

} // namespace

// Registers a class when (mode, tag) is (1, 0xFFFF): locks 0x08CF5134 and 0x08CF510C, sets up the class table,
// registers 23 natives; (0, 0xFFFF) unlocks and tail-calls 0x08B28DC4; other pairs answer 0xFFFF.
GT_FUNCTION(0x089CCAA4u, mListBox_enlist_class, Word, (Game &game, u32 mode, u32 tag)) {
    bool unregistering = false;
    const u32 answer = registration_mode(mode, tag, unregistering);
    if (answer == 0xFFFFu) return answer;
    Frame frame(game, 0xD0u);
    if (unregistering) {
        LightMutex_delete_mutex(game, &g_m_list_box_mutex);
        frame.close();
        return LightMutex_delete_mutex(game, &g_m_list_box_selection_mutex);
    }
    LightMutex_create(game, &g_m_list_box_selection_mutex);
    LightMutex_create(game, &g_m_list_box_mutex);
    ClassRecord_enlist(game, &g_list_box_class_record, text_08CA67C0, 0x1D0u, 0x089CC8A4u, 0x089D3CB0u, 0x089CC8C8u);
    func_08B2095C(game, &g_list_box_magnify_names, data_magnify_type_names, 2u);
    func_0897D534(game, &g_list_box_class_info, text_08CA67C0, 0x089D0B80u, 0x089D0398u);
    return register_scripts(game, frame, with_words<init_and_push_free_node_2>, 0xB0u, kScriptEntries1, 23u);
}

// Registers a second class for (1, 0xFFFF): locks 0x08CF55FC, sets up the class table and 23 natives;
// (0, 0xFFFF) unlocks and tail-calls 0x08B28DC4; other pairs answer 0xFFFF.
GT_FUNCTION(0x089DFAD4u, mImageFace_enlist_class, Word, (Game &game, u32 mode, u32 tag)) {
    bool unregistering = false;
    const u32 answer = registration_mode(mode, tag, unregistering);
    if (answer == 0xFFFFu) return answer;
    Frame frame(game, 0xD0u);
    if (unregistering) {
        frame.close();
        return LightMutex_delete_mutex(game, &g_m_image_face_texture_mutex);
    }
    LightMutex_create(game, &g_m_image_face_texture_mutex);
    ClassRecord_enlist(game, &g_image_face_class_record, text_08CA7610, 0x230u, 0x089DF9F8u, 0x089E2DA4u, 0x089DFA1Cu);
    func_08B2095C(game, &g_image_face_tex_wraps, data_tex_wrap_names, 2u);
    func_08B2095C(game, &g_image_face_tex_funcs, data_tex_func_names, 2u);
    func_0897D534(game, &g_image_face_class_info, text_08CA7610, 0x089E2F68u, 0x089E2F24u);
    return register_scripts(game, frame, with_words<init_and_push_m>, 0xB0u, kScriptEntries2, 23u);
}

} // namespace gt::game
