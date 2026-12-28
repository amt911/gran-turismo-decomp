// Unit tests of pointers and structs over the game's memory (include/gt/memory.hpp) and of the access without a type. Built three times:
// in the checked form, with GT_PLAIN_MEMORY in the plain one, and with GT_POINTER_BASE too. All must give the same answers.
#include "gt/game/structured.hpp"
#include "gt/globals.hpp"
#include "gt/memory.hpp"

#include "game_window.hpp"
#include "psprecomp/runtime.hpp"

#include <bit>
#include <csignal>
#include <cstdio>
#include <exception>
#include <string>
#include <type_traits>

#include <sys/wait.h>
#include <unistd.h>

namespace {

using gt::Ptr;
using gt::u32;

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

GT_STRUCT_DECLARE(Node);
GT_STRUCT_DECLARE(Body);

GT_STRUCT(Vector, 0xC) {
    GT_STRUCT_BEGIN(Vector, 0xC)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Node, 0x10) {
    GT_STRUCT_BEGIN(Node, 0x10)
    GT_MEMBER(gt::u16, id, 0x2);
    GT_MEMBER(Ptr<Node>, next, 0x4);
    GT_MEMBER(Ptr<Body>, body, 0x8);
};

// A struct that starts with another one, which starts with an array of a third.
GT_STRUCT(Entry, 0x8) {
    GT_STRUCT_BEGIN(Entry, 0x8)
    GT_MEMBER(u32, key, 0x0);
};
GT_STRUCT(List, 0x10) {
    GT_STRUCT_BEGIN(List, 0x10)
    GT_MEMBER(Entry[2], entries, 0x0);
};
GT_STRUCT(Table, 0x24) {
    GT_STRUCT_BEGIN(Table, 0x24)
    GT_MEMBER(List, first, 0x0);
    GT_MEMBER(List, second, 0x10);
    GT_MEMBER(u32, last, 0x20);
};

GT_STRUCT(Body, 0x80) {
    GT_STRUCT_BEGIN(Body, 0x80)
    GT_MEMBER(gt::u8, flag, 0x0);
    GT_MEMBER(gt::s8, offset, 0x1);
    GT_MEMBER(gt::u16, half, 0x2);
    GT_MEMBER(gt::u32, count, 0x4);
    GT_MEMBER(float, ratio, 0x8);
    GT_MEMBER(gt::be16, big_half, 0xC);
    GT_MEMBER(gt::s16, signed_half, 0xE);
    GT_MEMBER(gt::be32, big_word, 0x10);
    GT_MEMBER(gt::s32, signed_word, 0x14);
    GT_MEMBER(Vector, position, 0x18);
    GT_MEMBER(Vector[2], corners, 0x24);
    GT_MEMBER(gt::u8[4], bytes, 0x3C);
    GT_MEMBER(Node, node, 0x40);
    GT_MEMBER(Ptr<float>, curve, 0x50);
    GT_MEMBER(float, other, 0x54);
    GT_MEMBER(Ptr<Vector>[2], pointers, 0x58);
};

template <typename F>
std::string thrown(F &&f) {
    try {
        f();
    } catch (const std::exception &e) {
        return e.what();
    }
    return "";
}

// Whether `what` ends the program: the checked form throws; the plain one touches memory that is not there.
template <typename F>
bool stops(F what) {
    std::fflush(nullptr);
    const pid_t child = fork();
    if (child == 0) {
        std::signal(SIGSEGV, SIG_DFL);
        try {
            what();
        } catch (const std::exception &) {
            _exit(1);
        }
        _exit(0);
    }
    int status = 0;
    waitpid(child, &status, 0);
    return WIFSIGNALED(status) ? WTERMSIG(status) == SIGSEGV : WEXITSTATUS(status) == 1;
}

GT_GLOBAL(u32, g_count, 0x08810000u);
GT_GLOBAL(float, g_speed, 0x08810004u);
GT_GLOBAL(gt::u8, g_flag, 0x08810008u);
GT_GLOBAL(gt::s16, g_step, 0x0881000Au);
GT_GLOBAL(Ptr<Node>, g_head, 0x0881000Cu);
GT_GLOBAL(Node, g_node, 0x08810010u);
GT_GLOBAL(u32, g_other, 0x08810020u);
GT_TABLE(float, table_curve, 0x08810030u);
GT_TABLE(gt::u8, text_name, 0x08810040u);

u32 word_of(Ptr<Node> node) { return node; }
u32 twice(u32 value) { return value * 2u; }

// The variables of the game, by name.
void test_globals(psprecomp::Runtime &rt) {
    auto &memory = rt.memory();
    g_count = 5u;
    g_count += 2u;
    g_other = g_count;
    check(memory.load32(0x08810000u) == 7u && g_count == 7u && twice(g_count) == 14u, "a variable of one word");
    check(memory.load32(0x08810020u) == 7u && static_cast<gt::s32>(g_other) == 7, "one copied to another");
    g_count |= 8u;
    g_count &= ~1u;
    check(g_count == 14u, "its bits");

    g_speed = 1.5f;
    g_speed *= 2.0f;
    check(memory.load32(0x08810004u) == 0x40400000u && g_speed == 3.0f && gt::bits(g_speed) == 0x40400000u, "a float, and its word");
    gt::bits(g_speed) = 0u;
    check(g_speed == 0.0f, "the word of a float, written");

    memory.store32(0x08810008u, 0xAAAAAAAAu);
    g_flag = 3u;
    g_step = -2;
    check(memory.load32(0x08810008u) == 0xFFFEAA03u && g_step < 0 && g_flag == 3u, "a byte and half a word");

    g_node->id = 9u;
    g_node->next = &g_node;
    g_head = &g_node;
    check(&g_node == 0x08810010u && g_head == 0x08810010u && g_head->id == 9u && g_head->next->next == g_head, "a struct, and a pointer to it");
    check(word_of(g_head) == 0x08810010u && (*g_head).id == 9u && (*g_node).id == 9u && g_head != 0u, "a pointer given to a function");
    g_other = 0x08810010u;
    const Ptr<Node> from_word = g_other;
    check(from_word->id == 9u && gt::pointer_cast<Entry>(g_head)->key == memory.load32(0x08810010u), "a pointer kept in a word, or seen as another");
    check(gt::game::hot::word(rt, &g_count) == 14u, "its address where a number is expected");

    constexpr Ptr<Entry> kFirst = gt::pointer_cast<Entry>(&g_node);
    constexpr u32 kNode = &g_node;
    check(kFirst == 0x08810010u && kNode == 0x08810010u, "an address that the compiler knows");

    table_curve[2u] = 4.0f;
    check(memory.load32(0x08810038u) == 0x40800000u && table_curve[2u] == 4.0f, "a table");
    memory.store32(0x08810040u, 0x00636261u);
    check(text_name[0u] == 'a' && text_name[2u] == 'c' && text_name == 0x08810040u, "a text");
}

} // namespace

