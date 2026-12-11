#pragma once

#include <string_view>

namespace felis {

// the name the engine gives after "id name" in UCI
std::string_view engine_name();

// the project version from CMakeLists.txt, e.g. "0.1.0"
std::string_view engine_version();

} // namespace felis
