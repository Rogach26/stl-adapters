#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(OutTest, Out) {
    std::vector<std::string> input = {"One", "more", "successful", "test!"};
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) | Out(file_emulator);
    ASSERT_EQ(file_emulator.str(), "One\nmore\nsuccessful\ntest!\n");
}
