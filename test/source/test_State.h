#pragma once

#include "Action.h"
#include "State.h"
#include "common.h"
#include <gtest/gtest.h>
#include <numeric>
#include <stdexcept>
#include <vector>

class StateTest : public ::testing::Test {
protected:
  void SetUp() override {
    // テスト用のセットアップ
  }

  void TearDown() override {
    // テスト用のクリーンアップ
  }
};

// コンストラクタのテスト（IDから作成）
TEST_F(StateTest, ConstructorFromIDValidInput) {
  EXPECT_NO_THROW({
    State state(1, 0);
    EXPECT_TRUE(state.isValid());
  });
}

TEST_F(StateTest, ConstructorFromIDInvalidN) {
  EXPECT_THROW({ State state(0, 0); }, std::invalid_argument);
}

TEST_F(StateTest, ConstructorFromIDInvalidID) {
  EXPECT_THROW(
      {
        State state(1, 1000); // 範囲外のID
      },
      std::invalid_argument);
}

// コンストラクタのテスト（ベクトルから作成）
TEST_F(StateTest, ConstructorFromVectorValidInput) {
  std::vector<unsigned> valid_vector = {1, 0, 0, 0, 0, 0};
  EXPECT_NO_THROW({
    State state(1, valid_vector);
    EXPECT_TRUE(state.isValid());
  });
}

TEST_F(StateTest, ConstructorFromVectorInvalidN) {
  std::vector<unsigned> vector = {1, 0, 0, 0, 0, 0};
  EXPECT_THROW({ State state(0, vector); }, std::invalid_argument);
}

TEST_F(StateTest, ConstructorFromVectorInvalidVector) {
  std::vector<unsigned> invalid_vector = {2, 0, 0, 0, 0, 0}; // 合計が2だがn=1
  EXPECT_THROW({ State state(1, invalid_vector); }, std::invalid_argument);
}

// アクセサメソッドのテスト
TEST_F(StateTest, GetID) {
  State state(1, 0);
  EXPECT_EQ(state.getID(), 0);
}

TEST_F(StateTest, GetVector) {
  std::vector<unsigned> expected = {1, 0, 0, 0, 0, 0};
  State state(1, expected);
  EXPECT_EQ(state.getVector(), expected);
}

TEST_F(StateTest, IsValid) {
  State state(1, 0);
  EXPECT_TRUE(state.isValid());
}

// IDとベクトルの一貫性テスト
TEST_F(StateTest, IDVectorConsistency) {
  unsigned n = 3;
  for (unsigned id = 0; id < H(6, n); ++id) {
    State state_from_id(n, id);
    EXPECT_EQ(state_from_id.getID(), id);
    EXPECT_TRUE(state_from_id.isValid());

    State state_from_vector(n, state_from_id.getVector());
    EXPECT_EQ(state_from_vector.getID(), id);
    EXPECT_EQ(state_from_vector.getVector(), state_from_id.getVector());
    EXPECT_TRUE(state_from_vector.isValid());
  }
}

// ベクトルのバリデーションテスト
TEST_F(StateTest, VectorValidation) {
  unsigned n = 2;
  std::vector<unsigned> valid_v = {1, 1, 0, 0, 0, 0};
  State state(n, valid_v);
  EXPECT_TRUE(state.isValid());

  std::vector<unsigned> invalid_v = {1, 0, 0, 0, 0, 0}; // 合計がnと異なる
  EXPECT_THROW({ State state_invalid(n, invalid_v); }, std::invalid_argument);
}

// 異なるn値でのテスト
TEST_F(StateTest, DifferentNValues) {
  unsigned n1 = 1;
  State state1(n1, {1, 0, 0, 0, 0, 0});
  EXPECT_EQ(state1.getID(), 0);

  unsigned n2 = 2;
  State state2(n2, {2, 0, 0, 0, 0, 0});
  EXPECT_EQ(state2.getID(), 0);

  unsigned n3 = 3;
  State state3(n3, {1, 1, 1, 0, 0, 0});
  EXPECT_EQ(state3.getID(), 5); // 正しいID値
}

// エッジケースのテスト
TEST_F(StateTest, EdgeCases) {
  unsigned n = 6;
  // 最小ID
  State state_min(n, 0);
  EXPECT_EQ(state_min.getVector(), (std::vector<unsigned>{6, 0, 0, 0, 0, 0}));

  // 最大ID
  State state_max(n, H(6, n) - 1);
  EXPECT_EQ(state_max.getVector(), (std::vector<unsigned>{0, 0, 0, 0, 0, 6}));
}

// パフォーマンステスト
TEST_F(StateTest, PerformanceTest) {
  unsigned n = 6;
  const unsigned max_id = H(6, n);
  for (unsigned i = 0; i < max_id; ++i) {
    State state(n, i);
    state.getID();
    state.getVector();
  }
}

// コピーコンストラクタのテスト
TEST_F(StateTest, CopyConstructor) {
  State original_state(1, {1, 0, 0, 0, 0, 0});
  State copied_state = original_state;

  EXPECT_EQ(copied_state.getID(), original_state.getID());
  EXPECT_EQ(copied_state.getVector(), original_state.getVector());
  EXPECT_EQ(copied_state.isValid(), original_state.isValid());
}

// ムーブセマンティクスのテスト
TEST_F(StateTest, MoveSemantics) {
  State original_state(1, {1, 0, 0, 0, 0, 0});
  unsigned original_id = original_state.getID();
  bool original_valid = original_state.isValid();

  State state2 = std::move(original_state);

  EXPECT_EQ(state2.getID(), original_id);
  EXPECT_EQ(state2.isValid(), original_valid);
}

