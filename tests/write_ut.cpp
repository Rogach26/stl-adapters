#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

struct CustomStruct {
    int int_value;
    std::string string_value;

    friend std::ostream& operator<<(std::ostream& os, const CustomStruct& cs) {
        os << cs.int_value << ' ' << cs.string_value;
        return os;
    }
};

TEST(WriteTest, Write) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) | Write(file_emulator, '|');
    ASSERT_EQ(file_emulator.str(), "1|2|3|4|5|");
}

TEST(WriteTest, CustomStruct) {
    std::vector<CustomStruct> input = {{1, "First"}, {2, "Second"}};
    std::stringstream file_emulator;
    auto result = AsDataFlow(input) | Write(file_emulator, '|');
    ASSERT_EQ(file_emulator.str(), "1 First|2 Second|");
}
