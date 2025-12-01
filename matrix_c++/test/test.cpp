#include <gtest/gtest.h>

#include "../s21_matrix_oop.h"

TEST(Constructor, DefaultValues) {
  S21Matrix testMatrix;

  ASSERT_EQ(testMatrix.GetRows(), 3);
  ASSERT_EQ(testMatrix.GetCols(), 3);
}

TEST(Constructor, SomeValues) {
  S21Matrix testMatrix(2, 3);

  ASSERT_EQ(testMatrix.GetRows(), 2);
  ASSERT_EQ(testMatrix.GetCols(), 3);
}

TEST(Constructor, ErrorValues_1) {
  EXPECT_THROW(S21Matrix testMatrix(-2, 3), std::invalid_argument);
}

TEST(Constructor, ErrorValues_2) {
  EXPECT_THROW(S21Matrix testMatrix(2, -3), std::invalid_argument);
}

TEST(Constructor, ErrorValues_3) {
  EXPECT_THROW(S21Matrix testMatrix(-2, -3), std::invalid_argument);
}

TEST(CopyConstructor, BasicCopy) {
  S21Matrix original(2, 3);
  original(0, 0) = 1.0;
  original(0, 1) = 2.0;
  original(0, 2) = 3.0;
  original(1, 0) = 4.0;
  original(1, 1) = 5.0;
  original(1, 2) = 6.0;

  S21Matrix copy(original);

  EXPECT_EQ(copy.GetRows(), 2);
  EXPECT_EQ(copy.GetCols(), 3);

  EXPECT_DOUBLE_EQ(copy(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(copy(0, 1), 2.0);
  EXPECT_DOUBLE_EQ(copy(0, 2), 3.0);
  EXPECT_DOUBLE_EQ(copy(1, 0), 4.0);
  EXPECT_DOUBLE_EQ(copy(1, 1), 5.0);
  EXPECT_DOUBLE_EQ(copy(1, 2), 6.0);

  copy(0, 0) = 100.0;
  EXPECT_DOUBLE_EQ(original(0, 0), 1.0);
}

TEST(CopyConstructor, CopySingleElement) {
  S21Matrix original(1, 1);
  original(0, 0) = 42.0;

  S21Matrix copy(original);

  EXPECT_EQ(copy.GetRows(), 1);
  EXPECT_EQ(copy.GetCols(), 1);
  EXPECT_DOUBLE_EQ(copy(0, 0), 42.0);
}

TEST(CopyConstructor, CopyLargeMatrix) {
  S21Matrix original(100, 100);
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      original(i, j) = i * 100 + j;
    }
  }

  S21Matrix copy(original);

  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      EXPECT_DOUBLE_EQ(copy(i, j), i * 100 + j);
    }
  }
}

TEST(MoveConstructor, MoveToSelf) {
  S21Matrix matrix(2, 2);
  matrix(0, 0) = 1.0;

  S21Matrix moved(std::move(matrix));

  EXPECT_EQ(moved.GetRows(), 2);
  EXPECT_EQ(moved.GetCols(), 2);
  EXPECT_DOUBLE_EQ(moved(0, 0), 1.0);
}

TEST(MoveConstructor, MoveAfterModification) {
  S21Matrix original(3, 3);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      original(i, j) = i * 3 + j + 1;
    }
  }

  S21Matrix moved(std::move(original));

  EXPECT_DOUBLE_EQ(moved(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(moved(0, 1), 2.0);
  EXPECT_DOUBLE_EQ(moved(0, 2), 3.0);
  EXPECT_DOUBLE_EQ(moved(1, 0), 4.0);
  EXPECT_DOUBLE_EQ(moved(1, 1), 5.0);
  EXPECT_DOUBLE_EQ(moved(1, 2), 6.0);
  EXPECT_DOUBLE_EQ(moved(2, 0), 7.0);
  EXPECT_DOUBLE_EQ(moved(2, 1), 8.0);
  EXPECT_DOUBLE_EQ(moved(2, 2), 9.0);
}

TEST(ConstructorCombination, CopyThenMove) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(first);

  EXPECT_DOUBLE_EQ(second(0, 0), 10.0);
  EXPECT_DOUBLE_EQ(second(0, 1), 20.0);

  S21Matrix third(std::move(second));

  EXPECT_DOUBLE_EQ(third(0, 0), 10.0);
  EXPECT_DOUBLE_EQ(third(0, 1), 20.0);

  EXPECT_DOUBLE_EQ(first(0, 0), 10.0);
  EXPECT_DOUBLE_EQ(first(0, 1), 20.0);
}

