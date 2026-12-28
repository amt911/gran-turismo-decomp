// Pointers and structs over the game's memory (docs/superpowers/specs/2026-12-27-typed-memory-design.md).
//
// The game's objects stay where the PSP has them, so a pointer is an address of four bytes. A struct is declared once:
//
//     GT_STRUCT_DECLARE(Wheel);
//     GT_STRUCT(Wheel, 0x120) {
//         GT_STRUCT_BEGIN(Wheel, 0x120)
//         GT_MEMBER(float, load, 0x14);
//         GT_MEMBER(Ptr<Engine>, engine, 0x20);
//         GT_MEMBER(Vector[4], corners, 0x40);
//     };
//
// and used as in C++: `wheel->load = 2.0f; wheel->engine->torque; wheel->corners[i].x`. A Ptr<T> converts to and from the address, so
// typed and untyped code live together; to see an object as another struct write `pointer_cast<Other>(p)`.
//
// The declaration has two forms. Checked (the default): each access goes through GuestMemory, like `word(game, address)`; the gate and the
// comparisons use it. Plain (GT_PLAIN_MEMORY): a C++ struct at its address, which is an address of this program too (gt/game_memory.hpp). It needs
// -fno-strict-aliasing (untyped code reads the same bytes) and -fno-delete-null-pointer-checks (the game works out the address of a field of a
// null pointer), and stores do not reach the write watch of the comparisons. A pointer to no memory stops the program when it is read or
// written, not before, as in the checked form.
//
// In the checked form a field is a reference to memory, not its value: `auto x = p->load;` does not compile, write the type.
#pragma once

#include "gt/game_memory.hpp"

#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace gt {

using u8 = std::uint8_t;
using s8 = std::int8_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

template <typename T>
struct Ptr;
template <typename T, u32 Address>
struct Global;  // gt/globals.hpp

namespace detail {

template <typename V>
constexpr V other_endian(V value) {
    return static_cast<V>(sizeof(V) == 2u ? __builtin_bswap16(static_cast<u16>(value)) : __builtin_bswap32(value));
}

<<<<<<< HEAD

=======
>>>>>>> feat/native-memory-stack
// A word and a float: C++ converts the number, and what the game's code means is the same bits (`bits(p->speed) = 0x3F000000u;`). The compiler has
// warnings for it, but none for a constant, nor for a comparison with 0u, which -0.0 passes. A field says in `gt_number` which kind it is.
template <typename V, typename Of>
concept OtherKind = std::is_arithmetic_v<V> && std::floating_point<V> != std::floating_point<Of>;
template <typename V, typename F>
concept OtherKindFor = std::is_arithmetic_v<V> && requires { typename F::gt_number; } && OtherKind<V, typename F::gt_number>;
template <typename F, OtherKindFor<F> V> bool operator==(const F &, V) = delete;
template <typename F, OtherKindFor<F> V> auto operator<=>(const F &, V) = delete;
template <typename F, OtherKindFor<F> V> float operator+(const F &, V) = delete;
template <typename F, OtherKindFor<F> V> float operator+(V, const F &) = delete;
template <typename F, OtherKindFor<F> V> float operator-(const F &, V) = delete;
template <typename F, OtherKindFor<F> V> float operator-(V, const F &) = delete;
template <typename F, OtherKindFor<F> V> float operator*(const F &, V) = delete;
template <typename F, OtherKindFor<F> V> float operator*(V, const F &) = delete;
template <typename F, OtherKindFor<F> V> float operator/(const F &, V) = delete;
template <typename F, OtherKindFor<F> V> float operator/(V, const F &) = delete;

// A number the game stores big-endian. In the plain form it is the field itself.
template <typename V>
struct BigEndian {
    V stored;
    operator V() const { return other_endian(stored); }
    BigEndian &operator=(V value) {
        stored = other_endian(value);
        return *this;
    }
};

template <typename T>
concept Number = std::integral<T> || std::same_as<T, float>;

template <typename T>
struct Shape {  // of a struct: its declaration says the size
    static constexpr u32 bytes = T::gt_bytes;
    static constexpr u32 alignment = bytes % 4u == 0u ? 4u : bytes % 2u == 0u ? 2u : 1u;
};
template <Number T>
struct Shape<T> {
    static constexpr u32 bytes = sizeof(T), alignment = sizeof(T);
};
template <typename V>
struct Shape<BigEndian<V>> : Shape<V> {};
template <typename T>
struct Shape<Ptr<T>> : Shape<u32> {};
template <typename T, std::size_t N>
struct Shape<T[N]> {
    static constexpr u32 bytes = Shape<T>::bytes * static_cast<u32>(N), alignment = Shape<T>::alignment;
};

constexpr bool fits(u32 offset, u32 bytes, u32 alignment, u32 total) {
    return offset % alignment == 0u && bytes <= total && offset <= total - bytes;
}

}  // namespace detail

