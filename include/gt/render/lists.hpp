// The picture that is drawn and the one that is shown, beginning, ending and sending a list, and the writers of what is pending. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: the address of the picture that is drawn into
inline u32 drawn_picture(Game &game) { return game::PspLists_drawn_picture(game); }

// read: gives the list to the system (sceGeListEnQueue)
inline void send_list(Game &game, Ptr<render::OpenList> list) { game::PspLists_send_list(game, list); }

// writes Finish End
inline void end_list(Game &game) { game::PspLists_end_list(game); }

// writes Offset Base ViewMatrixRow ViewMatrix*12
inline void begin_list(Game &game) { game::PspLists_begin_list(game); }

// read: the list from the start on, the vertices from the end back
inline void set_list_memory(Game &game, u32 start, u32 bytes) { game::PspLists_set_list_memory(game, start, bytes); }

// read: waits until the last list was drawn (sceGeDrawSync, sceGeListSync)
inline void wait_for_list(Game &game) { game::PspLists_wait_for_list(game); }

// writes Blend BlendColourA BlendColourB
inline void send_pending(Game &game) { game::PspLists_send_pending(game); }

// read: waits for the screen that many times
inline u32 wait_vblanks(Game &game, u32 count) { return game::PspLists_wait_vblanks(game, count); }

// read: waits until the count of pictures of the screen is `count` after `start`
inline u32 wait_vblanks_since(Game &game, u32 count, u32 start, u32 past) { return game::PspLists_wait_vblanks_since(game, count, start, past); }

}  // namespace gt::render
