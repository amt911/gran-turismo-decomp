/* Gran Turismo PSP decomp - native mod SDK (API versions 1 to 10).
 *
 * A mod is a shared library that exports `gt_mod_init`. The loader calls it once with the host's function table;
 * the mod registers hooks on guest (PSP) addresses through `api->hook` and reads/writes guest state through the
 * ctx-taking accessors. Valid C99 and C++.
 *
 * Caveat: a hook fires only where the call goes through the runtime's function table. A call that stays inside one
 * recompiled unit (an in-unit goto/direct jump, e.g. 0x08952B68 from 0x0894DD9C in the default --decomp off build)
 * never reaches it. Check a hook point with GT_PROBE=<addr> (hits > 0) in both --decomp off and --decomp on. */
#ifndef GT_MOD_API_H
#define GT_MOD_API_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* GT_MOD_API_VERSION is the BASE version (1): a mod written for v1 keeps comparing `api->version` with it and keeps loading.
 * The host hands each mod a table whose `version` is the `api =` its mod.toml declares (1 or 2), so an unchanged v1 mod
 * (binary or rebuilt) sees 1. A mod that uses the v2 functions declares `api = 2` and checks `api->version >= 2`
 * (GT_MOD_API_VERSION_2); the v2 functions refuse a mod that declared api 1. */
#define GT_MOD_API_VERSION 1
#define GT_MOD_API_VERSION_2 2
/* v3 (docs/superpowers/specs/2026-11-10-named-mod-sdk-design.md): named game state, so mods never hard-code guest addresses.
 * The v3 functions refuse a mod that declared api < 3. */
#define GT_MOD_API_VERSION_3 3
/* v4 (docs/superpowers/specs/2026-11-11-cheat-device-design.md): actions with hotkeys the player binds, and entries in the
 * cheat device's categories. The v4 functions refuse a mod that declared api < 4. */
#define GT_MOD_API_VERSION_4 4
/* v5 (docs/superpowers/specs/2026-11-07-crash-deformation-design.md): named hook points, impact and mesh access, so the
 * deformation mod needs no guest address. The v5 functions refuse a mod that declared api < 5. */
#define GT_MOD_API_VERSION_5 5
/* v6 (2026-11-16): action_held, so a cheat can last while its button is held (nitro). */
#define GT_MOD_API_VERSION_6 6
/* v7 (docs/superpowers/specs/2026-11-18-rollover-physics-design.md): what a rigid-body mod needs: the car's dimensions, the ground under each wheel,
 * one named call that writes a whole pose, and the tilt switch. The v7 functions refuse a mod that declared api < 7. */
#define GT_MOD_API_VERSION_7 7
/* v8 (docs/superpowers/specs/2026-11-18-mod-draw-api-design.md): 2D drawing over the game (on_overlay, draw_text / draw_rect / draw_line) and a
 * whole-image colour grade (scene_grade). The v8 functions refuse a mod that declared api < 8. */
#define GT_MOD_API_VERSION_8 8
/* v9 (docs/superpowers/specs/2026-11-18-extra-cameras-design.md): the player camera's pose, readable and replaceable (GT_HOOK_CAMERA, camera_get, camera_set), replay_active and the game's
 * SELECT view list (GT_HOOK_VIEW_CYCLE, view_cycle, view_cycle_set). The v9 functions refuse a mod that declared api < 9. */
#define GT_MOD_API_VERSION_9 9
/* v10 (docs/superpowers/specs/2026-12-28-native-memory-design.md): memory that the game can keep a pointer to (memory_take, memory_give_back). The
 * v10 functions refuse a mod that declared api < 10. */
#define GT_MOD_API_VERSION_10 10

typedef struct GtModCtx GtModCtx; /* the guest CPU/memory state a hook runs against */
typedef struct GtMod GtMod;       /* one loaded mod (defined by the loader) */

typedef void (*GtHookFn)(GtModCtx *ctx);

/* v3: a car of the running race (host/game_state.hpp). `handle` is opaque: pass it back to car_state / car_set_state. */
typedef struct GtCar {
    uint32_t handle;
    uint32_t index; /* the car's slot in the race */
    int32_t role;   /* 1 the live human, 2 an AI car, 3 the human's car in its replay (the replay re-simulates the race; a mod that
                     * changes physics acts there as it did live, or the replayed car leaves the recorded line) */
} GtCar;

