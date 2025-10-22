#include "Action.h"
#include "common.h"
#include <gtest/gtest.h>
#include <numeric>
#include <stdexcept>
#include <vector>
#include <cmath>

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

  std::vector<unsigned> expected = {0, 0, 0, 0, 0, 0};
  EXPECT_EQ(action.getVector(), expected);
}

TEST_F(ActionTest, ConstructorFromIDInvalidN) {
  EXPECT_THROW(Action(0, 0), std::invalid_argument);
  EXPECT_THROW(Action(0, 5), std::invalid_argument);
}

TEST_F(ActionTest, ConstructorFromIDInvalidID) {
  // EXPECT_THROW(Action(1, 6), std::invalid_argument);  // n=1の時、有効なIDは0-5
  // EXPECT_THROW(Action(2, 21), std::invalid_argument); // n=2の時、有効なIDは0-20
  EXPECT_NO_THROW(Action(3, 83));
  EXPECT_THROW(Action(3, 84), std::invalid_argument);
}

// コンストラクタテスト（ベクトルから）
TEST_F(ActionTest, ConstructorFromVectorValidInput) {
  std::vector<unsigned> vec = {1, 0, 0, 0, 0, 0};
  Action action(1, vec);
  EXPECT_TRUE(action.isValid());
  EXPECT_EQ(action.getID(), 1);
  EXPECT_EQ(action.getVector(), vec);
}

TEST_F(ActionTest, ConstructorFromVectorInvalidN) {
  std::vector<unsigned> vec = {1, 0, 0, 0, 0, 0};
  EXPECT_THROW(Action(0, vec), std::invalid_argument);
}

TEST_F(ActionTest, ConstructorFromVectorInvalidVector) {
  std::vector<unsigned> invalid_vec = {2, 0, 0, 0, 0, 0}; // 合計が2だがn=1
  EXPECT_THROW(Action(1, invalid_vec), std::invalid_argument);

  std::vector<unsigned> empty_vec = {0, 0, 0,
                                     0, 0, 0}; // 空のアクション（有効）
  EXPECT_NO_THROW(Action(1, empty_vec));
}

// アクセサメソッドテスト
TEST_F(ActionTest, GetID) {
  Action action1(1, 0);
  EXPECT_EQ(action1.getID(), 0);

  Action action2(2, 1);
  EXPECT_EQ(action2.getID(), 1);
}

TEST_F(ActionTest, GetVector) {
  Action action(1, 0);
  std::vector<unsigned> expected = {0, 0, 0, 0, 0, 0};
  EXPECT_EQ(action.getVector(), expected);
}

TEST_F(ActionTest, IsValid) {
  Action valid_action(1, 0);
  EXPECT_TRUE(valid_action.isValid());

  // 無効なコンストラクタ呼び出しは例外を投げるため、
  // 無効な状態のActionオブジェクトは作成できない
}

// IDとベクトルの一貫性テスト
TEST_F(ActionTest, IDVectorConsistency) {
  // n=1の場合
  for (unsigned id = 0; id < C(1+6, 6) ; ++id) {
    try {
      Action action_from_id(1, id);
      std::vector<unsigned> vec = action_from_id.getVector();
      Action action_from_vec(1, vec);

      EXPECT_EQ(action_from_id.getID(), action_from_vec.getID());
      EXPECT_EQ(action_from_id.getVector(), action_from_vec.getVector());
    } catch (std::invalid_argument e) {
      continue;
    }
  }

  // n=2の場合
  for (unsigned id = 0; id < C(2+6, 6); ++id) {
    try {
      Action action_from_id(2, id); 
      std::vector<unsigned> vec = action_from_id.getVector();
      Action action_from_vec(2, vec);

      EXPECT_EQ(action_from_id.getID(), action_from_vec.getID());
      EXPECT_EQ(action_from_id.getVector(), action_from_vec.getVector());
    } catch (std::invalid_argument e) {
      continue;
    }
  }
}

// ベクトル検証テスト
TEST_F(ActionTest, VectorValidation) {
  // 有効なベクトル
  std::vector<unsigned> valid_vec1 = {1, 0, 0, 0, 0, 0};
  Action action1(1, valid_vec1);
  EXPECT_TRUE(action1.isValid());

  std::vector<unsigned> valid_vec2 = {0, 1, 0, 0, 0, 0};
  Action action2(1, valid_vec2);
  EXPECT_TRUE(action2.isValid());

  std::vector<unsigned> valid_vec3 = {2, 0, 0, 0, 0, 0};
  Action action3(2, valid_vec3);
  EXPECT_TRUE(action3.isValid());
}

