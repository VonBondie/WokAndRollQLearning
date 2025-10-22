#include <gtest/gtest.h>
#include <iostream>
#include <string>
#include <vector>

// 各テストのヘッダーファイルをインクルード
// #include "test_Action.h"
// #include "test_IDVectorConverter.h"
// #include "test_QTable.h"
// #include "test_State.h"

int main(int argc, char **argv) {
  std::cout << "=== WokAndRoll QLearning 一括テスト ===" << std::endl;
  std::cout << "実行時刻: " << __DATE__ << " " << __TIME__ << std::endl;
  std::cout << "==========================================" << std::endl;

  // 引数がある場合は、特定のテストのみ実行
  if (argc > 1) {
    std::string test_name = argv[1];
    std::cout << "指定されたテスト: " << test_name << std::endl;

    // 特定のテストクラスのみを実行するためのフィルタリング
    std::string filter = "*" + test_name + "*";
    ::testing::GTEST_FLAG(filter) = filter.c_str();
  }

  // Google Test を初期化
  ::testing::InitGoogleTest(&argc, argv);

  // テストを実行
  int result = RUN_ALL_TESTS();

  std::cout << "==========================================" << std::endl;
  if (result == 0) {
    std::cout << "すべてのテストが正常に完了しました！" << std::endl;
  } else {
    std::cout << "テストでエラーが発生しました。" << std::endl;
  }
  std::cout << "==========================================" << std::endl;

  return result;
}
