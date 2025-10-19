#pragma once

#include "QTable.h"
#include "common.h"
#include <cstdio>
#include <gtest/gtest.h>
#include <numeric>
#include <stdexcept>
#include <vector>

class QTableTest : public ::testing::Test {
protected:
  void SetUp() override {
    // テスト用の共通設定
  }

  void TearDown() override {
    // テスト後のクリーンアップ
  }
};

// コンストラクタの有効な入力テスト
TEST_F(QTableTest, ConstructorValidInput) {
  QTable qtable(1, 1);
  EXPECT_NO_THROW(QTable(6, 10));
  EXPECT_NO_THROW(QTable(1, 1));
}

// コンストラクタの無効な入力テスト
TEST_F(QTableTest, ConstructorInvalidInput) {
  EXPECT_THROW(QTable(0, 1), std::invalid_argument);
  EXPECT_THROW(QTable(1, 0), std::invalid_argument);
  EXPECT_THROW(QTable(0, 0), std::invalid_argument);
}

// vメソッドの基本テスト
TEST_F(QTableTest, VMethodBasic) {
  QTable qtable(1, 1);
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0); // 初期値は0
}

// vメソッドの異なる状態でのテスト
TEST_F(QTableTest, VMethodDifferentStates) {
  QTable qtable(2, 2); // n=2, k_max=2
  // H(6, 2) = C(6+2-1, 2) = C(7, 2) = 21
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(0, 10, 0), 0.0);
  EXPECT_EQ(qtable.v(1, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(1, 20, 0), 0.0);
}

// vメソッドの異なるアクションでのテスト
TEST_F(QTableTest, VMethodDifferentActions) {
  QTable qtable(1, 1);
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(0, 0, 1), 0.0);
  EXPECT_EQ(qtable.v(0, 0, 5), 0.0);
}

// エッジケースのテスト
TEST_F(QTableTest, EdgeCases) {
  QTable qtable(1, 1);
  EXPECT_EQ(qtable.v(0, H(6, 1) - 1, 0), 0.0); // 最大の状態ID
  EXPECT_EQ(qtable.v(0, 0, 999), 0.0);         // 存在しないアクションID
}

// パフォーマンステスト
TEST_F(QTableTest, PerformanceTest) {
  QTable qtable(6, 6); // n=6, k_max=6
  // H(6, 6) = C(6+6-1, 6) = C(11, 6) = 462
  for (unsigned k = 0; k <= 6; ++k) {
    for (unsigned s = 0; s < H(6, 6); ++s) {
      for (unsigned a = 0; a < 10; ++a) { // 仮のアクション数
        qtable.updateQ(k, s, a, static_cast<double>(k + s + a));
      }
    }
  }
  EXPECT_GE(qtable.v(0, 0, 0), 0.0);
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
  EXPECT_EQ(qtable.getLearningTime(0, 0, 0), 1);
  EXPECT_EQ(qtable.getLearningTime(0, 0, 1), 1);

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
    for (unsigned s = 0; s < H(6, 2); ++s) { // H(6, 2) = 21
      for (unsigned a = 0; a < 5; ++a) {
        double q_value = k * 10.0 + s * 1.0 + a * 0.1;
        qtable.updateQ(k, s, a, q_value);

        EXPECT_EQ(qtable.v(k, s, a), q_value);
        // updateQでlearning_timesが自動的に増加されることを確認
        EXPECT_EQ(qtable.getLearningTime(k, s, a), 1);
      }
    }
  }

  // 最大Q値の確認
  for (unsigned k = 0; k <= 2; ++k) {
    for (unsigned s = 0; s < H(6, 2); ++s) {
      auto max_q = qtable.getMaxQ(k, s);
      EXPECT_GE(max_q.second, 0.0);
    }
  }
}

// 例外安全性のテスト
TEST_F(QTableTest, ExceptionSafety) {
  EXPECT_THROW({ QTable qtable(0, 1); }, std::invalid_argument);
  EXPECT_THROW({ QTable qtable(1, 0); }, std::invalid_argument);
  EXPECT_THROW({ QTable qtable(0, 0); }, std::invalid_argument);
}

// コピーコンストラクタのテスト
TEST_F(QTableTest, CopyConstructor) {
  QTable original_qtable(1, 1);
  original_qtable.updateQ(0, 0, 0, 10.0);
  original_qtable.updateQ(0, 0, 1, 5.0);

  QTable copied_qtable = original_qtable;

  EXPECT_EQ(copied_qtable.v(0, 0, 0), 10.0);
  EXPECT_EQ(copied_qtable.v(0, 0, 1), 5.0);

  // 独立性の確認
  copied_qtable.updateQ(0, 0, 0, 20.0);
  EXPECT_EQ(original_qtable.v(0, 0, 0), 10.0);
  EXPECT_EQ(copied_qtable.v(0, 0, 0), 20.0);
}

// ムーブセマンティクスのテスト
TEST_F(QTableTest, MoveSemantics) {
  QTable original_qtable(1, 1);
  original_qtable.updateQ(0, 0, 0, 10.0);
  original_qtable.updateQ(0, 0, 1, 5.0);

  QTable moved_qtable = std::move(original_qtable);

  EXPECT_EQ(moved_qtable.v(0, 0, 0), 10.0);
  EXPECT_EQ(moved_qtable.v(0, 0, 1), 5.0);

  // 元のオブジェクトは有効だが、状態は不定
  // EXPECT_EQ(original_qtable.v(0, 0, 0), 0.0); // ムーブ後は保証されない
}