using be16 = detail::BigEndian<u16>;
using be32 = detail::BigEndian<u32>;

template <typename T>
inline constexpr u32 bytes_of = detail::Shape<T>::bytes;

#define GT_MEMBER_CHECK(T, name, offset)                                                                            \
    static_assert(::gt::detail::fits(offset, ::gt::bytes_of<T>, ::gt::detail::Shape<T>::alignment, gt_bytes),       \
                  "the field " #name " is outside its struct or not aligned")

#ifndef GT_PLAIN_MEMORY
// ---- Checked: a field knows its address and reads or writes it through GuestMemory. ----

inline void use_memory(psprecomp::GuestMemory &memory) { detail::memory = &memory; }

namespace detail {

template <typename T, u32 Offset>
struct Field;

template <typename T>
T load(u32 address) {
    if constexpr (std::same_as<T, float>) return std::bit_cast<float>(memory->load32(address));
    else if constexpr (sizeof(T) == 1u) return static_cast<T>(memory->load8(address));
    else if constexpr (sizeof(T) == 2u) return static_cast<T>(memory->load16(address));
    else return static_cast<T>(memory->load32(address));
}
template <typename T>
void store(u32 address, T value) {
    if constexpr (std::same_as<T, float>) memory->store32(address, std::bit_cast<u32>(value));
    else if constexpr (sizeof(T) == 1u) memory->store8(address, static_cast<u8>(value));
    else if constexpr (sizeof(T) == 2u) memory->store16(address, static_cast<u16>(value));
    else memory->store32(address, static_cast<u32>(value));
}

<<<<<<< HEAD
=======

>>>>>>> feat/native-memory-stack
// What reads and writes have in common: Self says load() and store().
template <typename Self, typename V>
struct Access {
    using gt_number = V;
    operator V() const { return self().get(); }
    const Self &operator+=(V value) const { return self().set(static_cast<V>(self().get() + value)); }
    const Self &operator-=(V value) const { return self().set(static_cast<V>(self().get() - value)); }
    const Self &operator*=(V value) const { return self().set(static_cast<V>(self().get() * value)); }
    const Self &operator&=(V value) const requires std::integral<V> { return self().set(static_cast<V>(self().get() & value)); }
    const Self &operator|=(V value) const requires std::integral<V> { return self().set(static_cast<V>(self().get() | value)); }
    const Self &operator^=(V value) const requires std::integral<V> { return self().set(static_cast<V>(self().get() ^ value)); }

private:
    const Self &self() const { return static_cast<const Self &>(*this); }
};

template <Number T, u32 Offset>
struct Field<T, Offset> : Access<Field<T, Offset>, T> {
    u32 object;
    explicit constexpr Field(u32 at) : object(at) {}
    Field(const Field &) = delete;
    T get() const { return load<T>(object + Offset); }
    const Field &set(T value) const {
        store<T>(object + Offset, value);
        return *this;
    }
    const Field &operator=(T value) const { return set(value); }
    template <OtherKind<T> N> const Field &operator=(N) const = delete;
    Ptr<T> operator&() const { return object + Offset; }
    const Field &operator=(const Field &other) const { return set(other.get()); }
};

template <typename V, u32 Offset>
struct Field<BigEndian<V>, Offset> : Access<Field<BigEndian<V>, Offset>, V> {
    u32 object;
    explicit constexpr Field(u32 at) : object(at) {}
    Field(const Field &) = delete;
    V get() const { return other_endian(load<V>(object + Offset)); }
    const Field &set(V value) const {
        store<V>(object + Offset, other_endian(value));
        return *this;
    }
    const Field &operator=(V value) const { return set(value); }
    Ptr<BigEndian<V>> operator&() const { return object + Offset; }
    const Field &operator=(const Field &other) const { return set(other.get()); }
};

template <typename T, u32 Offset>
struct Field<Ptr<T>, Offset> {
    u32 object;
    explicit constexpr Field(u32 at) : object(at) {}
    Field(const Field &) = delete;
    Ptr<T> get() const { return load<u32>(object + Offset); }
    operator Ptr<T>() const { return get(); }
    operator u32() const { return load<u32>(object + Offset); }
    auto operator->() const { return get().operator->(); }
    decltype(auto) operator*() const { return *get(); }
    decltype(auto) operator[](u32 index) const { return get()[index]; }
    Ptr<Ptr<T>> operator&() const { return object + Offset; }
    const Field &operator=(Ptr<T> value) const {
        store<u32>(object + Offset, value.address);
        return *this;
    }
    const Field &operator=(const Field &other) const { return *this = other.get(); }
};

template <typename T, u32 Offset>
struct Member {
    using type = typename T::template gt_at<Offset>;
};
template <typename T, u32 Offset>
    requires requires { sizeof(Field<T, Offset>); }
struct Member<T, Offset> {
    using type = Field<T, Offset>;
};
template <typename T, std::size_t N, u32 Offset>
struct Member<T[N], Offset> {
    struct type {
        u32 object;
        auto operator[](u32 index) const { return typename Member<T, 0u>::type{object + Offset + index * bytes_of<T>}; }
    };
};

}  // namespace detail

template <typename T>
struct Ptr {
    u32 address;

    Ptr() = default;
    template <std::integral V>
    constexpr Ptr(V at) : address(static_cast<u32>(at)) {}
    template <u32 Offset>
    Ptr(const detail::Field<u32, Offset> &at) : address(at) {}
    template <u32 At>
    Ptr(const Global<u32, At> &variable) : address(variable) {}
    constexpr Ptr(std::nullptr_t) : address(0u) {}
    constexpr operator u32() const { return address; }

    auto operator->() const {
        struct Arrow {
            typename detail::Member<T, 0u>::type object;
            const auto *operator->() const { return std::addressof(object); }
        };
        return Arrow{typename detail::Member<T, 0u>::type{address}};
    }
    auto operator*() const { return typename detail::Member<T, 0u>::type{address}; }
    auto operator[](u32 index) const { return typename detail::Member<T, 0u>::type{address + index * bytes_of<T>}; }
    Ptr &operator++() {  // the next object
        address += bytes_of<T>;
        return *this;
    }
    Ptr &operator--() {
        address -= bytes_of<T>;
        return *this;
    }
    Ptr operator++(int) {
        const Ptr before = *this;
        ++*this;
        return before;
    }
    Ptr &operator+=(u32 bytes) requires(bytes_of<T> == 1u) {  // for others it could be read as a number of objects
        address += bytes;
        return *this;
    }
    Ptr &operator-=(u32 bytes) requires(bytes_of<T> == 1u) {
        address -= bytes;
        return *this;
    }
};

template <typename T, u32 Offset>
Ptr<T> address_of(const detail::Field<T, Offset> &field) {
    return field.object + Offset;
}
template <typename View>
Ptr<typename View::gt_type> address_of(const View &object) {
    return object.gt_object + View::gt_offset;
}

// The word that holds a float: `bits(p->speed)` reads it, `bits(p->speed) = 0u;` writes it.
template <u32 Offset>
detail::Field<u32, Offset> bits(const detail::Field<float, Offset> &field) {
    return detail::Field<u32, Offset>{field.object};
}

#define GT_STRUCT_DECLARE(Name) struct Name
#define GT_STRUCT(Name, bytes)                          \
    template <::gt::u32 GtOffset>                       \
    union Name##_at;                                    \
    struct Name {                                       \
        static constexpr ::gt::u32 gt_bytes = bytes;    \
        template <::gt::u32 GtOffset>                   \
        using gt_at = Name##_at<GtOffset>;              \
    };                                                  \
    template <::gt::u32 GtOffset>                       \
    union Name##_at
#define GT_STRUCT_BEGIN(Name, bytes)                                         \
    ::gt::u32 gt_object;                                                     \
    using gt_type = Name;                                                    \
    static constexpr ::gt::u32 gt_bytes = bytes, gt_offset = GtOffset;        \
    ::gt::Ptr<Name> operator&() const { return gt_object + GtOffset; }
#define GT_MEMBER(T, name, offset)     \
    GT_MEMBER_CHECK(T, name, offset);  \
    typename ::gt::detail::Member<T, GtOffset + (offset)>::type name

#else
// ---- Plain: a struct over the memory. ----

static_assert(std::endian::native == std::endian::little, "the plain form reads the memory as the PSP stores it");

namespace detail {

template <typename T>
T *host(u32 address) {
    static_assert(sizeof(T) == bytes_of<T>, "a struct whose fields do not add up to its size");
    return reinterpret_cast<T *>(place(address));
}

// What is before a field. Of no bytes it is empty, and two empty objects of one type may not share an address: each struct has its own type.
template <u32 Bytes, typename Of>
struct Gap {
    u8 unknown[Bytes];
};
template <typename Of>
struct Gap<0u, Of> {};

template <typename T>
struct Stored;  // how a field of type T is kept

// The word that holds a float.
struct Bits {
    float *field;
    operator u32() const { return std::bit_cast<u32>(*field); }
    const Bits &operator=(u32 value) const {
        std::memcpy(field, &value, sizeof(value));
        return *this;
    }
    Bits(float *at) : field(at) {}
    Bits(const Bits &) = default;
    const Bits &operator=(const Bits &other) const { return *this = static_cast<u32>(other); }  // the word, not which field it is
};

}  // namespace detail

inline void use_memory(psprecomp::GuestMemory &memory) {
    constexpr u32 kRam = 0x08000000u, kVideo = 0x04000000u;
    const auto ram = reinterpret_cast<std::uintptr_t>(memory.raw_pointer(kRam, 1u)), video = reinterpret_cast<std::uintptr_t>(memory.raw_pointer(kVideo, 1u));
#ifdef GT_POINTER_BASE
    const std::uintptr_t window = ram - kRam;
#else
    constexpr std::uintptr_t window = 0u;
#endif
    if (ram != window + kRam || video != window + kVideo)
        throw std::runtime_error("the game's memory is not at its addresses: the runtime needs the memory of a gt::GameWindow");
    detail::memory = &memory;
#ifdef GT_POINTER_BASE
    detail::window = window;
#endif
}

template <typename T>
struct Ptr {
    u32 address;

    Ptr() = default;
    template <std::integral V>
    constexpr Ptr(V at) : address(static_cast<u32>(at)) {}
    template <u32 At>
    Ptr(const Global<u32, At> &variable) : address(variable) {}
    constexpr Ptr(std::nullptr_t) : address(0u) {}
    Ptr(const detail::Bits &at) : address(at) {}
    template <typename Object>
        requires std::same_as<Object, typename detail::Stored<T>::type>
    Ptr(const Object *object) : address(static_cast<u32>(reinterpret_cast<std::uintptr_t>(object) - detail::window)) {}
    constexpr operator u32() const { return address; }

    T *operator->() const { return detail::host<T>(address); }
    T &operator*() const { return *detail::host<T>(address); }
    T &operator[](u32 index) const { return *detail::host<T>(address + index * bytes_of<T>); }
    Ptr &operator++() {  // the next object
        address += bytes_of<T>;
        return *this;
    }
    Ptr &operator--() {
        address -= bytes_of<T>;
        return *this;
    }
    Ptr operator++(int) {
        const Ptr before = *this;
        ++*this;
        return before;
    }
    Ptr &operator+=(u32 bytes) requires(bytes_of<T> == 1u) {  // for others it could be read as a number of objects
        address += bytes;
        return *this;
    }
    Ptr &operator-=(u32 bytes) requires(bytes_of<T> == 1u) {
        address -= bytes;
        return *this;
    }
};

template <typename T>
Ptr<T> address_of(const T &object) {
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(&object) - detail::window);
}

