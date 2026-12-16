#include "../display.cpp"
#include <cstdio>
#include <cstring>

namespace {
opxy::i32 mode = 1, mask = 0x42;

bool check(bool valid, const char* description) {
    if (!valid) std::fprintf(stderr, "FAIL: %s\n", description);
    return valid;
}
}

extern "C" opxy::i32 sdk_control_display(opxy::u32 index) {
    return index == 0 ? mode : mask;
}

int main() {
    using namespace omnifilterrel;
    omnifilterrel::Frame frame{};
    DisplayState state{};
    opxy::draw::Input input{};
    input.parameters[0] = 0x40000000 + (1 << 20);
    input.parameters[1] = 0x60000000;
    input.parameters[2] = 0x20000000;
    input.parameters[3] = full;
    display(state, input, frame);
    bool ok = check(opxy::draw::valid(frame) && !std::strcmp(frame.header[0], "0%") &&
                    !std::strcmp(frame.header[1], "+50%") && !std::strcmp(frame.header[2], "-50%") &&
                    !std::strcmp(frame.header[3], "+100%"), "signed and neutral labels");
    ok &= check(!std::strcmp(frame.texts[0].chars, "Tracks - 2 - - - - 7 -"), "routing overview");
    mode = 2;
    display(state, input, frame);
    ok &= check(!std::strcmp(frame.header[0], "1 OFF") && !std::strcmp(frame.header[1], "2 ON"),
                "encoder labels for tracks 1-4");
    mode = 3;
    display(state, input, frame);
    ok &= check(!std::strcmp(frame.header[0], "5 OFF") && !std::strcmp(frame.header[2], "7 ON"),
                "encoder labels for tracks 5-8");
    return ok ? 0 : 1;
}
