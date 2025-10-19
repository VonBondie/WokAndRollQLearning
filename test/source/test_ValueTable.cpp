#include "ValueTable.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <gtest/gtest.h>
#include <vector>

class ValueTableTest : public ::testing::Test {
protected:
  void SetUp() override {
    // テスト用の共通設定
  }

  void TearDown() override {
    // テスト後のクリーンアップ
  }
};

// コンストラクタテスト
TEST_F(ValueTableTest, ConstructorValidInput) {
  EXPECT_NO_THROW(ValueTable(1));
  EXPECT_NO_THROW(ValueTable(2));
  EXPECT_NO_THROW(ValueTable(3));
}

TEST_F(ValueTableTest, ConstructorInvalidInput) {
  EXPECT_THROW(ValueTable(0), std::invalid_argument);
}

// 基本機能テスト
TEST_F(ValueTableTest, GetValue) {
  ValueTable table(1);

  // 初期値は0であることを確認
  EXPECT_EQ(table.getValue(0), 0);
  EXPECT_EQ(table[0], 0);

  // 範囲外のアクセスで例外が発生することを確認
  EXPECT_THROW(table.getValue(10), std::out_of_range);
  EXPECT_THROW(table[10], std::out_of_range);
}

// createTableテスト
TEST_F(ValueTableTest, CreateTableBasic) {
  ValueTable table(1);

  // 簡単なレシピを作成
  std::vector<Recipe> recipes;
  recipes.push_back({{1, 0, 0, 0, 0, 0}, 10}); // 材料1を1個使って価値10

  EXPECT_TRUE(table.createTable(recipes));

  // ステート0（材料1を1個持っている状態）の価値を確認
  EXPECT_EQ(table.getValue(0), 10);
}

TEST_F(ValueTableTest, CreateTableMultipleRecipes) {
  ValueTable table(2);

  // 複数のレシピを作成
  std::vector<Recipe> recipes;
  recipes.push_back({{1, 0, 0, 0, 0, 0}, 5});  // 材料1を1個使って価値5
  recipes.push_back({{0, 1, 0, 0, 0, 0}, 8});  // 材料2を1個使って価値8
  recipes.push_back({{1, 1, 0, 0, 0, 0}, 20}); // 材料1と2を1個ずつ使って価値20

  EXPECT_TRUE(table.createTable(recipes));

  // ステート0（材料1を2個持っている状態）の価値を確認
  // 材料1を2個使って2つのレシピを作る（5+5=10）
  // 材料1と2を1個ずつ使って1つのレシピを作ることはできない（材料2が0個）
  EXPECT_EQ(table.getValue(0), 10);
}

TEST_F(ValueTableTest, CreateTableEmptyRecipes) {
  ValueTable table(1);

  std::vector<Recipe> empty_recipes;
  EXPECT_FALSE(table.createTable(empty_recipes));
}

// エッジケーステスト
TEST_F(ValueTableTest, EdgeCases) {
  ValueTable table(1);

  // 材料が足りないレシピ
  std::vector<Recipe> recipes;
  recipes.push_back(
      {{2, 0, 0, 0, 0, 0},
       10}); // 材料1を2個必要だが、ステート0は材料1を1個しか持たない

  EXPECT_TRUE(table.createTable(recipes));
  EXPECT_EQ(table.getValue(0), 0); // 作れないので価値は0
}

// パフォーマンステスト
TEST_F(ValueTableTest, PerformanceTest) {
  ValueTable table(2);

  // 複数のレシピを作成
  std::vector<Recipe> recipes;
  for (int i = 0; i < 10; ++i) {
    std::vector<unsigned> materials(6, 0);
    materials[i % 6] = 1;
    recipes.push_back({materials, i + 1});
  }

  EXPECT_TRUE(table.createTable(recipes));

  // 各ステートの価値を確認
  for (unsigned i = 0; i < table.getValue(0); ++i) {
    EXPECT_GE(table.getValue(i), 0);
  }
}

// パラメータ化テスト（異なるn値）
class DifferentNValuesValueTableTest
    : public ::testing::TestWithParam<unsigned> {};

TEST_P(DifferentNValuesValueTableTest, CreateTableWithDifferentN) {
  unsigned n = GetParam();
  ValueTable table(n);

  // 簡単なレシピを作成
  std::vector<Recipe> recipes;
  recipes.push_back({{1, 0, 0, 0, 0, 0}, 10});

  EXPECT_TRUE(table.createTable(recipes));

  // 各ステートの価値を確認
  unsigned expected_size = (n == 1) ? 6 : (n == 2) ? 21 : (n == 3) ? 56 : 0;
  for (unsigned i = 0; i < expected_size; ++i) {
    EXPECT_GE(table.getValue(i), 0);
  }
}