inline detail::Bits bits(float &field) { return detail::Bits{&field}; }

namespace detail {

// A pointer inside a struct: a Ptr<T> without constructors, which an unnamed struct may not have.
template <typename T>
struct Link {
    u32 address;
    operator Ptr<T>() const { return address; }
    operator u32() const { return address; }
    T *operator->() const { return host<T>(address); }
    T &operator*() const { return *host<T>(address); }
    T &operator[](u32 index) const { return Ptr<T>(address)[index]; }
    Link &operator=(Ptr<T> value) {
        address = value.address;
        return *this;
    }
};

template <typename T>
struct Stored {
    using type = T;
};
template <typename T>
struct Stored<Ptr<T>> {
    using type = Link<T>;
};
// An array inside a struct. An index is a number of 32 bits, like the address it is added to: with 0xFFFFFFFF the game reads the element before
// the first one.
template <typename T, std::size_t N>
struct Row {
    T first[N];
    T &operator[](u32 index) { return *reinterpret_cast<T *>(reinterpret_cast<u8 *>(this) + static_cast<s32>(index * static_cast<u32>(sizeof(T)))); }
    const T &operator[](u32 index) const { return const_cast<Row &>(*this)[index]; }
};
template <typename T, std::size_t N>
struct Stored<T[N]> {
    using type = Row<typename Stored<T>::type, N>;
};

}  // namespace detail

