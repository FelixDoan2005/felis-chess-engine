#include <gtest/gtest.h>

#include "felis/version.h"

TEST(Version, EngineNameIsFelis) {
    EXPECT_EQ(felis::engine_name(), "Felis");
}

TEST(Version, VersionIsNotEmpty) {
    EXPECT_FALSE(felis::engine_version().empty());
}
