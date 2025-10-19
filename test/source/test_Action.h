#pragma once

#include "Action.h"
#include "common.h"
#include <gtest/gtest.h>
#include <numeric>
#include <stdexcept>
#include <vector>

class ActionTest : public ::testing::Test {
protected:
  void SetUp() override {
    // テスト用の共通設定
  }

  void TearDown() override {
    // テスト後のクリーンアップ
  }
};

// コンストラクタテスト（IDから）
TEST_F(ActionTest, ConstructorFromIDValidInput) {
  Action action(1, 0);
  EXPECT_TRUE(action.isValid());
  EXPECT_EQ(action.getID(), 0);

  std::vector<unsigned> expected = {1, 0, 0, 0, 0, 0};
  EXPECT_EQ(action.getVector(), expected);
}

TEST_F(ActionTest, ConstructorFromIDInvalidN) {
  EXPECT_THROW(Action(0, 0), std::invalid_argument);
}

TEST_F(ActionTest, ConstructorFromIDInvalidID) {
  EXPECT_THROW(Action(1, 1000), std::invalid_argument);
}

// コンストラクタテスト（ベクトルから）
TEST_F(ActionTest, ConstructorFromVectorValidInput) {
  std::vector<unsigned> valid_vector = {1, 0, 0, 0, 0, 0};
  Action action(1, valid_vector);
  EXPECT_TRUE(action.isValid());
  EXPECT_EQ(action.getID(), 0);
  EXPECT_EQ(action.getVector(), valid_vector);
}

TEST_F(ActionTest, ConstructorFromVectorInvalidN) {
  std::vector<unsigned> vector = {1, 0, 0, 0, 0, 0};
  EXPECT_THROW(Action(0, vector), std::invalid_argument);
}

TEST_F(ActionTest, ConstructorFromVectorInvalidVector) {
  std::vector<unsigned> invalid_vector = {2, 0, 0, 0, 0, 0}; // 合計が2だがn=1
  EXPECT_THROW(Action(1, invalid_vector), std::invalid_argument);
}

// アクセサメソッドテスト
TEST_F(ActionTest, GetID) {
  Action action(1, 0);
  EXPECT_EQ(action.getID(), 0);
}

TEST_F(ActionTest, GetVector) {
  std::vector<unsigned> expected = {1, 0, 0, 0, 0, 0};
  Action action(1, expected);
  EXPECT_EQ(action.getVector(), expected);
}

TEST_F(ActionTest, IsValid) {
  Action action(1, 0);
  EXPECT_TRUE(action.isValid());
}

// IDとベクトルの一貫性テスト
TEST_F(ActionTest, IDVectorConsistency) {
  unsigned n = 3;
  for (unsigned id = 0; id < H(6, n); ++id) {
    Action action_from_id(n, id);
    EXPECT_EQ(action_from_id.getID(), id);
    EXPECT_TRUE(action_from_id.isValid());

    Action action_from_vector(n, action_from_id.getVector());
    EXPECT_EQ(action_from_vector.getID(), id);
    EXPECT_EQ(action_from_vector.getVector(), action_from_id.getVector());
    EXPECT_TRUE(action_from_vector.isValid());
  }
}

// ベクトルのバリデーションテスト
TEST_F(ActionTest, VectorValidation) {
  unsigned n = 2;
  std::vector<unsigned> valid_v = {1, 1, 0, 0, 0, 0};
  Action action(n, valid_v);
  EXPECT_TRUE(action.isValid());

  std::vector<unsigned> invalid_v = {1, 0, 0,
                                     0, 0, 0}; // 合計がnより小さいが有効
  EXPECT_NO_THROW(Action(n, invalid_v));

  std::vector<unsigned> invalid_v2 = {2, 1, 0, 0, 0, 0}; // 合計がnより大きい
  EXPECT_THROW(Action(n, invalid_v2), std::invalid_argument);
}

// 異なるn値でのテスト
TEST_F(ActionTest, DifferentNValues) {
  unsigned n1 = 1;
  Action action1(n1, {1, 0, 0, 0, 0, 0});
  EXPECT_EQ(action1.getID(), 0);

  unsigned n2 = 2;
  Action action2(n2, {2, 0, 0, 0, 0, 0});
  EXPECT_EQ(action2.getID(), 0);

  unsigned n3 = 3;
  Action action3(n3, {1, 1, 1, 0, 0, 0});
  EXPECT_EQ(action3.getID(), 5); // 正しいID値
}

