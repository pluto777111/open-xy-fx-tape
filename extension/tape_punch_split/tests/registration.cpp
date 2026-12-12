#include <opxy/split_keyboard.hpp>
#include <cstdlib>
#include <cstdio>

namespace {
unsigned registrations = 0;
}

bool opxy::split_keyboard::install(const void* owner, const Configuration& configuration) {
    if (!owner || configuration.first_input_pitch != 53) std::exit(1);
    for (opxy::u32 i = 0; i < key_count; ++i) {
        const auto b = configuration.keys[i];
        // Punch-in keys play stock's Punch-in pitches 101..112; Tape starts at
        // its first 16th at normal pitch (tape_first_pitch, 69).
        const opxy::u32 pitch = i < 12 ? punch_first_pitch + i : tape_first_pitch + i % 12;
        if (b.track != (i < 12 ? punch_track : tape_track) || b.pitch != pitch)
            std::exit(1);
    }
    ++registrations;
    return true;
}

#include "../extension.cpp"

int main() {
    const opxy::extensions::Context context = {};
    const auto& hooks = opxy::extensions::tape_punch_split::hooks;
    hooks.context(context);
    hooks.context(context);
    if (registrations != 1) return 1;
    std::puts("PASS: extension registers the split map once");
}
