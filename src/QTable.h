#pragma once
#include <map>
#include <string>
#include <vector>

class QTable {
public:
  QTable(unsigned _n, unsigned _k_max);
  ~QTable();

  double v(unsigned k, unsigned s, unsigned a) const;
  void updateQ(unsigned k, unsigned s, unsigned a, double q);
  std::pair<unsigned, double> getMaxQ(unsigned k, unsigned s) const;
  unsigned getLearningTime(unsigned k, unsigned s, unsigned a) const;
  void reset();

  // ファイル入出力機能
  bool saveTable(const std::string &filename) const;
  bool loadTable(const std::string &filename);

private:
  unsigned n;
  unsigned k_max;
  std::vector<std::vector<std::map<unsigned, double>>> table;
  std::vector<std::vector<std::pair<unsigned, double>>> max_q_ksa;
  std::vector<std::vector<std::map<unsigned, unsigned>>> learning_times;
  void initialize();
};