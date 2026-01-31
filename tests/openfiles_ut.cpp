#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

TEST(OpenFilesTest, FileTextCheck) {
    std::vector<fs::directory_entry> entries {fs::directory_entry(fs::path("test_data/openfiles/file.txt"))};
    std::stringstream ss;

    entries | OpenFiles() | Split("") | Out(ss);

    ASSERT_EQ("some text\n", ss.str());
}
