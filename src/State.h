#pragma once
#include "Action.h"
#include <vector>
using namespace std;

class State {
public:
  State(unsigned _n, unsigned _id);
  State(unsigned _n, const vector<unsigned> &_v);

  unsigned getID() const;
  const vector<unsigned> &getVector() const;
  bool isValid() const;
  State getNextState(const Action &_a) const;

private:
  unsigned id;
  vector<unsigned> v;
  bool is_valid;
  unsigned n = 6;

  bool validateID(unsigned _id) const;
  bool validateVector(const vector<unsigned> &_v) const;
  vector<unsigned> convertIDToVector(unsigned _id) const;
  unsigned convertVectorToID(const vector<unsigned> &_v) const;
};