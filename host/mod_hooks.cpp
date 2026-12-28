#include "mod_hooks.hpp"

#include "direct_call.hpp"
#include "mod_camera.hpp"
#include "mod_services.hpp"
#include "tilt_free.hpp"

#include "psprecomp/runtime.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace gt::mods {
namespace {

// The C API does not carry the Runtime; the loader binds it (bind_runtime) before calling gt_mod_init.
psprecomp::Runtime *g_runtime = nullptr;

struct Link {
    GtHookFn fn;
    HookOwner owner;
};

// Every hook on one guest address, outermost first (load order), and the function they wrap.
struct Chain {
    psprecomp::Runtime::RecompiledFunction original;
    std::vector<Link> links;
};

std::unordered_map<std::uint32_t, Chain> &chains() {
    static std::unordered_map<std::uint32_t, Chain> table;
    return table;
}

bool link_on(const Link &link) {
#ifdef GT_MOD_SABOTAGE_IGNORE_ACTIVE  // verification only (tools/mod_pedals_check.sh --sabotage-active): the gate must matter
    (void)link;
    return true;
#else
    return link.owner.mod == nullptr || link.owner.mod->active.load(std::memory_order_acquire);
#endif
}

// Runs the chain of `address` from link `from`: the first active link's hook (its call_original continues after it), or the
// original when no active link is left. Each link's `active` is read once, when the call reaches it: a toggle in the middle
// of a call never gives a half-modded call of that mod.
void run_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const Chain &chain, std::uint32_t address,
               std::size_t from) {
    for (std::size_t i = from; i < chain.links.size(); ++i) {
        if (!link_on(chain.links[i])) continue;
        GtModCtx mod_ctx{&rt, &ctx, address, i, false, chain.links[i].owner.mod};
        chain.links[i].fn(&mod_ctx);
        return;
    }
    ctx.pc = address;  // the entry state the original expects (a decompiled trampoline finds itself by ctx.pc)
    chain.original(rt, ctx);
}

void trampoline(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const auto it = chains().find(ctx.pc);
    if (it == chains().end()) {
        rt.unsupported(ctx.pc, 0u, "mod trampoline reached for an unhooked address");
        return;
    }
    const std::uint32_t address = ctx.pc;
    const std::uint32_t return_address = ctx.gpr[31];
    if (address == services::kHookWorldStep) {
        services::note_world_step();
        camera::note_world(ctx.gpr[4]);
    }  // a race is on (services::racing)
    run_chain(rt, ctx, it->second, address, 0);
    ctx.gpr[0] = 0u;
    // A registered function ends with ctx.pc = ra; a hook that never called the original (or left pc on the entry) gets it here.
    if (ctx.pc == address) ctx.pc = return_address;
}

int api_hook(GtMod *self, std::uint32_t address, GtHookFn fn) {
    if (self == nullptr || fn == nullptr || g_runtime == nullptr) return 1;
    std::string error;
    if (install_hook(*g_runtime, address, fn, HookOwner{self->id, self}, error)) return 0;
    std::fprintf(stderr, "[mod:%s] hook 0x%08X refused: %s\n", self->id.c_str(), address, error.c_str());
    return 1;
}

int api_hook_point(GtMod *self, GtHookPoint point, GtHookFn fn) {
    if (self == nullptr) return 1;
    if (self->api_version < GT_MOD_API_VERSION_5) {
        std::fprintf(stderr, "[mod:%s] hook_point refused: the mod declared api %d (needs api = 5)\n", self->id.c_str(), self->api_version);
        return 1;
    }
    switch (point) {
    case GT_HOOK_WORLD_STEP: return api_hook(self, services::kHookWorldStep, fn);
    case GT_HOOK_MESH_DRAW: return api_hook(self, services::kHookMeshDraw, fn);
    case GT_HOOK_CAR_DRAW: return api_hook(self, services::kHookCarDraw, fn);
    case GT_HOOK_CAMERA: return camera::api_camera_hook(self, fn);
    case GT_HOOK_VIEW_CYCLE:
        if (self->api_version < GT_MOD_API_VERSION_9) {
            std::fprintf(stderr, "[mod:%s] hook_point(GT_HOOK_VIEW_CYCLE) refused: the mod declared api %d (needs api = 9)\n", self->id.c_str(), self->api_version);
            return 1;
        }
        return api_hook(self, camera::kViewCycle, fn);
    }
    std::fprintf(stderr, "[mod:%s] hook_point refused: unknown point %d\n", self->id.c_str(), static_cast<int>(point));
    return 1;
}

