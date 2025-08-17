#include <gtest/gtest.h>
#include <sstream>
#include "../include/Utils.hpp"

TEST(UtilsTest, GetValidatedIntegerAcceptsValidInput) {
    std::istringstream input("5\n");
    std::cin.rdbuf(input.rdbuf());
    int result = getValidatedInteger("Enter:", 1, 10);
    EXPECT_EQ(result, 5);
}

TEST(UtilsTest, GetSimpleInputTrimsWhitespace) {
    std::istringstream input("   Hello World   \n");
    std::cin.rdbuf(input.rdbuf());
    std::string result = getSimpleInput("Prompt:");
    EXPECT_EQ(result, "Hello World");
}