// エッジケースのテスト
TEST_F(ActionTest, EdgeCases) {
  unsigned n = 6;
  // 最小ID
  Action action_min(n, 0);
  EXPECT_EQ(action_min.getVector(), (std::vector<unsigned>{6, 0, 0, 0, 0, 0}));

  // 最大ID
  Action action_max(n, H(6, n) - 1);
  EXPECT_EQ(action_max.getVector(), (std::vector<unsigned>{0, 0, 0, 0, 0, 6}));

  // 空のアクション
  std::vector<unsigned> empty_vec = {0, 0, 0, 0, 0, 0};
  EXPECT_NO_THROW(Action(n, empty_vec));
}

// パフォーマンステスト
TEST_F(ActionTest, PerformanceTest) {
  unsigned n = 6;
  const unsigned max_id = H(6, n);
  for (unsigned i = 0; i < max_id; ++i) {
    Action action(n, i);
    action.getID();
    action.getVector();
  }
}

// コピーコンストラクタのテスト
TEST_F(ActionTest, CopyConstructor) {
  Action original_action(1, {1, 0, 0, 0, 0, 0});
  Action copied_action = original_action;

  EXPECT_EQ(copied_action.getID(), original_action.getID());
  EXPECT_EQ(copied_action.getVector(), original_action.getVector());
  EXPECT_EQ(copied_action.isValid(), original_action.isValid());
}

// ムーブセマンティクスのテスト
TEST_F(ActionTest, MoveSemantics) {
  Action original_action(1, {1, 0, 0, 0, 0, 0});
  unsigned original_id = original_action.getID();
  bool original_valid = original_action.isValid();

  Action action2 = std::move(original_action);

  EXPECT_EQ(action2.getID(), original_id);
  EXPECT_EQ(action2.isValid(), original_valid);
}

// 例外安全性のテスト
TEST_F(ActionTest, ExceptionSafety) {
  // 無効な入力で例外が発生することを確認
  EXPECT_THROW({ Action action(0, 0); }, std::invalid_argument);

  EXPECT_THROW({ Action action(1, 1000); }, std::invalid_argument);

  std::vector<unsigned> invalid_vector = {2, 1, 0,
                                          0, 0, 0}; // 合計がnより大きい
  EXPECT_THROW({ Action action(1, invalid_vector); }, std::invalid_argument);
}

// ベクトル変換の詳細テスト
TEST_F(ActionTest, VectorConversionDetails) {
  unsigned n = 2;
  std::vector<unsigned> v1 = {2, 0, 0, 0, 0, 0};
  Action a1(n, v1);
  EXPECT_EQ(a1.getID(), 0);

  std::vector<unsigned> v2 = {0, 2, 0, 0, 0, 0};
  Action a2(n, v2);
  EXPECT_EQ(a2.getID(), 2);

  std::vector<unsigned> v3 = {0, 0, 2, 0, 0, 0};
  Action a3(n, v3);
  EXPECT_EQ(a3.getID(), 5);

  std::vector<unsigned> v4 = {1, 1, 0, 0, 0, 0};
  Action a4(n, v4);
  EXPECT_EQ(a4.getID(), 1);
}

// メモリリークテスト (Valgrindなどで別途確認)
TEST_F(ActionTest, MemoryLeakTest) {
  for (int i = 0; i < 100; ++i) {
    Action action(1, {1, 0, 0, 0, 0, 0});
    action.getID();
  }
}

// パラメータ化テスト（異なるn値）
class DifferentNValuesActionTest : public ::testing::TestWithParam<unsigned> {};

TEST_P(DifferentNValuesActionTest, ConvertWithDifferentN) {
  unsigned n_val = GetParam();
  Action action(n_val, 0);
  EXPECT_EQ(action.getID(), 0);
  EXPECT_TRUE(action.isValid());
}

INSTANTIATE_TEST_SUITE_P(DifferentNValues, DifferentNValuesActionTest,
                         ::testing::Values(1, 2, 3) // n=1, n=2, n=3でテスト
);
