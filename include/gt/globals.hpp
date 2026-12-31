#pragma once
// The variables, texts and tables of the game, by name:
//     GT_GLOBAL(u32, g_adhoc_scan_state, 0x08D69174u);          // g_adhoc_scan_state += 1u;   if (g_adhoc_scan_state == 0u) ...   &g_adhoc_scan_state is a Ptr<u32>
//     GT_GLOBAL(Object_08B85EB8, g_global_manager, 0x08CFFAACu);  // g_global_manager->f0 = 1u;
//     GT_TABLE(u8, text_08C87C78, 0x08C87C78u);         // a text, or any row whose length nobody says: its address, as in C
// They have no storage here: a name is where the variable is in the game's memory, and what is there at the start comes from the player's
// own copy of the game. The declarations are generated (tools/globals.py) in include/gt/globals/.
#include "gt/memory.hpp"

namespace gt {
namespace detail {

template <typename T, u32 Address>
struct GlobalPlace {
    constexpr Ptr<T> operator&() const { return Address; }
    decltype(auto) operator*() const { return *Ptr<T>(Address); }
};

}  // namespace detail

template <typename T, u32 Address>
struct Global : detail::GlobalPlace<T, Address> {  // a struct
    auto operator->() const { return Ptr<T>(Address).operator->(); }
};

template <detail::Number T, u32 Address>
struct Global<T, Address> : detail::GlobalPlace<T, Address> {
    using gt_number = T;
    operator T() const { return **this; }
    const Global &operator=(T value) const { return **this = value, *this; }
    template <detail::OtherKind<T> N> const Global &operator=(N) const = delete;
    const Global &operator+=(T value) const { return **this += value, *this; }
    const Global &operator-=(T value) const { return **this -= value, *this; }
    const Global &operator*=(T value) const { return **this *= value, *this; }
    const Global &operator&=(T value) const requires std::integral<T> { return **this &= value, *this; }
    const Global &operator|=(T value) const requires std::integral<T> { return **this |= value, *this; }
    const Global &operator^=(T value) const requires std::integral<T> { return **this ^= value, *this; }
};

template <typename T, u32 Address>
struct Global<Ptr<T>, Address> : detail::GlobalPlace<Ptr<T>, Address> {
    operator Ptr<T>() const { return *Ptr<Ptr<T>>(Address); }
    operator u32() const { return static_cast<Ptr<T>>(*this).address; }
    auto operator->() const { return static_cast<Ptr<T>>(*this).operator->(); }
    decltype(auto) operator*() const { return *static_cast<Ptr<T>>(*this); }
    decltype(auto) operator[](u32 index) const { return static_cast<Ptr<T>>(*this)[index]; }
    const Global &operator=(Ptr<T> value) const { return *Ptr<Ptr<T>>(Address) = value, *this; }
};

template <u32 Address>
decltype(auto) bits(const Global<float, Address> &variable) {
    return bits(*variable);
}

#define GT_GLOBAL(T, name, address)                                                                             \
    static_assert((address) % ::gt::detail::Shape<T>::alignment == 0u, "the variable " #name " is not aligned"); \
    inline constexpr ::gt::Global<T, address> name {}
#define GT_TABLE(T, name, address) inline constexpr ::gt::Ptr<T> name = address

}  // namespace gt
