#include <iostream>

#include "version.h"

int main() {
    std::cout << felis::engine_name() << ' ' << felis::engine_version() << '\n';
    return 0;
}
