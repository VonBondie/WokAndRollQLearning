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
  std::vector<unsigned> invalid_vector = {2, 0, 0, 0, 0, 0}; // 合計が1でない
  EXPECT_THROW({ State state(1, invalid_vector); }, std::invalid_argument);
}

// getID() メソッドのテスト
TEST_F(StateTest, GetID) {
  State state(1, 0);
  EXPECT_EQ(state.getID(), 0);

  State state2(1, 5);
  EXPECT_EQ(state2.getID(), 5);
}

// getVector() メソッドのテスト
TEST_F(StateTest, GetVector) {
  State state(1, 0);
  const std::vector<unsigned> &vector = state.getVector();
  EXPECT_EQ(vector.size(), 6);

  // ベクトルの要素の合計がnと等しいことを確認
  unsigned sum = std::accumulate(vector.begin(), vector.end(), 0u);
  EXPECT_EQ(sum, 1u);
}

// isValid() メソッドのテスト
TEST_F(StateTest, IsValid) {
  State valid_state(1, 0);
  EXPECT_TRUE(valid_state.isValid());

  // 無効な状態のテスト（例外が発生するため、try-catchで処理）
  try {
    State invalid_state(0, 0);
    EXPECT_FALSE(invalid_state.isValid());
  } catch (const std::invalid_argument &) {
    // 例外が発生する場合は正常
  }
}

// IDとベクトルの変換の一貫性テスト
TEST_F(StateTest, IDVectorConsistency) {
  // n=1の場合のテスト
  for (unsigned i = 0; i < 6; i++) {
    State state_from_id(1, i);
    const std::vector<unsigned> &vector = state_from_id.getVector();

    // ベクトルからStateを作成
    State state_from_vector(1, vector);

    // IDが一致することを確認
    EXPECT_EQ(state_from_id.getID(), state_from_vector.getID());
  }
}

// ベクトルの検証テスト
TEST_F(StateTest, VectorValidation) {
  // 有効なベクトル
  std::vector<unsigned> valid_vector1 = {1, 0, 0, 0, 0, 0};
  std::vector<unsigned> valid_vector2 = {0, 1, 0, 0, 0, 0};
  std::vector<unsigned> valid_vector3 = {0, 0, 0, 0, 0, 1};

  EXPECT_NO_THROW({
    State state1(1, valid_vector1);
    State state2(1, valid_vector2);
    State state3(1, valid_vector3);
  });

  // 無効なベクトル
  std::vector<unsigned> invalid_vector1 = {2, 0, 0, 0, 0, 0}; // 合計が1でない
  std::vector<unsigned> invalid_vector2 = {0, 0, 0, 0, 0, 0}; // 合計が0
  std::vector<unsigned> invalid_vector3 = {1, 1, 0, 0, 0, 0}; // 合計が2

  EXPECT_THROW({ State state1(1, invalid_vector1); }, std::invalid_argument);

  EXPECT_THROW({ State state2(1, invalid_vector2); }, std::invalid_argument);

  EXPECT_THROW({ State state3(1, invalid_vector3); }, std::invalid_argument);
}

// 異なるn値でのテスト
TEST_F(StateTest, DifferentNValues) {
  // n=2の場合のテスト
  std::vector<unsigned> valid_vector_n2 = {1, 1, 0, 0, 0, 0};
  EXPECT_NO_THROW({
    State state(2, valid_vector_n2);
    EXPECT_TRUE(state.isValid());
  });

  // n=3の場合のテスト
  std::vector<unsigned> valid_vector_n3 = {1, 1, 1, 0, 0, 0};
  EXPECT_NO_THROW({
    State state(3, valid_vector_n3);
    EXPECT_TRUE(state.isValid());
  });
}

// エッジケースのテスト
TEST_F(StateTest, EdgeCases) {
  // n=1, ID=0（最初のID）
  State state1(1, 0);
  EXPECT_TRUE(state1.isValid());
  EXPECT_EQ(state1.getID(), 0);

  // n=1, ID=5（最後のID）
  State state2(1, 5);
  EXPECT_TRUE(state2.isValid());
  EXPECT_EQ(state2.getID(), 5);

  // 最大のn値でのテスト
  State state3(6, std::vector<unsigned>{0, 0, 0, 0, 0, 6});
  EXPECT_TRUE(state3.isValid());
}

// パフォーマンステスト（大量のIDでのテスト）
TEST_F(StateTest, PerformanceTest) {
  const unsigned n = 2;
  const unsigned max_id = H(6, n);

  // 最初の10個のIDでテスト
  for (unsigned i = 0; i < std::min(10u, max_id); i++) {
    EXPECT_NO_THROW({
      State state(n, i);
      EXPECT_TRUE(state.isValid());

      const std::vector<unsigned> &vector = state.getVector();
      unsigned sum = std::accumulate(vector.begin(), vector.end(), 0u);
      EXPECT_EQ(sum, n);
    });
  }
}

// コピーコンストラクタと代入演算子のテスト
TEST_F(StateTest, CopyConstructor) {
  State original(1, 0);
  State copy = original;

  EXPECT_EQ(original.getID(), copy.getID());
  EXPECT_EQ(original.isValid(), copy.isValid());
}

// ムーブセマンティクスのテスト
TEST_F(StateTest, MoveSemantics) {
  State state1(1, 0);
  unsigned original_id = state1.getID();
  bool original_valid = state1.isValid();

  State state2 = std::move(state1);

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
