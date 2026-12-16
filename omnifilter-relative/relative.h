#pragma once
#include <opxy/q31.hpp>

namespace omnifilterrel {
using opxy::i32;
using opxy::u32;
constexpr i32 full = opxy::q31::maximum;

// Convert the stock Q31 knob to the same whole percent the screen shows.
// Q15 precision keeps the conversion within 32 bits.
inline i32 offset_percent(i32 knob) {
    const i32 delta = (knob >> 16) - 16384;
    const i32 distance = delta < 0 ? -delta : delta;
    const i32 percent = (distance * 100 + 8192) / 16384;
    return delta < 0 ? -percent : percent;
}

inline i32 offset_from(i32 base, i32 percent) {
    const i32 edge = percent < 0 ? 0 : full;
    const i32 amount = percent < 0 ? -percent : percent;
    const i32 span = edge - base;
    return base + (span / 100) * amount + (span % 100) * amount / 100;
}
}