/* v3: the body fields the physics step integrates, plus the pedals (FACTS "Car body state"). */
typedef struct GtCarState {
    float position[3];
    float basis[9]; /* forward, right, up rows (left-handed) */
    float speed;    /* m/s */
    float velocity[3];
    float rates[5]; /* angular rates; rates[3] is the roll rate (FACTS "Rollovers") */
    float euler[3];
    float throttle; /* 0..1 */
    float brake;    /* 0..1 */
} GtCarState;

/* v2. A vblank tick: runs once per game vblank on whichever guest thread reaches the vblank wait first (not a fixed "main" thread).
 * Guest threads are scheduled cooperatively on one OS thread, so no other guest thread runs during the tick; but one that is parked
 * (at a thread-switch point, an HLE call) may be in the MIDDLE of a function, a decompiled one included (its fiber is suspended
 * there), and the GE worker is a real OS thread that keeps reading guest memory. Only here may a mod use `call_guest`. */
typedef void (*GtVblankFn)(GtModCtx *ctx);
/* v2. Menu row on the F9 MODS page. `label` writes the row text (NUL-terminated, at most capacity-1 chars) and `activate` is
 * called for Enter (direction 0), Left (-1) and Right (+1). The host calls both from threads other than the game's (the window
 * thread for the keyboard, a guest thread for the pad) and from several threads at once: keep the state in atomics and never touch
 * guest memory or call the game from them. Rows of a mod that is switched off show "<id> mod OFF" and ignore activation. */
typedef void (*GtMenuLabelFn)(GtMod *self, char *out, uint32_t capacity);
typedef void (*GtMenuActivateFn)(GtMod *self, int direction);
/* v4. An action: runs on the vblank tick (call_guest allowed, as in a tick) after its hotkey or its menu entry fired it, at most
 * once per vblank, never while its mod is switched off. */
typedef void (*GtActionFn)(GtMod *self, GtModCtx *ctx);
/* v8. Runs once per game vblank on the vblank tick thread, after every mod's tick (ctx may read game state; call_guest is allowed), never while
 * its mod is switched off. The draw_* calls are valid only inside it: the host keeps what was drawn until the next pass, so a pass that draws
 * nothing clears the mod's overlay. */
typedef void (*GtOverlayFn)(GtMod *self, GtModCtx *ctx);


/* v5. Named hook points: the host maps each to the guest function it researched (docs/MODS.md names the evidence). */
typedef enum GtHookPoint {
    GT_HOOK_WORLD_STEP = 1, /* the physics step of every car; a0 = the world (what race_cars / player_car take) */
    GT_HOOK_MESH_DRAW = 2,  /* the model draw leaf: draw_mesh_blob(ctx) is the blob about to be drawn */
    GT_HOOK_CAR_DRAW = 3,   /* the per-car "view" update that runs once per car per frame: draw_car_model(ctx) names the car and its model */
    /* v9. The player camera's view load (once per layer of the scene renderer, for the player camera only: not the rear-view mirror pass). Inside the function camera_get reads
     * the pose and camera_set replaces it. The host calls the game's load after every active mod's function: the function must NOT call call_original. One per mod. */
    GT_HOOK_CAMERA = 4,
    /* v9. The game applying one of its view lists (0x089274C8(S, list)): the call a SELECT press makes after moving the list's position by one (with wrap), and also at setup. Chains like an
     * ordinary hook (call call_original). Inside it view_cycle reads the list (a press: position != previous) and view_cycle_set changes the position the game then applies. */
    GT_HOOK_VIEW_CYCLE = 5
} GtHookPoint;

/* v5. What one physics step did to a car, from its velocity change (the game keeps no contact point: docs/FACTS.md). Call car_impact once
 * per world step per car: it compares with the previous call. */
typedef struct GtCarImpact {
    float dv_body[3];      /* velocity change in the body frame: forward, right, up (m/s) */
    float dv_magnitude;    /* |dv|; 0 on the first sample of a car */
    float speed_before;
    float yaw_rate_jump;
    int32_t off_track;     /* a wheel reads the off-track surface: a wall or terrain hit rather than a car-car one */
    float contact_dir[3];  /* -dv normalised in the body frame: where on the body the hit landed; 0 when dv is 0 */
    float box_half_length, box_half_width, box_floor, box_roof; /* the body box (a heuristic, FACTS "Rollover body box") */
} GtCarImpact;

