#include "ActionTable.h"
#include "State.h"
#include <algorithm>
#include <gtest/gtest.h>
#include <vector>
#include <cmath>
#include "common.h"

class ActionTableTest : public ::testing::Test {
protected:
  void SetUp() override {
    // テスト用の共通設定
  }

  void TearDown() override {
    // テスト後のクリーンアップ
  }
};

// コンストラクタテスト
TEST_F(ActionTableTest, ConstructorValidInput) {
  ActionTable table(1);
  EXPECT_NO_THROW(ActionTable(1));
  EXPECT_NO_THROW(ActionTable(2));
  EXPECT_NO_THROW(ActionTable(3));
}

TEST_F(ActionTableTest, ConstructorInvalidInput) {
  EXPECT_THROW(ActionTable(0), std::invalid_argument);
}

// getActionsテスト
TEST_F(ActionTableTest, GetActionsBasic) {
  ActionTable table(1);

  // n=1の場合、各ステートに対して有効なアクションを取得
  std::vector<unsigned> actions = table.getActions(0);
  EXPECT_FALSE(actions.empty());

  // アクションIDが有効な範囲内であることを確認
  for (unsigned action_id : actions) {
    EXPECT_LT(action_id, 6); // n=1の場合、最大アクションIDは5
  }
}

TEST_F(ActionTableTest, GetActionsDifferentStates) {
  ActionTable table(2);

  // 異なるステートに対してアクションを取得
  for (unsigned state_id = 0; state_id < 21;
       ++state_id) { // n=2の場合、最大ステートIDは20
    std::vector<unsigned> actions = table.getActions(state_id);


    for (unsigned action_id : actions) {
      EXPECT_LT(action_id, 2 * pow(3, 5)); // n=2の場合、最大アクションIDは20
    }
  }
}

// アクションの妥当性テスト
TEST_F(ActionTableTest, ActionValidity) {
  ActionTable table(1);

  // ステート0から取得できるアクションが有効であることを確認
  std::vector<unsigned> actions = table.getActions(0);

  for (unsigned action_id : actions) {
    // アクションIDが有効であることを確認
    EXPECT_GE(action_id, 0);
    EXPECT_LT(action_id, 6);
  }
}

// エッジケーステスト
TEST_F(ActionTableTest, EdgeCases) {
  ActionTable table(1);

  // 最小のステートID
  std::vector<unsigned> actions_min = table.getActions(0);
  EXPECT_FALSE(actions_min.empty());

  // 最大のステートID
  std::vector<unsigned> actions_max = table.getActions(5);
  EXPECT_FALSE(actions_max.empty());
}

// パフォーマンステスト
TEST_F(ActionTableTest, PerformanceTest) {
  ActionTable table(2);

  // 大量のアクション取得をテスト
  for (int i = 0; i < 1000; ++i) {
    for (unsigned state_id = 0; state_id < 21; ++state_id) {
      std::vector<unsigned> actions = table.getActions(state_id);
      EXPECT_FALSE(actions.empty());
    }
  }
}

// メモリテスト
TEST_F(ActionTableTest, MemoryTest) {
  // 大量のActionTableオブジェクトを作成・破棄
  for (int i = 0; i < 100; ++i) {
    ActionTable table(1);
    std::vector<unsigned> actions = table.getActions(0);
    EXPECT_FALSE(actions.empty());
  }
}

// パラメータ化テスト（異なるn値）
class DifferentNValuesActionTableTest
    : public ::testing::TestWithParam<unsigned> {};

TEST_P(DifferentNValuesActionTableTest, InitializeWithDifferentN) {
  unsigned n = GetParam();
  ActionTable table(n);

  // 各ステートに対してアクションを取得
  unsigned max_state_id = H(6, n) - 1;

  for (unsigned state_id = 0; state_id <= max_state_id; ++state_id) {
    std::vector<unsigned> actions = table.getActions(state_id);

    for(unsigned action_id : actions) {
      Action a(n, action_id);
      State s(n, state_id);

      std::vector<unsigned> v_s = s.getVector();
      std::vector<unsigned> v_a = a.getVector();

      for(int i = 0; i < 6; i++) {
        EXPECT_GE(v_s[i], v_a[i]);
      }
    }
  }
}

INSTANTIATE_TEST_SUITE_P(DifferentNValues, DifferentNValuesActionTableTest,
                         ::testing::Values(1, 2, 3));

// アクションの一意性テスト
TEST_F(ActionTableTest, ActionUniqueness) {
  ActionTable table(1);

  std::vector<unsigned> actions = table.getActions(0);

  // アクションIDが重複していないことを確認
  std::sort(actions.begin(), actions.end());
  auto it = std::unique(actions.begin(), actions.end());
  EXPECT_EQ(it, actions.end());
}

// ステートアクションペアの妥当性テスト
TEST_F(ActionTableTest, StateActionPairValidity) {
  ActionTable table(2);

  // 各ステートに対して取得したアクションが実際に有効であることを確認
  for (unsigned state_id = 0; state_id < 21; ++state_id) {
    std::vector<unsigned> actions = table.getActions(state_id);

    for (unsigned action_id : actions) {
      State s(2, state_id);
      Action a(2, action_id);

      std::vector sv = s.getVector();
      std::vector av = a.getVector();

      for(int i = 0; i < 5; i++) {
        EXPECT_GE(sv[i], av[i]);
      }
    }
  }
}

TEST_F(ActionTableTest, CountOfActionListN6) {
  ActionTable table(6);

  unsigned total = 0;
  for (unsigned state_id = 0; state_id < H(6, 6); ++state_id) {
    State s(6, state_id);
    std::vector<unsigned> v = s.getVector();

    std::vector<unsigned> actions = table.getActions(state_id);

    unsigned a = 1;
    for(int i = 0 ; i<6; i++) {
      a *= v[i] + 1;
    }
    total += actions.size();
    EXPECT_EQ(actions.size(), a);
  }
  EXPECT_EQ(12376, total);
}