INSTANTIATE_TEST_SUITE_P(DifferentNValues, DifferentNValuesValueTableTest,
                         ::testing::Values(1, 2, 3));

// レシピの組み合わせテスト
TEST_F(ValueTableTest, RecipeCombination) {
  ValueTable table(3);

  // 複数のレシピを作成
  std::vector<Recipe> recipes;
  recipes.push_back({{1, 0, 0, 0, 0, 0}, 5});  // 材料1を1個使って価値5
  recipes.push_back({{0, 1, 0, 0, 0, 0}, 3});  // 材料2を1個使って価値3
  recipes.push_back({{0, 0, 1, 0, 0, 0}, 7});  // 材料3を1個使って価値7
  recipes.push_back({{1, 1, 0, 0, 0, 0}, 15}); // 材料1と2を1個ずつ使って価値15

  EXPECT_TRUE(table.createTable(recipes));

  // ステート0（材料1を3個持っている状態）の価値を確認
  // 材料1を3個使って3つのレシピを作る（5+5+5=15）か、
  // 材料1と2を1個ずつ使って1つのレシピを作る（15）か
  // 後者の方が価値が高い
  EXPECT_EQ(table.getValue(0), 15);
}

// メモリテスト
TEST_F(ValueTableTest, MemoryTest) {
  // 大量のValueTableオブジェクトを作成・破棄
  for (int i = 0; i < 100; ++i) {
    ValueTable table(1);
    std::vector<Recipe> recipes;
    recipes.push_back({{1, 0, 0, 0, 0, 0}, 1});
    table.createTable(recipes);
    EXPECT_EQ(table.getValue(0), 1);
  }
}

// ファイル保存・読み込みテスト
TEST_F(ValueTableTest, SaveLoadTable) {
  ValueTable table(1);

  // レシピを作成して価値テーブルを生成
  std::vector<Recipe> recipes;
  recipes.push_back({{1, 0, 0, 0, 0, 0}, 10});
  recipes.push_back({{0, 1, 0, 0, 0, 0}, 5});

  EXPECT_TRUE(table.createTable(recipes));

  // ファイルに保存
  std::string filename = "test_value_table.txt";
  EXPECT_TRUE(table.saveTable(filename));

  // 新しいテーブルを作成してファイルから読み込み
  ValueTable loaded_table(1);
  EXPECT_TRUE(loaded_table.loadTable(filename));

  // 元のテーブルと読み込んだテーブルの価値が一致することを確認
  for (unsigned i = 0; i < 6; ++i) {
    EXPECT_EQ(table.getValue(i), loaded_table.getValue(i));
  }

  // テストファイルを削除
  std::remove(filename.c_str());
}

TEST_F(ValueTableTest, SaveLoadTableInvalidFile) {
  ValueTable table(1);

  // 存在しないファイルの読み込み
  EXPECT_FALSE(table.loadTable("nonexistent_file.txt"));

  // 無効なファイル形式の読み込み
  std::ofstream invalid_file("invalid_format.txt");
  invalid_file << "invalid data" << std::endl;
  invalid_file.close();

  EXPECT_FALSE(table.loadTable("invalid_format.txt"));

  // テストファイルを削除
  std::remove("invalid_format.txt");
}

TEST_F(ValueTableTest, SaveLoadTableWrongN) {
  ValueTable table1(1);
  ValueTable table2(2);

  // レシピを作成
  std::vector<Recipe> recipes;
  recipes.push_back({{1, 0, 0, 0, 0, 0}, 10});

  table1.createTable(recipes);

  // ファイルに保存
  std::string filename = "test_wrong_n.txt";
  EXPECT_TRUE(table1.saveTable(filename));

  // 異なるn値でテーブルを作成して読み込みを試行
  EXPECT_FALSE(table2.loadTable(filename));

  // テストファイルを削除
  std::remove(filename.c_str());
}

TEST_F(ValueTableTest, SaveLoadTableEmpty) {
  ValueTable table(1);

  // 空のテーブルを保存
  std::string filename = "test_empty.txt";
  EXPECT_TRUE(table.saveTable(filename));

  // 空のテーブルを読み込み
  ValueTable loaded_table(1);
  EXPECT_TRUE(loaded_table.loadTable(filename));

  // 全ての価値が0であることを確認
  for (unsigned i = 0; i < 6; ++i) {
    EXPECT_EQ(loaded_table.getValue(i), 0);
  }

  // テストファイルを削除
  std::remove(filename.c_str());
}
