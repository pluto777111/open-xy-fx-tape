#include "relative.h"
#include <opxy/track_control.hpp>

namespace omnifilterrel {
using opxy::u8;
namespace ctl = opxy::control;

struct alignas(4) ControlState {
    u8 tracks;
    u8 page;
};

inline void control_reset(ControlState& state) { state = {0xff, 1}; }

inline u32 control_save(const ControlState& state, u8* data, u32 capacity) {
    if (capacity < 2) return 0;
    data[0] = 1;
    data[1] = state.tracks;
    return 2;
}

inline void control_load(ControlState& state, const u8* data, u32 size) {
    control_reset(state);
    if (size == 2 && data[0] == 1) state.tracks = data[1];
}

inline void control(ControlState& state, const ctl::Input& input, ctl::Overlay& overlay) {
    if (input.page_key >= 1 && input.page_key <= 3) state.page = input.page_key;
    if (state.page > 1) {
        overlay.own_turns = 1;
        const u32 start = state.page == 2 ? 0 : 4;
        for (u32 i = 0; i < input.turn_count; ++i) {
            const ctl::Turn turn = input.turns[i];
            if (turn.slot >= 4) continue;
            const u8 bit = static_cast<u8>(1u << (start + turn.slot));
            if (turn.direction == 0) state.tracks ^= bit;
            else if (turn.direction > 0) state.tracks |= bit;
            else state.tracks &= static_cast<u8>(~bit);
        }
    }
    overlay.display[0] = state.page;
    overlay.display[1] = state.tracks;

    const i32* values = input.values[input.track];
    // The stock release word increases as the release time gets shorter.
    const i32 offsets[] = {offset_percent(values[0]), offset_percent(values[1]),
                           offset_percent(values[2]), -offset_percent(values[3])};
    constexpr u32 parameters[] = {16, 17, 8, 11};
    for (u32 knob = 0; knob < 4; ++knob) {
        if (!offsets[knob]) continue;
        const u32 parameter = parameters[knob];
        for (u32 track = 0; track < ctl::tracks; ++track) {
            if (!(state.tracks & (1u << track))) continue;
            const i32 own = input.values[track][parameter];
            const i32 value = offset_from(own, offsets[knob]);
            if (value != own) ctl::add(overlay, track, parameter, value);
        }
    }
}
}
