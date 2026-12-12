#include "felis/version.h"

namespace felis {

std::string_view engine_name() {
    return "Felis";
}

std::string_view engine_version() {
    return FELIS_VERSION; // set by CMakeLists.txt
}

} // namespace felis
