#include "QTable.h"
#include "common.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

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
