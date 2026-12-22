commit d4d60d312fe556259140a5a5e088e55b803b1963
Author: Andrés Merlo Trujillo <a.merlo.truji10@gmail.com>
Date:   Tue Dec 22 13:57:25 2026 +0100

    feat(src/game): draft 21 functions (shape batch 19)
    
    Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>

diff --git a/src/game/unsorted/shape_batch_19.cpp b/src/game/unsorted/shape_batch_19.cpp
new file mode 100644
index 00000000..cb3b9a7a
--- /dev/null
+++ b/src/game/unsorted/shape_batch_19.cpp
@@ -0,0 +1,823 @@
+// shape_batch_19: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
+// the siblings that differ only in constants are written by tools.family_clone from these bodies.
+#include "decomp_registry.hpp"
+#include "gt/game/hot_common.hpp"
+#include "guest_call.hpp"
+
+#include <bit>
+#include <cmath>
+#include <cstdint>
+#include <initializer_list>
+
+namespace gt::game {
+namespace shape_batch_19 {
+namespace {
+
+using namespace gt::game::hot;
+using psprecomp::AllegrexContext;
+using psprecomp::Runtime;
+using u32 = std::uint32_t;
+using s32 = std::int32_t;
+
+// A guest call that leaves v0 (and v1) as the callee did.
+[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
+    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
+    ctx.gpr[2] = result.v0;
+    ctx.gpr[3] = result.v1;
+    return result.v0;
+}
+// ll/sc add; returns the value before it.
+[[maybe_unused]] u32 atomic_add(Runtime &rt, u32 address, u32 delta) {
+    const u32 old = word(rt, address);
+    put(rt, address, old + delta);
+    return old;
+}
+} // namespace
+
+// Builds a named object, lets the virtual at +0x108 fill it, swaps the held child and registers three handlers.
+void func_089B9F80(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    gt::GuestFrame frame(ctx, 0x30u);
+    const u32 method = word(rt, word(rt, self) + 0x108u);
+    const u32 name = frame.at(4u);
+    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA5C04u, frame.at(1u)});
+    call(rt, ctx, method, {self, name});
+    const u32 data = word(rt, name);
+    const u32 rep = data - 0xCu;
+    if (rep != 0x08D74FD0u) {
+        const s32 refs = static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
+        if (refs <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
+    }
+    const u32 created = call(rt, ctx, 0x089FD934u);
+    if (created != 0u) call(rt, ctx, 0x08A5BA08u, {created});
+    const u32 previous = word(rt, self + 0x38u);
+    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
+    put(rt, self + 0x38u, created);
+    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA5C10u, 0x089BA2F8u, 0u});
+    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA5C18u, 0x089BA264u, 0u});
+    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA5C20u, 0x089BA264u, 0u});
+}
+
+// Resets the object's indices and looks up its named members.
+void func_089CD060(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    gt::GuestFrame frame(ctx, 0x30u);
+    const u32 extra = self + 0x184u;
+    call(rt, ctx, 0x08A02218u, {self});
+    const u32 first = frame.at(0xCu);
+    put(rt, self + 0x1BCu, 0xFFFFFFFFu);
+    put(rt, self + 0x19Cu, 0xFFFFFFFFu);
+    put(rt, self + 0x1A8u, 0xFFFFFFFFu);
+    put(rt, self + 0x1B4u, 0xFFFFFFFFu);
+    put(rt, self + 0x198u, 0u);
+    put(rt, self + 0x1B0u, 0u);
+    put(rt, self + 0x1B8u, 0u);
+    call(rt, ctx, 0x08A69B3Cu, {first, 0x08CA6918u});
+    call(rt, ctx, 0x08A7BFD0u, {self, self + 0x17Cu, first});
+    call(rt, ctx, 0x08A69D68u, {first});
+    const u32 second = frame.at(8u);
+    call(rt, ctx, 0x08A69B3Cu, {second, 0x08CA6928u});
+    call(rt, ctx, 0x08A7BFD0u, {self, self + 0x180u, second});
+    call(rt, ctx, 0x08A69D68u, {second});
+    const u32 third = frame.at(4u);
+    call(rt, ctx, 0x08A69B3Cu, {third, 0x08CA6938u});
+    call(rt, ctx, 0x08A7BFD0u, {self, extra, third});
+    call(rt, ctx, 0x08A69D68u, {third});
+    const u32 present = word(rt, self + 0x184u);
+    if (present != 0u) {
+        ctx.gpr[2] = present;
+        return;
+    }
+    const u32 fourth = frame.at(0u);
+    call(rt, ctx, 0x08A69B3Cu, {fourth, 0x08CA6948u});
+    call(rt, ctx, 0x08A7BFD0u, {self, extra, fourth});
+    call(rt, ctx, 0x08A69D68u, {fourth});
+}
+
+// Thread loop: while the run flag is set, feeds the stream when it is ready, otherwise sleeps.
+void func_08AC7D34(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    gt::GuestFrame frame(ctx, 0x20u);
+    const u32 queue = self + 8u;
+    const u32 stream = self + 0x578u;
+    while (rt.memory().load8(self + 0x568u) != 0u) {
+        if (rt.memory().load8(self + 0x565u) != 0u || word(rt, stream + 0xCu) == 0u) {
+            call(rt, ctx, 0x08B2E2B8u, {0x10000u | 0x86A0u});
+            continue;
+        }
+        const float base = float_at(rt, self + 0x554u);
+        const float volume = float_at(rt, self + 0x550u);
+        const float scale = float_at(rt, self + 0x558u);
+        const u32 channel = word(rt, self + 0x598u);
+        const float level = psp_mul(psp_mul(volume, base), scale);
+        call_guest(rt, ctx, 0x08AF0A74u, {channel}, {level, level});
+        const u32 offset = word(rt, stream + 0x10u);
+        const u32 size = word(rt, stream + 8u);
+        const u32 index = word(rt, stream + 0x14u);
+        const u32 extra = word(rt, self + 0x5A0u);
+        call(rt, ctx, 0x08AF0B78u, {word(rt, self + 0x598u), offset + size * index, extra, 1u});
+        call(rt, ctx, 0x08B24A60u, {stream, 1u});
+        if (rt.memory().load8(self + 0x594u) != 0u) {
+            call(rt, ctx, 0x08B34888u, {queue});
+            rt.memory().store8(self + 0x594u, 0u);
+            call(rt, ctx, 0x08B34C1Cu, {queue});
+            call(rt, ctx, 0x08B34B24u, {queue});
+        }
+        call_guest(rt, ctx, 0x08AC6F3Cu, {self}, {std::bit_cast<float>(0x3CBE37C6u)});
+        call(rt, ctx, 0x08AC793Cu, {self, 0x400u});
+    }
+    ctx.gpr[2] = 0u;
+}
+
+// Looks up an object's name in a table and copies the resulting string into the output.
+void func_0884509C(Runtime &rt, AllegrexContext &ctx) {
+    const u32 output = ctx.gpr[4];
+    const s32 count = static_cast<s32>(ctx.gpr[6]);
+    const u32 holder = ctx.gpr[7];
+    gt::GuestFrame frame(ctx, 0x30u);
+    if (count <= 0) return;
+    const u32 guard = frame.at(0xCu);
+    call(rt, ctx, 0x088447E8u, {guard});
+    const u32 table = word(rt, guard);
+    if (table == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C948u});
+    const u32 entry = call(rt, ctx, 0x08844634u, {table});
+    call(rt, ctx, 0x08A5B9ECu, {guard});
+    const u32 object = word(rt, holder);
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C908u});
+    const u32 name = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
+    const u32 source = frame.at(4u);
+    const u32 copy = frame.at(8u);
+    const u32 found = call(rt, ctx, 0x08893B80u, {entry, name});
+    call(rt, ctx, 0x08B85EB8u, {source, found, frame.at(1u)});
+    call(rt, ctx, 0x08A6D2D4u, {copy, source});
+    const u32 value = word(rt, copy);
+    if (output != copy) call(rt, ctx, 0x08A5BAD8u, {output, value});
+    call(rt, ctx, 0x08A5B9ECu, {copy});
+    const u32 data = word(rt, source);
+    const u32 rep = data - 0xCu;
+    if (rep == 0x08D74FD0u) {
+        ctx.gpr[2] = 0x08D74FD0u;
+        return;
+    }
+    const s32 refs = static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
+    if (refs <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
+}
+
+// Destructor (through the this-adjusting entry at -0xC): releases three shared pointers, restores the base vtables.
+void func_08BC23E8(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4] - 0xCu;
+    gt::GuestFrame frame(ctx, 0x20u);
+    const u32 begin = self + 0x10u;
+    u32 cursor = self + 0x28u;
+    put(rt, self, 0x08CC4280u);
+    put(rt, self + 8u, 0x08CC42D0u);
+    put(rt, self + 0xCu, 0x08CC42E4u);
+    if (begin != 0u) {
+        while (cursor != begin) {
+            cursor -= 8u;
+            const u32 block = word(rt, cursor + 4u);
+            if (block == 0u) continue;
+            if (atomic_add(rt, block + 4u, 0xFFFFFFFFu) != 1u) continue;
+            call(rt, ctx, word(rt, word(rt, block) + 8u), {block});
+            if (atomic_add(rt, block + 8u, 0xFFFFFFFFu) != 1u) continue;
+            call(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
+        }
+    }
+    put(rt, self, 0x08CBF518u);
+    put(rt, self + 0xCu, 0x08CBF560u);
+    put(rt, self + 8u, 0x08CBF548u);
+    ctx.gpr[2] = 0x08CBF548u;
+    ctx.gpr[3] = 0x08CBF560u;
+}
+
+// Takes the next pool slot's shared pointer into the ring of the member at +0x10, then continues.
+void func_088FBF58(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 argument = ctx.gpr[5];
+    const u32 extra = ctx.gpr[6];
+    {
+        gt::GuestFrame frame(ctx, 0x30u);
+        const u32 pool = self + 0x10u;
+        const u32 index = call(rt, ctx, 0x08B1BE48u, {word(rt, argument + 0x10u)});
+        const u32 source = word(rt, pool + 0x18u);
+        const u32 slot = pool + (index << 3);
+        const u32 value = word(rt, source);
+        const u32 held = word(rt, slot + 4u);
+        put(rt, slot, value);
+        const u32 incoming = word(rt, source + 4u);
+        if (incoming != held) {
+            const u32 target = slot + 4u;
+            if (incoming != 0u) atomic_add(rt, incoming + 4u, 1u);
+            const u32 old = word(rt, target);
+            if (old != 0u && atomic_add(rt, old + 4u, 0xFFFFFFFFu) == 1u) {
+                call(rt, ctx, word(rt, word(rt, old) + 8u), {old});
+                if (atomic_add(rt, old + 8u, 0xFFFFFFFFu) == 1u) call(rt, ctx, word(rt, word(rt, old) + 0xCu), {old});
+            }
+            put(rt, target, incoming);
+        }
+        put(rt, pool + 0x18u, slot);
+    }
+    gt::tail_call(ctx, 0x088FBC98u, {self, argument, extra});
+}
+
+// Inverts a 3x3 matrix given as eight registers and one stack float; returns the determinant.
+void func_08B50DD4(Runtime &rt, AllegrexContext &ctx) {
+    const float a = ctx.fpr[12];
+    const float b = ctx.fpr[13];
+    const float c = ctx.fpr[14];
+    const float d = ctx.fpr[15];
+    const float e = ctx.fpr[16];
+    const float f = ctx.fpr[17];
+    const float g = ctx.fpr[18];
+    const float h = ctx.fpr[19];
+    const u32 sp = ctx.gpr[29];
+    const float minus_c = -c;
+    const float bf = psp_mul(b, f);
+    const float cd = psp_mul(c, d);
+    const float fa = psp_mul(f, a);
+    const float minus_ce = psp_mul(minus_c, e);
+    const float gbf = psp_mul(g, bf);
+    const float cdh = psp_mul(cd, h);
+    const float first = psp_mul(minus_ce, g);
+    const float bd = psp_mul(b, d);
+    const float hfa = psp_mul(h, fa);
+    const float ea = psp_mul(e, a);
+    float determinant = first + gbf;
+    const float w = float_at(rt, sp + 4u);
+    const float eg = psp_mul(e, g);
+    const float minus_cg = psp_mul(minus_c, g);
+    determinant = determinant + cdh;
+    const float bdw = psp_mul(bd, w);
+    const float dw = psp_mul(d, w);
+    const float ew = psp_mul(e, w);
+    determinant = determinant - hfa;
+    const float gf = psp_mul(g, f);
+    const float bd2 = psp_mul(b, d);
+    const float gb = psp_mul(g, b);
+    const float bw = psp_mul(b, w);
+    const float ha = psp_mul(h, a);
+    determinant = determinant - bdw;
+    const float aw = psp_mul(a, w);
+    const float wea = psp_mul(w, ea);
+    const float ch = psp_mul(c, h);
+    const float fh = psp_mul(f, h);
+    const float dh = psp_mul(d, h);
+    determinant = determinant + wea;
+    const float m3 = ch - bw;
+    const float m2 = ew - fh;
+    const float m4 = minus_ce + bf;
+    const float m5 = gf - dw;
+    const float m6 = minus_cg + aw;
+    const float m7 = cd - fa;
+    const float m8 = dh - eg;
+    const float m1 = gb - ha;
+    const float m9 = ea - bd2;
+    ctx.fpr[0] = determinant;
+    if (determinant == 0.0f) return;
+    const float inverse = 1.0f / determinant;
+    const u32 last = word(rt, sp);
+    ctx.gpr[2] = last;
+    const float out9 = psp_mul(inverse, m9);
+    put_float(rt, ctx.gpr[4], psp_mul(inverse, m2));
+    put_float(rt, ctx.gpr[5], psp_mul(inverse, m3));
+    put_float(rt, ctx.gpr[6], psp_mul(inverse, m4));
+    put_float(rt, ctx.gpr[7], psp_mul(inverse, m5));
+    put_float(rt, ctx.gpr[8], psp_mul(inverse, m6));
+    put_float(rt, ctx.gpr[9], psp_mul(inverse, m7));
+    put_float(rt, ctx.gpr[10], psp_mul(inverse, m8));
+    put_float(rt, ctx.gpr[11], psp_mul(inverse, m1));
+    put_float(rt, last, out9);
+}
+
+// Destructor (through the this-adjusting entry at -0xC): releases three shared pointers and frees the object.
+void func_08BC1048(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4] - 0xCu;
+    {
+        gt::GuestFrame frame(ctx, 0x20u);
+        const u32 begin = self + 0x10u;
+        u32 cursor = self + 0x28u;
+        put(rt, self, 0x08CC4280u);
+        put(rt, self + 8u, 0x08CC42D0u);
+        put(rt, self + 0xCu, 0x08CC42E4u);
+        if (begin != 0u) {
+            while (cursor != begin) {
+                cursor -= 8u;
+                const u32 block = word(rt, cursor + 4u);
+                if (block == 0u) continue;
+                if (atomic_add(rt, block + 4u, 0xFFFFFFFFu) != 1u) continue;
+                call(rt, ctx, word(rt, word(rt, block) + 8u), {block});
+                if (atomic_add(rt, block + 8u, 0xFFFFFFFFu) != 1u) continue;
+                call(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
+            }
+        }
+        put(rt, self + 0xCu, 0x08CBF560u);
+        put(rt, self + 8u, 0x08CBF548u);
+        put(rt, self, 0x08CBF518u);
+        ctx.gpr[2] = 0x08CBF548u;
+        ctx.gpr[3] = 0x08CBF518u;
+    }
+    gt::tail_call(ctx, 0x08B64654u, {self});
+}
+
+// Draws one item of a list with a state chosen from its flags, then the two optional overlays.
+void func_088A25A8(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 index = ctx.gpr[5];
+    const u32 forced = ctx.gpr[6] & 0xFFu;
+    const u32 object = ctx.gpr[7];
+    const u32 first = ctx.gpr[8];
+    const u32 second = ctx.gpr[9];
+    {
+        gt::GuestFrame frame(ctx, 0x20u);
+        u32 state = 0u;
+        u32 extra = 0u;
+        if (forced != 0u) {
+            state = 4u;
+            if (object != 0u) extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
+        } else if (object != 0u) {
+            if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x60u), {object}) != 0u) state = 2u;
+            extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
+        }
+        const u32 entries = word(rt, self + 0x10u);
+        const u32 records = word(rt, self + 0x4Cu);
+        const s32 kind = static_cast<std::int16_t>(rt.memory().load16(entries + (index << 1)));
+        const u32 number = static_cast<u32>(kind);
+        const u32 scaled = (number << 7) - (number << 4);
+        const u32 record = records + ((scaled << 4) - scaled);
+        call(rt, ctx, 0x0894D9D0u, {word(rt, self + 0x54u), index, state, extra, record});
+        if (rt.memory().load8(self + 0x18u) == 0u) return;
+        call(rt, ctx, 0x088A24D0u, {word(rt, self + 0x3Cu), index, first});
+        if (second == 0u) return;
+    }
+    gt::tail_call(ctx, 0x088A258Cu, {word(rt, self + 0x3Cu), first, second});
+}
+
+// Builds a message, sends it to the handler (the given one or the static default) and applies the reply.
+void func_089005B0(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 target = ctx.gpr[5];
+    const u32 argument = ctx.gpr[6];
+    gt::GuestFrame frame(ctx, 0x50u);
+    const u32 name = frame.at(0xCu);
+    const u32 message = frame.at(0x18u);
+    call(rt, ctx, 0x08BBD250u, {name, self + 0xCu});
+    call(rt, ctx, 0x08B196B8u, {message, name, argument, 0u});
+    call(rt, ctx, 0x08B18A98u, {name});
+    const u32 handler = word(rt, target);
+    u32 receiver = 0x08D75878u;
+    if (handler != 0u) {
+        receiver = call_indirect(rt, ctx, word(rt, word(rt, handler) + 8u), {handler});
+    } else if (rt.memory().load8(0x08D75290u) == 0u) {
+        if (call(rt, ctx, 0x08B6441Cu, {0x08D75290u}) != 0u) {
+            put(rt, 0x08D75878u + 4u, 0u);
+            put(rt, 0x08D75878u + 8u, 0u);
+            put(rt, 0x08D75878u, 0u);
+            call(rt, ctx, 0x08B64494u, {0x08D75290u});
+        }
+    }
+    const u32 reply = call(rt, ctx, 0x08B18F18u, {receiver});
+    if (reply != 0u) {
+        const u32 result = frame.at(0u);
+        call(rt, ctx, 0x08B19244u, {result, reply, target});
+        call(rt, ctx, 0x08B18BF0u, {message, result});
+        call(rt, ctx, 0x08B18A98u, {result});
+    } else {
+        ctx.gpr[5] = reply;
+        ctx.gpr[6] = target;
+    }
+    call(rt, ctx, 0x089000CCu, {self});
+    call(rt, ctx, 0x08B18A98u, {message});
+}
+
+// Destructor: frees the four buffers, destroys the 1 KiB element array backwards and frees the object.
+void func_088B230C(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    {
+        gt::GuestFrame frame(ctx, 0x20u);
+        u32 buffer = word(rt, self + 0x318u);
+        put(rt, self, 0x08CC30A0u);
+        put(rt, self + 4u, 0x08CC30B8u);
+        if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
+        put(rt, (self + 0x318u) + 4u, 0u);
+        buffer = word(rt, self + 0x310u);
+        put(rt, self + 0x318u, 0u);
+        if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
+        put(rt, (self + 0x310u) + 4u, 0u);
+        buffer = word(rt, self + 0x2F0u);
+        put(rt, self + 0x310u, 0u);
+        if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
+        put(rt, (self + 0x2F0u) + 4u, 0u);
+        buffer = word(rt, self + 0x2E4u);
+        put(rt, self + 0x2F0u, 0u);
+        if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
+        put(rt, (self + 0x2E4u) + 4u, 0u);
+        const u32 array = self + 0x2DCu;
+        const u32 elements = word(rt, self + 0x2DCu);
+        put(rt, self + 0x2E4u, 0u);
+        if (elements != 0u) {
+            u32 element = elements + (word(rt, elements - 4u) << 10);
+            if (elements != element) {
+                do {
+                    element -= 0x400u;
+                    call(rt, ctx, word(rt, word(rt, element)), {element});
+                } while (word(rt, array) != element);
+            }
+            call(rt, ctx, 0x08B61FC0u, {element - 4u});
+        }
+        put(rt, array + 4u, 0u);
+        put(rt, array, 0u);
+        call(rt, ctx, 0x08AF20E8u, {self + 4u});
+        put(rt, self, 0x08CC31A0u);
+        ctx.gpr[2] = 0x08CC31A0u;
+    }
+    gt::tail_call(ctx, 0x08B64654u, {self});
+}
+
+// Allocates one shared buffer and creates the six slots, each with two objects and a thread.
+void func_08AC6D38(Runtime &rt, AllegrexContext &ctx) {
+    gt::GuestFrame frame(ctx, 0x40u);
+    const u32 count = call(rt, ctx, 0x08C1A1B8u, {0x08CFFD74u});
+    const u32 total = count * 0x27680u;
+    const u32 memory = call(rt, ctx, 0x08B2B4D8u, {0x80u, total});
+    call(rt, ctx, 0x08B2B760u, {0x08CFFD58u, memory, total, 0x27680u});
+    u32 slot = 0x08CFFD90u;
+    for (u32 index = 0u; index != 6u; ++index, slot += 0x1Cu) {
+        rt.memory().store8(slot + 0xCu, 1u);
+        rt.memory().store8(slot + 0xDu, 0u);
+        put(rt, slot + 0x14u, 0u);
+        put(rt, slot + 0x10u, 0u);
+        put(rt, slot + 0x18u, 0u);
+        const u32 first = call(rt, ctx, 0x08B62344u, {0x2Cu});
+        call(rt, ctx, 0x08B28D34u, {first});
+        put(rt, slot + 4u, first);
+        const u32 second = call(rt, ctx, 0x08B62344u, {0x2Cu});
+        call(rt, ctx, 0x08B28D34u, {second});
+        put(rt, slot + 8u, second);
+        put(rt, frame.at(0xCu), slot);
+        put(rt, frame.at(8u), 0x08AC7EDCu);
+        put(rt, frame.at(0u), 0u);
+        put(rt, frame.at(4u), 0x3000u);
+        const u32 thread = call(rt, ctx, 0x08B1B92Cu, {frame.at(8u), frame.at(0u), 0u, 0u});
+        put(rt, slot, thread);
+    }
+}
+
+// Builds a descriptor on the stack and registers it for the object's id; returns the object.
+void func_0892A7F0(Runtime &rt, AllegrexContext &ctx) {
+    const u32 owner = ctx.gpr[5];
+    const u32 source = ctx.gpr[6];
+    const u32 object = ctx.gpr[7];
+    gt::GuestFrame frame(ctx, 0x200u);
+    call(rt, ctx, 0x08929980u, {object});
+    const u32 info = call(rt, ctx, 0x08B21894u, {source});
+    const u32 bits = call(rt, ctx, 0x08B214D8u, {info, 0u});
+    put(rt, object + 0x20u, (bits & 0x1FFu) | word(rt, object + 0x20u));
+    const u32 scratch = frame.at(0xF0u);
+    const u32 key = rt.memory().load16(source + 2u);
+    call(rt, ctx, 0x08B20A78u, {scratch, source});
+    const u32 descriptor = frame.at(0u);
+    u32 from = scratch;
+    u32 to = descriptor;
+    const u32 limit = frame.at(0x1D0u);
+    do {
+        const u32 word0 = word(rt, from);
+        const u32 word1 = word(rt, from + 4u);
+        const u32 word2 = word(rt, from + 8u);
+        const u32 word3 = word(rt, from + 0xCu);
+        put(rt, to, word0);
+        put(rt, to + 4u, word1);
+        put(rt, to + 8u, word2);
+        put(rt, to + 0xCu, word3);
+        from += 0x10u;
+        to += 0x10u;
+    } while (from != limit);
+    const u32 tail0 = word(rt, from);
+    const u32 tail1 = word(rt, from + 4u);
+    const u32 tail2 = word(rt, from + 8u);
+    put(rt, to, tail0);
+    put(rt, to + 8u, tail2);
+    put(rt, to + 4u, tail1);
+    rt.memory().store8(to + 0xCu, rt.memory().load8(from + 0xCu));
+    call(rt, ctx, 0x0892A978u, {descriptor});
+    const u32 entry = call(rt, ctx, 0x0892A14Cu, {owner, key});
+    if (entry != 0u) {
+        const u32 name = call(rt, ctx, 0x08B21C64u, {descriptor});
+        call(rt, ctx, 0x0892AD90u, {entry + 0x10u, name, object});
+        call(rt, ctx, 0x0892B268u, {entry + 4u, frame.at(4u), object});
+    }
+    const u32 flags = rt.memory().load8(object + 7u);
+    if ((flags & 6u) == 6u) rt.memory().store8(object + 7u, static_cast<std::uint8_t>(flags & ~6u));
+    ctx.gpr[2] = object;
+}
+
+// Reads up to `count` bytes from the stream object at +0x1C into a buffer; returns how many.
+void func_08A93A48(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 buffer = ctx.gpr[5];
+    const u32 count = ctx.gpr[6];
+    gt::GuestFrame frame(ctx, 0x30u);
+    const u32 holder = self + 0x1Cu;
+    u32 stream = word(rt, self + 0x1Cu);
+    u32 position = word(rt, self + 0x24u);
+    if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB208Cu});
+    u32 size = call_indirect(rt, ctx, word(rt, word(rt, stream) + 0xD8u), {stream});
+    if (position >= size) {
+        put(rt, self + 0x14u, 1u);
+        ctx.gpr[2] = 0u;
+        return;
+    }
+    u32 done = 0u;
+    if (count != 0u) {
+        do {
+            stream = word(rt, holder);
+            position = word(rt, self + 0x24u);
+            if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB208Cu});
+            size = call_indirect(rt, ctx, word(rt, word(rt, stream) + 0xD8u), {stream});
+            if (position >= size) break;
+            stream = word(rt, holder);
+            if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB208Cu});
+            const u32 vtable = word(rt, stream);
+            const u32 at = word(rt, self + 0x24u);
+            const u32 method = word(rt, vtable + 0xDCu);
+            put(rt, self + 0x24u, at + 1u);
+            const u32 byte = call_indirect(rt, ctx, method, {stream, at, vtable});
+            const std::uint8_t value = rt.memory().load8(byte);
+            const u32 out = buffer + done;
+            ++done;
+            rt.memory().store8(out, value);
+        } while (count != done);
+    }
+    ctx.gpr[2] = done;
+}
+
+// Static constructor / destructor of the module's globals (priority 0xFFFF).
+void func_08804E4C(Runtime &rt, AllegrexContext &ctx) {
+    const u32 initialize = ctx.gpr[4];
+    const u32 priority = ctx.gpr[5];
+    ctx.gpr[2] = 1u;
+    if (initialize == 1u) {
+        ctx.gpr[2] = 0xFFFFu;
+        if (priority != 0xFFFFu) return;
+        {
+            gt::GuestFrame frame(ctx, 0x10u);
+            call(rt, ctx, 0x08B1D5B0u, {0x08CE1F08u, 0x08C979FCu});
+            call(rt, ctx, 0x08B1DDECu, {0x08CE1EECu, 0x08D68A94u, 0x08C97A08u, 0x08CE1F08u});
+            call(rt, ctx, 0x08B3356Cu, {0x08CE1EE0u});
+            call(rt, ctx, 0x08B12180u, {0x08CE19E8u, 0x08C97A28u, 0x08C97A48u, 0x7FFFFFFFu});
+            call(rt, ctx, 0x08B14C80u, {0x08CE1938u, 0x08C97A4Cu, 0x08C97A6Cu, 0u});
+        }
+        gt::tail_call(ctx, 0x08B14FA8u, {0x08CE1888u, 0x08C97A74u, 0x08C97A7Cu, 0u});
+        return;
+    }
+    if (initialize != 0u) return;
+    ctx.gpr[2] = 0xFFFFu;
+    if (priority != 0xFFFFu) return;
+    {
+        gt::GuestFrame frame(ctx, 0x10u);
+        call(rt, ctx, 0x08B14D68u, {0x08CE1888u});
+        call(rt, ctx, 0x08B14C2Cu, {0x08CE1938u});
+        call(rt, ctx, 0x08B11D7Cu, {0x08CE19E8u});
+        call(rt, ctx, 0x08B335ACu, {0x08CE1EE0u});
+    }
+    gt::tail_call(ctx, 0x08B1DE1Cu, {0x08CE1EECu});
+}
+
+// Event handler: forwards to the child if there is one; otherwise swallows it in a small window around zero.
+void func_08982BE8(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 event = ctx.gpr[5];
+    u32 next = 0x08982BA4u;
+    u32 receiver = self;
+    {
+        gt::GuestFrame frame(ctx, 0x20u);
+        const u32 child = word(rt, self + 0x1F0u);
+        if (child != 0u) {
+            const u32 vtable = word(rt, child);
+            ctx.gpr[2] = vtable;
+            next = word(rt, vtable + 8u);
+            receiver = child;
+        } else {
+            const s32 state = static_cast<std::int8_t>(rt.memory().load8(self + 0x206u));
+            const float difference = float_at(rt, self + 0x218u) - float_at(rt, self + 0x230u);
+            ctx.gpr[2] = state < 4 ? 1u : 0u;
+            if (state >= 4 && std::bit_cast<float>(0xBDCCCCCDu) < difference && difference < std::bit_cast<float>(0x3DCCCCCDu)) {
+                const u32 flags = word(rt, event + 0x70u);
+                const u32 pad = word(rt, event + 0x14u);
+                bool held = false;
+                if ((flags & 1u) != 0u) held = (call(rt, ctx, 0x08977270u, {pad, 0u}) & 0x400u) != 0u;
+                if ((flags & 2u) != 0u && (call(rt, ctx, 0x08977270u, {pad, 1u}) & 0x400u) != 0u) {
+                    ctx.gpr[2] = 0x400u;
+                    return;
+                }
+                ctx.gpr[2] = 0u;
+                if (held) return;
+            }
+        }
+    }
+    gt::tail_call(ctx, next, {receiver, event});
+}
+
+// Elastic ease-out: (t, b, c, amplitude, period).
+void func_089D7A60(Runtime &rt, AllegrexContext &ctx) {
+    const float t = ctx.fpr[12];
+    float base = ctx.fpr[13];
+    const float change = ctx.fpr[14];
+    float amplitude = ctx.fpr[15];
+    float period = ctx.fpr[16];
+    gt::GuestFrame frame(ctx, 0x30u);
+    if (t == 0.0f) {
+        ctx.fpr[0] = base;
+        return;
+    }
+    if (t == 1.0f) {
+        ctx.fpr[0] = base + change;
+        return;
+    }
+    if (period == 0.0f) period = std::bit_cast<float>(0x3E99999Au);
+    float shift;
+    if (amplitude == 0.0f || amplitude < std::fabs(change)) {
+        shift = psp_mul(period, 0.25f);
+        amplitude = change;
+    } else {
+        const float ratio = change / amplitude;
+        const float turn = period / std::bit_cast<float>(0x40C90FDBu);
+        const float angle = call_guest(rt, ctx, 0x08B66E88u, {}, {ratio}).f0;
+        shift = psp_mul(turn, angle);
+    }
+    const float power = call_guest(rt, ctx, 0x08B67720u, {}, {2.0f, psp_mul(t, -10.0f)}).f0;
+    const float offset = t - shift;
+    const float scaled = psp_mul(amplitude, power);
+    const float phase = psp_mul(offset, std::bit_cast<float>(0x40C90FDBu)) / period;
+    const float wave = call_guest(rt, ctx, 0x08B66524u, {}, {phase}).f0;
+    base = base + (psp_mul(scaled, wave) + change);
+    ctx.fpr[0] = base;
+}
+
+// Elastic ease-in: (t, b, c, amplitude, period).
+void func_089D7920(Runtime &rt, AllegrexContext &ctx) {
+    const float t = ctx.fpr[12];
+    float base = ctx.fpr[13];
+    const float change = ctx.fpr[14];
+    float amplitude = ctx.fpr[15];
+    float period = ctx.fpr[16];
+    gt::GuestFrame frame(ctx, 0x30u);
+    if (t == 0.0f) {
+        ctx.fpr[0] = base;
+        return;
+    }
+    if (t == 1.0f) {
+        ctx.fpr[0] = base + change;
+        return;
+    }
+    if (period == 0.0f) period = std::bit_cast<float>(0x3E99999Au);
+    float shift;
+    if (amplitude == 0.0f || amplitude < std::fabs(change)) {
+        shift = psp_mul(period, 0.25f);
+        amplitude = change;
+    } else {
+        const float ratio = change / amplitude;
+        const float turn = period / std::bit_cast<float>(0x40C90FDBu);
+        const float angle = call_guest(rt, ctx, 0x08B66E88u, {}, {ratio}).f0;
+        shift = psp_mul(turn, angle);
+    }
+    const float previous = t - 1.0f;
+    const float exponent = psp_mul(previous, 10.0f);
+    const float offset = previous - shift;
+    const float power = call_guest(rt, ctx, 0x08B67720u, {}, {2.0f, exponent}).f0;
+    const float scaled = psp_mul(amplitude, power);
+    const float phase = psp_mul(offset, std::bit_cast<float>(0xC0C90FDBu)) / period;
+    const float wave = call_guest(rt, ctx, 0x08B66524u, {}, {phase}).f0;
+    base = base + psp_mul(scaled, wave);
+    ctx.fpr[0] = base;
+}
+
+// Takes element `index` of the pool if it is free: constructs it, appends it to the list and marks it used.
+void func_088B2A04(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const s32 index = static_cast<s32>(ctx.gpr[5]);
+    const u32 argument = ctx.gpr[6];
+    gt::GuestFrame frame(ctx, 0x20u);
+    const u32 pool = self + 0x2DCu;
+    if (index < 0 || index >= static_cast<s32>(word(rt, pool + 4u))) {
+        ctx.gpr[2] = 0u;
+        return;
+    }
+    const u32 bitmap = self + 0x2F0u;
+    const u32 bits = word(rt, self + 0x2F0u);
+    const u32 number = static_cast<u32>(index);
+    if ((word(rt, bits + ((number >> 5) << 2)) & (1u << (number & 31u))) != 0u) {
+        ctx.gpr[2] = 0u;
+        return;
+    }
+    call(rt, ctx, 0x088B4080u, {self + 0x310u, 0u});
+    const u32 element = word(rt, pool) + (number << 10);
+    call(rt, ctx, 0x088B4AE8u, {element, argument});
+    const u32 end = word(rt, self + 0x2ECu);
+    put(rt, end, element);
+    put(rt, self + 0x2ECu, end + 4u);
+    const u32 slot = word(rt, bitmap) + ((number >> 5) << 2);
+    put(rt, slot, word(rt, slot) | (1u << (number & 31u)));
+    ctx.gpr[2] = element;
+}
+
+// Destroys an object: releases its twelve-slot pointer array, deletes both child lists and frees it.
+void func_08C3F200(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[5];
+    {
+        gt::GuestFrame frame(ctx, 0x20u);
+        if (self == 0u) return;
+        const u32 begin = self + 0x18u;
+        u32 cursor = self + 0x298u;
+        if (begin != 0u) {
+            while (cursor != begin) {
+                cursor -= 0x14u;
+                const u32 block = word(rt, cursor + 4u);
+                if (block == 0u) continue;
+                if (atomic_add(rt, block + 4u, 0xFFFFFFFFu) != 1u) continue;
+                call(rt, ctx, word(rt, word(rt, block) + 8u), {block});
+                if (atomic_add(rt, block + 8u, 0xFFFFFFFFu) != 1u) continue;
+                call(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
+            }
+        }
+        u32 root = word(rt, self + 4u);
+        const u32 spare = word(rt, self + 8u);
+        put(rt, self + 0x14u, 0u);
+        put(rt, self + 0x10u, spare);
+        put(rt, self + 0xCu, root);
+        if (root != 0u) {
+            u32 node = word(rt, root + 0x80u);
+            if (node != 0u) {
+                do {
+                    const u32 next = word(rt, node + 0x80u);
+                    call(rt, ctx, 0x08B35254u, {node});
+                    node = next;
+                } while (node != 0u);
+                root = word(rt, self + 4u);
+            }
+            if (root != 0u) {
+                node = root;
+                do {
+                    const u32 next = word(rt, node + 0x84u);
+                    call(rt, ctx, 0x08B35254u, {node});
+                    node = next;
+                } while (node != 0u);
+            }
+        }
+    }
+    gt::tail_call(ctx, 0x08B64654u, {self});
+}
+
+// Picks the two strings for the current selection and writes them to the given text object; returns 1.
+void func_0887F89C(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 text = ctx.gpr[5];
+    const u32 language = ctx.gpr[6];
+    gt::GuestFrame frame(ctx, 0x20u);
+    const u32 holder = self + 0x74u;
+    const u32 item = call(rt, ctx, 0x08885268u, {word(rt, self + 0x74u) + 4u});
+    u32 suffix = 0u;
+    if (item != 0u && language != 0u) {
+        const s32 found = static_cast<s32>(call_indirect(rt, ctx, word(rt, word(rt, item) + 0x30u), {item, language}));
+        if (found >= 0) {
+            call(rt, ctx, 0x08885310u, {word(rt, self + 0x74u) + 4u});
+            call(rt, ctx, 0x08885280u, {word(rt, self + 0x74u) + 4u});
+            suffix = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x34u), {item, static_cast<u32>(found)});
+        }
+    }
+    const u32 names = call(rt, ctx, 0x0886F8D4u, {word(rt, holder) + 0x50u});
+    if (suffix == 0u && names != 0u && language != 0u) {
+        const s32 row = static_cast<s32>(call_indirect(rt, ctx, word(rt, word(rt, names) + 0x54u), {names, language}));
+        if (row >= 0) suffix = call_indirect(rt, ctx, word(rt, word(rt, names) + 0x94u), {names, static_cast<u32>(row)});
+    }
+    const u32 title = call(rt, ctx, 0x088703ACu, {word(rt, holder) + 0x3Cu});
+    call(rt, ctx, 0x08B4E9E0u, {text, title});
+    if (suffix != 0u) call(rt, ctx, 0x08B4E9D4u, {text, suffix});
+    ctx.gpr[2] = 1u;
+}
+
+} // namespace shape_batch_19
+} // namespace gt::game
+
+#define SHAPE19(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_19::name, gt::ReturnKind::kind)
+
+SHAPE19(0x089B9F80u, func_089B9F80, Word);
+SHAPE19(0x089CD060u, func_089CD060, Word);
+SHAPE19(0x08AC7D34u, func_08AC7D34, Word);
+SHAPE19(0x0884509Cu, func_0884509C, Void);
+SHAPE19(0x08BC23E8u, func_08BC23E8, Word);
+SHAPE19(0x088FBF58u, func_088FBF58, Word);
+SHAPE19(0x08B50DD4u, func_08B50DD4, Float);
+SHAPE19(0x08BC1048u, func_08BC1048, Word);
+SHAPE19(0x088A25A8u, func_088A25A8, Word);
+SHAPE19(0x089005B0u, func_089005B0, Word);
+SHAPE19(0x088B230Cu, func_088B230C, Word);
+SHAPE19(0x08AC6D38u, func_08AC6D38, Word);
+SHAPE19(0x0892A7F0u, func_0892A7F0, Word);
+SHAPE19(0x08A93A48u, func_08A93A48, Word);
+SHAPE19(0x08804E4Cu, func_08804E4C, Void);
+SHAPE19(0x08982BE8u, func_08982BE8, Word);
+SHAPE19(0x089D7A60u, func_089D7A60, Float);
+SHAPE19(0x089D7920u, func_089D7920, Float);
+SHAPE19(0x088B2A04u, func_088B2A04, Word);
+SHAPE19(0x08C3F200u, func_08C3F200, Word);
+SHAPE19(0x0887F89Cu, func_0887F89C, Word);
