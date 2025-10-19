#include "RecipeLoader.h"
#include "ValueTable.h"
#include "common.h"
#include <chrono>
#include <climits>
#include <iomanip>
#include <iostream>
#include <string>

void printUsage(const char *program_name) {
  std::cout << "使用方法: " << program_name << " [オプション]" << std::endl;
  std::cout << "オプション:" << std::endl;
  std::cout << "  -r <ファイル>       レシピファイル (必須)" << std::endl;
  std::cout << "  -n <数値>           ダイス数 (デフォルト: 6)" << std::endl;
  std::cout << "  -o <ファイル>       出力ファイル (デフォルト: "
               "value_table_<n>dice.txt)"
            << std::endl;
  std::cout << "  -h                  このヘルプを表示" << std::endl;
  std::cout << std::endl;
  std::cout << "例:" << std::endl;
  std::cout << "  " << program_name << " -r data/test_recipes_6dice.txt"
            << std::endl;
  std::cout << "  " << program_name
            << " -r my_recipes.txt -n 4 -o my_vtable.txt" << std::endl;
}

int main(int argc, char *argv[]) {
  std::cout << "=== Wok And Roll ValueTable作成ツール ===" << std::endl;

  // デフォルトパラメータ
  std::string recipe_file;
  unsigned n = 6;
  std::string output_file;

  // コマンドライン引数の解析
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];

    if (arg == "-h" || arg == "--help") {
      printUsage(argv[0]);
      return 0;
    } else if (arg == "-r" && i + 1 < argc) {
      recipe_file = argv[++i];
    } else if (arg == "-n" && i + 1 < argc) {
      n = std::stoul(argv[++i]);
    } else if (arg == "-o" && i + 1 < argc) {
      output_file = argv[++i];
    } else {
      std::cerr << "不明なオプション: " << arg << std::endl;
      printUsage(argv[0]);
      return 1;
    }
  }

  // レシピファイルが指定されていない場合はエラー
  if (recipe_file.empty()) {
    std::cerr << "エラー: レシピファイルが指定されていません" << std::endl;
    printUsage(argv[0]);
    return 1;
  }

  // 出力ファイル名が指定されていない場合はデフォルト名を生成
  if (output_file.empty()) {
    output_file = "value_table_" + std::to_string(n) + "dice.txt";
  }

  std::cout << "パラメータ:" << std::endl;
  std::cout << "  レシピファイル: " << recipe_file << std::endl;
  std::cout << "  ダイス数 (n): " << n << std::endl;
  std::cout << "  出力ファイル: " << output_file << std::endl;
  std::cout << std::endl;

  // 処理開始時間を記録
  auto start_time = std::chrono::high_resolution_clock::now();

  // レシピファイルを読み込み
  std::cout << "レシピファイルを読み込み中..." << std::endl;
  RecipeLoader loader;
  if (!loader.loadFromFile(recipe_file)) {
    std::cout << "レシピファイルの読み込みに失敗しました: " << recipe_file
              << std::endl;
    return 1;
  }

  auto load_time = std::chrono::high_resolution_clock::now();
  auto load_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
      load_time - start_time);
  std::cout << "レシピ読み込み完了: " << load_duration.count() << "ms"
            << std::endl;

  // レシピファイルのnと指定されたnが一致するかチェック
  if (loader.getN() != n) {
    std::cout << "警告: レシピファイルのダイス数(" << loader.getN()
              << ")と指定されたダイス数(" << n << ")が異なります" << std::endl;
    std::cout << "レシピファイルのダイス数(" << loader.getN() << ")を使用します"
              << std::endl;
    n = loader.getN();
  }

  std::cout << "n = " << n << std::endl;
  std::cout << "レシピ数 = " << loader.getRecipeCount() << std::endl;
  std::cout << "全ステート数 = " << H(6, n) << std::endl;

  // ValueTableを作成
  std::cout << "\nValueTableを作成中..." << std::endl;
  ValueTable valueTable(n);

  auto create_start = std::chrono::high_resolution_clock::now();
  if (!valueTable.createTable(loader.getRecipes())) {
    std::cout << "価値テーブルの作成に失敗しました" << std::endl;
    return 1;
  }
  auto create_end = std::chrono::high_resolution_clock::now();
  auto create_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
      create_end - create_start);

  std::cout << "ValueTable作成完了: " << create_duration.count() << "ms"
            << std::endl;

  // ファイルに保存
  std::cout << "\nValueTableをファイルに保存中..." << std::endl;

  auto save_start = std::chrono::high_resolution_clock::now();
  if (!valueTable.saveTable(output_file)) {
    std::cout << "ValueTableの保存に失敗しました: " << output_file << std::endl;
    return 1;
  }
  auto save_end = std::chrono::high_resolution_clock::now();
  auto save_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
      save_end - save_start);

  std::cout << "ValueTable保存完了: " << save_duration.count() << "ms"
            << std::endl;
  std::cout << "保存ファイル: " << output_file << std::endl;

  // 全体の処理時間
  auto end_time = std::chrono::high_resolution_clock::now();
  auto total_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
      end_time - start_time);

  std::cout << "\n=== 処理時間サマリー ===" << std::endl;
  std::cout << "レシピ読み込み: " << load_duration.count() << "ms" << std::endl;
  std::cout << "ValueTable作成: " << create_duration.count() << "ms"
            << std::endl;
  std::cout << "ファイル保存: " << save_duration.count() << "ms" << std::endl;
  std::cout << "総処理時間: " << total_duration.count() << "ms" << std::endl;

  // いくつかの状態の価値を表示して検証
  std::cout << "\n=== 状態価値サンプル ===" << std::endl;

  // 全ステートの価値の統計を計算
  unsigned max_value = 0;
  unsigned min_value = UINT_MAX;
  unsigned total_value = 0;
  unsigned zero_count = 0;
  unsigned total_states = H(6, n);

  for (unsigned i = 0; i < total_states; ++i) {
    unsigned value = valueTable.getValue(i);
    max_value = std::max(max_value, value);
    min_value = std::min(min_value, value);
    total_value += value;
    if (value == 0)
      zero_count++;
  }

  double avg_value = static_cast<double>(total_value) / total_states;

  std::cout << "最大価値: " << max_value << "点" << std::endl;
  std::cout << "最小価値: " << min_value << "点" << std::endl;
  std::cout << "平均価値: " << std::fixed << std::setprecision(2) << avg_value
            << "点" << std::endl;
  std::cout << "価値0の状態数: " << zero_count << "個" << std::endl;

  // 価値の高い状態をいくつか表示
  std::cout << "\n=== 高価値状態サンプル ===" << std::endl;
  unsigned high_value_count = 0;
  for (unsigned i = 0; i < total_states && high_value_count < 10; ++i) {
    unsigned value = valueTable.getValue(i);
    if (value >= 5) { // 5点以上の状態を表示
      std::cout << "状態ID " << i << ": " << value << "点" << std::endl;
      high_value_count++;
    }
  }

  std::cout << "\nValueTable作成完了！" << std::endl;
  return 0;
}
