#include "display.h"
#include "relative.h"
#include <opxy/track_control.hpp>

namespace omnifilterrel {
using namespace opxy::draw;

inline void display_reset(DisplayState& state) { state.unused = 0; }

inline void display(DisplayState&, const Input& input, Frame& frame) {
    place(frame, 0, 310 * unit, 150 * unit, unit, 0, keep);
    const i32 page = opxy::control::from_control(0);
    const u32 targets = page ? static_cast<u32>(opxy::control::from_control(1)) : 0xff;
    char summary[] = "Tracks 1 2 3 4 5 6 7 8";
    for (u32 track = 0; track < 8; ++track)
        if (!(targets & (1u << track))) summary[7 + track * 2] = '-';
    if (page > 1) {
        for (u32 encoder = 0; encoder < 4; ++encoder) {
            const u32 track = encoder + (page == 3 ? 4 : 0);
            char label[] = "1 OFF";
            label[0] += track;
            if (targets & (1u << track)) {
                label[3] = 'N';
                label[4] = 0;
            }
            header(frame, encoder, label);
        }
    } else {
        for (u32 encoder = 0; encoder < 4; ++encoder) {
            i32 value = offset_percent(input.parameters[encoder]);
            char label[header_capacity];
            u32 n = 0;
            if (value < 0) { label[n++] = '-'; value = -value; }
            else if (value) label[n++] = '+';
            if (value == 100) label[n++] = '1';
            if (value >= 10) label[n++] = '0' + (value / 10) % 10;
            label[n++] = '0' + value % 10;
            label[n++] = '%';
            label[n] = 0;
            header(frame, encoder, label);
        }
    }
    text(frame, 0, 154 * unit, 189 * unit, unit, page > 1 ? "Click encoders / M1" : summary);
}
}
