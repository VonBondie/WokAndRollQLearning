#pragma once
#include <vector>

class ActionTable {
public:
  ActionTable(unsigned _n);
  ~ActionTable();
  std::vector<unsigned> getActions(unsigned state_id) const;
  void initialize();

private:
  unsigned n;
  std::vector<std::vector<unsigned>> table;
  bool isValidStateActionPair(unsigned state_id, unsigned action_id) const;
};