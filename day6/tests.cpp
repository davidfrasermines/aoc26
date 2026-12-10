#include <gtest/gtest.h>
#include "functions.h"

int add(int a, int b) {
  return a + b;
}

// ADDITION

TEST(Addition, PositiveNumbers) {
  EXPECT_EQ(add(2, 3), 5);
}

TEST(Addition, NegativeNumbers) {
  EXPECT_EQ(add(-2, -3), -5);
}

TEST(Addition, Zero) {
  EXPECT_EQ(add(0, 0), 0);
}

// Functions


