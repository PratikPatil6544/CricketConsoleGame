#include <gtest/gtest.h>
#include "../include/Logger.hpp"
#include <fstream>

TEST(LoggerTest, SingletonReturnsSameInstance) {
    Logger& logger1 = Logger::getInstance();
    Logger& logger2 = Logger::getInstance();
    EXPECT_EQ(&logger1, &logger2);
}
