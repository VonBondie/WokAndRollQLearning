#pragma once
#include <string>
#include <vector>

typedef std::pair<std::vector<unsigned>, unsigned> Recipe;

class ValueTable {
public:
  ValueTable(unsigned _n);
  ~ValueTable();

  unsigned getValue(unsigned state_id) const;
  unsigned operator[](unsigned state_id) const;

  bool createTable(const std::vector<Recipe> &recipes);
  bool loadTable(std::string filename);
  bool saveTable(std::string filename);

  // 最大価値の取得
  // std::pair<unsigned, unsigned> getMaxValue() const;

private:
  unsigned n;
  std::vector<unsigned> values;
  std::pair<unsigned, unsigned> max_value;

  unsigned solveKnapsack(const std::vector<unsigned> &materials,
                       const std::vector<Recipe> &recipes) const;
};