// getNextStateメソッドのテスト
TEST_F(StateTest, GetNextStateBasic) {
  State state(1, {1, 0, 0, 0, 0, 0});   // 材料1を1個持つ状態
  Action action(1, {1, 0, 0, 0, 0, 0}); // 材料1を1個使うアクション

  State next_state = state.getNextState(action);

  // 次の状態が有効であることを確認
  EXPECT_TRUE(next_state.isValid());

  // 元の状態は変更されていないことを確認
  EXPECT_EQ(state.getID(), 0); // 元の状態は変更されない
  EXPECT_EQ(state.getVector(), (std::vector<unsigned>{1, 0, 0, 0, 0, 0}));

  // 次の状態の材料の合計は同じであることを確認
  unsigned original_sum =
      std::accumulate(state.getVector().begin(), state.getVector().end(), 0);
  unsigned next_sum = std::accumulate(next_state.getVector().begin(),
                                      next_state.getVector().end(), 0);
  EXPECT_EQ(original_sum, next_sum);
}

TEST_F(StateTest, GetNextStateMultipleMaterials) {
  State state(3, {1, 1, 1, 0, 0, 0}); // 材料1,2,3を1個ずつ持つ状態
  Action action(3,
                {0, 0, 0, 1, 1, 1}); // 材料1,2,3を材料4,5,6に変換するアクション

  State next_state = state.getNextState(action);

  // 次の状態が有効であることを確認
  EXPECT_TRUE(next_state.isValid());

  // 元の状態は変更されていないことを確認
  EXPECT_EQ(state.getVector(), (std::vector<unsigned>{1, 1, 1, 0, 0, 0}));

  // 次の状態の材料の合計は同じであることを確認
  unsigned original_sum =
      std::accumulate(state.getVector().begin(), state.getVector().end(), 0);
  unsigned next_sum = std::accumulate(next_state.getVector().begin(),
                                      next_state.getVector().end(), 0);
  EXPECT_EQ(original_sum, next_sum);
}

TEST_F(StateTest, GetNextStateEmptyAction) {
  State state(1, {1, 0, 0, 0, 0, 0});   // 材料1を1個持つ状態
  Action action(1, {0, 0, 0, 0, 0, 0}); // 何もしないアクション

  State next_state = state.getNextState(action);

  // 何もしないアクションの場合、状態は変わらないはず
  EXPECT_TRUE(next_state.isValid());
  EXPECT_EQ(next_state.getVector(), state.getVector());
  EXPECT_EQ(next_state.getID(), state.getID());
}

TEST_F(StateTest, GetNextStateConsistency) {
  State state(2, {2, 0, 0, 0, 0, 0});   // 材料1を2個持つ状態
  Action action(2, {1, 0, 0, 0, 0, 0}); // 材料1を1個使うアクション

  // 同じアクションを複数回実行しても、元の状態は変更されない
  State next_state1 = state.getNextState(action);
  State next_state2 = state.getNextState(action);

  EXPECT_TRUE(next_state1.isValid());
  EXPECT_TRUE(next_state2.isValid());

  // 元の状態は変更されていない
  EXPECT_EQ(state.getVector(), (std::vector<unsigned>{2, 0, 0, 0, 0, 0}));
  EXPECT_EQ(state.getID(), 0);

  // 次の状態の材料の合計は同じ
  unsigned original_sum =
      std::accumulate(state.getVector().begin(), state.getVector().end(), 0);
  unsigned next1_sum = std::accumulate(next_state1.getVector().begin(),
                                       next_state1.getVector().end(), 0);
  unsigned next2_sum = std::accumulate(next_state2.getVector().begin(),
                                       next_state2.getVector().end(), 0);

  EXPECT_EQ(original_sum, next1_sum);
  EXPECT_EQ(original_sum, next2_sum);
}

TEST_F(StateTest, GetNextStateRandomness) {
  State state(1, {1, 0, 0, 0, 0, 0});   // 材料1を1個持つ状態
  Action action(1, {1, 0, 0, 0, 0, 0}); // 材料1を1個使うアクション

  // ランダム要素があるため、複数回実行すると異なる結果になる可能性がある
  State next_state1 = state.getNextState(action);
  State next_state2 = state.getNextState(action);

  EXPECT_TRUE(next_state1.isValid());
  EXPECT_TRUE(next_state2.isValid());

  // 元の状態は変更されていない
  EXPECT_EQ(state.getVector(), (std::vector<unsigned>{1, 0, 0, 0, 0, 0}));

  // 次の状態の材料の合計は同じ
  unsigned original_sum =
      std::accumulate(state.getVector().begin(), state.getVector().end(), 0);
  unsigned next1_sum = std::accumulate(next_state1.getVector().begin(),
                                       next_state1.getVector().end(), 0);
  unsigned next2_sum = std::accumulate(next_state2.getVector().begin(),
                                       next_state2.getVector().end(), 0);

  EXPECT_EQ(original_sum, next1_sum);
  EXPECT_EQ(original_sum, next2_sum);
}

// 例外安全性のテスト
TEST_F(StateTest, ExceptionSafety) {
  // 無効な入力で例外が発生することを確認
  EXPECT_THROW({ State state(0, 0); }, std::invalid_argument);

  EXPECT_THROW({ State state(1, 1000); }, std::invalid_argument);

  std::vector<unsigned> invalid_vector = {2, 0, 0, 0, 0, 0};
  EXPECT_THROW({ State state(1, invalid_vector); }, std::invalid_argument);
}