TEST(EqMatrix, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  EXPECT_EQ(first.EqMatrix(second), true);
}

TEST(EqMatrix, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(first);

  EXPECT_EQ(first.EqMatrix(second), true);
}

TEST(EqMatrix, SimpleTest_3) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.00001;

  EXPECT_EQ(first.EqMatrix(second), false);
}

TEST(EqMatrix, SimpleTest_4) {
  S21Matrix first(3, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;
  first(2, 0) = 30.0;
  first(2, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  EXPECT_EQ(first.EqMatrix(second), false);
}

TEST(SumMatrix, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  first.SumMatrix(second);

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(SumMatrix, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;
  second(1, 0) = -30.0;
  second(1, 1) = -40.0;

  first.SumMatrix(second);

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(SumMatrix, ErrorRank_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(1, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;

  EXPECT_THROW(first.SumMatrix(second), std::out_of_range);
}

TEST(SumMatrix, ErrorRank_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 1);
  second(0, 0) = -10.0;
  second(1, 0) = -20.0;

  EXPECT_THROW(first.SumMatrix(second), std::out_of_range);
}

TEST(SubMatrix, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  first.SubMatrix(second);

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(SubMatrix, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;
  second(1, 0) = -30.0;
  second(1, 1) = -40.0;

  first.SubMatrix(second);

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(SubMatrix, ErrorRank_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(1, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;

  EXPECT_THROW(first.SubMatrix(second), std::out_of_range);
}

TEST(SubMatrix, ErrorRank_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 1);
  second(0, 0) = -10.0;
  second(1, 0) = -20.0;

  EXPECT_THROW(first.SubMatrix(second), std::out_of_range);
}

TEST(MulNumber, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.MulNumber(2);

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(MulNumber, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.MulNumber(-2);

  S21Matrix real(2, 2);
  real(0, 0) = -20.0;
  real(0, 1) = -40.0;
  real(1, 0) = -60.0;
  real(1, 1) = -80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(MulNumber, SimpleTest_3) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.MulNumber(0);

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(MulMatrix, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(2, 2);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(1, 0) = 3.0;
  second(1, 1) = 4.0;

  first.MulMatrix(second);

  S21Matrix real(2, 2);
  real(0, 0) = 7.0;
  real(0, 1) = 10.0;
  real(1, 0) = 15.0;
  real(1, 1) = 22.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(MulMatrix, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(2, 3);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(0, 2) = 3.0;
  second(1, 0) = 4.0;
  second(1, 1) = 5.0;
  second(1, 2) = 6.0;

  first.MulMatrix(second);

  S21Matrix real(2, 3);
  real(0, 0) = 9.0;
  real(0, 1) = 12.0;
  real(0, 2) = 15.0;
  real(1, 0) = 19.0;
  real(1, 1) = 26.0;
  real(1, 2) = 33.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(MulMatrix, ErrorTest) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(3, 2);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(1, 0) = 3.0;
  second(1, 1) = 4.0;
  second(2, 0) = 5.0;
  second(2, 1) = 6.0;

  EXPECT_THROW(first.MulMatrix(second), std::out_of_range);
}

TEST(Transpose, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second = first.Transpose();

  S21Matrix real(2, 2);
  real(0, 0) = 1.0;
  real(0, 1) = 3.0;
  real(1, 0) = 2.0;
  real(1, 1) = 4.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(second(i, j), real(i, j));
    }
  }
}

TEST(Transpose, SimpleTest_2) {
  S21Matrix first(2, 4);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(0, 2) = 3.0;
  first(0, 3) = 4.0;
  first(1, 0) = 5.0;
  first(1, 1) = 6.0;
  first(1, 2) = 7.0;
  first(1, 3) = 8.0;

  S21Matrix second = first.Transpose();

  S21Matrix real(4, 2);
  real(0, 0) = 1.0;
  real(0, 1) = 5.0;
  real(1, 0) = 2.0;
  real(1, 1) = 6.0;
  real(2, 0) = 3.0;
  real(2, 1) = 7.0;
  real(3, 0) = 4.0;
  real(3, 1) = 8.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(second(i, j), real(i, j));
    }
  }
}

TEST(Transpose, SimpleTest_3) {
  S21Matrix first(4, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 5.0;
  first(1, 0) = 2.0;
  first(1, 1) = 6.0;
  first(2, 0) = 3.0;
  first(2, 1) = 7.0;
  first(3, 0) = 4.0;
  first(3, 1) = 8.0;

  S21Matrix second = first.Transpose();

  S21Matrix real(2, 4);
  real(0, 0) = 1.0;
  real(0, 1) = 2.0;
  real(0, 2) = 3.0;
  real(0, 3) = 4.0;
  real(1, 0) = 5.0;
  real(1, 1) = 6.0;
  real(1, 2) = 7.0;
  real(1, 3) = 8.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(second(i, j), real(i, j));
    }
  }
}

TEST(GetMinor, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix res = first.GetMinor(1, 1);

  EXPECT_DOUBLE_EQ(res(0, 0), 4);
}

TEST(GetMinor, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix res = first.GetMinor(1, 2);

  EXPECT_DOUBLE_EQ(res(0, 0), 3);
}

TEST(GetMinor, SimpleTest_3) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix res = first.GetMinor(2, 1);

  EXPECT_DOUBLE_EQ(res(0, 0), 2);
}

TEST(GetMinor, SimpleTest_4) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix res = first.GetMinor(2, 2);

  EXPECT_DOUBLE_EQ(res(0, 0), 1);
}

TEST(GetMinor, SimpleTest_5) {
  S21Matrix first(3, 3);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(0, 2) = 3.0;
  first(1, 0) = 4.0;
  first(1, 1) = 5.0;
  first(1, 2) = 6.0;
  first(2, 0) = 7.0;
  first(2, 1) = 8.0;
  first(2, 2) = 9.0;

  S21Matrix res = first.GetMinor(1, 1);

  S21Matrix real(2, 2);
  real(0, 0) = 5.0;
  real(0, 1) = 6.0;
  real(1, 0) = 8.0;
  real(1, 1) = 9.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(GetMinor, ErrorTest) {
  S21Matrix first(3, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;
  first(2, 0) = 3.0;
  first(2, 1) = 4.0;

  EXPECT_THROW(first.GetMinor(1, 1), std::out_of_range);
}

TEST(Determinant, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  EXPECT_DOUBLE_EQ(first.Determinant(), -2);
}

TEST(Determinant, SimpleTest_2) {
  S21Matrix first(3, 3);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(0, 2) = 3.0;
  first(1, 0) = 4.0;
  first(1, 1) = 5.0;
  first(1, 2) = 6.0;
  first(2, 0) = 7.0;
  first(2, 1) = 8.0;
  first(2, 2) = 9.0;

  EXPECT_DOUBLE_EQ(first.Determinant(), 0);
}

TEST(Determinant, ErrorTest) {
  S21Matrix first(3, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;
  first(2, 0) = 3.0;
  first(2, 1) = 4.0;

  EXPECT_THROW(first.Determinant(), std::out_of_range);
}

TEST(CalcComplements, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second = first.CalcComplements();

  S21Matrix real(2, 2);
  real(0, 0) = 4.0;
  real(0, 1) = -3.0;
  real(1, 0) = -2.0;
  real(1, 1) = 1.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(second(i, j), real(i, j));
    }
  }
}

TEST(CalcComplements, SimpleTest_2) {
  S21Matrix first(3, 3);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(0, 2) = 3.0;
  first(1, 0) = 4.0;
  first(1, 1) = 5.0;
  first(1, 2) = 6.0;
  first(2, 0) = 7.0;
  first(2, 1) = 8.0;
  first(2, 2) = 9.0;

  S21Matrix second = first.CalcComplements();

  S21Matrix real(3, 3);
  real(0, 0) = -3.0;
  real(0, 1) = 6.0;
  real(0, 2) = -3.0;
  real(1, 0) = 6.0;
  real(1, 1) = -12.0;
  real(1, 2) = 6.0;
  real(2, 0) = -3.0;
  real(2, 1) = 6.0;
  real(2, 2) = -3.0;

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      EXPECT_DOUBLE_EQ(second(i, j), real(i, j));
    }
  }
}

TEST(CalcComplements, ErrorTest) {
  S21Matrix first(3, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;
  first(2, 0) = 3.0;
  first(2, 1) = 4.0;

  EXPECT_THROW(first.CalcComplements(), std::out_of_range);
}

TEST(InverseMatrix, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second = first.InverseMatrix();

  S21Matrix real(2, 2);
  real(0, 0) = -2.0;
  real(0, 1) = 1.0;
  real(1, 0) = 1.5;
  real(1, 1) = -0.5;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(second(i, j), real(i, j));
    }
  }
}

