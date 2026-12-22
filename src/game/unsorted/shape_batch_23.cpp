commit 2bc552b7d6ac92eaeb19750584d54f5a0bbabd8f
Author: Andrés Merlo Trujillo <a.merlo.truji10@gmail.com>
Date:   Tue Dec 22 14:12:18 2026 +0100

    feat(src/game): draft 12 functions (shape batch 23)
    
    Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>

diff --git a/src/game/unsorted/shape_batch_23.cpp b/src/game/unsorted/shape_batch_23.cpp
new file mode 100644
index 00000000..cf0ff170
--- /dev/null
+++ b/src/game/unsorted/shape_batch_23.cpp
@@ -0,0 +1,737 @@
+// shape_batch_23: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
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
+namespace shape_batch_23 {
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
+// The FPU's trunc.w.s: toward zero, NaN and out of range give 0x7FFFFFFF.
+[[maybe_unused]] s32 trunc_w_s(float value) {
+    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
+    return static_cast<s32>(value);
+}
+
+// Builds three strings from a definition and copies them, and four of its virtual results, into an object.
+void func_08A0CBA4(Runtime &rt, AllegrexContext &ctx) {
+    const u32 kind = ctx.gpr[6], source = ctx.gpr[7];
+    if (kind != 6u) {
+        ctx.gpr[2] = 6u;
+        return;
+    }
+    GuestFrame frame(ctx, 0x30u);
+    const u32 object = frame.at(0), first = frame.at(4), second = frame.at(8);
+    call(rt, ctx, 0x08A0CB04u, {object});
+    call(rt, ctx, 0x089AB370u, {first, source});
+    call(rt, ctx, 0x08969244u, {second, source + 4u});
+    u32 target = word(rt, object);
+    u32 value = word(rt, first);
+    if (target == 0u) {
+        call(rt, ctx, 0x08A5BB7Cu, {0x08CA9454u});
+        value = word(rt, first);
+    }
+    put(rt, target + 0x1Cu, value);
+    target = word(rt, object);
+    value = word(rt, second);
+    if (target == 0u) {
+        call(rt, ctx, 0x08A5BB7Cu, {0x08CA9454u});
+        value = word(rt, second);
+    }
+    u32 copy = 0u;
+    if (value != 0u) {
+        copy = value;
+        call(rt, ctx, 0x08A5BA08u, {value});
+    }
+    const u32 old = word(rt, target + 0x20u);
+    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
+    put(rt, target + 0x20u, copy);
+
+    u32 out = word(rt, object);
+    if (out == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9454u});
+    u32 item = word(rt, source + 8u);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA93ECu});
+    put(rt, out + 0x24u, call_indirect(rt, ctx, word(rt, word(rt, item) + 0x3Cu), {item}));
+
+    out = word(rt, object);
+    if (out == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9454u});
+    item = word(rt, source + 0xCu);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA93ECu});
+    put(rt, out + 0x28u, call_indirect(rt, ctx, word(rt, word(rt, item) + 0x3Cu), {item}));
+
+    out = word(rt, object);
+    if (out == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9454u});
+    item = word(rt, source + 0x10u);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA93ECu});
+    put_float(rt, out + 0x2Cu, call_indirect(rt, ctx, word(rt, word(rt, item) + 0x54u), {item}, {}).f0);
+
+    out = word(rt, object);
+    if (out == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9454u});
+    item = word(rt, source + 0x14u);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA93ECu});
+    put_float(rt, out + 0x30u, call_indirect(rt, ctx, word(rt, word(rt, item) + 0x54u), {item}, {}).f0);
+
+    call(rt, ctx, 0x08A5B9ECu, {second});
+    call(rt, ctx, 0x08A5B9ECu, {first});
+    call(rt, ctx, 0x08A5B9ECu, {object});
+}
+
+// Reads a script call's arguments (name, two numbers, a flag), makes the result string and stores it.
+void func_08A211BC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 destination = ctx.gpr[4], context = ctx.gpr[5];
+    const s32 count = static_cast<s32>(ctx.gpr[6]);
+    const u32 arguments = ctx.gpr[7];
+    GuestFrame frame(ctx, 0x40u);
+    u32 extra = 0u;
+    if (count > 0) {
+        u32 item = word(rt, arguments);
+        if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA7ECu});
+        u32 table = word(rt, item);
+        u32 method = word(rt, table + 0xCu);
+        ctx.gpr[2] = table;
+        call(rt, ctx, method, {frame.at(0xC), item});
+        float first = 0.0f, second = 1.0f;
+        u32 third = 0u;
+        if (count >= 2) {
+            item = word(rt, arguments + 4u);
+            if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA7ECu});
+            first = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x54u), {item}, {}).f0;
+            if (count >= 3) {
+                item = word(rt, arguments + 8u);
+                if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA7ECu});
+                table = word(rt, item);
+                method = word(rt, table + 0x54u);
+                ctx.gpr[2] = table;
+                const GuestResult result = call_guest(rt, ctx, method, {item}, {});
+                ctx.gpr[2] = result.v0;
+                ctx.gpr[3] = result.v1;
+                second = result.f0;
+                if (count >= 4) {
+                    item = word(rt, arguments + 0xCu);
+                    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA7ECu});
+                    third = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x30u), {item});
+                }
+            }
+        }
+        const u32 name = frame.at(8);
+        call(rt, ctx, 0x08A20CC8u, {name, context});
+        const u32 object = word(rt, name);
+        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA7F4u});
+        const GuestResult made = call_guest(rt, ctx, 0x08A208CCu, {object, word(rt, frame.at(0xC)), third}, {first, second});
+        ctx.gpr[3] = made.v1;
+        extra = made.v0;
+        call(rt, ctx, 0x08A5B9ECu, {name});
+        const u32 text = word(rt, frame.at(0xC));
+        const u32 rep = text - 0xCu;
+        if (rep != 0x08D74FD0u) {
+            const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+            if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0)});
+        }
+    }
+    const u32 result = frame.at(4);
+    call(rt, ctx, 0x08A97A6Cu, {result, extra});
+    if (destination != result) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, result)});
+    call(rt, ctx, 0x08A5B9ECu, {result});
+}
+
+// A worker thread's loop: waits for a request, takes it from the queue, runs it and signals the requester.
+void func_08AEEB08(Runtime &rt, AllegrexContext &ctx) {
+    GuestFrame frame(ctx, 0x20u);
+    const u32 self = 0x08D41AD0u;
+    for (;;) {
+        call(rt, ctx, 0x08C7AA20u, {word(rt, self + 0x4F0u), 1u, 0u});
+        if (word(rt, self + 0x4E8u) == 0u) break;
+        call(rt, ctx, 0x08C7AA20u, {word(rt, self + 0x4F8u), 1u, 0u});
+        const u32 index = word(rt, self + 0x50Cu);
+        const u32 base = word(rt, self + 0x500u);
+        const u32 size = word(rt, self + 0x504u);
+        const u32 entry = (index << 5) + base;
+        const s32 next = static_cast<s32>(index + 1u);
+        for (u32 i = 0u; i < 8u; ++i) put(rt, self + 0x514u + i * 4u, word(rt, entry + i * 4u));
+        s32 wrapped = next;
+        if (size != 0u) wrapped = (size == 0xFFFFFFFFu) ? 0 : next % static_cast<s32>(size);
+        const u32 pending = word(rt, self + 0x510u);
+        const u32 lock = word(rt, self + 0x4F8u);
+        put(rt, self + 0x50Cu, static_cast<u32>(wrapped));
+        put(rt, self + 0x510u, pending - 1u);
+        call(rt, ctx, 0x08C7AA08u, {lock, 1u});
+        call(rt, ctx, 0x08C7AA08u, {word(rt, self + 0x4F4u), 1u});
+        const s32 command = static_cast<s32>(word(rt, self + 0x518u));
+        if (command == 1) {
+            call(rt, ctx, 0x08AEE8C0u, {word(rt, self + 0x51Cu), word(rt, self + 0x520u), self + 0x530u});
+        } else if (command == 0) {
+            call(rt, ctx, 0x08AEE744u,
+                 {word(rt, self + 0x51Cu), word(rt, self + 0x520u), word(rt, self + 0x524u), self + 0x530u});
+        } else if (command == 2) {
+            call(rt, ctx, 0x08AEE934u, {word(rt, self + 0x51Cu), self + 0x520u, word(rt, self + 0x524u),
+                                        word(rt, self + 0x528u), word(rt, self + 0x52Cu), self + 0x530u});
+        }
+        call(rt, ctx, 0x08C7AA20u, {word(rt, self + 0x4F8u), 1u, 0u});
+        const u32 again = word(rt, self + 0x4F8u);
+        const u32 slot = word(rt, self + 0x514u);
+        put(rt, self + 0x514u, 0xFFFFFFFFu);
+        const u32 bit = 1u << (slot & 31u);
+        put(rt, self + 0x518u, 0xFFFFFFFFu);
+        call(rt, ctx, 0x08C7AA08u, {again, 1u});
+        call(rt, ctx, 0x08C7A9A0u, {word(rt, self + 0x4FCu), bit});
+    }
+    if ((word(rt, 0x08CDFB3Cu) & 4u) != 0u) {
+        const u32 thread = call(rt, ctx, 0x08C7AA28u, {0u});
+        call(rt, ctx, 0x08AD8464u, {0x08C92538u, thread, word(rt, self + 0x4E4u)});
+    }
+    ctx.gpr[2] = 0u;
+}
+
+// Builds a resource name from three or four script arguments and stores it in the destination string.
+void func_08A3DE1C(Runtime &rt, AllegrexContext &ctx) {
+    const u32 destination = ctx.gpr[4];
+    const s32 count = static_cast<s32>(ctx.gpr[6]);
+    const u32 arguments = ctx.gpr[7];
+    if (count < 3) {
+        ctx.gpr[2] = 1u;
+        return;
+    }
+    GuestFrame frame(ctx, 0x40u);
+    const u32 holder = frame.at(8);
+    call(rt, ctx, 0x08A3D8B0u, {holder});
+    const u32 owner = word(rt, holder);
+    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD8CCu});
+    const u32 key = word(rt, owner + 0x14u);
+    call(rt, ctx, 0x08A5B9ECu, {holder});
+
+    u32 item = word(rt, arguments);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD898u});
+    call_indirect(rt, ctx, word(rt, word(rt, item) + 0xCu), {frame.at(0xC), item});
+    item = word(rt, arguments + 4u);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD898u});
+    call_indirect(rt, ctx, word(rt, word(rt, item) + 0xCu), {frame.at(0x10), item});
+    item = word(rt, arguments + 8u);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD898u});
+    const u32 table = word(rt, item);
+    const u32 method = word(rt, table + 0xCu);
+    ctx.gpr[2] = table;
+    call(rt, ctx, method, {frame.at(0x14), item});
+    u32 size = 0x400u;
+    if (count >= 4) {
+        item = word(rt, arguments + 0xCu);
+        if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD898u});
+        size = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x3Cu), {item});
+    }
+    const u32 built = call(rt, ctx, 0x08B0BCBCu,
+                           {key, word(rt, frame.at(0xC)), word(rt, frame.at(0x10)), word(rt, frame.at(0x14)), size});
+    const u32 result = frame.at(4);
+    call(rt, ctx, 0x08A85B1Cu, {result, built});
+    if (destination != result) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, result)});
+    call(rt, ctx, 0x08A5B9ECu, {result});
+
+    u32 text = word(rt, frame.at(0x14));
+    ctx.gpr[2] = 0x08D70000u;
+    u32 rep = text - 0xCu;
+    if (rep != 0x08D74FD0u) {
+        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(2)});
+    }
+    text = word(rt, frame.at(0x10));
+    rep = text - 0xCu;
+    if (rep != 0x08D74FD0u) {
+        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(1)});
+    }
+    text = word(rt, frame.at(0xC));
+    rep = text - 0xCu;
+    if (rep != 0x08D74FD0u) {
+        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0)});
+    }
+}
+
+// Jumps to the routine that handles the global object.
+void func_08A5AB58(Runtime &rt, AllegrexContext &ctx) {
+    ctx.gpr[2] = 0x08CF0000u;
+    gt::tail_call(ctx, 0x08A5AA18u, {word(rt, 0x08CF6ED0u)});
+}
+
+// Resizes a list of 8-byte entries to match the object's count, telling the listener about each one.
+void func_08C09224(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4], listener = ctx.gpr[5];
+    GuestFrame frame(ctx, 0x60u);
+    const s32 count = static_cast<s32>(word(rt, self + 8u));
+    if (count > 0) {
+        const u32 list = word(rt, self + 0xCu);
+        const u32 end = word(rt, list + 4u);
+        const u32 begin = word(rt, list);
+        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
+        if (static_cast<u32>(count) < size) {
+            call(rt, ctx, 0x08BF1080u, {list, begin + (static_cast<u32>(count) << 3), end});
+        } else {
+            call(rt, ctx, 0x08BF1768u, {list, end, static_cast<u32>(count) - size, frame.at(0xC)});
+        }
+        s32 index = 0;
+        do {
+            const u32 entries = word(rt, self + 0xCu);
+            const u32 table = word(rt, listener);
+            const u32 offset = static_cast<u32>(index) << 3;
+            const u32 data = word(rt, entries);
+            put(rt, frame.at(0x18), 0x08D74FDCu);
+            put(rt, frame.at(0x20), data + offset);
+            put(rt, frame.at(0x1C), 0xFFFFFFFFu);
+            put(rt, frame.at(0x14), 0x08CCDA08u);
+            const u32 method = word(rt, table + 8u);
+            ++index;
+            call_indirect(rt, ctx, method, {listener, frame.at(0x14), table});
+            const u32 text = word(rt, frame.at(0x18));
+            put(rt, frame.at(0x14), 0x08CCD990u);
+            const u32 rep = text - 0xCu;
+            ctx.gpr[2] = 0x08D74FD0u;
+            if (rep != 0x08D74FD0u) {
+                const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+                if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(1)});
+            }
+        } while (count != index);
+        return;
+    }
+    u32 list = word(rt, self + 0xCu);
+    const u32 end = word(rt, list + 4u);
+    const u32 begin = word(rt, list);
+    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
+    if (size >= 2u) {
+        call(rt, ctx, 0x08BF1080u, {list, begin + 8u, end});
+    } else {
+        call(rt, ctx, 0x08BF1768u, {list, end, 1u - size, frame.at(4)});
+    }
+    list = word(rt, self + 0xCu);
+    const u32 data = word(rt, list);
+    put(rt, frame.at(0x18), 0x08D74FDCu);
+    put(rt, frame.at(0x14), 0x08CCDA08u);
+    put(rt, frame.at(0x1C), 0xFFFFFFFFu);
+    put(rt, frame.at(0x20), data);
+    call(rt, ctx, 0x089765C0u, {frame.at(0x14), listener, data});
+    const u32 text = word(rt, frame.at(0x18));
+    const u32 rep = text - 0xCu;
+    put(rt, frame.at(0x14), 0x08CCD990u);
+    ctx.gpr[2] = 0x08CCD990u;
+    if (rep != 0x08D74FD0u) {
+        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0)});
+    }
+}
+
+// Sets up the two views' settings: from a script-style record (state 0) or by copying them (state 1).
+void func_08AD5098(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    u32 source = ctx.gpr[5];
+    GuestFrame frame(ctx, 0x20u);
+    const u32 state = word(rt, self + 4u);
+    if (state == 0u) {
+        const u32 a2 = word(rt, source + 4u);
+        const u32 a3 = word(rt, source + 8u);
+        const u32 t0 = word(rt, source + 0xCu);
+        const u32 a0 = word(rt, source + 0x10u);
+        const u32 a1 = word(rt, source);
+        put(rt, 0x08D4057Cu, a0);
+        put(rt, 0x08D40570u, a2);
+        put(rt, 0x08D40574u, a3);
+        put(rt, 0x08D40578u, t0);
+        put(rt, 0x08D4056Cu, a1);
+        ctx.gpr[2] = 0x08D4056Cu;
+        call(rt, ctx, 0x08AB9CB0u, {a0, a1, a2, a3, t0});
+        const u32 kind = word(rt, source);
+        u32 setting = 0u;
+        switch (kind) {
+        case 0u: setting = 5u; break;
+        case 2u: setting = 1u; break;
+        case 4u: setting = 2u; break;
+        case 5u: setting = 3u; break;
+        case 6u: setting = 4u; break;
+        case 7u: setting = 6u; break;
+        case 8u:
+            call(rt, ctx, 0x08AEFC74u,
+                 {0u, 1u, static_cast<u32>(trunc_w_s(psp_mul(float_at(rt, source + 0x10u), 128.0f)))});
+            setting = 7u;
+            break;
+        case 9u:
+            call(rt, ctx, 0x08AEFC74u,
+                 {0u, 0u, static_cast<u32>(trunc_w_s(psp_mul(float_at(rt, source + 0xCu), 128.0f)))});
+            setting = 8u;
+            break;
+        case 10u: setting = 9u; break;
+        default: break;
+        }
+        call(rt, ctx, 0x08AEFB40u, {0u, setting});
+        const u32 volume = static_cast<u32>(trunc_w_s(psp_mul(float_at(rt, source + 4u), 128.0f)));
+        call(rt, ctx, 0x08AEFC14u, {0u, volume, volume});
+        gt::tail_call(ctx, 0x08AB9CFCu, {});
+        return;
+    }
+    if (state != 1u) {
+        ctx.gpr[2] = 1u;
+        return;
+    }
+    u32 from = source, to = 0x08D404E4u;
+    const u32 limit = source + 0x80u;
+    do {
+        const u32 w0 = word(rt, from), w1 = word(rt, from + 4u), w2 = word(rt, from + 8u), w3 = word(rt, from + 0xCu);
+        put(rt, to, w0);
+        put(rt, to + 4u, w1);
+        put(rt, to + 8u, w2);
+        put(rt, to + 0xCu, w3);
+        from += 0x10u;
+        to += 0x10u;
+    } while (from != limit);
+    const u32 second = word(rt, from + 4u);
+    const u32 first = word(rt, from);
+    put(rt, to + 4u, second);
+    put(rt, to, first);
+    u32 index = 0u;
+    do {
+        const float level = static_cast<float>(static_cast<s32>(word(rt, source + 8u)));
+        const u32 enabled = (word(rt, source + 4u) == 1u) ? 1u : 0u;
+        const float scale = float_at(rt, source + 0x10u);
+        const u32 view = index;
+        ++index;
+        const GuestResult result = call_guest(rt, ctx, 0x08AD45C4u, {0x08CFFE40u, view, enabled}, {level, scale});
+        ctx.gpr[2] = result.v0;
+        ctx.gpr[3] = result.v1;
+        source += 0x44u;
+    } while (index != 2u);
+}
+
+// Loads a named script resource list entry by entry and stores the joined text in the destination string.
+void func_08A35EEC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 destination = ctx.gpr[4];
+    const s32 count = static_cast<s32>(ctx.gpr[6]);
+    const u32 arguments = ctx.gpr[7];
+    if (count <= 0) return;
+    GuestFrame frame(ctx, 0xD0u);
+    const u32 item = word(rt, arguments);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CACEB8u});
+    call_indirect(rt, ctx, word(rt, word(rt, item) + 0xCu), {frame.at(0x10), item});
+    const u32 set = call(rt, ctx, 0x08ABC318u, {word(rt, frame.at(0x10)), 0u});
+    if (set != 0u) {
+        call(rt, ctx, 0x08A98A70u, {frame.at(0x14)});
+        u32 index = 0u;
+        for (;;) {
+            const u32 more = call(rt, ctx, 0x08ABBE60u, {frame.at(0x18), 0x80u, set, index});
+            const u32 list = word(rt, frame.at(0x14));
+            if (more == 0u) break;
+            if (list == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD04Cu});
+            call(rt, ctx, 0x08B85EB8u, {frame.at(8), frame.at(0x18), frame.at(2)});
+            const u32 vector = list + 0x14u;
+            call(rt, ctx, 0x08A6D2D4u, {frame.at(0xC), frame.at(8)});
+            u32 end = word(rt, vector + 4u);
+            const u32 capacity = word(rt, vector + 8u);
+            if (end == capacity) {
+                call(rt, ctx, 0x08B8A03Cu, {vector, word(rt, list + 0x18u), frame.at(0xC)});
+            } else {
+                u32 next = 4u;
+                if (end != 0u) {
+                    call(rt, ctx, 0x08A76ABCu, {end, frame.at(0xC)});
+                    end = word(rt, vector + 4u);
+                    next = end + 4u;
+                }
+                put(rt, vector + 4u, next);
+            }
+            call(rt, ctx, 0x08A5B9ECu, {frame.at(0xC)});
+            const u32 text = word(rt, frame.at(8));
+            const u32 rep = text - 0xCu;
+            if (rep != 0x08D74FD0u) {
+                const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+                if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(1)});
+            }
+            ++index;
+        }
+        const u32 result = frame.at(0x14);
+        if (destination != result) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, result)});
+        call(rt, ctx, 0x08A5B9ECu, {result});
+    } else {
+        const u32 result = frame.at(4);
+        call(rt, ctx, 0x08A983D8u, {result, 0x08CF6ED8u});
+        if (destination != result) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, result)});
+        call(rt, ctx, 0x08A5B9ECu, {result});
+    }
+    const u32 text = word(rt, frame.at(0x10));
+    const u32 rep = text - 0xCu;
+    ctx.gpr[2] = 0x08D74FD0u;
+    if (rep != 0x08D74FD0u) {
+        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0)});
+    }
+}
+
+// The static constructors (1, 0xFFFF) and destructors (0, 0xFFFF) of six global objects.
+void func_08804C0C(Runtime &rt, AllegrexContext &ctx) {
+    const u32 initialize = ctx.gpr[4], priority = ctx.gpr[5];
+    if (initialize == 1u) {
+        if (priority != 0xFFFFu) {
+            ctx.gpr[2] = 0xFFFFu;
+            return;
+        }
+        {
+            GuestFrame frame(ctx, 0x30u);
+            ctx.gpr[2] = 0xFFFFu;
+            call(rt, ctx, 0x08B1D5B0u, {0x08CE1878u, 0x08C97964u});
+            call(rt, ctx, 0x08B1DDECu, {0x08CE1860u, 0x08D68A94u, 0x08C97970u, 0x08CE1878u});
+            call(rt, ctx, 0x08B1D5B0u, {0x08CE1850u, 0x08C87C88u});
+            call(rt, ctx, 0x08B1DDECu, {0x08CE1838u, 0x08D68A94u, 0x08C97980u, 0x08CE1850u});
+            call(rt, ctx, 0x08B1D5B0u, {0x08CE1828u, 0x08C87C88u});
+            call(rt, ctx, 0x08B1DDECu, {0x08CE1810u, 0x08D68A94u, 0x08C97994u, 0x08CE1828u});
+            call(rt, ctx, 0x08B1D5B0u, {0x08CE1800u, 0x08C87C88u});
+            call(rt, ctx, 0x08B1DDECu, {0x08CE17E8u, 0x08D68A94u, 0x08C979A8u, 0x08CE1800u});
+            call(rt, ctx, 0x08B1D5B0u, {0x08CE17D8u, 0x08C87C88u});
+            call(rt, ctx, 0x08B1DDECu, {0x08CE17C0u, 0x08D68A94u, 0x08C979C4u, 0x08CE17D8u});
+            call(rt, ctx, 0x08B1D5B0u, {0x08CE17B0u, 0x08C87C88u});
+        }
+        gt::tail_call(ctx, 0x08B1DDECu, {0x08CE1798u, 0x08D68A94u, 0x08C979E0u, 0x08CE17B0u});
+        return;
+    }
+    if (initialize != 0u) {
+        ctx.gpr[2] = 1u;
+        return;
+    }
+    if (priority != 0xFFFFu) {
+        ctx.gpr[2] = 0xFFFFu;
+        return;
+    }
+    {
+        GuestFrame frame(ctx, 0x30u);
+        ctx.gpr[2] = 0xFFFFu;
+        call(rt, ctx, 0x08B1DE1Cu, {0x08CE1798u});
+        call(rt, ctx, 0x08B1DE1Cu, {0x08CE17C0u});
+        call(rt, ctx, 0x08B1DE1Cu, {0x08CE17E8u});
+        call(rt, ctx, 0x08B1DE1Cu, {0x08CE1810u});
+        call(rt, ctx, 0x08B1DE1Cu, {0x08CE1838u});
+    }
+    gt::tail_call(ctx, 0x08B1DE1Cu, {0x08CE1860u});
+}
+
+// Builds a menu item's text from a resource and two virtual calls, and stores it in the destination string.
+void func_08AA15C0(Runtime &rt, AllegrexContext &ctx) {
+    const u32 destination = ctx.gpr[4];
+    GuestFrame frame(ctx, 0x70u);
+    const u32 memory = call(rt, ctx, 0x08A5BC20u, {0x7Cu, 4u});
+    call(rt, ctx, 0x08A8E85Cu, {memory});
+    put(rt, frame.at(0x10), memory);
+    call(rt, ctx, 0x08A8C1D4u, {frame.at(0x14), frame.at(0x10)});
+    call(rt, ctx, 0x08B85EB8u, {frame.at(0xC), 0x08C8FBD8u, frame.at(3)});
+    call(rt, ctx, 0x08A6B5E0u, {frame.at(0x18), frame.at(0xC)});
+    u32 text = word(rt, frame.at(0xC));
+    u32 rep = text - 0xCu;
+    if (rep != 0x08D74FD0u) {
+        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(1)});
+    }
+    call(rt, ctx, 0x08A690E4u, {frame.at(0x1C), frame.at(0x18)});
+    call(rt, ctx, 0x08A76764u, {frame.at(0x2C), frame.at(0x1C)});
+    const u32 window = word(rt, frame.at(0x14));
+    if (window == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2A4Cu});
+    call(rt, ctx, 0x08B85EB8u, {frame.at(8), 0x08CB2A58u, frame.at(2)});
+    call(rt, ctx, 0x08A76724u, {frame.at(0x20), frame.at(8)});
+    call(rt, ctx, 0x08A8D1E0u, {window, frame.at(0x2C), frame.at(0x20)});
+    call(rt, ctx, 0x08A75A88u, {frame.at(0x20)});
+    text = word(rt, frame.at(8));
+    rep = text - 0xCu;
+    if (rep != 0x08D74FD0u) {
+        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0)});
+    }
+    u32 object = word(rt, frame.at(0x18));
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2A68u});
+    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xDCu), {object, 0u});
+    object = word(rt, frame.at(0x18));
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2A68u});
+    const u32 second = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xD8u), {object});
+    const u32 result = frame.at(4);
+    call(rt, ctx, 0x08A950D0u, {result, first, second, 0x10u});
+    if (destination != result) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, result)});
+    call(rt, ctx, 0x08A5B9ECu, {result});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x34)});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1C)});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18)});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14)});
+}
+
+// Fills the values of a settings record from the script arguments, by how many there are.
+void func_0884CF78(Runtime &rt, AllegrexContext &ctx) {
+    const u32 destination = ctx.gpr[4], key = ctx.gpr[5];
+    const s32 count = static_cast<s32>(ctx.gpr[6]);
+    const u32 arguments = ctx.gpr[7];
+    GuestFrame frame(ctx, 0x40u);
+    if (count <= 0) {
+        const u32 holder = frame.at(4);
+        call(rt, ctx, 0x0884C868u, {holder, key});
+        const u32 record = word(rt, holder);
+        if (record == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D094u});
+        const u32 low = word(rt, record + 0x18u);
+        const u32 high = word(rt, record + 0x1Cu);
+        const u32 result = frame.at(8);
+        call(rt, ctx, 0x08A5DEE8u, {result, ctx.gpr[5], low, high});
+        if (destination != result) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, result)});
+        call(rt, ctx, 0x08A5B9ECu, {result});
+        call(rt, ctx, 0x08A5B9ECu, {holder});
+        return;
+    }
+    u32 item = word(rt, arguments);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D08Cu});
+    const u32 type = call(rt, ctx, 0x08A6BF34u);
+    if (call(rt, ctx, 0x08A76F20u, {item, type}) != 0u) {
+        item = word(rt, arguments);
+        if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D08Cu});
+        call_indirect(rt, ctx, word(rt, word(rt, item) + 0xCu), {frame.at(0x18), item});
+        const u32 holder = frame.at(0x14);
+        call(rt, ctx, 0x0884C868u, {holder, key});
+        const u32 record = word(rt, holder);
+        if (record == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D094u});
+        const GuestResult number = call_guest(rt, ctx, 0x08930170u, {word(rt, frame.at(0x18))}, {});
+        ctx.gpr[3] = number.v1;
+        put(rt, record + 0x18u, number.v0);
+        put(rt, record + 0x1Cu, number.v1);
+        call(rt, ctx, 0x08A5B9ECu, {holder});
+        const u32 text = word(rt, frame.at(0x18));
+        const u32 rep = text - 0xCu;
+        if (rep != 0x08D74FD0u) {
+            const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+            if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0)});
+        }
+    } else {
+        const u32 holder = frame.at(0x10);
+        call(rt, ctx, 0x0884C868u, {holder, key});
+        const u32 record = word(rt, holder);
+        if (record == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D094u});
+        item = word(rt, arguments);
+        if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D08Cu});
+        const u32 method = word(rt, word(rt, item) + 0x50u);
+        ctx.gpr[2] = method;
+        const GuestResult number = call_guest(rt, ctx, method, {item}, {});
+        ctx.gpr[2] = number.v0;
+        ctx.gpr[3] = number.v1;
+        put(rt, record + 0x18u, number.v0);
+        put(rt, record + 0x1Cu, number.v1);
+        call(rt, ctx, 0x08A5B9ECu, {holder});
+    }
+    if (count < 2) {
+        ctx.gpr[2] = 1u;
+        return;
+    }
+    const u32 holder = frame.at(0xC);
+    call(rt, ctx, 0x0884C868u, {holder, key});
+    const u32 record = word(rt, holder);
+    if (record == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D094u});
+    item = word(rt, arguments + 4u);
+    if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D08Cu});
+    const u32 flags = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x3Cu), {item});
+    rt.memory().store16(record + 0x20u, static_cast<std::uint16_t>(flags));
+    call(rt, ctx, 0x08A5B9ECu, {holder});
+}
+
+// Builds a temporary array from the object's tree, adds each entry's name to the text and notifies each entry.
+void func_08A53EB0(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4], output = ctx.gpr[5];
+    GuestFrame frame(ctx, 0x50u);
+    const u32 tree = self + 0x38u;
+    const u32 header = self + 0x3Cu;
+    const u32 name = frame.at(8);
+    const s32 count = static_cast<s32>(word(rt, tree + 0x14u));
+    put(rt, frame.at(0xC), 0u);
+    const u32 bytes = static_cast<u32>(count) << 3;
+    put(rt, frame.at(0x10), 0u);
+    put(rt, frame.at(0x14), 0u);
+    u32 node = word(rt, tree + 0xCu);
+    const u32 memory = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
+    put(rt, frame.at(0x14), memory + bytes);
+    put(rt, frame.at(4), 0x08D74FDCu);
+    put(rt, frame.at(0xC), memory);
+    put(rt, frame.at(0x10), memory);
+    call(rt, ctx, 0x08A7C0D8u, {name, 0x08CF6ED8u});
+    call(rt, ctx, 0x08C1DA98u, {memory, static_cast<u32>(count), frame.at(4), frame.at(2)});
+    call(rt, ctx, 0x08A5B9ECu, {name});
+    const u32 text = word(rt, frame.at(4));
+    const u32 rep = text - 0xCu;
+    if (rep != 0x08D74FD0u) {
+        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
+        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(1)});
+    }
+    u32 array = word(rt, frame.at(0xC));
+    put(rt, frame.at(0x10), bytes + array);
+    if (header != node) {
+        do {
+            u32 entry = word(rt, node + 0x14u);
+            if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
+            u32 offset = word(rt, entry + 0x14u);
+            const u32 key = word(rt, node + 0x10u);
+            const u32 base = word(rt, frame.at(0xC));
+            offset <<= 3;
+            call(rt, ctx, 0x08B855E0u, {base + offset, key + 4u});
+            entry = word(rt, node + 0x14u);
+            const u32 previous = entry;
+            if (entry == 0u) {
+                call(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
+                entry = word(rt, node + 0x14u);
+            }
+            const u32 place = word(rt, previous + 0x14u);
+            const u32 field = word(rt, frame.at(0xC)) + (place << 3) + 4u;
+            if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
+            if (field != entry + 0xCu) call(rt, ctx, 0x08A5BAD8u, {field, word(rt, entry + 0xCu)});
+            node = call(rt, ctx, 0x08B5F16Cu, {node});
+        } while (node != header);
+        array = word(rt, frame.at(0xC));
+    }
+    if (count > 0) {
+        s32 index = 0;
+        do {
+            const u32 offset = static_cast<u32>(index) << 3;
+            const u32 label = word(rt, array + offset);
+            const u32 sink = word(rt, output);
+            ++index;
+            const u32 joined = call(rt, ctx, 0x08B29E00u, {sink, label, word(rt, label - 0xCu)});
+            const u32 current = word(rt, frame.at(0xC));
+            put(rt, output, joined);
+            const u32 target = word(rt, current + offset + 4u);
+            if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF548u});
+            call_indirect(rt, ctx, word(rt, word(rt, target) + 0x158u), {target, output});
+            array = word(rt, frame.at(0xC));
+        } while (count != index);
+    }
+    call(rt, ctx, 0x08C1DA0Cu, {array, word(rt, frame.at(0x10)), frame.at(0)});
+    const u32 begin = word(rt, frame.at(0xC));
+    const s32 capacity = static_cast<s32>(word(rt, frame.at(0x14)) - begin) >> 3;
+    ctx.gpr[2] = static_cast<u32>(capacity);
+    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(capacity) << 3, 4u});
+}
+
+} // namespace shape_batch_23
+} // namespace gt::game
+
+#define SHAPE23(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_23::name, gt::ReturnKind::kind)
+
+SHAPE23(0x08A0CBA4u, func_08A0CBA4, Word);
+SHAPE23(0x08A211BCu, func_08A211BC, Word);
+SHAPE23(0x08AEEB08u, func_08AEEB08, Word);
+SHAPE23(0x08A3DE1Cu, func_08A3DE1C, Word);
+SHAPE23(0x08A5AB58u, func_08A5AB58, Word);
+SHAPE23(0x08C09224u, func_08C09224, Word);
+SHAPE23(0x08AD5098u, func_08AD5098, Word);
+SHAPE23(0x08A35EECu, func_08A35EEC, Word);
+SHAPE23(0x08804C0Cu, func_08804C0C, Word);
+SHAPE23(0x08AA15C0u, func_08AA15C0, Word);
+SHAPE23(0x0884CF78u, func_0884CF78, Word);
+SHAPE23(0x08A53EB0u, func_08A53EB0, Word);