int main() {
#ifdef GT_PLAIN_MEMORY
    {
        psprecomp::Runtime elsewhere;
        check(!thrown([&] { gt::use_memory(elsewhere.memory()); }).empty(), "a memory that is not in the window is refused");
    }
    const gt::GameWindow window;
    psprecomp::Runtime rt(window.ram(), window.video());
#else
    psprecomp::Runtime rt;
#endif
    auto &memory = rt.memory();
    gt::use_memory(memory);
    constexpr u32 base = 0x08900000u;
    const Ptr<Body> body = base;

#ifdef GT_PLAIN_MEMORY
    check(reinterpret_cast<std::uintptr_t>(&*body) == reinterpret_cast<std::uintptr_t>(window.base()) + base, "an object is at its address in the window");
#ifndef GT_POINTER_BASE
    check(reinterpret_cast<std::uintptr_t>(&*body) == base, "which is the address itself");
#endif
#endif
    static_assert(sizeof(Ptr<Body>) == 4u, "a pointer is four bytes, as on the console");
    static_assert(!std::is_convertible_v<Ptr<Body>, Ptr<Node>>, "a pointer to one struct is not a pointer to another");

    body->flag = 0xAB;
    check(memory.load8(base) == 0xABu && body->flag == 0xAB, "u8 at +0");
    memory.store8(base + 1u, 0xFEu);
    check(body->offset == -2, "s8 is signed");
    body->half = 0x1234;
    check(memory.load16(base + 2u) == 0x1234u, "u16 at +2");
    body->count = 0xDEADBEEFu;
    check(memory.load32(base + 4u) == 0xDEADBEEFu && body->count == 0xDEADBEEFu, "u32 at +4");
    body->ratio = 1.5f;
    check(memory.load32(base + 8u) == std::bit_cast<u32>(1.5f) && body->ratio == 1.5f, "float at +8");
    memory.store16(base + 0xEu, 0x8000u);
    check(body->signed_half == -32768, "s16 is signed");
    body->signed_word = -5;
    check(memory.load32(base + 0x14u) == 0xFFFFFFFBu && body->signed_word < 0, "s32 is signed");
    body->big_half = 0x1234;
    check(memory.load16(base + 0xCu) == 0x3412u && body->big_half == 0x1234, "be16 is swapped");
    body->big_word = 0x11223344u;
    check(memory.load32(base + 0x10u) == 0x44332211u && body->big_word == 0x11223344u, "be32 is swapped");

    body->position.y = 2.0f;
    check(memory.load32(base + 0x1Cu) == std::bit_cast<u32>(2.0f) && body->position.y == 2.0f, "a struct inside a struct");
    body->corners[1].z = 3.0f;
    check(memory.load32(base + 0x24u + 0xCu + 8u) == std::bit_cast<u32>(3.0f), "an array of structs");
    const u32 which = 3u;
    body->bytes[which] = 7;
    check(memory.load8(base + 0x3Fu) == 7u && body->bytes[3u] == 7, "an array of bytes with a variable index");

    body->other = body->ratio;
    check(memory.load32(base + 0x54u) == std::bit_cast<u32>(1.5f), "a field assigned from a field of the same kind copies the value");
    body->position.x = body->position.y;
    check(body->position.x == 2.0f, "and inside the same struct");
    body->count += 1u;
    check(body->count == 0xDEADBEF0u, "a compound assignment");
    body->count &= 0xFFFFu;
    check(body->count == 0xBEF0u, "and another");
    body->count |= 0x10000u;
    body->count ^= 0x30000u;
    body->count -= 0x20000u;
    check(body->count == 0xBEF0u, "or, exclusive or, minus");
    body->ratio *= 2.0f;
    body->ratio *= 0.5f;
    check(body->ratio == 1.5f, "times");
    const float larger = body->ratio < body->position.y ? body->position.y : body->ratio;
    check(larger == 2.0f, "two fields as the arms of a conditional");
    body->flag = 200;
    check(body->flag - 201 == -1, "a u8 is promoted as in C++");
    check(gt::bits(body->ratio) == 0x3FC00000u, "the bits of a float field");
    gt::bits(body->ratio) = 0x40000000u;
    check(body->ratio == 2.0f, "and written");
    body->position.y = 7.0f;
    gt::bits(body->ratio) = gt::bits(body->position.y);
    check(body->ratio == 7.0f && body->position.y == 7.0f, "the bits of one field into another");
    body->ratio = 2.0f;
    body->position.y = 2.0f;

    const Ptr<Node> first = base + 0x100u, second = base + 0x200u;
    body->node.next = first;
    first->next = second;
    second->id = 9;
    second->body = body;
    check(memory.load32(base + 0x44u) == base + 0x100u, "a pointer field holds the address");
    check(body->node.next->next->id == 9, "two pointer fields followed");
    check(body->node.next->next->body->count == 0xBEF0u, "back to the first struct, which was only declared");
    const Ptr<Node> copy = body->node.next;
    check(copy == first && copy != second && copy != 0u, "a pointer read from a field");
    body->node.next = 0u;
    check(!body->node.next && body->node.next == 0u, "a null pointer field");
    const u32 address = body;
    check(address == base && static_cast<u32>(first->next) == base + 0x200u, "a pointer where an address is expected");

    body->curve = base + 0x300u;
    body->curve[2u] = 4.0f;
    check(memory.load32(base + 0x308u) == std::bit_cast<u32>(4.0f) && *Ptr<float>(base + 0x308u) == 4.0f, "a pointer to floats");
    check(gt::address_of(body->corners[1]) == base + 0x30u, "the address of an element");
    check(gt::address_of(body->ratio) == base + 8u, "the address of a field");
    const Ptr<Vector> corner = gt::address_of(body->corners[1]);
    check(corner->z == 3.0f, "a pointer to the middle of a struct");
    body->pointers[1] = corner;
    check(body->pointers[1]->z == 3.0f, "an array of pointers");
    const Ptr<Ptr<Node>> link = gt::address_of(first->next);
    check(link == base + 0x104u && (*link)->id == 9, "the address of a pointer field");
    check(Ptr<Vector>(base + 0x24u)[1u].z == 3.0f, "a pointer as an array of structs");
    const Ptr<Node> cast = gt::pointer_cast<Node>(body);
    check(cast == base, "a cast that is written");

    Ptr<Vector> walk = gt::address_of(body->corners[0u]);
    ++walk;
    check(walk == base + 0x30u && walk++ == base + 0x30u && walk == base + 0x3Cu, "the next element, before and after");
    --walk;
    check(walk == base + 0x30u && (--walk)->x == body->corners[0u].x, "and the one before");
    Ptr<gt::u8> cursor = base + 0x3Cu;
    cursor += which;
    check(*cursor == 7 && *cursor++ == 7, "a pointer to bytes moves by bytes");
    cursor -= 2u;
    check(cursor == base + 0x3Eu, "and back");
    const Ptr<Node> nothing = nullptr;
    check(nothing == 0u && !nothing, "nullptr is address 0");
    gt::bits(body->ratio) = base + 0x200u;
    const Ptr<Node> from_a_float = gt::bits(body->ratio);
    check(from_a_float->id == 9, "a word of two uses: a float for some, a pointer for others");
    body->ratio = 2.0f;

    const Ptr<Body> uncached = base | 0x40000000u;
    check(uncached->flag == 200, "the uncached mirror of an address");
    const Ptr<Body> video = 0x04000100u;
    video->count = 77u;
    check(memory.load32(0x04000104u) == 77u && video->count == 77u, "video memory");

    const Ptr<Body> null = 0u;
    volatile u32 seen = 0u;  // a value that nobody uses is not read at all
    check(stops([&] { seen = null->count; }) && stops([&] { null->count = 1u; }), "a read or a write through a null pointer stops the game");
    check(!stops([&] { body->count = 1u; }), "and one through a good pointer does not");
#ifndef GT_PLAIN_MEMORY
    check(thrown([&] { (void)static_cast<gt::u8>(null->flag); }) == thrown([&] { (void)memory.load8(0u); }), "the same error as the access by address");
#endif
    // The access without a type.
    namespace st = gt::game::structured;
    st::put(rt, base + 0x400u, 0x80FF7F01u);
    check(memory.load32(base + 0x400u) == 0x80FF7F01u && st::word(rt, base + 0x400u) == 0x80FF7F01u, "a word");
    check(st::u8_at(rt, base + 0x402u) == 0xFFu && st::s8_at(rt, base + 0x402u) == -1 && st::s8_at(rt, base + 0x401u) == 0x7F, "a byte");
    check(st::u16_at(rt, base + 0x402u) == 0x80FFu && st::s16_at(rt, base + 0x402u) == -0x7F01, "a half");
    st::put8(rt, base + 0x400u, 0x1FFu);
    st::put16(rt, base + 0x402u, 0x12345u);
    check(memory.load32(base + 0x400u) == 0x23457FFFu, "only the bytes that are named are written");
    st::put_float(rt, base + 0x404u, 1.5f);
    check(memory.load32(base + 0x404u) == 0x3FC00000u && st::float_at(rt, base + 0x404u) == 1.5f, "a float");
    st::put(rt, base + 0x404u, 0x7FA00001u);
    st::put_float(rt, base + 0x408u, st::float_at(rt, base + 0x404u));
    check(memory.load32(base + 0x408u) == 0x7FA00001u, "a float that is no number keeps its bits");
    check(st::word(rt, (base + 0x404u) | 0x40000000u) == 0x7FA00001u && st::word(rt, 0x04000104u) == 77u, "without cache, and in the video memory");
    st::put_unaligned(rt, base + 0x40Du, 0x11223344u);
    check(st::unaligned_word(rt, base + 0x40Du) == 0x11223344u && memory.load8(base + 0x40Eu) == 0x33u, "a word at an odd address");
    check(stops([&] { seen = st::word(rt, 0x10u); }) && stops([&] { st::put(rt, 0x10u, 1u); }) && stops([&] { seen = st::word(rt, 0x0A000000u); }),
          "an access without memory stops the game");

    // An index is a number of 32 bits, like the address it is added to: 0xFFFFFFFF is the element before the first one.
    volatile u32 before = 0xFFFFFFFFu;
    memory.store32(base + 0x20u, 55u);
    check(static_cast<u32>(body->pointers[before]) == memory.load32(base + 0x54u) && gt::bits(body->corners[before].z) == 55u, "the element before the first of an array");
    body->bytes[before - 1u] = 9;
    check(memory.load8(base + 0x3Au) == 9u && gt::address_of(body->corners[before]) == base + 0x18u, "and what is written there");
    const Ptr<Body> last = 0x0A000000u - 0x10u;  // the pointer can be to something smaller than the struct says
    last->count = 78u;
    check(memory.load32(0x0A000000u - 0xCu) == 78u && last->count == 78u, "a struct that would end after the memory");

    // An empty list is a null pointer, and the game works out where its elements would be without reading them.
    const Ptr<Vector> none = 0u, past = 0x0A000000u, high = 0xFFFFFF00u;
    check(gt::address_of(none->x) == 0u && gt::address_of(none->z) == 8u && gt::address_of(none[3u].y) == 0x28u, "the address of a field of nothing");
    check(gt::address_of(past->x) == 0x0A000000u && gt::address_of(past->z) == 0x0A000008u, "and of one after the end of the memory");
    check(gt::address_of(high->z) == 0xFFFFFF08u, "and of one that is no address");

    const Ptr<Table> table = 0x08800100u;
    table->first.entries[1u].key = 5u;
    table->second.entries[1u].key = 6u;
    table->last = 7u;
    check(memory.load32(0x08800108u) == 5u && memory.load32(0x08800118u) == 6u && memory.load32(0x08800120u) == 7u, "structs that start with another struct");

    static_assert(gt::detail::fits(0x4u, 4u, 4u, 0x10u) && !gt::detail::fits(0xEu, 4u, 4u, 0x10u) && !gt::detail::fits(0x2u, 4u, 4u, 0x10u),
                  "a field outside its struct, or not aligned, does not compile");
    static_assert(gt::bytes_of<Body> == 0x80u && gt::bytes_of<Vector[2]> == 0x18u && gt::bytes_of<Ptr<Body>> == 4u);

    test_globals(rt);

    if (failures == 0) std::puts("typed_memory: all tests passed");
    return failures == 0 ? 0 : 1;
}