TEST(InverseMatrix, SimpleTest_2) {
  S21Matrix first(3, 3);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(0, 2) = 3.0;
  first(1, 0) = 4.0;
  first(1, 1) = 5.0;
  first(1, 2) = 6.0;
  first(2, 0) = 7.0;
  first(2, 1) = 8.0;
  first(2, 2) = 10.0;

  S21Matrix second = first.InverseMatrix();

  S21Matrix real(3, 3);
  real(0, 0) = -2 / 3.0;
  real(0, 1) = -4 / 3.0;
  real(0, 2) = 1.0;
  real(1, 0) = -2 / 3.0;
  real(1, 1) = 11 / 3.0;
  real(1, 2) = -2.0;
  real(2, 0) = 1.0;
  real(2, 1) = -2.0;
  real(2, 2) = 1.0;

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      EXPECT_DOUBLE_EQ(second(i, j), real(i, j));
    }
  }
}

TEST(InverseMatrix, ErrorTest) {
  S21Matrix first(3, 3);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(0, 2) = 3.0;
  first(1, 0) = 4.0;
  first(1, 1) = 5.0;
  first(1, 2) = 6.0;
  first(2, 0) = 7.0;
  first(2, 1) = 8.0;
  first(2, 2) = 9.0;

  EXPECT_THROW(first.InverseMatrix(), std::logic_error);
}

