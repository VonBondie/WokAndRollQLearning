#include "QTable.h"
#include "common.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <climits>
#include <limits>
#include <iomanip>

QTable::QTable(unsigned _n, unsigned _k_max) {
  if (_n <= 0 || _k_max <= 0) {
    throw std::invalid_argument("Invalid n or k");
  }
  n = _n;
  k_max = _k_max;

  table.resize(k_max + 1);
  max_q_ksa.resize(k_max + 1);
  learning_times.resize(k_max + 1);
  for (unsigned i = 0; i <= k_max; i++) {
    table[i].resize(H(6, n));
    max_q_ksa[i].resize(H(6, n));
    learning_times[i].resize(H(6, n));
  }

  for (unsigned i = 0; i < H(6, n); i++) {
    max_q_ksa[k_max][i] = std::make_pair(0, 0.0);
  }
}

QTable::~QTable() { table.clear(); }

double QTable::v(unsigned k, unsigned s, unsigned a) const {
  auto it = table[k][s].find(a);
  return (it != table[k][s].end()) ? it->second : 0.0;
}

void QTable::updateQ(unsigned k, unsigned s, unsigned a, double q) {
  table[k][s][a] = q;
  // max_q_ksaを更新
  if (q > max_q_ksa[k][s].second) {
    max_q_ksa[k][s] = std::make_pair(a, q);
  }
  learning_times[k][s][a]++;
}

std::pair<unsigned, double> QTable::getMaxQ(unsigned k, unsigned s) const {
  return max_q_ksa[k][s];
}

unsigned QTable::getLearningTime(unsigned k, unsigned s, unsigned a) const {
  auto it = learning_times[k][s].find(a);
  return (it != learning_times[k][s].end()) ? it->second : 0;
}

void QTable::reset() {
  for (unsigned k = 0; k <= k_max; ++k) {
    for (unsigned s = 0; s < H(6, n); ++s) {
      table[k][s].clear();
      max_q_ksa[k][s] = std::make_pair(0, 0.0);
      learning_times[k][s].clear();
    }
  }
}

bool QTable::saveTable(const std::string &filename) const {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Cannot open file for writing: " << filename
              << std::endl;
    return false;
  }

  // ヘッダー情報を保存
  file << "# QTable Save File" << std::endl;
  file << "# Format: n k_max" << std::endl;
  file << n << " " << k_max << std::endl;
  file << "# Format: k s a q_value learning_time" << std::endl;

  // Q値と学習回数を保存
  for (unsigned k = 0; k <= k_max; ++k) {
    for (unsigned s = 0; s < H(6, n); ++s) {
      // Q値を保存
      for (const auto &q_pair : table[k][s]) {
        unsigned a = q_pair.first;
        double q_value = q_pair.second;
        unsigned learning_time = getLearningTime(k, s, a);
        file << k << " " << s << " " << a << " " << q_value << " "
             << learning_time << std::endl;
      }
    }
  }

  file.close();
  return true;
}

bool QTable::loadTable(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Cannot open file for reading: " << filename
              << std::endl;
    return false;
  }

  std::string line;
  unsigned file_n, file_k_max;

  // ヘッダー行をスキップ
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#') {
      continue;
    }

    // n と k_max を読み取り
    std::istringstream iss(line);
    if (!(iss >> file_n >> file_k_max)) {
      std::cerr << "Error: Invalid header format in file: " << filename
                << std::endl;
      return false;
    }
    break;
  }

  // ファイルのnとk_maxが現在のQTableと一致するかチェック
  if (file_n != n || file_k_max != k_max) {
    std::cerr << "Error: File parameters (n=" << file_n
              << ", k_max=" << file_k_max
              << ") do not match current QTable (n=" << n << ", k_max=" << k_max
              << ")" << std::endl;
    return false;
  }

  // まずテーブルをリセット
  reset();

  // データを読み込み
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#') {
      continue;
    }

    std::istringstream iss(line);
    unsigned k, s, a, learning_time;
    double q_value;

    if (!(iss >> k >> s >> a >> q_value >> learning_time)) {
      std::cerr << "Error: Invalid data format in file: " << filename
                << std::endl;
      return false;
    }

    // 範囲チェック
    if (k > k_max || s >= H(6, n)) {
      std::cerr << "Error: Data out of range in file: " << filename
                << std::endl;
      return false;
    }

    // Q値を設定
    table[k][s][a] = q_value;
    learning_times[k][s][a] = learning_time;

    // max_q_ksaを更新
    if (q_value > max_q_ksa[k][s].second) {
      max_q_ksa[k][s] = std::make_pair(a, q_value);
    }
  }

  file.close();
  return true;
}

