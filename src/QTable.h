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

  // デバッグ・検証機能
  struct QTableStatistics {
    unsigned total_states;
    unsigned total_actions;
    unsigned learned_q_values;
    unsigned max_q_values_per_state;
    unsigned min_q_values_per_state;
    double avg_q_values_per_state;
    double max_q_value;
    double min_q_value;
    double avg_q_value;
  };
  
  QTableStatistics getStatistics() const;
  void validateConsistency() const;
  void printDetailedStatistics() const;

private:
  unsigned n;
  unsigned k_max;
  std::vector<std::vector<std::map<unsigned, double>>> table;
  std::vector<std::vector<std::pair<unsigned, double>>> max_q_ksa;
  std::vector<std::vector<std::map<unsigned, unsigned>>> learning_times;
  void initialize();
};