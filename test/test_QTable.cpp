#include "QTable.h"
#include <gtest/gtest.h>
#include <stdexcept>

class QTableTest : public ::testing::Test {
protected:
  void SetUp() override {
    // テスト用の共通設定
  }

  void TearDown() override {
    // テスト後のクリーンアップ
  }
};

// コンストラクタテスト
TEST_F(QTableTest, ConstructorValidInput) {
  EXPECT_NO_THROW(QTable(1, 1));
  EXPECT_NO_THROW(QTable(2, 3));
  EXPECT_NO_THROW(QTable(3, 5));
}

TEST_F(QTableTest, ConstructorInvalidInput) {
  EXPECT_THROW(QTable(0, 1), std::invalid_argument);
  EXPECT_THROW(QTable(1, 0), std::invalid_argument);
  EXPECT_THROW(QTable(0, 0), std::invalid_argument);
}

// vメソッドのテスト
TEST_F(QTableTest, VMethodBasic) {
  QTable qtable(1, 1);

  // 初期値は0であることを確認
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(1, 0, 0), 0.0);
}

TEST_F(QTableTest, VMethodDifferentStates) {
  QTable qtable(2, 2);

  // 異なる状態でのアクセス
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(0, 1, 0), 0.0);
  EXPECT_EQ(qtable.v(1, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(1, 1, 0), 0.0);
}

TEST_F(QTableTest, VMethodDifferentActions) {
  QTable qtable(1, 1);

  // 異なるアクションでのアクセス
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(0, 0, 1), 0.0);
  EXPECT_EQ(qtable.v(0, 0, 2), 0.0);
}

// エッジケーステスト
TEST_F(QTableTest, EdgeCases) {
  QTable qtable(1, 1);

  // 境界値でのアクセス
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(1, 0, 0), 0.0);
}

// パフォーマンステスト
TEST_F(QTableTest, PerformanceTest) {
  QTable qtable(2, 2);

  // 大量のアクセスをテスト
  for (unsigned k = 0; k <= 2; ++k) {
    for (unsigned s = 0; s < 21; ++s) { // H(6, 2) = 21
      for (unsigned a = 0; a < 10; ++a) {
        EXPECT_EQ(qtable.v(k, s, a), 0.0);
      }
    }
  }
}

// メモリテスト
TEST_F(QTableTest, MemoryTest) {
  // 大量のQTableオブジェクトを作成・破棄
  for (int i = 0; i < 100; ++i) {
    QTable qtable(1, 1);
    EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  }
}

// updateQメソッドのテスト
TEST_F(QTableTest, UpdateQBasic) {
  QTable qtable(1, 1);

  // Q値を更新
  qtable.updateQ(0, 0, 0, 5.5);
  EXPECT_EQ(qtable.v(0, 0, 0), 5.5);

  // 別のアクションのQ値を更新
  qtable.updateQ(0, 0, 1, 3.2);
  EXPECT_EQ(qtable.v(0, 0, 1), 3.2);
  EXPECT_EQ(qtable.v(0, 0, 0), 5.5); // 既存の値は保持される
}

// getMaxQメソッドのテスト
TEST_F(QTableTest, GetMaxQMethod) {
  QTable qtable(1, 1);

  // 初期値は(0, 0.0)
  auto max_q = qtable.getMaxQ(0, 0);
  EXPECT_EQ(max_q.first, 0);
  EXPECT_EQ(max_q.second, 0.0);

  // Q値を更新して最大値を確認
  qtable.updateQ(0, 0, 0, 3.0);
  qtable.updateQ(0, 0, 1, 5.0);
  qtable.updateQ(0, 0, 2, 2.0);

  max_q = qtable.getMaxQ(0, 0);
  EXPECT_EQ(max_q.first, 1); // アクション1が最大
  EXPECT_EQ(max_q.second, 5.0);
}

// getLearningTimeメソッドのテスト
TEST_F(QTableTest, GetLearningTimeMethod) {
  QTable qtable(1, 1);

  // 初期値は0
  EXPECT_EQ(qtable.getLearningTime(0, 0, 0), 0);
  EXPECT_EQ(qtable.getLearningTime(0, 0, 1), 0);
}