// The next active link of the chain, or the game's function after the last one.
void api_call_original(GtModCtx *c) {
    const auto it = chains().find(c->address);
    if (it == chains().end()) return;
    // a0-a3 come back as they were when the hook called: the caller's convention lets a callee clobber them, and a decompiled function does (`--decomp on` runs the whole body inside this call, `--decomp off`
    // returns from it before the recompiled body has run), so a mod that read `world = gpr(ctx, 4)` AFTER call_original saw another value in one build and the right one in the other (extra-cameras, 2026-11-20:
    // no pose was ever set with `--decomp on`). The game's code after the call does not read them.
    // Only when the original returned (pc = ra): an original that ends in a tail call leaves pc on the target and the target's arguments in a0-a3, and the
    // dispatcher runs that call after the hook; restoring them handed it the hook's arguments (0x08945F6C tail-calls 0x0893C3E4: every race crashed with
    // `--decomp on` and the rollover or orbit-camera mod, "Guest memory access outside PSP RAM/EDRAM at 0x00000001", 2026-11-23).
    std::uint32_t args[4];
    for (unsigned i = 0; i < 4; ++i) args[i] = c->ctx->gpr[4 + i];
    const std::uint32_t return_address = c->ctx->gpr[31];
    run_chain(*c->rt, *c->ctx, it->second, c->address, c->link + 1);
    if (c->ctx->pc == return_address)
        for (unsigned i = 0; i < 4; ++i) c->ctx->gpr[4 + i] = args[i];
}

std::uint32_t api_gpr(GtModCtx *c, unsigned reg) { return c->ctx->gpr[reg & 31u]; }
void api_set_gpr(GtModCtx *c, unsigned reg, std::uint32_t value) {
    if ((reg & 31u) != 0u) c->ctx->gpr[reg & 31u] = value;
}
std::uint8_t api_read8(GtModCtx *c, std::uint32_t a) { return c->rt->memory().load8(a); }
std::uint16_t api_read16(GtModCtx *c, std::uint32_t a) { return c->rt->memory().load16(a); }
std::uint32_t api_read32(GtModCtx *c, std::uint32_t a) { return c->rt->memory().load32(a); }
float api_readf(GtModCtx *c, std::uint32_t a) {
    const std::uint32_t bits = c->rt->memory().load32(a);
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}
void api_write8(GtModCtx *c, std::uint32_t a, std::uint8_t v) { c->rt->memory().store8(a, v); }
void api_write16(GtModCtx *c, std::uint32_t a, std::uint16_t v) { c->rt->memory().store16(a, v); }
void api_write32(GtModCtx *c, std::uint32_t a, std::uint32_t v) { c->rt->memory().store32(a, v); }
void api_writef(GtModCtx *c, std::uint32_t a, float v) {
    std::uint32_t bits;
    std::memcpy(&bits, &v, sizeof bits);
    c->rt->memory().store32(a, bits);
}
const char *api_config(GtMod *self, const char *key) {
    if (self == nullptr || key == nullptr) return nullptr;
    const auto it = self->settings.find(key);
    return it == self->settings.end() ? nullptr : it->second.c_str();
}
void api_log(GtMod *self, const char *message) {
    std::fprintf(stderr, "[mod:%s] %s\n", self != nullptr ? self->id.c_str() : "?", message != nullptr ? message : "");
}

}  // namespace

// Load time only (gt_mod_init on the loader thread): run_chain walks the links without a lock, so a hook installed while the
// game runs could reallocate the vector under a running call.
bool install_hook(psprecomp::Runtime &rt, std::uint32_t address, GtHookFn fn, HookOwner owner, std::string &error) {
    const auto existing = chains().find(address);
    if (existing != chains().end()) {
        for (const Link &link : existing->second.links)
            if (owner.mod != nullptr && link.owner.mod == owner.mod) {
                error = "mod '" + owner.mod_id + "' already hooks this address";
                return false;
            }
        existing->second.links.push_back(Link{fn, std::move(owner)});  // the next link in: runs inside the earlier ones
        return true;
    }
    const auto original = rt.function_at(address);
    if (original == nullptr) {
        error = "mod '" + owner.mod_id + "': no function at guest address";
        return false;
    }
    const std::string name = "mod:" + owner.mod_id;
    chains().emplace(address, Chain{original, {Link{fn, std::move(owner)}}});
    rt.register_function(address, &trampoline, name);
    hold_direct_calls(address, true);  // decompiled callers go through the dispatcher too, or the hook would not see them
    return true;
}

