#include <opxy/extension.hpp>
#include <opxy/split_keyboard.hpp>

namespace opxy { namespace extensions { namespace tape_punch_split {
namespace {
const unsigned char owner = 0;
bool installed = false;

void context(const Context&) {
    if (installed) return;
    auto configuration = split_keyboard::default_configuration();
    installed = split_keyboard::install(&owner, configuration);
}
}
extern constexpr Hooks hooks = Hooks().with_context(context);
}}}
