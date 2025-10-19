#include "ValueTable.h"
#include "State.h"
#include "common.h"
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <vector>

ValueTable::ValueTable(unsigned _n) {
  if (_n <= 0) {
    throw std::invalid_argument("Invalid n");
  }
  n = _n;

  // 全ステートIDの数だけ価値テーブルを初期化
  unsigned size = H(6, n);
  values.resize(size, 0);
}

ValueTable::~ValueTable() { values.clear(); }

unsigned ValueTable::getValue(unsigned state_id) const {
  if (state_id >= values.size()) {
    throw std::out_of_range("State ID out of range");
  }
  return values[state_id];
}

unsigned ValueTable::operator[](unsigned state_id) const {
  return getValue(state_id);
}

bool ValueTable::createTable(const std::vector<Recipe> &recipes) {
  if (recipes.empty()) {
    return false;
  }

  for (unsigned state_id = 0; state_id < values.size(); state_id++) {
    try {
      State state(n, state_id);
      std::vector<unsigned> state_vector = state.getVector();

      // ナップサック問題を解いて最大価値を計算
      unsigned max_value = solveKnapsack(state_vector, recipes);
      values[state_id] = max_value;
    } catch (const std::invalid_argument &) {
      // 無効なステートIDはスキップ
      values[state_id] = 0;
    }
  }

  return true;
}

unsigned ValueTable::solveKnapsack(const std::vector<unsigned> &materials,
                                   const std::vector<Recipe> &recipes) const {
  if (materials.size() != 6) {
    return 0;
  }

  // 材料の合計が0の場合は価値0を返す
  unsigned total_materials = 0;
  for (unsigned i = 0; i < 6; ++i) {
    total_materials += materials[i];
  }
  if (total_materials == 0) {
    return 0;
  }

  unsigned max_value = 0;

  // 各レシピについて、作れるかどうかをチェック
  for (const auto &recipe : recipes) {
    const std::vector<unsigned> &required = recipe.first;
    unsigned value = recipe.second;

    // このレシピを作れるかチェック
    bool can_make = true;
    for (unsigned i = 0; i < 6; ++i) {
      if (materials[i] < required[i]) {
        can_make = false;
        break;
      }
    }

    if (can_make) {
      // このレシピを作った場合の残り材料を計算
      std::vector<unsigned> remaining_materials = materials;
      for (unsigned i = 0; i < 6; ++i) {
        remaining_materials[i] -= required[i];
      }

      // 残り材料で作れる最大価値を再帰的に計算
      // 無限再帰を防ぐため、材料の合計が減っていることを確認
      unsigned remaining_total = 0;
      for (unsigned i = 0; i < 6; ++i) {
        remaining_total += remaining_materials[i];
      }

      if (remaining_total < total_materials) {
        unsigned remaining_value = solveKnapsack(remaining_materials, recipes);
        unsigned total_value = value + remaining_value;
        max_value = std::max(max_value, total_value);
      } else {
        // 材料が減らない場合は、このレシピの価値のみを考慮
        max_value = std::max(max_value, value);
      }
    }
  }

  return max_value;
}

bool ValueTable::loadTable(std::string filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    return false;
  }

  // ファイル形式: 最初の行にnの値、2行目以降に価値データ
  unsigned file_n;
  file >> file_n;

  if (file_n != n) {
    file.close();
    return false;
  }

  // 価値データを読み込み
  for (unsigned i = 0; i < values.size(); ++i) {
    if (!(file >> values[i])) {
      file.close();
      return false;
    }
  }

  file.close();
  return true;
}

bool ValueTable::saveTable(std::string filename) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    return false;
  }

  // ファイル形式: 最初の行にnの値、2行目以降に価値データ
  file << n << std::endl;

  for (unsigned value : values) {
    file << value << std::endl;
  }

  file.close();
  return true;
}