// パラメータ化テスト（異なるn値）
class DifferentNValuesQTableTest : public ::testing::TestWithParam<unsigned> {};

TEST_P(DifferentNValuesQTableTest, ConstructorWithDifferentN) {
  unsigned n_val = GetParam();
  QTable qtable(n_val, 1);
  EXPECT_NO_THROW(QTable(n_val, 1));
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(0, H(6, n_val) - 1, 0), 0.0);
}

INSTANTIATE_TEST_SUITE_P(DifferentNValues, DifferentNValuesQTableTest,
                         ::testing::Values(1, 2, 3) // n=1, n=2, n=3でテスト
);

// パラメータ化テスト（異なるk_max値）
class DifferentKMaxValuesQTableTest
    : public ::testing::TestWithParam<unsigned> {};

TEST_P(DifferentKMaxValuesQTableTest, ConstructorWithDifferentKMax) {
  unsigned k_max_val = GetParam();
  QTable qtable(1, k_max_val);
  EXPECT_NO_THROW(QTable(1, k_max_val));
  EXPECT_EQ(qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(qtable.v(k_max_val, 0, 0), 0.0);
}

INSTANTIATE_TEST_SUITE_P(
    DifferentKMaxValues, DifferentKMaxValuesQTableTest,
    ::testing::Values(1, 2, 3, 6) // k_max=1, k_max=2, k_max=3, k_max=6でテスト
);

// ファイル入出力機能のテスト
TEST_F(QTableTest, SaveLoadTable) {
  QTable qtable(2, 2);

  // テストデータを設定
  qtable.updateQ(0, 0, 0, 1.5);
  qtable.updateQ(0, 0, 1, 2.3);
  qtable.updateQ(1, 1, 0, 3.7);
  qtable.updateQ(1, 1, 1, 4.1);

  // ファイルに保存
  std::string filename = "test_qtable.txt";
  EXPECT_TRUE(qtable.saveTable(filename));

  // 新しいQTableを作成してファイルから読み込み
  QTable loaded_qtable(2, 2);
  EXPECT_TRUE(loaded_qtable.loadTable(filename));

  // データが正しく読み込まれたか確認
  EXPECT_EQ(loaded_qtable.v(0, 0, 0), 1.5);
  EXPECT_EQ(loaded_qtable.v(0, 0, 1), 2.3);
  EXPECT_EQ(loaded_qtable.v(1, 1, 0), 3.7);
  EXPECT_EQ(loaded_qtable.v(1, 1, 1), 4.1);

  // 学習回数も正しく読み込まれたか確認
  EXPECT_EQ(loaded_qtable.getLearningTime(0, 0, 0), 1);
  EXPECT_EQ(loaded_qtable.getLearningTime(0, 0, 1), 1);
  EXPECT_EQ(loaded_qtable.getLearningTime(1, 1, 0), 1);
  EXPECT_EQ(loaded_qtable.getLearningTime(1, 1, 1), 1);

  // 最大Q値も正しく読み込まれたか確認
  auto max_q = loaded_qtable.getMaxQ(0, 0);
  EXPECT_EQ(max_q.first, 1);
  EXPECT_EQ(max_q.second, 2.3);

  // テストファイルを削除
  std::remove(filename.c_str());
}

TEST_F(QTableTest, SaveLoadTableInvalidFile) {
  QTable qtable(2, 2);

  // 存在しないファイルから読み込み
  EXPECT_FALSE(qtable.loadTable("nonexistent_file.txt"));

  // 無効なディレクトリに保存
  EXPECT_FALSE(qtable.saveTable("/invalid/path/file.txt"));
}

TEST_F(QTableTest, SaveLoadTableWrongParameters) {
  QTable qtable1(2, 2);
  QTable qtable2(3, 3);

  // テストデータを設定
  qtable1.updateQ(0, 0, 0, 1.5);

  // ファイルに保存
  std::string filename = "test_qtable_wrong_params.txt";
  EXPECT_TRUE(qtable1.saveTable(filename));

  // 異なるパラメータで読み込み（失敗するはず）
  EXPECT_FALSE(qtable2.loadTable(filename));

  // テストファイルを削除
  std::remove(filename.c_str());
}

TEST_F(QTableTest, SaveLoadTableEmpty) {
  QTable qtable(1, 1);

  // 空のテーブルを保存
  std::string filename = "test_qtable_empty.txt";
  EXPECT_TRUE(qtable.saveTable(filename));

  // 新しいQTableを作成してファイルから読み込み
  QTable loaded_qtable(1, 1);
  EXPECT_TRUE(loaded_qtable.loadTable(filename));

  // 空のテーブルが正しく読み込まれたか確認
  EXPECT_EQ(loaded_qtable.v(0, 0, 0), 0.0);
  EXPECT_EQ(loaded_qtable.getLearningTime(0, 0, 0), 0);

  // テストファイルを削除
  std::remove(filename.c_str());
}