TEST(operator_eq, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  EXPECT_EQ(first == second, true);
}

TEST(operator_eq, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(first);

  EXPECT_EQ(first == second, true);
}

TEST(operator_eq, SimpleTest_3) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.00001;

  EXPECT_EQ(first == second, false);
}

TEST(operator_eq, SimpleTest_4) {
  S21Matrix first(3, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;
  first(2, 0) = 30.0;
  first(2, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  EXPECT_EQ(first == second, false);
}

TEST(operator_sum, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  S21Matrix res = first + second;

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_sum, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;
  second(1, 0) = -30.0;
  second(1, 1) = -40.0;

  S21Matrix res = first + second;

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_sum, ErrorRank_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(1, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;

  EXPECT_THROW(first + second, std::out_of_range);
}

TEST(operator_sum, ErrorRank_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 1);
  second(0, 0) = -10.0;
  second(1, 0) = -20.0;

  EXPECT_THROW(first + second, std::out_of_range);
}

TEST(operator_sub, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  S21Matrix res = first - second;

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_sub, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;
  second(1, 0) = -30.0;
  second(1, 1) = -40.0;

  S21Matrix res = first - second;

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_sub, ErrorRank_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(1, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;

  EXPECT_THROW(first - second, std::out_of_range);
}

TEST(operator_sub, ErrorRank_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 1);
  second(0, 0) = -10.0;
  second(1, 0) = -20.0;

  EXPECT_THROW(first - second, std::out_of_range);
}

TEST(operator_mul_num, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix res = first * 2;

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_num, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix res = first * -2;

  S21Matrix real(2, 2);
  real(0, 0) = -20.0;
  real(0, 1) = -40.0;
  real(1, 0) = -60.0;
  real(1, 1) = -80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_num, SimpleTest_3) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix res = first * 0;

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_matrix, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(2, 2);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(1, 0) = 3.0;
  second(1, 1) = 4.0;

  S21Matrix res = first * second;

  S21Matrix real(2, 2);
  real(0, 0) = 7.0;
  real(0, 1) = 10.0;
  real(1, 0) = 15.0;
  real(1, 1) = 22.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_matrix, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(2, 3);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(0, 2) = 3.0;
  second(1, 0) = 4.0;
  second(1, 1) = 5.0;
  second(1, 2) = 6.0;

  S21Matrix res = first * second;

  S21Matrix real(2, 3);
  real(0, 0) = 9.0;
  real(0, 1) = 12.0;
  real(0, 2) = 15.0;
  real(1, 0) = 19.0;
  real(1, 1) = 26.0;
  real(1, 2) = 33.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      EXPECT_DOUBLE_EQ(res(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_matrix, ErrorTest) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(3, 2);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(1, 0) = 3.0;
  second(1, 1) = 4.0;
  second(2, 0) = 5.0;
  second(2, 1) = 6.0;

  EXPECT_THROW(first * second, std::out_of_range);
}

TEST(operator_sum_eq, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  first += second;

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_sum_eq, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;
  second(1, 0) = -30.0;
  second(1, 1) = -40.0;

  first += second;

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_sum_eq, ErrorRank_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(1, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;

  EXPECT_THROW(first += second, std::out_of_range);
}

TEST(operator_sum_eq, ErrorRank_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 1);
  second(0, 0) = -10.0;
  second(1, 0) = -20.0;

  EXPECT_THROW(first += second, std::out_of_range);
}

TEST(operator_sub_eq, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = 10.0;
  second(0, 1) = 20.0;
  second(1, 0) = 30.0;
  second(1, 1) = 40.0;

  first -= second;

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_sub_eq, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;
  second(1, 0) = -30.0;
  second(1, 1) = -40.0;

  first -= second;

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_sub_eq, ErrorRank_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(1, 2);
  second(0, 0) = -10.0;
  second(0, 1) = -20.0;

  EXPECT_THROW(first -= second, std::out_of_range);
}

TEST(operator_sub_eq, ErrorRank_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  S21Matrix second(2, 1);
  second(0, 0) = -10.0;
  second(1, 0) = -20.0;

  EXPECT_THROW(first -= second, std::out_of_range);
}

TEST(operator_mul_num_eq, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first *= 2;

  S21Matrix real(2, 2);
  real(0, 0) = 20.0;
  real(0, 1) = 40.0;
  real(1, 0) = 60.0;
  real(1, 1) = 80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_num_eq, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first *= -2;

  S21Matrix real(2, 2);
  real(0, 0) = -20.0;
  real(0, 1) = -40.0;
  real(1, 0) = -60.0;
  real(1, 1) = -80.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_num_eq, SimpleTest_3) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first *= 0;

  S21Matrix real(2, 2);
  real(0, 0) = 0.0;
  real(0, 1) = 0.0;
  real(1, 0) = 0.0;
  real(1, 1) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_matrix_eq, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(2, 2);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(1, 0) = 3.0;
  second(1, 1) = 4.0;

  first *= second;

  S21Matrix real(2, 2);
  real(0, 0) = 7.0;
  real(0, 1) = 10.0;
  real(1, 0) = 15.0;
  real(1, 1) = 22.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_matrix_eq, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(2, 3);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(0, 2) = 3.0;
  second(1, 0) = 4.0;
  second(1, 1) = 5.0;
  second(1, 2) = 6.0;

  first *= second;

  S21Matrix real(2, 3);
  real(0, 0) = 9.0;
  real(0, 1) = 12.0;
  real(0, 2) = 15.0;
  real(1, 0) = 19.0;
  real(1, 1) = 26.0;
  real(1, 2) = 33.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(operator_mul_matrix_eq, ErrorTest) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  S21Matrix second(3, 2);
  second(0, 0) = 1.0;
  second(0, 1) = 2.0;
  second(1, 0) = 3.0;
  second(1, 1) = 4.0;
  second(2, 0) = 5.0;
  second(2, 1) = 6.0;

  EXPECT_THROW(first *= second, std::out_of_range);
}

TEST(operator_staples, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  EXPECT_DOUBLE_EQ(first(1, 1), 4);
}

TEST(operator_staples, ErrorTest) {
  S21Matrix first(2, 2);
  first(0, 0) = 1.0;
  first(0, 1) = 2.0;
  first(1, 0) = 3.0;
  first(1, 1) = 4.0;

  EXPECT_THROW(first(-1, 1), std::out_of_range);
}

TEST(Get_Rows, SimpleTest_1) {
  S21Matrix first(2, 2);
  EXPECT_EQ(first.GetRows(), 2);
}

TEST(Get_Rows, SimpleTest_2) {
  S21Matrix first(3, 2);
  EXPECT_EQ(first.GetRows(), 3);
}

TEST(GetCols, SimpleTest_1) {
  S21Matrix first(2, 2);
  EXPECT_EQ(first.GetCols(), 2);
}

TEST(GetCols, SimpleTest_2) {
  S21Matrix first(3, 2);
  EXPECT_EQ(first.GetCols(), 2);
}

TEST(setRows, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.setRows(3);

  S21Matrix real(3, 2);
  real(0, 0) = 10.0;
  real(0, 1) = 20.0;
  real(1, 0) = 30.0;
  real(1, 1) = 40.0;
  real(2, 0) = 0.0;
  real(2, 1) = 0.0;

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(setRows, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.setRows(1);

  S21Matrix real(1, 2);
  real(0, 0) = 10.0;
  real(0, 1) = 20.0;

  for (int i = 0; i < 1; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(setRows, SimpleTest_3) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.setRows(2);

  S21Matrix real(2, 2);
  real(0, 0) = 10.0;
  real(0, 1) = 20.0;
  real(1, 0) = 30.0;
  real(1, 1) = 40.0;

  for (int i = 0; i < 1; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(setRows, Error_Test) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  EXPECT_THROW(first.setRows(0), std::invalid_argument);
}

TEST(setCols, SimpleTest_1) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.setCols(3);

  S21Matrix real(2, 3);
  real(0, 0) = 10.0;
  real(0, 1) = 20.0;
  real(0, 2) = 0.0;
  real(1, 0) = 30.0;
  real(1, 1) = 40.0;
  real(1, 2) = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(setCols, SimpleTest_2) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.setCols(1);

  S21Matrix real(2, 1);
  real(0, 0) = 10.0;
  real(1, 0) = 30.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 1; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(setCols, SimpleTest_3) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  first.setCols(2);

  S21Matrix real(2, 2);
  real(0, 0) = 10.0;
  real(0, 1) = 20.0;
  real(1, 0) = 30.0;
  real(1, 1) = 40.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 1; j++) {
      EXPECT_DOUBLE_EQ(first(i, j), real(i, j));
    }
  }
}

TEST(setCols, Error_Test) {
  S21Matrix first(2, 2);
  first(0, 0) = 10.0;
  first(0, 1) = 20.0;
  first(1, 0) = 30.0;
  first(1, 1) = 40.0;

  EXPECT_THROW(first.setCols(0), std::invalid_argument);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}