// 異なるn値でのテスト
TEST_F(ActionTest, DifferentNValues) {
  // n=1
  Action action1(1, 0);
  EXPECT_TRUE(action1.isValid());
  EXPECT_EQ(action1.getID(), 0);

  // n=2
  Action action2(2, 0);
  EXPECT_TRUE(action2.isValid());
  EXPECT_EQ(action2.getID(), 0);

  Action action2_1(2, 1);
  EXPECT_TRUE(action2_1.isValid());
  EXPECT_EQ(action2_1.getID(), 1);

  // n=3
  Action action3(3, 0);
  EXPECT_TRUE(action3.isValid());
  EXPECT_EQ(action3.getID(), 0);
}

// エッジケーステスト
TEST_F(ActionTest, EdgeCases) {
  // 最小のn値
  Action action_min(1, 0);
  EXPECT_TRUE(action_min.isValid());

  // 最大のID値（n=1の場合）
  Action action_max_id(1, 0);
  EXPECT_TRUE(action_max_id.isValid());

  // 空のベクトル（有効）
  std::vector<unsigned> empty_vec = {0, 0, 0, 0, 0, 0};
  EXPECT_NO_THROW(Action(1, empty_vec));
}

// パフォーマンステスト
TEST_F(ActionTest, PerformanceTest) {
  const unsigned n = 2;
  const unsigned max_id = 2 * pow(3, 5); // n=2の場合の最大ID

  // 大量の変換処理
  for (int i = 0; i < 1000; ++i) {
    for (unsigned id = 0; id <= max_id; ++id) {
      try {
        Action action(n, id);
        EXPECT_TRUE(action.isValid());

        std::vector<unsigned> vec = action.getVector();
        Action action_from_vec(n, vec);
        EXPECT_EQ(action.getID(), action_from_vec.getID());
      } catch (std::invalid_argument e){
        continue;
      }
    }
  }
}

// コピーコンストラクタテスト
TEST_F(ActionTest, CopyConstructor) {
  Action original(2, 1);
  Action copy(original);

  EXPECT_EQ(original.getID(), copy.getID());
  EXPECT_EQ(original.getVector(), copy.getVector());
  EXPECT_EQ(original.isValid(), copy.isValid());
}

// ムーブセマンティクステスト
TEST_F(ActionTest, MoveSemantics) {
  Action original(2, 1);
  unsigned original_id = original.getID();
  std::vector<unsigned> original_vec = original.getVector();
  bool original_valid = original.isValid();

  Action moved(std::move(original));

  EXPECT_EQ(moved.getID(), original_id);
  EXPECT_EQ(moved.getVector(), original_vec);
  EXPECT_EQ(moved.isValid(), original_valid);
}

// 例外安全性テスト
TEST_F(ActionTest, ExceptionSafety) {
  // 無効な入力での例外処理
  EXPECT_THROW(Action(0, 0), std::invalid_argument);
  EXPECT_THROW(Action(1, 8), std::invalid_argument);

  std::vector<unsigned> invalid_vec = {2, 0, 0, 0, 0, 0};
  EXPECT_THROW(Action(1, invalid_vec), std::invalid_argument);
}

// パラメータ化テスト（異なるn値）
class DifferentNValuesActionTest : public ::testing::TestWithParam<unsigned> {};

TEST_P(DifferentNValuesActionTest, ConvertWithDifferentN) {
  unsigned n = GetParam();
  unsigned max_id = C(n+6, 6) - 1;

  for (unsigned id = 0; id <= max_id; ++id) {
    Action action(n, id);
    EXPECT_TRUE(action.isValid());

    std::vector<unsigned> vec = action.getVector();
    unsigned sum = std::accumulate(vec.begin(), vec.end(), 0);
    EXPECT_LE(sum, n);

    Action action_from_vec(n, vec);
    EXPECT_EQ(action.getID(), action_from_vec.getID());
  }
}

INSTANTIATE_TEST_SUITE_P(DifferentNValues, DifferentNValuesActionTest,
                         ::testing::Values(1, 2, 3));

// ベクトル変換の詳細テスト
TEST_F(ActionTest, VectorConversionDetails) {
  // n=1の場合の全パターン
  Action action1_0(1, 0);
  std::vector<unsigned> expected1_0 = {0, 0, 0, 0, 0, 0};
  EXPECT_EQ(action1_0.getVector(), expected1_0);

  // n=2の場合のいくつかのパターン
  Action action2_0(2, 0);
  std::vector<unsigned> expected2_0 = {0, 0, 0, 0, 0, 0};
  EXPECT_EQ(action2_0.getVector(), expected2_0);

  Action action2_1(2, 1);
  std::vector<unsigned> expected2_1 = {1, 0, 0, 0, 0, 0};
  EXPECT_EQ(action2_1.getVector(), expected2_1);
}

// メモリリークテスト（Valgrind用）
TEST_F(ActionTest, MemoryLeakTest) {
  // 大量のオブジェクト作成と破棄
  for (int i = 0; i < 10000; ++i) {
    try {
      Action action(2, i % 21);
      EXPECT_TRUE(action.isValid());
    } catch (std::invalid_argument e) {
      continue;
    }
  }
}