/* v5. A model blob (GE command list + its vertices). Positions are s16 in model units. */
typedef struct GtMeshInfo {
    uint32_t vertex_count;
    uint32_t stride;
    uint32_t position_offset;
    uint32_t vertex_data;
    uint32_t command_bytes; /* the command list up to its RET; mesh_copy copies it and then the vertex_count * stride bytes of vertices */
} GtMeshInfo;

/* v5. One run of vertices of a model's part: `blob` (opaque, from model_runs) and `run` (its index inside the blob) name it for run_vertex. */
typedef struct GtVertexRun {
    uint32_t blob;
    uint32_t run;
    uint32_t count;
} GtVertexRun;

/* v7. The car's size, in metres, from its car record (FACTS "Rollover body box"). The game keeps no body length, width or height. */
typedef struct GtCarDimensions {
    float wheelbase;
    float track;
    float front_axle; /* the front axle's offset from the body origin along the car's forward axis (+) */
    float rear_axle;  /* the rear axle's offset (-) */
    float radius;     /* the radius the game's car-car pair test uses */
} GtCarDimensions;

/* v7. One wheel's ground record, in the physics frame (Z up): where the game's road query looked and what it found. */
typedef struct GtWheelContact {
    float x, y;          /* the query point on the ground plane */
    float ground_height; /* the ground's height there; meaningful only when `valid` */
    int32_t surface;     /* the surface type byte: 0 asphalt, 2 and 3 off-track terrain */
    int32_t valid;       /* 1 when the query found ground under the wheel (off-track terrain counts: it has a height) */
    float load;          /* the wheel's load; 0 with the wheel in the air */
} GtWheelContact;

