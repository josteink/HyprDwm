#pragma once

#include <vector>

#include "ConfigValues.hpp"

namespace Config::Values {
    // Fork-specific (downstream) config values. Keeping them in one place and
    // appending them from getConfigValues() avoids editing the large upstream
    // config value list, which is a common source of rebase conflicts.
    void appendForkValues(std::vector<SP<IValue>>& values);
}
