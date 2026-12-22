commit a807aeb6beee17e95902b13f07bc74b482ae71d0
Author: Andrés Merlo Trujillo <a.merlo.truji10@gmail.com>
Date:   Tue Dec 22 13:53:22 2026 +0100

    feat(src/game): draft 25 functions (shape batch 18)
    
    Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>

diff --git a/src/game/unsorted/shape_batch_18.cpp b/src/game/unsorted/shape_batch_18.cpp
new file mode 100644
index 00000000..6398d15d
--- /dev/null
+++ b/src/game/unsorted/shape_batch_18.cpp
@@ -0,0 +1,926 @@
+// shape_batch_18: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
+// the siblings that differ only in constants are written by tools.family_clone from these bodies.
+#include "decomp_registry.hpp"
+#include "gt/game/hot_common.hpp"
+#include "guest_call.hpp"
+
+#include <bit>
+#include <cstdint>
+#include <initializer_list>
+
+namespace gt::game {
+namespace shape_batch_18 {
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
+} // namespace
+
+// Bounce ease-out: base + range * curve(t).
+void func_089D6804(Runtime &, AllegrexContext &ctx) {
+    const float t = ctx.fpr[12];
+    const float base = ctx.fpr[13];
+    const float range = ctx.fpr[14];
+    const auto f = [](u32 bits) { return std::bit_cast<float>(bits); };
+    float curve;
+    if (t < f(0x3EBA2E8Cu)) {
+        curve = psp_mul(t, psp_mul(t, f(0x40F20000u)));
+    } else {
+        const float second = t - f(0x3F0BA2E9u);
+        if (t < f(0x3F3A2E8Cu)) {
+            curve = psp_mul(second, psp_mul(second, f(0x40F20000u))) + f(0x3F400000u);
+        } else {
+            const float third = t - f(0x3F51745Du);
+            const float fourth = t - f(0x3F745D17u);
+            if (t < f(0x3F68BA2Fu)) {
+                curve = psp_mul(third, psp_mul(third, f(0x40F20000u))) + f(0x3F700000u);
+            } else {
+                ctx.fpr[0] = psp_mul(psp_mul(fourth, psp_mul(fourth, f(0x40F20000u))) + f(0x3F7C0000u), range) + base;
+                return;
+            }
+        }
+    }
+    ctx.fpr[0] = base + psp_mul(range, curve);
+}
+
+// Formats a string and hands it to the logger (a2 <= 0: a fixed message).
+void func_08A2EDE4(Runtime &rt, AllegrexContext &ctx) {
+    const s32 count = static_cast<s32>(ctx.gpr[6]);
+    const u32 source = ctx.gpr[7];
+    GuestFrame frame(ctx, 0x20u);
+    put(rt, frame.at(8u), 0x08D74FD0u + 0xCu);
+    u32 message = 0x08CAC728u;
+    if (count > 0) {
+        const u32 object = word(rt, source);
+        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAC378u});
+        const u32 table = word(rt, object);
+        const u32 method = word(rt, table + 0xCu);
+        ctx.gpr[2] = table;
+        ctx.gpr[3] = method;
+        call(rt, ctx, method, {frame.at(4u), object});
+        call(rt, ctx, 0x08B855E0u, {frame.at(8u), frame.at(4u)});
+        const u32 text = word(rt, frame.at(4u));
+        const u32 header = text - 0xCu;
+        if (header != 0x08D74FD0u) {
+            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+                call(rt, ctx, 0x08B8542Cu, {header, frame.at(2u)});
+        }
+        message = word(rt, frame.at(8u));
+    }
+    call(rt, ctx, 0x08B09804u, {word(rt, 0x08CF6648u), message});
+    const u32 text = word(rt, frame.at(8u));
+    const u32 header = text - 0xCu;
+    if (header != 0x08D74FD0u) {
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+    }
+}
+
+// Creates an object for the request and records two values in it.
+void func_08AE7BD8(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 request = ctx.gpr[5];
+    GuestFrame frame(ctx, 0x30u);
+    const u32 first = word(rt, request + 4u);
+    const u32 key = word(rt, request + 8u);
+    const u32 v20 = word(rt, request + 0x20u);
+    const u32 v0C = word(rt, request + 0xCu);
+    const u32 v14 = word(rt, request + 0x14u);
+    const u32 v18 = word(rt, request + 0x18u);
+    const u32 v1C = word(rt, request + 0x1Cu);
+    const u32 v10 = word(rt, request + 0x10u);
+    call(rt, ctx, 0x08AE753Cu, {self, first, 0u});
+    if (call(rt, ctx, 0x08ADC1CCu, {key}) == 0u) return;
+    const u32 object = call(rt, ctx, 0x08AE7618u, {self, first, key, v0C, v14, v18, v1C, v20});
+    if (object != 0u) {
+        rt.memory().store16(object + 0x40u, static_cast<std::uint16_t>(v10));
+        if (word(rt, 0x08D40A34u) != 0u) rt.memory().store8(object + 0x50u, 1u);
+    }
+    call(rt, ctx, 0x08ADC230u, {key, object});
+}
+
+// Destructor (this is 4 bytes into the object): destroys two arrays of four members.
+void func_08BADB04(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4] - 4u;
+    GuestFrame frame(ctx, 0x20u);
+    const u32 first = self + 0x88u;
+    put(rt, self, 0x08CC2590u);
+    put(rt, self + 4u, 0x08CC26B4u);
+    if (first != 0u) {
+        u32 element = self + 0xD8u;
+        if (first != element) {
+            u32 slot = self + 0xC4u;
+            for (u32 left = 4u; left != 0u; --left) {
+                const u32 table = word(rt, slot);
+                element -= 0x14u;
+                const u32 method = word(rt, table);
+                ctx.gpr[2] = table;
+                ctx.gpr[3] = method;
+                call(rt, ctx, method, {element});
+                slot -= 0x14u;
+            }
+        }
+    }
+    const u32 second = self + 0x18u;
+    if (second != 0u && second != first) {
+        u32 element = first;
+        u32 slot = self + 0x6Cu;
+        for (u32 left = 4u; left != 0u; --left) {
+            const u32 table = word(rt, slot);
+            element -= 0x1Cu;
+            const u32 method = word(rt, table);
+            ctx.gpr[2] = table;
+            ctx.gpr[3] = method;
+            call(rt, ctx, method, {element});
+            slot -= 0x1Cu;
+        }
+    }
+    put(rt, self, 0x08CBF428u);
+    put(rt, self + 4u, 0x08CC16A0u);
+    ctx.gpr[2] = 0x08CBF428u;
+    ctx.gpr[3] = 0x08CC16A0u;
+}
+
+// Static constructor / destructor of one global object (a0: construct, a1: priority).
+void func_088C97DC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 construct = ctx.gpr[4];
+    const u32 priority = ctx.gpr[5];
+    if (construct == 1u) {
+        ctx.gpr[2] = 0xFFFFu;
+        if (priority != 0xFFFFu) return;
+        GuestFrame frame(ctx, 0x10u);
+        const u32 state = 0x08CE3BD0u;
+        put(rt, state + 0x24u, 0xFFFFFFFFu);
+        put(rt, state + 4u, 0xFFFFFFFFu);
+        put(rt, state + 0x1Cu, 0xFFFFFFFFu);
+        put(rt, state + 0x20u, 0xFFFFFFFFu);
+        put(rt, state + 0x30u, 0xFFFFFFFFu);
+        put(rt, state + 0x34u, 0xFFFFFFFFu);
+        rt.memory().store8(state + 8u, 0u);
+        put(rt, state + 0xCu, 0u);
+        put(rt, state + 0x10u, 0u);
+        put(rt, state + 0x14u, 0u);
+        put(rt, state + 0x18u, 0u);
+        put(rt, state + 0x28u, 0u);
+        put(rt, state, 0xFFFFFFFFu);
+        call(rt, ctx, 0x08B28DCCu, {0x08CE3C08u, state, 0xFFFFFFFFu});
+        // The original then spins in an empty delay loop, which leaves these values.
+        ctx.gpr[2] = 0xFFFFFFFFu;
+        ctx.gpr[3] = 0xFFFFFFFFu;
+        return;
+    }
+    if (construct != 0u) {
+        ctx.gpr[2] = 0xFFFFu;
+        return;
+    }
+    ctx.gpr[2] = 0xFFFFu;
+    if (priority != 0xFFFFu) return;
+    gt::tail_call(ctx, 0x08B28DC4u, {0x08CE3C08u});
+}
+
+// Deleting destructor (this is 4 bytes into the object): destroys two arrays of four members.
+void func_08BAD9AC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4] - 4u;
+    {
+        GuestFrame frame(ctx, 0x20u);
+        const u32 first = self + 0x88u;
+        put(rt, self, 0x08CC2590u);
+        put(rt, self + 4u, 0x08CC26B4u);
+        if (first != 0u) {
+            u32 element = self + 0xD8u;
+            if (first != element) {
+                u32 slot = self + 0xC4u;
+                for (u32 left = 4u; left != 0u; --left) {
+                    const u32 table = word(rt, slot);
+                    element -= 0x14u;
+                    const u32 method = word(rt, table);
+                    ctx.gpr[2] = table;
+                    ctx.gpr[3] = method;
+                    call(rt, ctx, method, {element});
+                    slot -= 0x14u;
+                }
+            }
+        }
+        const u32 second = self + 0x18u;
+        if (second != 0u && second != first) {
+            u32 element = first;
+            u32 slot = self + 0x6Cu;
+            for (u32 left = 4u; left != 0u; --left) {
+                const u32 table = word(rt, slot);
+                element -= 0x1Cu;
+                const u32 method = word(rt, table);
+                ctx.gpr[2] = table;
+                ctx.gpr[3] = method;
+                call(rt, ctx, method, {element});
+                slot -= 0x1Cu;
+            }
+        }
+        put(rt, self + 4u, 0x08CC16A0u);
+        put(rt, self, 0x08CBF428u);
+    }
+    ctx.gpr[2] = 0x08CBF428u;
+    gt::tail_call(ctx, 0x08B64654u, {self});
+}
+
+// With two or more arguments: reads a name and a value from them and applies it.
+void func_089C0DA8(Runtime &rt, AllegrexContext &ctx) {
+    const u32 a1 = ctx.gpr[5];
+    const s32 count = static_cast<s32>(ctx.gpr[6]);
+    const u32 values = ctx.gpr[7];
+    if (count < 2) return;
+    GuestFrame frame(ctx, 0x30u);
+    call(rt, ctx, 0x089BEE4Cu, {frame.at(4u), a1});
+    const u32 source = word(rt, values + 4u);
+    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5E6Cu});
+    u32 table = word(rt, source);
+    ctx.gpr[3] = table;
+    call_indirect(rt, ctx, word(rt, table + 0xCu), {frame.at(8u), source});
+    const u32 target = word(rt, frame.at(4u));
+    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5EB4u});
+    const u32 number = word(rt, values);
+    if (number == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5E6Cu});
+    table = word(rt, number);
+    ctx.gpr[3] = table;
+    const u32 result = call_indirect(rt, ctx, word(rt, table + 0x3Cu), {number});
+    call(rt, ctx, 0x089BE874u, {target, result, word(rt, frame.at(8u))});
+    const u32 text = word(rt, frame.at(8u));
+    const u32 header = text - 0xCu;
+    if (header != 0x08D74FD0u) {
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+    }
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+}
+
+// Opens a widget: runs its virtual hook with a name, swaps its resource and registers two handlers.
+void func_089C37B0(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    GuestFrame frame(ctx, 0x20u);
+    const u32 table = word(rt, self);
+    const u32 hook = word(rt, table + 0x108u);
+    ctx.gpr[2] = table;
+    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA62A0u, frame.at(1u)});
+    call(rt, ctx, hook, {self, frame.at(4u)});
+    const u32 text = word(rt, frame.at(4u));
+    const u32 header = text - 0xCu;
+    if (header != 0x08D74FD0u) {
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+    }
+    const u32 resource = call(rt, ctx, 0x08965418u);
+    if (resource != 0u) call(rt, ctx, 0x08A5BA08u, {resource});
+    const u32 previous = word(rt, self + 0x38u);
+    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
+    put(rt, self + 0x38u, resource);
+    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA62B0u, 0x089C3AF4u, 0u});
+    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA62B4u, 0x089C3A14u, 0u});
+}
+
+// Looks up an entry and, when it is the tagged kind, loads it into the object.
+void func_089EE1E0(Runtime &rt, AllegrexContext &ctx) {
+    const u32 a1 = ctx.gpr[5];
+    const s32 index = static_cast<s32>(ctx.gpr[6]);
+    const u32 key = ctx.gpr[7];
+    GuestFrame frame(ctx, 0x20u);
+    call(rt, ctx, 0x089EE140u, {frame.at(4u), a1, static_cast<u32>(index), key});
+    u32 object;
+    if (index > 0) {
+        call(rt, ctx, 0x08A449B8u, {frame.at(0u), key});
+        u32 entry = word(rt, frame.at(0u));
+        if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EACu});
+        entry = word(rt, entry + 0x14u);
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
+        if (entry != 0u) {
+            if (word(rt, entry) != 0x544E504Du) {
+                call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+                return;
+            }
+            const u32 loader = word(rt, frame.at(4u));
+            if (loader == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
+            call(rt, ctx, 0x089EDA30u, {loader, entry + 8u});
+        }
+    }
+    object = word(rt, frame.at(4u));
+    u32 checked = object;
+    if (object == 0u) {
+        call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
+        checked = word(rt, frame.at(4u));
+    }
+    if (checked == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
+    call(rt, ctx, 0x089EDEDCu, {object, word(rt, checked + 0x264u)});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+}
+
+// Builds a string from the arguments and assigns it to the output (a1 <= 0: nothing).
+void func_08A242F8(Runtime &rt, AllegrexContext &ctx) {
+    const u32 output = ctx.gpr[4];
+    const s32 count = static_cast<s32>(ctx.gpr[5]);
+    const u32 values = ctx.gpr[6];
+    if (count <= 0) return;
+    GuestFrame frame(ctx, 0x30u);
+    call(rt, ctx, 0x08A6C410u, {frame.at(0xCu), values});
+    const u32 formatter = call(rt, ctx, 0x08ABB9E8u, {0u});
+    const u32 source = word(rt, frame.at(0xCu));
+    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAACD8u});
+    const u32 table = word(rt, source);
+    ctx.gpr[3] = table;
+    call_indirect(rt, ctx, word(rt, table + 0xCu), {frame.at(8u), source});
+    const u32 result = call(rt, ctx, 0x08ABBB20u, {formatter, word(rt, frame.at(8u))});
+    const u32 text = word(rt, frame.at(8u));
+    const u32 header = text - 0xCu;
+    if (header != 0x08D74FD0u) {
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+    }
+    call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), result});
+    if (output != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(4u))});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+}
+
+// Takes four elements of a 3x3 float matrix (the cofactor of one cell) and returns their determinant.
+void func_08B507FC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 matrix = ctx.gpr[4];
+    const u32 row = ctx.gpr[5];
+    const u32 column = ctx.gpr[6];
+    const s32 nextColumn = static_cast<s32>(column + 1u) % 3;
+    const s32 lastColumn = static_cast<s32>(column + 2u) % 3;
+    const s32 nextRow = static_cast<s32>(row + 1u) % 3;
+    const s32 lastRow = static_cast<s32>(row + 2u) % 3;
+    const auto element = [matrix](s32 r, s32 c) { return matrix + static_cast<u32>(r * 3 + c) * 4u; };
+    GuestFrame frame(ctx, 0x20u);
+    const u32 a = word(rt, element(nextColumn, nextRow));
+    const u32 b = word(rt, element(lastColumn, nextRow));
+    const u32 c = word(rt, element(nextColumn, lastRow));
+    const u32 d = word(rt, element(lastColumn, lastRow));
+    put(rt, frame.at(8u), b);
+    put(rt, frame.at(0u), a);
+    put(rt, frame.at(4u), c);
+    put(rt, frame.at(0xCu), d);
+    ctx.gpr[2] = element(lastColumn, nextRow);
+    ctx.gpr[3] = element(nextColumn, lastRow);
+    const GuestResult result = call_guest(rt, ctx, 0x08B507E8u,
+        {frame.at(0u), element(lastColumn, lastRow), element(nextColumn, nextRow), static_cast<u32>(static_cast<s32>(row + 1u) / 3 * 3)}, {});
+    ctx.gpr[2] = result.v0;
+    ctx.gpr[3] = result.v1;
+    ctx.fpr[0] = result.f0;
+}
+
+// Destructor (this is 8 bytes into the object): releases three entries and a buffer.
+void func_08BAA274(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4] - 8u;
+    GuestFrame frame(ctx, 0x30u);
+    const u32 first = self + 0x1Cu;
+    put(rt, self, 0x08CC19B0u);
+    put(rt, self + 8u, 0x08CC19ECu);
+    if (first != 0u && first != self + 0x40u) {
+        u32 entry = self + 0x34u;
+        for (u32 left = 3u; left != 0u; --left) {
+            call(rt, ctx, 0x08BA8D90u, {word(rt, entry), word(rt, entry + 4u), frame.at(1u)});
+            const u32 block = word(rt, entry);
+            if (block != 0u) call(rt, ctx, 0x08B35254u, {block});
+            entry -= 0xCu;
+        }
+    }
+    put(rt, self, 0x08CC1950u);
+    const u32 buffer = word(rt, self + 0xCu);
+    const u32 size = word(rt, self + 0x10u);
+    put(rt, self + 8u, 0x08CC198Cu);
+    ctx.gpr[2] = 0x08CC198Cu;
+    call(rt, ctx, 0x08B8E594u, {buffer, size, frame.at(0u)});
+    const u32 block = word(rt, self + 0xCu);
+    if (block != 0u) call(rt, ctx, 0x08B35254u, {block});
+    put(rt, self, 0x08CBF518u);
+    put(rt, self + 8u, 0x08CBF578u);
+    ctx.gpr[2] = 0x08CBF518u;
+    ctx.gpr[3] = 0x08CBF578u;
+}
+
+// Builds the state flag word from the object's mode and option bytes.
+void func_089219E8(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 mode = word(rt, self + 0x1FCu);
+    u32 flags = word(rt, self + 0x21Cu);
+    const auto byte = [&rt, self](u32 offset) { return static_cast<u32>(rt.memory().load8(self + offset)); };
+    u32 paused;
+    if (mode == 0u) {
+        flags &= ~1u;
+        paused = byte(0x24Cu);
+        if (paused != 0u) flags |= 4u;
+        else if (byte(0x24Du) != 0u) flags |= 4u;
+        else if (byte(0x24Fu) != 0u) flags |= 4u;
+        else flags |= 0x14u;
+    } else if (mode == 5u) {
+        paused = byte(0x24Cu);
+        flags &= ~1u;
+    } else if (mode == 26u) {
+        paused = byte(0x24Cu);
+        if (paused != 0u) {
+            flags &= ~1u;
+        } else if (byte(0x24Du) != 0u) {
+            flags = (flags | 0x20u) & ~1u;
+        } else if (byte(0x24Fu) != 0u) {
+            flags |= 0x20u;
+        } else {
+            flags |= 0x30u;
+        }
+    } else {
+        if (mode == 28u || mode == 29u || mode == 31u || mode == 32u) flags |= 0x60u;
+        paused = byte(0x24Cu);
+        if (mode - 0x1Eu < 3u) flags |= 0x800u;
+    }
+    const u32 kind = word(rt, self + 0x284u);
+    if (paused != 0u) flags |= 0x400u;
+    if ((kind == 3u || kind == 5u) && byte(0x24Eu) != 0u) flags &= ~1u;
+    ctx.gpr[2] = flags;
+}
+
+// Advances a ping-pong animation value between 0 and 1, pausing or looping at the ends.
+void func_089EDACC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const float speed = float_at(rt, self + 0x25Cu);
+    if (speed == 0.0f) return;
+    const float position = speed + float_at(rt, self + 0x258u);
+    const float limit = static_cast<float>(static_cast<s32>(word(rt, self + 0x264u)));
+    const auto byte = [&rt, self](u32 offset) { return static_cast<u32>(rt.memory().load8(self + offset)); };
+    if (limit < position) {
+        put_float(rt, self + 0x258u, position);
+        const u32 reverses = byte(0x261u);
+        if (reverses != 0u) {
+            ctx.gpr[2] = reverses;
+            put_float(rt, self + 0x258u, limit);
+            put_float(rt, self + 0x25Cu, -speed);
+            return;
+        }
+        const u32 loops = byte(0x260u);
+        ctx.gpr[2] = loops;
+        if (loops == 0u) {
+            put_float(rt, self + 0x25Cu, 0.0f);
+            put_float(rt, self + 0x258u, limit);
+            return;
+        }
+        const u32 waited = word(rt, self + 0xE68u) + 1u;
+        const u32 over = static_cast<s32>(word(rt, self + 0xE6Cu)) < static_cast<s32>(waited) ? 1u : 0u;
+        put(rt, self + 0xE68u, waited);
+        ctx.gpr[2] = waited;
+        ctx.gpr[3] = over;
+        if (over == 0u) {
+            put_float(rt, self + 0x258u, position - speed);
+        } else {
+            put_float(rt, self + 0x258u, 1.0f);
+            put(rt, self + 0xE68u, 0u);
+        }
+        return;
+    }
+    put_float(rt, self + 0x258u, position);
+    if (!(position < 1.0f)) return;
+    const u32 reverses = byte(0x261u);
+    if (reverses != 0u) {
+        ctx.gpr[2] = reverses;
+        put_float(rt, self + 0x258u, 1.0f);
+        put_float(rt, self + 0x25Cu, -speed);
+        return;
+    }
+    const u32 loops = byte(0x260u);
+    ctx.gpr[2] = loops;
+    if (loops == 0u) {
+        put_float(rt, self + 0x25Cu, 0.0f);
+        put_float(rt, self + 0x258u, 1.0f);
+        return;
+    }
+    const u32 waited = word(rt, self + 0xE68u) + 1u;
+    const u32 over = static_cast<s32>(word(rt, self + 0xE6Cu)) < static_cast<s32>(waited) ? 1u : 0u;
+    put(rt, self + 0xE68u, waited);
+    ctx.gpr[2] = waited;
+    ctx.gpr[3] = over;
+    if (over == 0u) {
+        put_float(rt, self + 0x258u, position - speed);
+    } else {
+        put_float(rt, self + 0x258u, limit);
+        put(rt, self + 0xE68u, 0u);
+    }
+}
+
+// Formats into a 0x100-byte buffer and assigns the converted string to the output.
+void func_08A3A0F0(Runtime &rt, AllegrexContext &ctx) {
+    const u32 output = ctx.gpr[4];
+    const u32 a1 = ctx.gpr[5];
+    const u32 a2 = ctx.gpr[6];
+    const u32 a3 = ctx.gpr[7];
+    GuestFrame frame(ctx, 0x140u);
+    call(rt, ctx, 0x08A39AF0u, {frame.at(0xCu), a1, a2, a3});
+    const u32 source = word(rt, frame.at(0xCu));
+    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD480u});
+    const u32 length = call(rt, ctx, 0x08A39BE0u, {source, frame.at(0x10u), 0x100u});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+    rt.memory().store8(frame.at(0u) + length + 0x10u, 0u);
+    ctx.gpr[2] = frame.at(0u) + length;
+    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), frame.at(0x10u), frame.at(1u)});
+    call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
+    if (output != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
+    const u32 text = word(rt, frame.at(4u));
+    const u32 header = text - 0xCu;
+    ctx.gpr[2] = 0x08D74FD0u;
+    if (header != 0x08D74FD0u) {
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+    }
+}
+
+// Reads `size` bytes through the object's 0x1000-byte buffer; returns the number copied.
+void func_08A88E4C(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 destination = ctx.gpr[5];
+    const u32 size = ctx.gpr[6];
+    GuestFrame frame(ctx, 0x30u);
+    u32 total = 0u;
+    if (size != 0u) {
+        u32 position = word(rt, self + 0x140u);
+        do {
+            u32 filled = word(rt, self + 0x13Cu);
+            const u32 wanted = size - total;
+            u32 chunk;
+            for (;;) {
+                if (!(position < filled)) {
+                    const u32 buffer = word(rt, self + 0x138u);
+                    put(rt, frame.at(4u), 0x1000u);
+                    put(rt, frame.at(0u), buffer);
+                    ctx.gpr[2] = buffer;
+                    filled = call(rt, ctx, 0x08B0C650u, {self + 0x20u, frame.at(0u)});
+                    put(rt, self + 0x13Cu, filled);
+                    position = 0u;
+                    put(rt, self + 0x140u, 0u);
+                }
+                chunk = filled < position + wanted ? filled - position : wanted;
+                if (chunk != 0u) break;
+                if (filled < 0x1000u) {
+                    put(rt, self + 0x14u, 1u);
+                    ctx.gpr[2] = total;
+                    return;
+                }
+            }
+            call(rt, ctx, 0x08B79A88u, {destination + total, word(rt, self + 0x138u) + position, chunk});
+            position = word(rt, self + 0x140u);
+            total += chunk;
+            position += chunk;
+            put(rt, self + 0x140u, position);
+        } while (total < size);
+    }
+    ctx.gpr[2] = total;
+}
+
+// Runs a task's step callback while it asks to continue (at most 0x4000 steps).
+void func_08AE55D0(Runtime &rt, AllegrexContext &ctx) {
+    const u32 owner = ctx.gpr[4];
+    const u32 task = ctx.gpr[5];
+    const u32 ticks = ctx.gpr[6];
+    GuestFrame frame(ctx, 0x20u);
+    s32 steps = 0;
+    for (;;) {
+        if (rt.memory().load8(task + 0x55u) != 0u) break;
+        if (static_cast<s32>(word(rt, task + 0x4Cu)) > 0) break;
+        if (static_cast<s32>(call_indirect(rt, ctx, word(rt, task + 0x38u), {task})) <= 0) break;
+        if (!(steps < 0x4000)) break;
+        ++steps;
+        if (call(rt, ctx, 0x08AE4BB0u, {owner, task, 1u}) == 0u) return;
+    }
+    if (steps < 0x4000) {
+        if (static_cast<s32>(call_indirect(rt, ctx, word(rt, task + 0x38u), {task})) > 0) {
+            const u32 remaining = word(rt, task + 0x4Cu) - ticks;
+            put(rt, task + 0x4Cu, remaining);
+            ctx.gpr[2] = remaining;
+            return;
+        }
+    } else if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
+        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x818u, 0x08C916D8u});
+    }
+    rt.memory().store8(task + 0x55u, 1u);
+    ctx.gpr[2] = 1u;
+}
+
+// Releases the queued references while the queue is marked active.
+void func_08B1A17C(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    GuestFrame frame(ctx, 0x20u);
+    const u32 queue = self + 0x2Cu;
+    ctx.gpr[2] = rt.memory().load8(self + 0x60u);
+    while (ctx.gpr[2] != 0u) {
+        if (call(rt, ctx, 0x08B1F3A8u, {self + 0x3Cu}) != 0u) {
+            call(rt, ctx, 0x08B28C44u, {self});
+            ctx.gpr[2] = rt.memory().load8(self + 0x60u);
+            if (ctx.gpr[2] == 0u) return;
+        }
+        const u32 node = call(rt, ctx, 0x08B1F2B8u, {queue});
+        if (node != 0u) {
+            call(rt, ctx, 0x08B19FF4u, {node});
+            const u32 shared = word(rt, node + 0x14u);
+            if (shared != 0u) {
+                const u32 uses = word(rt, shared + 4u);
+                put(rt, shared + 4u, uses - 1u);
+                if (uses == 1u) {
+                    const u32 table = word(rt, shared);
+                    ctx.gpr[3] = table;
+                    call_indirect(rt, ctx, word(rt, table + 8u), {shared});
+                    const u32 weak = word(rt, shared + 8u);
+                    put(rt, shared + 8u, weak - 1u);
+                    if (weak == 1u) {
+                        const u32 weakTable = word(rt, shared);
+                        ctx.gpr[3] = weakTable;
+                        call_indirect(rt, ctx, word(rt, weakTable + 0xCu), {shared});
+                    }
+                }
+            }
+            call(rt, ctx, 0x08B34DA0u, {node + 8u});
+            call(rt, ctx, 0x08B64654u, {node});
+        }
+        ctx.gpr[2] = rt.memory().load8(self + 0x60u);
+    }
+}
+
+// With exactly one argument: formats a property of the named object into the output string.
+void func_08AB43B4(Runtime &rt, AllegrexContext &ctx) {
+    const u32 output = ctx.gpr[4];
+    const u32 a1 = ctx.gpr[5];
+    const u32 count = ctx.gpr[6];
+    const u32 values = ctx.gpr[7];
+    ctx.gpr[2] = 1u;
+    if (count != 1u) return;
+    GuestFrame frame(ctx, 0x30u);
+    call(rt, ctx, 0x08AB3FC0u, {frame.at(0xCu), a1, count, values});
+    const u32 target = word(rt, frame.at(0xCu));
+    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB3D40u});
+    const u32 source = word(rt, values);
+    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB3D0Cu});
+    const u32 table = word(rt, source);
+    const u32 method = word(rt, table + 0xCu);
+    ctx.gpr[2] = table;
+    ctx.gpr[3] = method;
+    call(rt, ctx, method, {frame.at(4u), source});
+    const u32 result = call(rt, ctx, 0x08AB3E04u, {target, frame.at(4u)});
+    call(rt, ctx, 0x08A97A6Cu, {frame.at(8u), result});
+    if (output != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
+    const u32 text = word(rt, frame.at(4u));
+    const u32 header = text - 0xCu;
+    if (header != 0x08D74FD0u) {
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+    }
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+}
+
+// Deleting destructor (this is 8 bytes into the object): releases three entries and a buffer.
+void func_08BA8E60(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4] - 8u;
+    GuestFrame frame(ctx, 0x30u);
+    const u32 first = self + 0x1Cu;
+    put(rt, self, 0x08CC19B0u);
+    put(rt, self + 8u, 0x08CC19ECu);
+    if (first != 0u && first != self + 0x40u) {
+        u32 entry = self + 0x34u;
+        for (u32 left = 3u; left != 0u; --left) {
+            call(rt, ctx, 0x08BA8D90u, {word(rt, entry), word(rt, entry + 4u), frame.at(1u)});
+            const u32 block = word(rt, entry);
+            if (block != 0u) call(rt, ctx, 0x08B35254u, {block});
+            entry -= 0xCu;
+        }
+    }
+    put(rt, self, 0x08CC1950u);
+    const u32 buffer = word(rt, self + 0xCu);
+    const u32 size = word(rt, self + 0x10u);
+    put(rt, self + 8u, 0x08CC198Cu);
+    ctx.gpr[2] = 0x08CC198Cu;
+    call(rt, ctx, 0x08B8E594u, {buffer, size, frame.at(0u)});
+    const u32 block = word(rt, self + 0xCu);
+    if (block != 0u) call(rt, ctx, 0x08B35254u, {block});
+    put(rt, self + 8u, 0x08CBF578u);
+    put(rt, self, 0x08CBF518u);
+    ctx.gpr[2] = 0x08CBF518u;
+    call(rt, ctx, 0x08B64654u, {self});
+}
+
+// Converts the first argument to a string (with two or more, asks the second for a value first).
+void func_08A21C48(Runtime &rt, AllegrexContext &ctx) {
+    const u32 a1 = ctx.gpr[5];
+    const s32 count = static_cast<s32>(ctx.gpr[6]);
+    const u32 values = ctx.gpr[7];
+    if (count <= 0) return;
+    GuestFrame frame(ctx, 0x30u);
+    call(rt, ctx, 0x08A21818u, {frame.at(4u), a1, static_cast<u32>(count), values});
+    const u32 source = word(rt, values);
+    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA8B4u});
+    const u32 table = word(rt, source);
+    const u32 method = word(rt, table + 0xCu);
+    ctx.gpr[2] = table;
+    ctx.gpr[3] = method;
+    call(rt, ctx, method, {frame.at(8u), source});
+    if (count >= 2) {
+        const u32 other = word(rt, values + 4u);
+        if (other == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA8B4u});
+        const u32 otherTable = word(rt, other);
+        ctx.gpr[3] = otherTable;
+        call_indirect(rt, ctx, word(rt, otherTable + 0x54u), {other});
+        if (word(rt, frame.at(4u)) == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA91Cu});
+    } else if (word(rt, frame.at(4u)) == 0u) {
+        call(rt, ctx, 0x08A5BB7Cu, {0x08CAA91Cu});
+        if (word(rt, frame.at(4u)) == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA91Cu});
+    }
+    const u32 text = word(rt, frame.at(8u));
+    const u32 header = text - 0xCu;
+    if (header != 0x08D74FD0u) {
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+    }
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+}
+
+// Releases an object's two children and three strings, then frees it.
+void func_08B96F90(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[5];
+    if (self == 0u) return;
+    GuestFrame frame(ctx, 0x20u);
+    u32 child = word(rt, self);
+    if (child != 0u) {
+        const u32 table = word(rt, child);
+        ctx.gpr[3] = table;
+        call_indirect(rt, ctx, word(rt, table + 0x2Cu), {child});
+        put(rt, self, 0u);
+    }
+    child = word(rt, self + 4u);
+    if (child != 0u) {
+        const u32 table = word(rt, child);
+        ctx.gpr[3] = table;
+        call_indirect(rt, ctx, word(rt, table + 0x2Cu), {child});
+        put(rt, self + 4u, 0u);
+    }
+    u32 text = word(rt, self + 0x10Cu);
+    if (text - 0xCu != 0x08D75298u) {
+        const u32 header = text - 0xCu;
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B93554u, {header, frame.at(2u)});
+    }
+    text = word(rt, self + 0x108u);
+    if (text - 0xCu != 0x08D75298u) {
+        const u32 header = text - 0xCu;
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B93554u, {header, frame.at(1u)});
+    }
+    text = word(rt, self + 0x104u);
+    if (text - 0xCu != 0x08D75298u) {
+        const u32 header = text - 0xCu;
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B93554u, {header, frame.at(0u)});
+    }
+    call(rt, ctx, 0x0890AFC0u, {self + 8u});
+    call(rt, ctx, 0x08B64654u, {self});
+}
+
+// Deleting destructor: destroys two arrays of four members and a base member.
+void func_08BAD6DC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    {
+        GuestFrame frame(ctx, 0x20u);
+        const u32 base = self + 0x3698u;
+        const u32 first = self + 0x3720u;
+        put(rt, self, 0x08CC2460u);
+        put(rt, self + 0x3698u, 0x08CC2590u);
+        put(rt, base + 4u, 0x08CC26B4u);
+        if (first != 0u) {
+            u32 element = self + 0x3770u;
+            if (first != element) {
+                u32 slot = self + 0x375Cu;
+                for (u32 left = 4u; left != 0u; --left) {
+                    const u32 table = word(rt, slot);
+                    element -= 0x14u;
+                    const u32 method = word(rt, table);
+                    ctx.gpr[2] = table;
+                    ctx.gpr[3] = method;
+                    call(rt, ctx, method, {element});
+                    slot -= 0x14u;
+                }
+            }
+        }
+        const u32 second = base + 0x18u;
+        if (second != 0u && second != base + 0x88u) {
+            u32 element = base + 0x88u;
+            u32 slot = base + 0x6Cu;
+            for (u32 left = 4u; left != 0u; --left) {
+                const u32 table = word(rt, slot);
+                element -= 0x1Cu;
+                const u32 method = word(rt, table);
+                ctx.gpr[2] = table;
+                ctx.gpr[3] = method;
+                call(rt, ctx, method, {element});
+                slot -= 0x1Cu;
+            }
+        }
+        put(rt, base, 0x08CBF428u);
+        put(rt, base + 4u, 0x08CC16A0u);
+        ctx.gpr[2] = 0x08CC16A0u;
+        call(rt, ctx, 0x0889E9F4u, {self + 4u});
+        put(rt, self, 0x08CC24F0u);
+    }
+    ctx.gpr[2] = 0x08CC24F0u;
+    gt::tail_call(ctx, 0x08B64654u, {self});
+}
+
+// With exactly one argument reads a property of it, then stores the string result in the output.
+void func_08A7F140(Runtime &rt, AllegrexContext &ctx) {
+    const u32 output = ctx.gpr[4];
+    const u32 a1 = ctx.gpr[5];
+    const u32 count = ctx.gpr[6];
+    const u32 values = ctx.gpr[7];
+    GuestFrame frame(ctx, 0x30u);
+    u32 value = 0u;
+    ctx.gpr[2] = 1u;
+    if (count == 1u) {
+        call(rt, ctx, 0x08A7C3A4u, {frame.at(0xCu), a1, count, values});
+        const u32 target = word(rt, frame.at(0xCu));
+        if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1360u});
+        const u32 source = word(rt, values);
+        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1350u});
+        const u32 table = word(rt, source);
+        ctx.gpr[3] = table;
+        call_indirect(rt, ctx, word(rt, table + 0xCu), {frame.at(8u), source});
+        value = call(rt, ctx, 0x08A7C194u, {target, frame.at(8u)});
+        const u32 text = word(rt, frame.at(8u));
+        const u32 header = text - 0xCu;
+        if (header != 0x08D74FD0u) {
+            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+                call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+        }
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+    }
+    ctx.gpr[3] = value;
+    call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), value});
+    if (output != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(4u))});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+}
+
+// Opens a widget: runs its virtual hook with a name, swaps its resource and registers three handlers.
+void func_08A40524(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    GuestFrame frame(ctx, 0x20u);
+    const u32 table = word(rt, self);
+    const u32 hook = word(rt, table + 0x108u);
+    ctx.gpr[2] = table;
+    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CADA84u, frame.at(1u)});
+    call(rt, ctx, hook, {self, frame.at(4u)});
+    const u32 text = word(rt, frame.at(4u));
+    const u32 header = text - 0xCu;
+    if (header != 0x08D74FD0u) {
+        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
+            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
+    }
+    const u32 resource = call(rt, ctx, 0x08A76A94u);
+    if (resource != 0u) call(rt, ctx, 0x08A5BA08u, {resource});
+    const u32 previous = word(rt, self + 0x38u);
+    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
+    put(rt, self + 0x38u, resource);
+    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAA8u, 0x08A3FAD8u, 0u});
+    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAB0u, 0x08A3FB80u, 0u});
+    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAF0u, 0x08A406E4u, 0u});
+}
+
+} // namespace shape_batch_18
+} // namespace gt::game
+
+#define SHAPE18(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_18::name, gt::ReturnKind::kind)
+
+SHAPE18(0x089D6804u, func_089D6804, Float);
+SHAPE18(0x08A2EDE4u, func_08A2EDE4, Word);
+SHAPE18(0x08AE7BD8u, func_08AE7BD8, Word);
+SHAPE18(0x08BADB04u, func_08BADB04, Word);
+SHAPE18(0x088C97DCu, func_088C97DC, Word);
+SHAPE18(0x08BAD9ACu, func_08BAD9AC, Word);
+SHAPE18(0x089C0DA8u, func_089C0DA8, Word);
+SHAPE18(0x089C37B0u, func_089C37B0, Word);
+SHAPE18(0x089EE1E0u, func_089EE1E0, Word);
+SHAPE18(0x08A242F8u, func_08A242F8, Word);
+SHAPE18(0x08B507FCu, func_08B507FC, Float);
+SHAPE18(0x08BAA274u, func_08BAA274, Word);
+SHAPE18(0x089219E8u, func_089219E8, Word);
+SHAPE18(0x089EDACCu, func_089EDACC, Void);
+SHAPE18(0x08A3A0F0u, func_08A3A0F0, Word);
+SHAPE18(0x08A88E4Cu, func_08A88E4C, Word);
+SHAPE18(0x08AE55D0u, func_08AE55D0, Word);
+SHAPE18(0x08B1A17Cu, func_08B1A17C, Word);
+SHAPE18(0x08AB43B4u, func_08AB43B4, Word);
+SHAPE18(0x08BA8E60u, func_08BA8E60, Word);
+SHAPE18(0x08A21C48u, func_08A21C48, Word);
+SHAPE18(0x08B96F90u, func_08B96F90, Word);
+SHAPE18(0x08BAD6DCu, func_08BAD6DC, Word);
+SHAPE18(0x08A7F140u, func_08A7F140, Word);
+SHAPE18(0x08A40524u, func_08A40524, Word);
