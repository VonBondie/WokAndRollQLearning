#include <gtest/gtest.h>
#include <vector>
#include <stdexcept>
#include "IDVectorConverter.h"

class IDVectorConverterTest : public ::testing::Test {
protected:
  void SetUp() override {
      // テスト用のセットアップ
  }
  
  void TearDown() override {
      // テスト用のクリーンアップ
  }
};

// コンストラクタのテスト
TEST_F(IDVectorConverterTest, ConstructorValidInput) {
  EXPECT_NO_THROW({
      IDVectorConverter converter(3);
  });
}

TEST_F(IDVectorConverterTest, ConstructorInvalidInput) {
  EXPECT_THROW({
      IDVectorConverter converter(0);
  }, std::invalid_argument);
}

// initialize メソッドのテスト
TEST_F(IDVectorConverterTest, InitializeValidInput) {
  IDVectorConverter converter(1);
  EXPECT_TRUE(converter.initialize(2));
}

TEST_F(IDVectorConverterTest, InitializeInvalidInput) {
  IDVectorConverter converter(1);
  EXPECT_FALSE(converter.initialize(0));
}

// convert メソッドのテスト
TEST_F(IDVectorConverterTest, ConvertBasic) {
  IDVectorConverter converter1(1);
  std::vector<unsigned> result1 = converter1.convert(0);
  EXPECT_EQ(result1.size(), 6);
  
  IDVectorConverter converter2(2);
  std::vector<unsigned> result2 = converter2.convert(0);
  EXPECT_EQ(result2.size(), 6);
}

TEST_F(IDVectorConverterTest, ConvertEdgeCases) {
  IDVectorConverter converter(3);
  
  // 最初のID
  std::vector<unsigned> result_first = converter.convert(0);
  EXPECT_EQ(result_first.size(), 6);
  
  // 最後のID（H(6,3) - 1）
  unsigned last_id = C(6 + 3 - 1, 3) - 1;
  std::vector<unsigned> result_last = converter.convert(last_id);
  EXPECT_EQ(result_last.size(), 6);
}

TEST_F(IDVectorConverterTest, ConvertInvalidId) {
  IDVectorConverter converter(2);
  
  // 範囲外のIDでテスト
  unsigned invalid_id = C(6 + 2 - 1, 2) + 1;
  EXPECT_THROW({
      converter.convert(invalid_id);
  }, std::out_of_range);
}

TEST_F(IDVectorConverterTest, VectorProperties) {
  IDVectorConverter converter(2);
  std::vector<unsigned> result = converter.convert(0);
  
  // ベクトルの要素の合計がnと等しいことを確認
  unsigned sum = 0;
  for (unsigned val : result) {
      sum += val;
  }
  EXPECT_EQ(sum, 2);
}

TEST_F(IDVectorConverterTest, MultipleConversions) {
  IDVectorConverter converter(3);
  
  // 複数のIDで変換をテスト
  for (unsigned i = 0; i < std::min(10u, (unsigned)C(6 + 3 - 1, 3)); i++) {
      std::vector<unsigned> result = converter.convert(i);
      EXPECT_EQ(result.size(), 6);
      
      // 各ベクトルの要素の合計がnと等しいことを確認
      unsigned sum = 0;
      for (unsigned val : result) {
          sum += val;
      }
      EXPECT_EQ(sum, 3);
  }
}

// パラメータ化テスト（複数のn値でテスト）
class IDVectorConverterParamTest : public ::testing::TestWithParam<unsigned> {
protected:
  void SetUp() override {
      n = GetParam();
  }
  
  unsigned n;
};

TEST_P(IDVectorConverterParamTest, ConvertWithDifferentN) {
  IDVectorConverter converter(n);
  
  // 最初のIDをテスト
  std::vector<unsigned> result = converter.convert(0);
  EXPECT_EQ(result.size(), 6);
  
  // ベクトルの要素の合計がnと等しいことを確認
  unsigned sum = 0;
  for (unsigned val : result) {
      sum += val;
  }
  EXPECT_EQ(sum, n);
}

INSTANTIATE_TEST_SUITE_P(
  DifferentNValues,
  IDVectorConverterParamTest,
  ::testing::Values(1, 2, 3, 4, 5)
);

// デスクトップテスト（特定のケースを詳細にテスト）
TEST_F(IDVectorConverterTest, SpecificCaseN1) {
  IDVectorConverter converter(1);
  
  // n=1の場合、各IDは異なる位置に1を持つべき
  for (unsigned i = 0; i < 6; i++) {
      std::vector<unsigned> result = converter.convert(i);
      EXPECT_EQ(result.size(), 6);
      
      // 1つの要素のみが1で、他は0であるべき
      unsigned sum = 0;
      for (unsigned val : result) {
          sum += val;
      }
      EXPECT_EQ(sum, 1);
  }
}

// エラーハンドリングのテスト
TEST_F(IDVectorConverterTest, ErrorHandling) {
  // 無効なnでのコンストラクタ
  EXPECT_THROW({
      IDVectorConverter converter(0);
  }, std::invalid_argument);
  
  // 正常なコンストラクタ
  IDVectorConverter converter(1);
  
  // 範囲外のID
  EXPECT_THROW({
      converter.convert(1000);
  }, std::out_of_range);
}