template <typename T>
Ptr<Ptr<T>> address_of(const detail::Link<T> &field) {
    return static_cast<u32>(address_of(field.address));
}

#define GT_STRUCT_DECLARE(Name) union Name
#define GT_STRUCT(Name, bytes) union alignas((bytes) % 4u == 0u ? 4u : (bytes) % 2u == 0u ? 2u : 1u) Name
#define GT_STRUCT_BEGIN(Name, bytes)                \
    using gt_self = Name;                           \
    static constexpr ::gt::u32 gt_bytes = bytes;    \
    ::gt::u8 gt_whole[bytes];
#define GT_MEMBER(T, name, offset)                                \
    GT_MEMBER_CHECK(T, name, offset);                             \
    __extension__ struct {                                        \
        [[no_unique_address]] ::gt::detail::Gap<offset, gt_self> gt_gap_##name; \
        typename ::gt::detail::Stored<T>::type name;              \
    }

#endif

// The same address seen as a pointer to another struct.
template <typename To, typename From>
    requires(!std::integral<From>)  // a pointer, or a field that is one
constexpr Ptr<To> pointer_cast(const From &pointer) {
    return static_cast<u32>(pointer);
}
#ifdef GT_PLAIN_MEMORY
template <typename To, typename From>
Ptr<To> pointer_cast(From *object) {  // the address of a local variable (gt/locals.hpp)
    return static_cast<u32>(address_of(*object));
}
#endif

}  // namespace gt
