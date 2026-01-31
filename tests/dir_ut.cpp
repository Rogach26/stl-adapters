#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>

namespace fs = std::filesystem;

TEST(DirTest, FilenameCheck) {
    Dir dir("test_data/dir", true);
    auto entries = dir | AsVector();

    bool is_outer_found = false;
    bool is_inner_found = false;

    for (const auto& entry : entries) {
        std::string filename = entry.path().filename().string();

        if (filename == "outer.txt") {
            is_outer_found = true;
        }

        if (filename == "inner.txt") {
            is_inner_found = true;
        }
    }
    ASSERT_EQ(1, is_inner_found && is_outer_found);
}
