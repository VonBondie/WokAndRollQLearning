#include "State.h"
#include "IDVectorConverter.h"
#include "IDVectorConverterManager.h"
#include "common.h"
#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>

State::State(unsigned _n, unsigned _id) {
  if (_n <= 0) {
    is_valid = false;
    throw std::invalid_argument("Invalid n");
  }
  n = _n;

  if (!validateID(_id)) {
    throw std::invalid_argument("Invalid ID");
    is_valid = false;
  }

  id = _id;
  v = convertIDToVector(id);
  is_valid = true;
}

State::State(unsigned _n, const vector<unsigned> &_v) {
  if (_n <= 0) {
    is_valid = false;
    throw std::invalid_argument("Invalid n");
  }
  n = _n;

  if (!validateVector(_v)) {
    throw std::invalid_argument("Invalid Vector");
    is_valid = false;
  }
  v = _v;
  id = convertVectorToID(v);
  is_valid = true;
}

bool State::validateID(unsigned _id) const { return _id >= 0 && _id < H(6, n); }

bool State::validateVector(const vector<unsigned> &_v) const {
  return std::accumulate(_v.begin(), _v.end(), 0) == n;
}

unsigned State::convertVectorToID(const vector<unsigned> &_v) const {
  unsigned id = 0;

  int k = 1;

  vector<unsigned> v = _v;
  for (unsigned i = 1; i <= _v.size(); i++) {
    while (v[i - 1] > 0) {
      v[i - 1]--;
      unsigned x = i + k - 1;
      id += C(x - 1, k);
      k++;
    }
  }
  return id;
}

vector<unsigned> State::convertIDToVector(unsigned _id) const {
  IDVectorConverterManager &manager = IDVectorConverterManager::getInstance();
  return manager.getConverter(n).convert(_id);
}

unsigned State::getID() const { return id; }

const vector<unsigned> &State::getVector() const { return v; }

bool State::isValid() const { return is_valid; }

State State::getNextState(const Action &_a) const {
  State next_state = *this;

  static std::random_device seed_gen;
  static std::mt19937 rd(seed_gen());

  for (unsigned i = 0; i < 6; i++) {
    // 使用可能な材料数とアクションで要求される材料数の最小値を取る
    unsigned available = next_state.v[i];
    unsigned required = _a.getVector()[i];
    unsigned actual_used = std::min(available, required);

    for (unsigned j = 0; j < actual_used; j++) {
      next_state.v[i]--;
      next_state.v[rd() % 6]++;
    }
  }
  next_state.id = convertVectorToID(next_state.v);
  return next_state;
}