QTable::QTableStatistics QTable::getStatistics() const {
  QTableStatistics stats = {};
  stats.total_states = H(6, n);
  stats.total_actions = 0;
  stats.learned_q_values = 0;
  stats.max_q_values_per_state = 0;
  stats.min_q_values_per_state = UINT_MAX;
  stats.max_q_value = -std::numeric_limits<double>::infinity();
  stats.min_q_value = std::numeric_limits<double>::infinity();
  
  double total_q_value = 0.0;
  unsigned total_q_count = 0;
  
  for (unsigned k = 0; k <= k_max; ++k) {
    for (unsigned s = 0; s < H(6, n); ++s) {
      unsigned q_values_in_state = 0;
      
      for (const auto& q_pair : table[k][s]) {
        stats.learned_q_values++;
        q_values_in_state++;
        
        double q_val = q_pair.second;
        total_q_value += q_val;
        total_q_count++;
        
        stats.max_q_value = std::max(stats.max_q_value, q_val);
        stats.min_q_value = std::min(stats.min_q_value, q_val);
      }
      
      if (q_values_in_state > 0) {
        stats.max_q_values_per_state = std::max(stats.max_q_values_per_state, q_values_in_state);
        stats.min_q_values_per_state = std::min(stats.min_q_values_per_state, q_values_in_state);
      }
    }
  }
  
  // 総行動数を計算（ActionTableが必要だが、ここでは概算）
  // 実際の実装では、ActionTableを参照する必要がある
  stats.total_actions = stats.learned_q_values; // 暫定的な値
  
  if (stats.learned_q_values > 0) {
    stats.avg_q_values_per_state = static_cast<double>(stats.learned_q_values) / (stats.total_states * (k_max + 1));
    stats.avg_q_value = total_q_value / total_q_count;
  } else {
    stats.avg_q_values_per_state = 0.0;
    stats.avg_q_value = 0.0;
  }
  
  if (stats.min_q_values_per_state == UINT_MAX) {
    stats.min_q_values_per_state = 0;
  }
  
  return stats;
}

void QTable::validateConsistency() const {
  std::cout << "=== QTable整合性検証 ===" << std::endl;
  
  // 基本パラメータの検証
  if (n == 0 || k_max == 0) {
    std::cerr << "エラー: 無効なパラメータ (n=" << n << ", k_max=" << k_max << ")" << std::endl;
    return;
  }
  
  // テーブルサイズの検証
  if (table.size() != k_max + 1) {
    std::cerr << "エラー: テーブルサイズが不正 (期待: " << (k_max + 1) 
              << ", 実際: " << table.size() << ")" << std::endl;
    return;
  }
  
  for (unsigned k = 0; k <= k_max; ++k) {
    if (table[k].size() != H(6, n)) {
      std::cerr << "エラー: k=" << k << " の状態テーブルサイズが不正 (期待: " 
                << H(6, n) << ", 実際: " << table[k].size() << ")" << std::endl;
      return;
    }
    
    if (max_q_ksa[k].size() != H(6, n)) {
      std::cerr << "エラー: k=" << k << " のmax_q_ksaサイズが不正 (期待: " 
                << H(6, n) << ", 実際: " << max_q_ksa[k].size() << ")" << std::endl;
      return;
    }
    
    if (learning_times[k].size() != H(6, n)) {
      std::cerr << "エラー: k=" << k << " のlearning_timesサイズが不正 (期待: " 
                << H(6, n) << ", 実際: " << learning_times[k].size() << ")" << std::endl;
      return;
    }
  }
  
  // max_q_ksaの整合性検証
  for (unsigned k = 0; k <= k_max; ++k) {
    for (unsigned s = 0; s < H(6, n); ++s) {
      if (!table[k][s].empty()) {
        auto max_q = max_q_ksa[k][s];
        bool found_max = false;
        
        for (const auto& q_pair : table[k][s]) {
          if (q_pair.first == max_q.first && std::abs(q_pair.second - max_q.second) < 1e-10) {
            found_max = true;
            break;
          }
        }
        
        if (!found_max) {
          std::cerr << "警告: k=" << k << ", s=" << s 
                    << " でmax_q_ksaと実際のQ値が一致しません" << std::endl;
        }
      }
    }
  }
  
  std::cout << "QTable整合性検証完了" << std::endl;
}

void QTable::printDetailedStatistics() const {
  QTableStatistics stats = getStatistics();
  
  std::cout << "\n=== QTable詳細統計 ===" << std::endl;
  std::cout << "基本パラメータ:" << std::endl;
  std::cout << "  ダイス数 (n): " << n << std::endl;
  std::cout << "  最大振り直し回数 (k_max): " << k_max << std::endl;
  std::cout << "  状態数: " << stats.total_states << std::endl;
  
  std::cout << "\nQ値統計:" << std::endl;
  std::cout << "  学習済みQ値数: " << stats.learned_q_values << std::endl;
  std::cout << "  状態あたりの平均Q値数: " << std::fixed << std::setprecision(2) 
            << stats.avg_q_values_per_state << std::endl;
  std::cout << "  状態あたりの最大Q値数: " << stats.max_q_values_per_state << std::endl;
  std::cout << "  状態あたりの最小Q値数: " << stats.min_q_values_per_state << std::endl;
  
  if (stats.learned_q_values > 0) {
    std::cout << "\nQ値の値統計:" << std::endl;
    std::cout << "  平均Q値: " << std::fixed << std::setprecision(4) 
              << stats.avg_q_value << std::endl;
    std::cout << "  最大Q値: " << std::fixed << std::setprecision(4) 
              << stats.max_q_value << std::endl;
    std::cout << "  最小Q値: " << std::fixed << std::setprecision(4) 
              << stats.min_q_value << std::endl;
  }
  
  // kレベル別統計
  std::cout << "\nkレベル別統計:" << std::endl;
  for (unsigned k = 0; k <= k_max; ++k) {
    unsigned learned_in_k = 0;
    for (unsigned s = 0; s < H(6, n); ++s) {
      learned_in_k += table[k][s].size();
    }
    std::cout << "  k=" << k << ": " << learned_in_k << " Q値" << std::endl;
  }
}