typedef struct GtModApi {
    uint32_t version; /* GT_MOD_API_VERSION the host implements */
    /* Several mods may hook one address: the hooks chain in load order, and call_original runs the next active mod's hook
     * (the game's function after the last one). A hook must not assume it is the only one: read the state it needs after
     * call_original returns, never cache what another mod may change. */
    int (*hook)(GtMod *self, uint32_t address, GtHookFn fn);
    void (*call_original)(GtModCtx *ctx);
    uint32_t (*gpr)(GtModCtx *ctx, unsigned reg);
    void (*set_gpr)(GtModCtx *ctx, unsigned reg, uint32_t value);
    uint8_t (*read8)(GtModCtx *ctx, uint32_t address);
    uint16_t (*read16)(GtModCtx *ctx, uint32_t address);
    uint32_t (*read32)(GtModCtx *ctx, uint32_t address);
    float (*readf)(GtModCtx *ctx, uint32_t address);
    void (*write8)(GtModCtx *ctx, uint32_t address, uint8_t value);
    void (*write16)(GtModCtx *ctx, uint32_t address, uint16_t value);
    void (*write32)(GtModCtx *ctx, uint32_t address, uint32_t value);
    void (*writef)(GtModCtx *ctx, uint32_t address, float value);
    const char *(*config)(GtMod *self, const char *key);
    void (*log)(GtMod *self, const char *message);
    /* ---- v2 (appended: the v1 prefix is unchanged). Only valid for a mod that declared `api = 2`; a v1 mod gets a refusal. ---- */
    /* Adds a row to the MODS page (during gt_mod_init only). Returns 0, or non-zero: after init, a null function, an empty or
     * over-long (> 31 chars) id, or the same `id` registered twice by this mod. Rows of several mods coexist, in load order. */
    int (*add_menu_row)(GtMod *self, const char *id, GtMenuLabelFn label, GtMenuActivateFn activate);
    /* Registers this mod's vblank tick (during gt_mod_init only; one per mod). 0 = ok. A switched-off mod's tick is skipped. */
    int (*on_vblank)(GtMod *self, GtVblankFn fn);
    /* Calls the guest function at `address` with `nargs` (<= 8) integer arguments (a0-a3, t0-t3); *v0_out gets its v0 (may be
     * NULL). Allowed ONLY from a vblank tick: returns non-zero and runs nothing from a hook (or any other place), when the
     * runtime is stopped, or when the arguments are bad. The callee must not block (a thread switch stops the runtime), runs on the
     * stack and context copy of the tick's thread, and runs while the other guest threads are parked, possibly in the middle of a
     * function: call only getters, or setters that are safe between any two instructions of the game's own code. */
    int (*call_guest)(GtModCtx *ctx, uint32_t address, const uint32_t *args, uint32_t nargs, uint32_t *v0_out);
    /* Non-zero while the host's F9/F10 overlay is open. gt_play hides the pad from the game then (when v2 mods are installed); a mod
     * that injects input of its own (analog pedals) should stop doing so. Callable from hooks and ticks; any api version. */
    int (*is_menu_open)(GtMod *self);
    /* The game's vblank count as of the latest vblank tick (the tick runs for every installed v2 mod, switched on or off), 0 before
     * the first. A mod that was switched off for a while sees it jump: use it, not the wall clock, to tell a stale state. */
    uint64_t (*vblank_index)(GtMod *self);
    /* ---- v3 (appended): named game state. Only valid for a mod that declared `api = 3`. ---- */
    /* The live balance (Cr). Returns 0 and sets *value, or non-zero when no game is loaded (the host checks the cell). */
    int (*money_get)(GtMod *self, GtModCtx *ctx, uint32_t *value);
    /* Sets the balance (0..999,999,999). Returns 0, or non-zero when no game is loaded or the value is out of range. The game
     * keeps it once it saves. */
    int (*money_set)(GtMod *self, GtModCtx *ctx, uint32_t value);
    /* The cars of the race whose world step is `world` (the a0 of the world-step hook): fills up to `capacity` entries and returns
     * how many there are (the live human, the AI cars and, in a replay, the replayed human as role 3; empty slots are left out). */
    uint32_t (*race_cars)(GtMod *self, GtModCtx *ctx, uint32_t world, GtCar *out, uint32_t capacity);
    /* The live human car of `world`: 0 and *car set when there is exactly one, non-zero otherwise (menus, replays, two humans). */
    int (*player_car)(GtMod *self, GtModCtx *ctx, uint32_t world, uint32_t *car);
    /* Reads / writes a car's state (0 = ok). Write only from a world-step hook or the vblank tick. */
    int (*car_state)(GtMod *self, GtModCtx *ctx, uint32_t car, GtCarState *out);
    int (*car_set_state)(GtMod *self, GtModCtx *ctx, uint32_t car, const GtCarState *state);
    /* ---- v4 (appended): the cheat device. Only valid for a mod that declared `api = 4`; during gt_mod_init only. ---- */
    /* Declares an action `<mod id>.<id>` shown in `category` ("Race", "Car", "Money & garage", "Camera" or "Settings") with its
     * default hotkeys: `default_key` like "Ctrl+N" / "F6" (SDL key names), `default_pad` like "L+TRIANGLE" or "SELECT@30" (held
     * 30 vblanks); "" = none. The player rebinds them from Controls (bindings.toml). A default another action already holds is
     * not an error: the action is declared without that hotkey and the log names the owner. 0 = ok. */
    int (*add_action)(GtMod *self, const char *id, const char *label, const char *category, GtActionFn fn,
                      const char *default_key, const char *default_pad);
    /* A menu row (the v2 add_menu_row contract: label and activate from other threads, atomics only) placed in `category`
     * instead of the Mods list. 0 = ok. */
    int (*add_entry)(GtMod *self, const char *category, const char *id, GtMenuLabelFn label, GtMenuActivateFn activate);
    /* ---- v5 (appended): hook points, impact and meshes. Only valid for a mod that declared `api = 5`. ---- */
    /* Hooks a named point (during gt_mod_init only; the hook() contract: chains in load order). 0 = ok. */
    int (*hook_point)(GtMod *self, GtHookPoint point, GtHookFn fn);
    /* Impact of the latest step for car `car` of `world` (0 = ok; non-zero when the car is no slot of the world). */
    int (*car_impact)(GtMod *self, GtModCtx *ctx, uint32_t world, uint32_t car, GtCarImpact *out);
    /* Parses the blob (0 = ok; non-zero for a header or format that is not a known car model). */
    int (*mesh_info)(GtMod *self, GtModCtx *ctx, uint32_t blob, GtMeshInfo *out);
    /* Reads / writes the s16 position of vertex `index` (0 = ok; non-zero when the blob or the index is bad). */
    int (*mesh_vertex)(GtMod *self, GtModCtx *ctx, uint32_t blob, uint32_t index, int16_t xyz[3]);
    int (*mesh_set_vertex)(GtMod *self, GtModCtx *ctx, uint32_t blob, uint32_t index, const int16_t xyz[3]);
    /* A copy of the blob in memory the host allocates (vblank tick only), its vertex address rewritten to the copy: edit the copy, then
     * redirect draws of the original to it. 0 = ok. mesh_release frees it (tick only); give back what you copied, at the latest when
     * the race ends. */
    int (*mesh_copy)(GtMod *self, GtModCtx *ctx, uint32_t blob, uint32_t *copy);
    int (*mesh_release)(GtMod *self, GtModCtx *ctx, uint32_t copy);
    /* In a GT_HOOK_MESH_DRAW hook: the blob being drawn, and a replacement the game draws instead (call before call_original). */
    uint32_t (*draw_mesh_blob)(GtModCtx *ctx);
    void (*draw_mesh_redirect)(GtModCtx *ctx, uint32_t blob);
    /* In a GT_HOOK_CAR_DRAW hook: the car (the handle car_state / player_car use) this call is for and its body model, an opaque handle for
     * model_blobs. 0 = ok; non-zero when the call does not check out (the model's magic is wrong, a null link). */
    int (*draw_car_model)(GtMod *self, GtModCtx *ctx, uint32_t *car, uint32_t *model);
    /* The blobs of a model (its parts: shell pieces, glass, lights...), those that parse as meshes; fills up to `capacity` and returns how many. */
    uint32_t (*model_blobs)(GtMod *self, GtModCtx *ctx, uint32_t model, uint32_t *out, uint32_t capacity);
    /* Every run of vertices of every part of a model, including parts whose list has several vertex arrays (model_blobs and mesh_info refuse
     * those): fills up to `capacity` and returns how many. Read / write a run's s16 position in place with run_vertex / run_set_vertex
     * (0 = ok; non-zero for a stale blob or a bad index). A model belongs to one car: the mod saves what it overwrites and restores it. */
    uint32_t (*model_runs)(GtMod *self, GtModCtx *ctx, uint32_t model, GtVertexRun *out, uint32_t capacity);
    int (*run_vertex)(GtMod *self, GtModCtx *ctx, uint32_t blob, uint32_t run, uint32_t index, int16_t xyz[3]);
    int (*run_set_vertex)(GtMod *self, GtModCtx *ctx, uint32_t blob, uint32_t run, uint32_t index, const int16_t xyz[3]);
    /* Registers a function that runs once, on the first vblank after the mod is switched off from the menu (a tick context, like on_vblank's),
     * so the mod can undo what it changed in the game's memory. During gt_mod_init only; 0 = ok. */
    int (*on_switch_off)(GtMod *self, GtVblankFn fn);
    /* The vertex runs of any one blob (for instance the blob a GT_HOOK_MESH_DRAW hook sees: the game also draws copies of a model's parts that it
     * keeps in video memory (0x04xxxxxx), whose vertices are bytes-for-bytes the container's, FACTS "VRAM copies of the model parts"). Fills
     * up to `capacity`, returns how many; run_vertex / run_set_vertex take the same (blob, run) pairs. */
    uint32_t (*blob_runs)(GtMod *self, GtModCtx *ctx, uint32_t blob, GtVertexRun *out, uint32_t capacity);
    /* In a GT_HOOK_MESH_DRAW hook (before call_original): the 4x3 matrix the display list under construction has uploaded last (WORLDN + 12 WORLDD
     * commands in front of the list cursor), as 12 floats in upload order. Whatever the game composed into it (view included) is in it: use it
     * relative to the matrix of another part of the same car in the same frame. 0 = found, non-zero = none in the last 64 KB of the list. */
    int (*draw_matrix)(GtMod *self, GtModCtx *ctx, float out[12]);
    /* The s8 normal (x, y, z, in 1/127) of vertex `index` of a run, for the runs whose format has one (0 = ok; non-zero for a run without normals,
     * a stale blob or a bad index). Same (blob, run) pairs as run_vertex. */
    int (*run_normal)(GtMod *self, GtModCtx *ctx, uint32_t blob, uint32_t run, uint32_t index, int8_t xyz[3]);
    int (*run_set_normal)(GtMod *self, GtModCtx *ctx, uint32_t blob, uint32_t run, uint32_t index, const int8_t xyz[3]);
    /* v6. 1 while the binding of this mod's action `id` (as given to add_action) is held down right now: all its pad buttons, or its key with its
     * modifiers. Pad bindings count only in a race (the host passes those buttons to the game in the menus); 0 for an unknown id or no binding. */
    int (*action_held)(GtMod *self, const char *id);
    /* ---- v7 (appended). Only valid for a mod that declared `api = 7`. ---- */
    /* The car's dimensions / the four wheels' ground records (index 0, 1 front, 2, 3 rear). `world` is the a0 of the world-step hook, `car` a handle
     * of player_car / race_cars. 0 = ok; non-zero when the car is no slot of the world or its records do not check out. */
    int (*car_dimensions)(GtMod *self, GtModCtx *ctx, uint32_t world, uint32_t car, GtCarDimensions *out);
    int (*car_wheel_contacts)(GtMod *self, GtModCtx *ctx, uint32_t world, uint32_t car, GtWheelContact out[4]);
    /* Writes a whole pose consistently (world-step hook, car-draw hook or vblank tick): the position, the three basis rows (forward, right, up: the
     * game's left-handed rows) and the three Euler angles the game rebuilds its basis from (derived from the rows, so a mod never sees +0x6FC),
     * the velocity and the speed, and zero in every angular-rate field. `angular_velocity` (world, rad/s) is checked for finiteness and NOT stored (the rate fields are
     * zeroed; it only lets a mod pass what it has): the game's rate fields are not body-axis components (FACTS "Rollover body box"), so zero is the one value that is proven to make the
     * game's next step leave the pose alone. 0 = ok; non-zero for a bad handle, a non-finite value rows that are not a rotation, or a right-handed set (the game's rows are left-handed: forward x right . up = -1). */
    int (*car_set_pose)(GtMod *self, GtModCtx *ctx, uint32_t car, const float position[3], const float basis[9], const float velocity[3],
                        const float angular_velocity[3]);
    /* Lifts (on != 0) or restores the game's 35-degree tilt clamp for `car`'s body step, the way the rollover mod always did (FACTS "Rollovers"):
     * only the clamp and the Euler-angle wrap read the lifted flag, never the dormant flip machine. Takes effect at the next physics step; undone
     * when the mod is switched off in the menu. 0 = ok; non-zero for a null handle. */
    int (*tilt_free)(GtMod *self, GtModCtx *ctx, uint32_t car, int on);
    /* ---- v8 (appended). Only valid for a mod that declared `api = 8`. ---- */
    /* Registers the overlay callback (during gt_mod_init only; one per mod). 0 = ok. */
    int (*on_overlay)(GtMod *self, GtOverlayFn fn);
    /* 2D drawing in a 480 x 272 logical space (origin top-left, scaled to the shown game picture, anti-aliased, sharp at any output size), drawn over
     * the game and under the host's menus. Valid only inside the on_overlay callback (other calls are ignored and logged once); at most 4096 commands
     * per pass, later ones are dropped. `rgba` is 0xRRGGBBAA, straight alpha. Draw order = call order. Non-finite coordinates drop the command.
     * draw_text: (x, y) is the top-left of the text line, `size` its height in logical units (the host UI font, UTF-8, cut at 95 bytes);
     * draw_line: round caps, `width` in logical units. */
    void (*draw_text)(GtMod *self, float x, float y, float size, uint32_t rgba, const char *text);
    void (*draw_rect)(GtMod *self, float x, float y, float w, float h, uint32_t rgba);
    void (*draw_line)(GtMod *self, float x0, float y0, float x1, float y1, float width, uint32_t rgba);
    /* A colour grade of the whole game picture (not of the draw_* layer or the host's menus): per channel, c' = clamp(mix(luma(c * (r, g, b)), c * (r, g, b),
     * saturation) * brightness) with c in 0..1 and luma = Rec.709. (1, 1, 1, 1, 1) is neutral: no grade at all, frames byte-identical to a run without it.
     * r, g, b, brightness and saturation must be finite and are clamped to 0..4. It stays until the mod sets another one or is switched off in the menu;
     * several mods' grades multiply (a product within 1e-4 of neutral counts as neutral). To clear its grade a mod calls scene_grade(1, 1, 1, 1, 1); it is also dropped
     * when the mod is switched off or unloaded. Call it during gt_mod_init or from a tick / overlay (a mod that only sets a grade must still be loaded active: the host
     * publishes grades on the vblank tick, installed whenever any mod registered something or set a grade in init). Callable from hooks, ticks and the overlay.
     * 0 = ok, non-zero for a non-finite value. Only tint * brightness (clamped to 1) is guaranteed on every backend: the GPU window applies all five numbers,
     * the SDL software window has no saturation and cannot brighten past 1; frame dumps (GT_FRAME_DUMP) apply all of it. Do not rely on saturation or brightness > 1 being visible everywhere. The picture shown includes the game's own HUD:
     * the grade cannot tell the HUD from the 3D scene yet (docs/FACTS.md "Scene grade"). */
    int (*scene_grade)(GtMod *self, float r, float g, float b, float brightness, float saturation);
    /* ---- v9 (appended after v8). Only valid for a mod that declared `api = 9`. ---- */
    /* In a GT_HOOK_CAMERA function: the camera's pose in the PHYSICS frame (Z up, the frame of car_state): `eye` and `basis` = three rows (forward, right, up), the car's convention
     * (left-handed rows). 0 = ok; non-zero outside a camera hook or for a matrix that is not finite. */
    int (*camera_get)(GtMod *self, GtModCtx *ctx, float eye[3], float basis[9]);
    /* Replaces the pose the game is about to render with (same frame and row convention). The rows must be unit length and orthogonal within 1e-2, the values finite; non-zero (nothing
     * changed) otherwise. Applies to this load only: write it every frame. The pose, not the game's view object, so nothing else in the game sees the edit. */
    int (*camera_set)(GtMod *self, GtModCtx *ctx, const float eye[3], const float basis[9]);
    /* 1 while the race being shown is a replay (the latest world step had the human's car in its replay role), else 0. Callable from hooks, ticks and camera functions. The host learns the world from the world-step hook (GT_HOOK_WORLD_STEP): a mod that never hooks it (nor does any other loaded mod) always gets 0. */
    int (*replay_active)(GtMod *self, GtModCtx *ctx);
    /* In a GT_HOOK_VIEW_CYCLE function: the list's position, previous position and number of views (0 = ok; non-zero outside the hook or for a list that does not check out). */
    int (*view_cycle)(GtMod *self, GtModCtx *ctx, uint32_t *position, uint32_t *previous, uint32_t *count);
    /* Sets the position (< count) the game applies when the function calls call_original. 0 = ok. */
    int (*view_cycle_set)(GtMod *self, GtModCtx *ctx, uint32_t position);
    /* In a GT_HOOK_CAMERA function: the focal lengths in pixels (of the 480 x 272 picture) of the 3D projection the game has loaded: x_pixel = 240 + focal_x * x_view / -z_view, y_pixel = 136 - focal_y * y_view / -z_view
     * (view space: x right, y up, camera looking along -z; the pose of camera_get in the physics frame maps to it with the basis rows). 0 = ok; non-zero outside a camera function or when no perspective projection is loaded. */
    int (*camera_projection)(GtMod *self, GtModCtx *ctx, float *focal_x, float *focal_y);
    /* v10. `bytes` of memory, all zeros, whose address fits in a pointer of the game: it can be written into the game's objects and given to its functions. It comes from
     * the game's own heap, which has 32 MB in all unless the game is started with `--memory 64`. Only from a tick (it calls the game's allocator). 0 = ok. */
    int (*memory_take)(GtMod *self, GtModCtx *ctx, uint32_t bytes, uint32_t *address);
    /* Gives back what memory_take gave. Only from a tick, and when nothing of the game points to it any more. 0 = ok. */
    int (*memory_give_back)(GtMod *self, GtModCtx *ctx, uint32_t address);
} GtModApi;

/* Entry point every mod exports. Returns 0 on success; non-zero makes the loader skip the mod. */
int gt_mod_init(const GtModApi *api, GtMod *self);

#ifdef __cplusplus
}
#endif

#endif /* GT_MOD_API_H */
