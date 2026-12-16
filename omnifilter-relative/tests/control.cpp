#include "../control.cpp"
#include <cstdio>

using namespace omnifilterrel;
namespace {
ctl::Input input{};
ctl::Overlay overlay{};
ControlState state;

void tick(u32 page = 0) {
    input.page_key = page;
    overlay = {};
    control(state, input, overlay);
    input.turn_count = 0;
}

bool check(bool condition, const char* description) {
    if (!condition) std::fprintf(stderr, "FAIL: %s\n", description);
    return condition;
}
}

int main() {
    constexpr i32 middle = 0x40000000;
    input.track = 11;
    for (u32 i = 0; i < 4; ++i) input.values[11][i] = middle;
    for (u32 track = 0; track < ctl::tracks; ++track) {
        input.values[track][16] = 0x10000000 + static_cast<i32>(track) * 0x02000000;
        input.values[track][11] = middle;
    }
    control_reset(state);
    tick(1);
    bool ok = check(overlay.count == 0, "four zeros leave all words unchanged");
    input.values[11][0] += 1 << 20;
    tick();
    ok &= check(overlay.count == 0, "values displayed as zero are neutral");
    tick(2);
    input.turns[0] = {1, 0, 0};
    input.turns[1] = {0, 0, -1};
    input.turns[2] = {2, 0, -1};
    input.turns[3] = {3, 0, -1};
    input.turn_count = 4;
    tick();
    tick(3);
    for (u32 i = 0; i < 4; ++i) input.turns[i] = {static_cast<u8>(i), 0, -1};
    input.turn_count = 4;
    tick();
    ok &= check(state.tracks == 0 && overlay.own_turns, "click and counterclockwise remove tracks");
    input.turns[0] = {2, 0, 1};
    input.turn_count = 1;
    tick();
    ok &= check(state.tracks == 0x40, "M3 encoder 3 enables track 7");
    tick(1);
    ok &= check(!overlay.own_turns, "M1 releases encoders to the parameter page");
    input.values[11][0] = 0x60000000;
    input.values[11][3] = full;
    tick();
    ok &= check(overlay.count == 2 &&
                overlay.entries[0].track == 6 && overlay.entries[0].index == 16 &&
                overlay.entries[0].value == offset_from(input.values[6][16], 50) &&
                overlay.entries[1].track == 6 && overlay.entries[1].index == 11 &&
                overlay.entries[1].value == 0, "relative cutoff and longer release affect only track 7");
    input.values[6][16] = 0x20000000;
    tick();
    ok &= check(overlay.entries[0].value == offset_from(0x20000000, 50), "a changing base is followed");
    input.values[11][0] = 0;
    tick();
    ok &= check(overlay.entries[0].value == 0, "full negative reaches the low endpoint");
    input.values[11][0] = full;
    tick();
    ok &= check(overlay.entries[0].value == full, "full positive reaches the high endpoint");
    input.values[11][0] = input.values[11][3] = middle;
    tick();
    ok &= check(overlay.count == 0, "returning to zero releases all overrides");
    u8 saved[2];
    const u32 size = control_save(state, saved, sizeof saved);
    control_load(state, nullptr, 0);
    ok &= check(state.tracks == 0xff, "projects without settings start with all tracks selected");
    control_load(state, saved, size);
    ok &= check(state.tracks == 0x40 && state.page == 1, "saved targeting round-trips");
    return ok ? 0 : 1;
}
