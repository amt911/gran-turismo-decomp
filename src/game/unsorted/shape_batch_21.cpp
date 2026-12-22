commit 4d485c083e26012e588780386bc47748d0792f4c
Author: Andrés Merlo Trujillo <a.merlo.truji10@gmail.com>
Date:   Tue Dec 22 14:05:09 2026 +0100

    feat(src/game): draft 13 functions (shape batch 21)
    
    Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>

diff --git a/src/game/unsorted/shape_batch_21.cpp b/src/game/unsorted/shape_batch_21.cpp
new file mode 100644
index 00000000..be02abaa
--- /dev/null
+++ b/src/game/unsorted/shape_batch_21.cpp
@@ -0,0 +1,660 @@
+// shape_batch_21: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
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
+namespace shape_batch_21 {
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
+// Writes the path's name (mode 0) or passes it to the owner object (mode 1).
+void func_08A09274(Runtime &rt, AllegrexContext &ctx) {
+    const u32 out = ctx.gpr[4];
+    const u32 mode = ctx.gpr[6];
+    const u32 args = ctx.gpr[7];
+    gt::GuestFrame frame(ctx, 0x40u);
+    const auto release = [&](u32 data, u32 scratch) {
+        if (data - 0xCu != 0x08D74FD0u) {
+            if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, scratch});
+        }
+    };
+    if (mode == 0u) {
+        call(rt, ctx, 0x08A08228u, {frame.at(0xCu)});
+        const u32 source = word(rt, frame.at(0xCu));
+        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA90C0u});
+        call(rt, ctx, 0x08A08384u, {frame.at(0x10u), source});
+        call(rt, ctx, 0x08A6D2D4u, {frame.at(0x14u), frame.at(0x10u)});
+        if (out != frame.at(0x14u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x14u))});
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
+        release(word(rt, frame.at(0x10u)), frame.at(1u));
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+    } else if (mode == 1u) {
+        call(rt, ctx, 0x08A08228u, {frame.at(8u)});
+        const u32 owner = word(rt, frame.at(8u));
+        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA90C0u});
+        const u32 object = word(rt, args);
+        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA90B8u});
+        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(4u), object});
+        call(rt, ctx, 0x08A07468u, {owner, frame.at(4u)});
+        release(word(rt, frame.at(4u)), frame.at(0u));
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
+    } else {
+        ctx.gpr[2] = 1u;
+    }
+}
+
+// Mode 2: builds a text from two argument objects; otherwise returns a default text.
+void func_08A89750(Runtime &rt, AllegrexContext &ctx) {
+    const u32 out = ctx.gpr[4];
+    const u32 mode = ctx.gpr[6];
+    const u32 args = ctx.gpr[7];
+    gt::GuestFrame frame(ctx, 0x40u);
+    ctx.gpr[2] = 2u;
+    if (mode != 2u) {
+        call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), 0u});
+        if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+        return;
+    }
+    call(rt, ctx, 0x08A890DCu, {frame.at(0xCu)});
+    const u32 owner = word(rt, frame.at(0xCu));
+    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1A54u});
+    u32 object = word(rt, args);
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB19DCu});
+    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(8u), object});
+    object = word(rt, args + 4u);
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB19DCu});
+    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
+    const u32 found = call(rt, ctx, 0x08A8917Cu, {owner, frame.at(8u), value});
+    call(rt, ctx, 0x08A97A6Cu, {frame.at(0x10u), found});
+    if (out != frame.at(0x10u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x10u))});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
+    const u32 data = word(rt, frame.at(8u));
+    ctx.gpr[2] = 0x08D74FD0u;
+    if (data - 0xCu != 0x08D74FD0u) {
+        if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
+    }
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+}
+
+// Destructor: releases the strings and the two ranges of records, then the base and the memory.
+void func_089DBB68(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    gt::GuestFrame frame(ctx, 0x30u);
+    put(rt, self, 0x08CBC738u);
+    put(rt, self + 0x38u, 0x08CBC970u);
+    call(rt, ctx, 0x08A5B9ECu, {self + 0x13Cu});
+    call(rt, ctx, 0x08A5B9ECu, {self + 0x138u});
+    const u32 data = word(rt, self + 0x134u);
+    if (data - 0xCu != 0x08D74FD0u) {
+        if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(3u)});
+    }
+    const u32 first = self + 0x11Cu;
+    if (first != 0u) {
+        u32 record = self + 0x134u;
+        if (first != record) {
+            do {
+                record -= 0xCu;
+                call(rt, ctx, 0x08C06684u, {word(rt, record), word(rt, record + 4u), frame.at(2u)});
+                const u32 buffer = word(rt, record);
+                if (buffer != 0u) call(rt, ctx, 0x08B35254u, {buffer});
+            } while (first != record);
+        }
+    }
+    const u32 second = self + 0x104u;
+    if (second != 0u && second != first) {
+        u32 record = first;
+        do {
+            record -= 0xCu;
+            call(rt, ctx, 0x08BF0BF0u, {word(rt, record), word(rt, record + 4u), frame.at(1u)});
+            const u32 buffer = word(rt, record);
+            if (buffer != 0u) call(rt, ctx, 0x08B35254u, {buffer});
+        } while (second != record);
+    }
+    const u32 third = self + 0xECu;
+    if (third != 0u) {
+        u32 record = second;
+        while (record != third) {
+            record -= 0xCu;
+            call(rt, ctx, 0x08BF0BF0u, {word(rt, record), word(rt, record + 4u), frame.at(0u)});
+            const u32 buffer = word(rt, record);
+            if (buffer != 0u) call(rt, ctx, 0x08B35254u, {buffer});
+        }
+    }
+    call(rt, ctx, 0x0896BC0Cu, {self});
+    call(rt, ctx, 0x08A5BC54u, {self, 0x1C0u, 4u});
+}
+
+// Clears a buffer and copies a record of 0x30 + 0x480 + 8 bytes into it; returns the end of the buffer.
+void func_088A6DEC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 out = ctx.gpr[5];
+    gt::GuestFrame frame(ctx, 0x10u);
+    const u32 size = call(rt, ctx, 0x088A6C70u, {self});
+    call(rt, ctx, 0x08B36018u, {out, 0u, size});
+    const auto store = [&](u32 address, u32 value, bool aligned) {
+        if (aligned) {
+            put(rt, address, value);
+        } else {
+            for (u32 i = 0u; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
+        }
+    };
+    const auto copy = [&](u32 to, u32 from, u32 end) {
+        const bool aligned = ((from | to) & 3u) == 0u;
+        do {
+            const u32 w0 = word(rt, from);
+            const u32 w1 = word(rt, from + 4u);
+            const u32 w2 = word(rt, from + 8u);
+            const u32 w3 = word(rt, from + 0xCu);
+            store(to, w0, aligned);
+            store(to + 4u, w1, aligned);
+            store(to + 8u, w2, aligned);
+            store(to + 0xCu, w3, aligned);
+            from += 0x10u;
+            to += 0x10u;
+        } while (from != end);
+    };
+    copy(out, self + 4u, self + 0x34u);
+    copy(out + 0x30u, self + 0x38u, self + 0x4B8u);
+    const auto load = [&](u32 address) {
+        u32 value = 0u;
+        for (u32 i = 0u; i < 4u; ++i) value |= u32(rt.memory().load8(address + i)) << (8u * i);
+        return value;
+    };
+    const u32 tail0 = load(self + 0x4B8u);
+    const u32 tail1 = load(self + 0x4B8u + 4u);
+    store(out + 0x30u + 0x480u, tail0, false);
+    store(out + 0x30u + 0x480u + 4u, tail1, false);
+    ctx.gpr[2] = out + size;
+}
+
+// Looks a type up by name and attaches a counter-sized array to the matching object.
+void func_08A92F60(Runtime &rt, AllegrexContext &ctx) {
+    const s32 count = s32(ctx.gpr[6]);
+    const u32 args = ctx.gpr[7];
+    gt::GuestFrame frame(ctx, 0x30u);
+    call(rt, ctx, 0x08A92548u, {frame.at(0xCu), ctx.gpr[5]});
+    const u32 target = word(rt, frame.at(0xCu));
+    if (count > 0) {
+        if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1FB0u});
+        const u32 table = word(rt, target);
+        const u32 object = word(rt, args);
+        const u32 method = word(rt, table + 0x108u);
+        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1F74u});
+        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(8u), object});
+        call_indirect(rt, ctx, method, {target, frame.at(8u)});
+        const u32 data = word(rt, frame.at(8u));
+        if (data - 0xCu != 0x08D74FD0u) {
+            if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
+        }
+        u32 child = 0u;
+        if (count >= 2) {
+            call(rt, ctx, 0x08A92548u, {frame.at(4u), args + 4u});
+            const u32 found = word(rt, frame.at(4u));
+            if (found == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1FB0u});
+            call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+            child = found;
+        } else {
+            child = call(rt, ctx, 0x08A76A94u);
+        }
+        const u32 owner = word(rt, frame.at(0xCu));
+        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1FB0u});
+        if (child != 0u) call(rt, ctx, 0x08A5BA08u, {child});
+        const u32 previous = word(rt, owner + 0x38u);
+        if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
+        put(rt, owner + 0x38u, child);
+    }
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+}
+
+// The float math wrapper around exp: reports overflow and underflow through matherr or errno.
+void func_08B67100(Runtime &rt, AllegrexContext &ctx) {
+    const float x = ctx.fpr[12];
+    gt::GuestFrame frame(ctx, 0x50u);
+    float result = call_guest(rt, ctx, 0x08B6AB30u, {}, {x}).f0;
+    const u32 version = word(rt, 0x08C96698u);
+    const auto finish = [&] { ctx.fpr[0] = result; };
+    if (version == 0xFFFFFFFFu) return finish();
+    const GuestResult finite = call_guest(rt, ctx, 0x08B6EC94u, {}, {x});
+    ctx.gpr[2] = finite.v0;
+    ctx.gpr[3] = finite.v1;
+    if (finite.v0 == 0u) return finish();
+    // The exception record at sp: type, name, arg1, arg2, retval, err.
+    const auto call_value = [&](u32 type) {
+        put(rt, frame.at(0u), type);
+        put(rt, frame.at(4u), 0x08CB5E54u);
+        put(rt, frame.at(0x20u), 0u);
+        const GuestResult wide = call_guest(rt, ctx, 0x08B70F28u, {}, {x});
+        ctx.gpr[2] = wide.v0;
+        ctx.gpr[3] = wide.v1;
+        put(rt, frame.at(8u), wide.v0);
+        put(rt, frame.at(0xCu), wide.v1);
+        put(rt, frame.at(0x10u), wide.v0);
+        put(rt, frame.at(0x14u), wide.v1);
+    };
+    bool skip_matherr = false;
+    if (float_at(rt, 0x08CB62BCu) < x) {
+        call_value(3u);
+        if (version == 0u) {
+            const u32 low = word(rt, 0x08CB6600u);
+            const u32 high = word(rt, 0x08CB6604u);
+            put(rt, frame.at(0x18u), low);
+            put(rt, frame.at(0x1Cu), high);
+        } else {
+            put(rt, frame.at(0x18u), word(rt, 0x08C96690u));
+            put(rt, frame.at(0x1Cu), word(rt, 0x08C96694u));
+            skip_matherr = version == 2u;
+        }
+    } else if (x < float_at(rt, 0x08CB62C0u)) {
+        call_value(4u);
+        put(rt, frame.at(0x18u), 0u);
+        put(rt, frame.at(0x1Cu), 0u);
+        skip_matherr = version == 2u;
+    } else {
+        return finish();
+    }
+    if (!skip_matherr && call(rt, ctx, 0x08B6E524u, {frame.at(0u)}) != 0u) {
+        if (word(rt, frame.at(0x20u)) != 0u) {
+            const u32 errno_address = call(rt, ctx, 0x08B77D40u);
+            const u32 error = word(rt, frame.at(0x20u));
+            const u32 low = word(rt, frame.at(0x18u));
+            const u32 high = word(rt, frame.at(0x1Cu));
+            put(rt, errno_address, error);
+            ctx.gpr[3] = error;
+            const GuestResult narrow = call_guest(rt, ctx, 0x08B71EC8u, {low, high}, {});
+            ctx.gpr[2] = narrow.v0;
+            ctx.gpr[3] = narrow.v1;
+            result = narrow.f0;
+            return finish();
+        }
+    } else {
+        const u32 errno_address = call(rt, ctx, 0x08B77D40u);
+        put(rt, errno_address, 0x22u);
+        if (word(rt, frame.at(0x20u)) != 0u) {
+            const u32 second_address = call(rt, ctx, 0x08B77D40u);
+            const u32 error = word(rt, frame.at(0x20u));
+            const u32 low = word(rt, frame.at(0x18u));
+            const u32 high = word(rt, frame.at(0x1Cu));
+            put(rt, second_address, error);
+            ctx.gpr[3] = error;
+            const GuestResult narrow = call_guest(rt, ctx, 0x08B71EC8u, {low, high}, {});
+            ctx.gpr[2] = narrow.v0;
+            ctx.gpr[3] = narrow.v1;
+            result = narrow.f0;
+            return finish();
+        }
+    }
+    const GuestResult narrow = call_guest(rt, ctx, 0x08B71EC8u, {word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu))}, {});
+    ctx.gpr[2] = narrow.v0;
+    ctx.gpr[3] = narrow.v1;
+    result = narrow.f0;
+    finish();
+}
+
+// Updates an object through one of three hooks and calls one of its five virtual or plain handlers, by the kind in bits 20..23.
+void func_08A0F1B4(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 kind = (word(rt, self + 0x60u) >> 20u) & 0xFu;
+    ctx.gpr[2] = kind * 4u + 0x08C8E090u;
+    ctx.gpr[3] = 0x08C8E090u;
+    if (kind == 0u) return;
+    u32 slot = 0u;
+    u32 direct = 0u;
+    {
+        gt::GuestFrame frame(ctx, 0x10u);
+        if (kind <= 5u) {
+            call(rt, ctx, 0x08A0F0BCu, {self});
+        } else if (kind <= 10u) {
+            call(rt, ctx, 0x08A0F15Cu, {self});
+        } else {
+            call(rt, ctx, 0x08A0F16Cu, {self});
+        }
+    }
+    switch (kind) {
+    case 1u: case 6u: case 11u: slot = 0x1B0u; break;
+    case 2u: case 7u: case 12u: slot = 0x1B4u; break;
+    case 3u: case 8u: case 13u: slot = 0x1B8u; break;
+    case 4u: case 9u: case 14u: direct = 0x08A0F0CCu; break;
+    default: direct = 0x08A0F114u; break;
+    }
+    if (slot != 0u) {
+        const u32 table = word(rt, self);
+        ctx.gpr[2] = table;
+        ctx.gpr[25] = word(rt, table + slot);
+        gt::tail_call(ctx, ctx.gpr[25], {self});
+    } else {
+        gt::tail_call(ctx, direct, {self});
+    }
+}
+
+// Sets up the video system: memory blocks, the display set-up, callbacks and the first task.
+void func_08AC864C(Runtime &rt, AllegrexContext &ctx) {
+    gt::GuestFrame frame(ctx, 0x260u);
+    put(rt, 0x08CDFB3Cu, 0u);
+    call(rt, ctx, 0x08B2EEB8u, {0x08CFFF58u});
+    call(rt, ctx, 0x08B2EEB8u, {0x08CFFF44u});
+    call(rt, ctx, 0x08B2EEB8u, {0x08CFFF30u});
+    put(rt, frame.at(0u), 8u);
+    put(rt, frame.at(0x18u), 0x20u);
+    put(rt, frame.at(0x20u), 0x10u);
+    put(rt, frame.at(0x1Cu), 0x10u);
+    put(rt, frame.at(0x30u), 2u);
+    put(rt, frame.at(8u), 1u);
+    put(rt, frame.at(0x2Cu), 0x1000u);
+    put(rt, frame.at(0x24u), 0x200u);
+    put(rt, frame.at(4u), 0u);
+    put(rt, frame.at(0xCu), 0u);
+    put(rt, frame.at(0x10u), 0u);
+    put(rt, frame.at(0x14u), 0u);
+    put(rt, frame.at(0x28u), 0u);
+    call(rt, ctx, 0x08B37640u, {frame.at(0x50u), 0x08CB4780u, 0x90u, 0x20u, 0x18u, 0x18u, 0x20u, 0x30u});
+    call(rt, ctx, 0x08AD9738u, {0x08AC8634u});
+    call(rt, ctx, 0x08AD9748u, {0x08AC8644u});
+    call(rt, ctx, 0x08AD90ACu, {frame.at(0x50u)});
+    call(rt, ctx, 0x08C7AB20u, {0u, 2u});
+    call(rt, ctx, 0x08AEFB40u, {0u, 5u});
+    call(rt, ctx, 0x08AEFC14u, {0u, 0x23u, 0x23u});
+    call(rt, ctx, 0x08AEFC74u, {0u, 0u, 0x1Eu});
+    call(rt, ctx, 0x08AEFC74u, {0u, 1u, 0x1Eu});
+    rt.memory().store8(0x08CFFF99u, 1u);
+    put(rt, frame.at(0x44u), 0x1000u);
+    put(rt, frame.at(0x48u), 0x08AC848Cu);
+    put(rt, frame.at(0x4Cu), 0u);
+    put(rt, frame.at(0x40u), 0u);
+    const u32 first = call(rt, ctx, 0x08B2E314u, {2u, 0u});
+    const u32 size = call(rt, ctx, 0x08B2E134u, {first});
+    const u32 thread = call(rt, ctx, 0x08B1B92Cu, {frame.at(0x48u), frame.at(0x40u), size, 0u});
+    put(rt, 0x08CFFF9Cu, thread);
+    call(rt, ctx, 0x08AEC01Cu, {0x08AC8928u});
+}
+
+// Builds a text: from a table entry chosen by the value's kind, or from the default name.
+void func_0883C5BC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 out = ctx.gpr[4];
+    const s32 count = s32(ctx.gpr[5]);
+    const u32 value = ctx.gpr[6];
+    const u32 w0 = word(rt, 0x08C8832Cu);
+    const u32 w4 = word(rt, 0x08C8832Cu + 4u);
+    const u32 w8 = word(rt, 0x08C8832Cu + 8u);
+    const u32 wc = word(rt, 0x08C8832Cu + 0xCu);
+    const u32 w10 = word(rt, 0x08C8832Cu + 0x10u);
+    gt::GuestFrame frame(ctx, 0x1D0u);
+    put(rt, frame.at(0x14u), w0);
+    put(rt, frame.at(0x18u), w4);
+    put(rt, frame.at(0x1Cu), w8);
+    put(rt, frame.at(0x20u), wc);
+    put(rt, frame.at(0x24u), w10);
+    ctx.gpr[2] = 0x08C8832Cu;
+    if (count <= 0) return;
+    call(rt, ctx, 0x0893600Cu, {frame.at(0x28u)});
+    const u32 low = call(rt, ctx, 0x0883B848u, {value});
+    const u32 high = ctx.gpr[3];
+    call(rt, ctx, 0x08935B10u, {frame.at(0x28u), ctx.gpr[5], low, high});
+    if (call(rt, ctx, 0x08932944u, {frame.at(0x28u)}) == 0u) {
+        call(rt, ctx, 0x08B85EB8u, {frame.at(0xCu), 0x08C9C45Cu, frame.at(3u)});
+        call(rt, ctx, 0x08A6D2D4u, {frame.at(0x10u), frame.at(0xCu)});
+        if (out != frame.at(0x10u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x10u))});
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
+        const u32 data = word(rt, frame.at(0xCu));
+        if (data - 0xCu != 0x08D74FD0u) {
+            if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(1u)});
+        }
+    } else {
+        const u32 kind = call(rt, ctx, 0x08932890u, {frame.at(0x28u)});
+        const u32 name = word(rt, frame.at(0u) + (kind << 2u) + 0x14u);
+        call(rt, ctx, 0x08B85EB8u, {frame.at(4u), name, frame.at(2u)});
+        call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
+        if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
+        const u32 data = word(rt, frame.at(4u));
+        if (data - 0xCu != 0x08D74FD0u) {
+            if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
+        }
+    }
+    call(rt, ctx, 0x08932448u, {frame.at(0x28u)});
+}
+
+// A control value of the current car, by the device kind and the wanted input (f0).
+void func_08957930(Runtime &rt, AllegrexContext &ctx) {
+    const u32 self = ctx.gpr[4];
+    const u32 input = ctx.gpr[5];
+    const u32 pad = word(rt, self + 0xCu);
+    if (rt.memory().load8(pad + 0x52u) == 8u) {
+        ctx.gpr[2] = 1u;
+        if (input == 0u) {
+            gt::tail_call(ctx, 0x08954E80u, {self});
+            return;
+        }
+        ctx.fpr[2] = -1.0f;
+        ctx.fpr[0] = -1.0f;
+        if (input == 1u) gt::tail_call(ctx, 0x08954E5Cu, {self});
+        return;
+    }
+    const u32 type = rt.memory().load8(pad + 0x140Fu);
+    s32 available = 0;
+    if (type < 9u) {
+        const u32 bit = 1u << type;
+        if ((bit & 0x166u) != 0u) {
+            available = 1;
+        } else if ((bit & 0x8u) != 0u) {
+            available = 2;
+        } else if ((bit & 0x10u) != 0u) {
+            available = 4;
+        }
+    }
+    ctx.gpr[2] = 4u;
+    float result = -1.0f;
+    if (s32(input) < available) {
+        const u32 car = word(rt, self + 8u);
+        if (type != 4u) {
+            const u32 entry = (input << 2u) + car;
+            ctx.gpr[2] = entry;
+            result = float_at(rt, entry + 0x610u);
+        } else if (input == 1u) {
+            ctx.gpr[2] = 1u;
+            const float value = float_at(rt, car + 0x614u);
+            result = 0.0f < value ? value : 0.0f;
+        } else if (input == 2u) {
+            ctx.gpr[2] = 3u;
+            const float brake = float_at(rt, car + 0x614u);
+            float total = float_at(rt, car + 0x610u);
+            if (brake < 0.0f) total = total - brake;
+            result = 1.0f < total ? 1.0f : total;
+        } else if (input == 3u) {
+            ctx.gpr[2] = 3u;
+            const float brake = float_at(rt, car + 0x614u);
+            float total = float_at(rt, car + 0x610u);
+            if (0.0f < brake) total = total + brake;
+            result = 1.0f < total ? 1.0f : total;
+        } else if (s32(input) >= 2) {
+            ctx.gpr[2] = 3u;
+            result = 0.0f;
+        } else if (input == 0u) {
+            ctx.gpr[2] = 1u;
+            const float value = float_at(rt, car + 0x614u);
+            result = value < 0.0f ? -value : 0.0f;
+        } else {
+            ctx.gpr[2] = 1u;
+            result = 0.0f;
+        }
+    }
+    ctx.fpr[2] = result;
+    ctx.fpr[0] = result;
+}
+
+// Mode 2: builds a text from the arguments through an object's methods; otherwise a default one.
+void func_08A1C704(Runtime &rt, AllegrexContext &ctx) {
+    const u32 out = ctx.gpr[4];
+    const u32 mode = ctx.gpr[6];
+    const u32 args = ctx.gpr[7];
+    gt::GuestFrame frame(ctx, 0x40u);
+    ctx.gpr[2] = 2u;
+    if (mode != 2u) {
+        call(rt, ctx, 0x08A85B1Cu, {frame.at(4u), 1u});
+        if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+        return;
+    }
+    call(rt, ctx, 0x08A1C370u, {frame.at(0xCu)});
+    const u32 owner = word(rt, frame.at(0xCu));
+    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA224u});
+    const u32 found = call(rt, ctx, 0x08A1C0F4u, {owner});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+    u32 object = word(rt, args);
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA21Cu});
+    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(0x10u), object});
+    object = word(rt, args + 4u);
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA21Cu});
+    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xDCu), {object, 0u});
+    object = word(rt, args + 4u);
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA21Cu});
+    const u32 second = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xD8u), {object});
+    const u32 made = call(rt, ctx, 0x08A1C1E0u, {found, word(rt, frame.at(0x10u)), first, second});
+    call(rt, ctx, 0x08A85B1Cu, {frame.at(8u), made});
+    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
+    const u32 data = word(rt, frame.at(0x10u));
+    ctx.gpr[2] = 0x08D74FD0u;
+    if (data - 0xCu != 0x08D74FD0u) {
+        if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
+    }
+}
+
+// Computes the view's scale and offset terms from a record and stores them in the global transform.
+void func_088171E4(Runtime &rt, AllegrexContext &ctx) {
+    const u32 source = ctx.gpr[4];
+    gt::GuestFrame frame(ctx, 0x130u);
+    call(rt, ctx, 0x08B10170u, {frame.at(0xC0u), source, frame.at(0x48u), 0x38u, 1u});
+    u32 from = frame.at(0xC0u);
+    u32 to = frame.at(8u);
+    do {
+        const u32 w0 = word(rt, from);
+        const u32 w1 = word(rt, from + 4u);
+        const u32 w2 = word(rt, from + 8u);
+        const u32 w3 = word(rt, from + 0xCu);
+        put(rt, to, w0);
+        from += 0x10u;
+        to += 0x10u;
+        put(rt, to - 0xCu, w1);
+        put(rt, to - 8u, w2);
+        put(rt, to - 4u, w3);
+    } while (from != frame.at(0xF0u));
+    const u32 last2 = word(rt, from + 8u);
+    const u32 last0 = word(rt, from);
+    const u32 last1 = word(rt, from + 4u);
+    put(rt, to + 8u, last2);
+    put(rt, to, last0);
+    put(rt, to + 4u, last1);
+    ctx.gpr[2] = word(rt, frame.at(8u));
+    if (ctx.gpr[2] != 0u) return;
+    call(rt, ctx, 0x088FBAD4u, {frame.at(0x48u)});
+    const float width = static_cast<float>(word(rt, frame.at(0x58u)));
+    const float height = static_cast<float>(word(rt, frame.at(0x5Cu)));
+    const float angle = psp_mul(float_at(rt, frame.at(0x6Cu)), std::bit_cast<float>(0x3C8EFA35u));
+    const float a = float_at(rt, frame.at(0x60u));
+    const float b = float_at(rt, frame.at(0x64u));
+    const float scale = float_at(rt, frame.at(0x68u));
+    call_guest(rt, ctx, 0x08B67C24u, {frame.at(0u), frame.at(4u)}, {angle});
+    const float sine = float_at(rt, frame.at(0u));
+    const float cosine = float_at(rt, frame.at(4u));
+    const float half_height = psp_mul(height, 0.5f);
+    const float sc = psp_mul(scale, cosine);
+    const float ss = psp_mul(scale, sine);
+    const float half_width = psp_mul(width, 0.5f);
+    const float bc = psp_mul(b, sc);
+    const float as = psp_mul(a, ss);
+    const float bs = psp_mul(b, ss);
+    const float ac = psp_mul(a, sc);
+    const float sum = as + bc;
+    const float difference = ac - bs;
+    constexpr u32 kTransform = 0x08CE2A04u;
+    put_float(rt, kTransform + 0xCu, -ss);
+    put(rt, kTransform + 0x20u, 0u);
+    put_float(rt, kTransform + 0x1Cu, half_height - sum);
+    put_float(rt, kTransform + 0x18u, half_width - difference);
+    put_float(rt, kTransform, sc);
+    put_float(rt, kTransform + 4u, ss);
+    put_float(rt, kTransform + 0x10u, sc);
+    put(rt, kTransform + 8u, 0u);
+    put(rt, kTransform + 0x14u, 0u);
+    ctx.gpr[2] = kTransform;
+}
+
+// Appends a text for a key when the count is positive: from the object's own value or a looked-up one.
+void func_08839FDC(Runtime &rt, AllegrexContext &ctx) {
+    const u32 out = ctx.gpr[4];
+    const u32 key = ctx.gpr[5];
+    const s32 count = s32(ctx.gpr[6]);
+    const u32 args = ctx.gpr[7];
+    gt::GuestFrame frame(ctx, 0x40u);
+    if (count <= 0) return;
+    u32 object = word(rt, args);
+    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BB94u});
+    const u32 probe = call(rt, ctx, 0x08A6BF34u);
+    u32 text = 0u;
+    if (call(rt, ctx, 0x08A76F20u, {object, probe}) == 0u) {
+        call(rt, ctx, 0x08838FBCu, {frame.at(0xCu), key});
+        const u32 table = word(rt, frame.at(0xCu));
+        if (table == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BBF8u});
+        object = word(rt, args);
+        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BB94u});
+        const u32 low = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x50u), {object});
+        const u32 high = ctx.gpr[3];
+        text = call(rt, ctx, 0x08838E68u, {table, ctx.gpr[5], low, high});
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
+    } else {
+        object = word(rt, args);
+        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BB94u});
+        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(0x10u), object});
+        call(rt, ctx, 0x08838FBCu, {frame.at(8u), key});
+        const u32 table = word(rt, frame.at(8u));
+        if (table == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BBF8u});
+        text = call(rt, ctx, 0x08838E28u, {table, word(rt, frame.at(0x10u))});
+        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
+        const u32 data = word(rt, frame.at(0x10u));
+        if (data - 0xCu != 0x08D74FD0u) {
+            if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
+        }
+    }
+    call(rt, ctx, 0x08A85B1Cu, {frame.at(4u), text});
+    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
+    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
+}
+
+} // namespace shape_batch_21
+} // namespace gt::game
+
+#define SHAPE21(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_21::name, gt::ReturnKind::kind)
+SHAPE21(0x08A09274u, func_08A09274, Word);
+SHAPE21(0x08A89750u, func_08A89750, Word);
+SHAPE21(0x089DBB68u, func_089DBB68, Word);
+SHAPE21(0x088A6DECu, func_088A6DEC, Word);
+SHAPE21(0x08A92F60u, func_08A92F60, Word);
+SHAPE21(0x08B67100u, func_08B67100, Float);
+SHAPE21(0x08A0F1B4u, func_08A0F1B4, Word);
+SHAPE21(0x08AC864Cu, func_08AC864C, Word);
+SHAPE21(0x0883C5BCu, func_0883C5BC, Word);
+SHAPE21(0x08957930u, func_08957930, Float);
+SHAPE21(0x08A1C704u, func_08A1C704, Word);
+SHAPE21(0x088171E4u, func_088171E4, Word);
+SHAPE21(0x08839FDCu, func_08839FDC, Word);