const GtModApi &mod_api(int version) {
    // One table per declared api: the same functions, only `version` differs (a v1 mod compares it with 1).
    const auto table = [](std::uint32_t v) {
        return GtModApi{v, api_hook, api_call_original, api_gpr, api_set_gpr, api_read8, api_read16, api_read32, api_readf,
                        api_write8, api_write16, api_write32, api_writef, api_config, api_log,
                        services::api_add_menu_row, services::api_on_vblank, services::api_call_guest,
                        services::api_is_menu_open, services::api_vblank_index,
                        services::api_money_get, services::api_money_set, services::api_race_cars,
                        services::api_player_car, services::api_car_state, services::api_car_set_state,
                        services::api_add_action, services::api_add_entry,
                        api_hook_point, services::api_car_impact, services::api_mesh_info, services::api_mesh_vertex,
                        services::api_mesh_set_vertex, services::api_mesh_copy, services::api_mesh_release,
                        services::api_draw_mesh_blob, services::api_draw_mesh_redirect, services::api_draw_car_model, services::api_model_blobs,
                        services::api_model_runs, services::api_run_vertex, services::api_run_set_vertex, services::api_on_switch_off, services::api_blob_runs, services::api_draw_matrix,
                        services::api_run_normal, services::api_run_set_normal, services::api_action_held,
                        services::api_car_dimensions, services::api_car_wheel_contacts, services::api_car_set_pose, tilt::api_tilt_free,
                        services::api_on_overlay, services::api_draw_text, services::api_draw_rect, services::api_draw_line,
                        services::api_scene_grade,
                        camera::api_camera_get, camera::api_camera_set, camera::api_replay_active, camera::api_view_cycle, camera::api_view_cycle_set, camera::api_camera_projection,
                        services::api_memory_take, services::api_memory_give_back};
    };
    static const GtModApi v1 = table(GT_MOD_API_VERSION), v2 = table(GT_MOD_API_VERSION_2), v3 = table(GT_MOD_API_VERSION_3),
                          v4 = table(GT_MOD_API_VERSION_4), v5 = table(GT_MOD_API_VERSION_5), v6 = table(GT_MOD_API_VERSION_6),
                          v7 = table(GT_MOD_API_VERSION_7), v8 = table(GT_MOD_API_VERSION_8), v9 = table(GT_MOD_API_VERSION_9),
                          v10 = table(GT_MOD_API_VERSION_10);
    switch (version) {
    case GT_MOD_API_VERSION: return v1;
    case GT_MOD_API_VERSION_2: return v2;
    case GT_MOD_API_VERSION_3: return v3;
    case GT_MOD_API_VERSION_4: return v4;
    case GT_MOD_API_VERSION_5: return v5;
    case GT_MOD_API_VERSION_6: return v6;
    case GT_MOD_API_VERSION_7: return v7;
    case GT_MOD_API_VERSION_8: return v8;
    case GT_MOD_API_VERSION_9: return v9;
    default: return v10;
    }
}

void set_active(GtMod *mod, bool on) {
    if (mod != nullptr) mod->active.store(on, std::memory_order_release);
}

void remove_hooks_for(psprecomp::Runtime &rt, const GtMod *mod) {
    services::remove_for(mod);  // its menu rows and vblank tick go too
    tilt::forget(mod);
    camera::forget(mod);
    for (auto it = chains().begin(); it != chains().end();) {
        auto &links = it->second.links;
        links.erase(std::remove_if(links.begin(), links.end(), [mod](const Link &l) { return l.owner.mod == mod; }), links.end());
        if (links.empty()) {
            rt.register_function(it->first, it->second.original, "mod:removed");
            hold_direct_calls(it->first, false);
            it = chains().erase(it);
        } else {
            ++it;
        }
    }
}

void bind_runtime(psprecomp::Runtime &rt) { g_runtime = &rt; }

void clear_hooks_for_tests() {
    chains().clear();
    services::clear_for_tests();
    camera::clear_for_tests();
    g_runtime = nullptr;
}

}  // namespace gt::mods
