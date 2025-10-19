#include <algorithm>
#include <numeric>
#include <stdexcept>

#include "Action.h"
#include "ActionTable.h"
#include "State.h"
#include "common.h"

ActionTable::ActionTable(unsigned _n) {
  if (_n <= 0) {
    throw std::invalid_argument("Invalid n");
  }
  n = _n;
  table.resize(H(6, n));
  initialize();
}

ActionTable::~ActionTable() { table.clear(); }

std::vector<unsigned> ActionTable::getActions(unsigned state_id) const {
  return table[state_id];
}

void ActionTable::initialize() {
  // 各ステートIDに対して実行可能なアクションを列挙
  for (unsigned state_id = 0; state_id < H(6, n); state_id++) {
    std::vector<unsigned> valid_actions;

    try {
      // 全アクションIDをチェックして、有効なものを列挙
      for (unsigned action_id = 0; action_id < H(6, n); action_id++) {
        try {
          // ステートベクトルとアクションベクトルの組み合わせが有効かチェック
          if (isValidStateActionPair(state_id, action_id)) {
            valid_actions.push_back(action_id);
          }
        } catch (const std::invalid_argument &) {
          // 無効なアクションIDはスキップ
          continue;
        }
      }
    } catch (const std::invalid_argument &) {
      // 無効なステートIDはスキップ
      continue;
    }

    // 有効なアクションをテーブルに保存
    table[state_id] = valid_actions;
  }
}

bool ActionTable::isValidStateActionPair(unsigned state_id,
                                         unsigned action_id) const {
  State state(n, state_id);
  std::vector<unsigned> state_vector = state.getVector();
  Action action(n, action_id);
  std::vector<unsigned> action_vector = action.getVector();

  // ステートベクトルの合計がnであることを確認
  unsigned state_sum =
      std::accumulate(state_vector.begin(), state_vector.end(), 0);
  if (state_sum != n) {
    return false;
  }

  // アクションベクトルの合計がn以下であることを確認
  unsigned action_sum =
      std::accumulate(action_vector.begin(), action_vector.end(), 0);
  if (action_sum > n) {
    return false;
  }

  // ステートベクトルとアクションベクトルの組み合わせが有効かチェック
  // ここでは、各次元でステートの値がアクションの値以上であることを確認
  // これは、アクションを実行するために十分なリソースがあることを意味する
  for (size_t i = 0; i < 6; ++i) {
    if (state_vector[i] < action_vector[i]) {
      return false;
    }
  }

  return true;
}
