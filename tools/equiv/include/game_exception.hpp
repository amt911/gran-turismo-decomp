// What the solver and the random inputs see of host/game_exception.hpp: nothing is thrown in a case, so the body is all there is.
#pragma once

#include "direct_call.hpp"

#include <cstdint>
#include <utility>

namespace gt {

constexpr std::uint32_t kUnwinderRaise = 0x08B758A4u, kUnwinderRaiseAgain = 0x08B75B04u;
constexpr bool exceptions_in_cpp = false;

template <typename Body, typename Handler>
auto catching(Game &, Body &&body, Handler &&) -> decltype(body()) { return std::forward<Body>(body)(); }

template <typename CleanUp>
struct OnException {
    explicit OnException(CleanUp) {}
    ~OnException() {}
};

} // namespace gt