// resetメソッドのテスト
TEST_F(QTableTest, ResetMethod) {
  QTable qtable(1, 1);

  // データを設定
  qtable.updateQ(0, 0, 0, 5.0);
  qtable.updateQ(0, 0, 1, 3.0);

  // リセット前の確認
  EXPECT_EQ(qtable.v(0, 0, 0), 5.0);
  EXPECT_EQ(qtable.v(0, 0, 1), 3.0);
  EXPECT_GE(qtable.getLearningTime(0, 0, 0), 1);
  EXPECT_GE(qtable.getLearningTime(0, 0, 1), 1);

  // リセット
  qtable.reset();

  // リセット後の確認
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(0, 0, 1), 0.0);
  EXPECT_EQ(qtable.getLearningTime(0, 0, 0), 0);
  EXPECT_EQ(qtable.getLearningTime(0, 0, 1), 0);

  auto max_q = qtable.getMaxQ(0, 0);
  EXPECT_EQ(max_q.first, 0);
  EXPECT_EQ(max_q.second, 0.0);
}

// 統合テスト
TEST_F(QTableTest, IntegrationTest) {
  QTable qtable(2, 2);

  // 複数の状態とアクションでQ学習をシミュレート
  for (unsigned k = 0; k <= 2; ++k) {
    for (unsigned s = 0; s < 21; ++s) { // H(6, 2) = 21
      for (unsigned a = 0; a < 5; ++a) {
        double q_value = k * 10.0 + s * 1.0 + a * 0.1;
        qtable.updateQ(k, s, a, q_value);

        EXPECT_EQ(qtable.v(k, s, a), q_value);
        // updateQでlearning_timesが自動的に増加されることを確認
        EXPECT_GE(qtable.getLearningTime(k, s, a), 1);
      }
    }
  }

  // 最大Q値の確認
  for (unsigned k = 0; k <= 2; ++k) {
    for (unsigned s = 0; s < 21; ++s) {
      auto max_q = qtable.getMaxQ(k, s);
      EXPECT_GE(max_q.second, 0.0);
    }
  }
}

// パラメータ化テスト（異なるn値）
class DifferentNValuesQTableTest : public ::testing::TestWithParam<unsigned> {};

TEST_P(DifferentNValuesQTableTest, ConstructorWithDifferentN) {
  unsigned n = GetParam();
  QTable qtable(n, 1);

  // 基本的なアクセスが可能であることを確認
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(1, 0, 0), 0.0);
}

INSTANTIATE_TEST_SUITE_P(DifferentNValues, DifferentNValuesQTableTest,
                         ::testing::Values(1, 2, 3));

// パラメータ化テスト（異なるk_max値）
class DifferentKMaxValuesQTableTest
    : public ::testing::TestWithParam<unsigned> {};

TEST_P(DifferentKMaxValuesQTableTest, ConstructorWithDifferentKMax) {
  unsigned k_max = GetParam();
  QTable qtable(1, k_max);

  // 基本的なアクセスが可能であることを確認
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(k_max, 0, 0), 0.0);
}

INSTANTIATE_TEST_SUITE_P(DifferentKMaxValues, DifferentKMaxValuesQTableTest,
                         ::testing::Values(1, 2, 3, 5));

// 例外安全性テスト
TEST_F(QTableTest, ExceptionSafety) {
  // 無効なパラメータでの例外が正しく投げられることを確認
  EXPECT_THROW(QTable(0, 1), std::invalid_argument);
  EXPECT_THROW(QTable(1, 0), std::invalid_argument);

  // 有効なパラメータでは例外が投げられないことを確認
  EXPECT_NO_THROW(QTable(1, 1));
}

// コピーコンストラクタテスト（コンパイラが生成するもの）
TEST_F(QTableTest, CopyConstructor) {
  QTable qtable1(1, 1);
  QTable qtable2 = qtable1;

  // コピーされたオブジェクトが同じ値を返すことを確認
  EXPECT_EQ(qtable1.v(0, 0, 0), qtable2.v(0, 0, 0));
}

// ムーブセマンティクステスト（コンパイラが生成するもの）
TEST_F(QTableTest, MoveSemantics) {
  QTable qtable1(1, 1);
  QTable qtable2 = std::move(qtable1);

  // ムーブされたオブジェクトが正常に動作することを確認
  EXPECT_EQ(qtable2.v(0, 0, 0), 0.0);
}
